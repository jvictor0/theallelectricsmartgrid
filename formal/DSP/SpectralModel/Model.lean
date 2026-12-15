import DSP.SpectralModel.Extraction
import DSP.SpectralModel.Matcher
import DSP.StateFocus

namespace DSP.SpectralModel

open Codegen.Index

abbrev Parameters := Vector Float32 4

structure Lane where
  fraction : Float32
  index : Fin 4
  deriving Inhabited

private def nextLane (index : Fin 4) : Fin 4 :=
  if h : index.val < 3 then addFin index.val 1 4 (by omega) else 0

def linearParameter (parameter : Parameters) (lane : Lane) : Float32 :=
  let left := parameter.get lane.index
  let right := parameter.get (nextLane lane.index)
  left + (right - left) * lane.fraction

def positiveParameter (parameter : Parameters) (lane : Lane) : Float32 :=
  let left := max 1e-12 (parameter.get lane.index).toFloat
  let right := max 1e-12 (parameter.get (nextLane lane.index)).toFloat
  if left == right then left.toFloat32
  else (left * Float.exp (lane.fraction.toFloat * Float.log (right / left))).toFloat32

def laneAt (linearFrequency : Parameters) (logFrequency : Float32) : Lane :=
  let scale : Float32 :=
    if logFrequency ≤ 0 then (max 1e-12 (linearFrequency.get 0).toFloat).toFloat32
    else if 6 < logFrequency then (max 1e-12 (linearFrequency.get 3).toFloat).toFloat32
    else
      let intermediate : Lane :=
        if logFrequency ≤ 2 then ⟨logFrequency / 2, 0⟩
        else if logFrequency ≤ 4 then ⟨(logFrequency - 2) / 2, 1⟩
        else ⟨(logFrequency - 4) / 2, 2⟩
      positiveParameter linearFrequency intermediate
  let position := (logFrequency * scale) * 4
  let floor := Float32.floor position
  let segment := floorMod floor.toFloat.toInt64.toInt 4 (by decide)
  have lower := Int.emod_nonneg floor.toFloat.toInt64.toInt (by decide : (4 : Int) ≠ 0)
  have upper := Int.emod_lt_of_pos floor.toFloat.toInt64.toInt (by decide : (0 : Int) < 4)
  ⟨position - floor, ⟨toNat segment lower, by unfold segment floorMod toNat; omega⟩⟩

structure TrackingInput where
  budget : Endpoint
  linearFrequency : Parameters
  attack : Parameters
  decay : Parameters
  portamento : Parameters
  density : Parameters

private structure TrackingPolicy where
  lane : Float32 → Lane
  attack : Lane → Float32
  decay : Lane → Float32
  portamento : Lane → Float32
  density : Lane → Float32

private def lanePolicy (input : TrackingInput) : TrackingPolicy :=
  ⟨laneAt input.linearFrequency, positiveParameter input.attack, positiveParameter input.decay,
    positiveParameter input.portamento, positiveParameter input.density⟩

structure Atom (Payload : Type) where
  targetFrequency : Float32
  logFrequency : Float32
  analysisMagnitude : Float32
  analysisPhase : Float32
  lane : Lane
  frequency : Float32
  magnitude : Float32
  payload : Payload
  deriving Inhabited

structure ModelLayout where
  analysis : Type
  window : Type
  residual : Type
  binLogs : Type

def modelView : ModelLayout := ⟨AnalysisView, HannTable, Vector Float32 2048, Vector Float32 2048⟩
def partialStorage : ModelLayout := ⟨AnalysisStorage, PUnit, Vector Float32 2048, PUnit⟩
def vocoderStorage : ModelLayout := ⟨AnalysisStorage, PUnit, PUnit, PUnit⟩

structure Model (Payload : Type) (layout : ModelLayout := modelView) where
  extraction : Extraction layout.analysis layout.window
  matcher : Matcher Float32 Float
  atoms : SortBuffer (Atom Payload) 512
  count : Endpoint
  residual : layout.residual
  binLogFrequencies : layout.binLogs
  claimed : Vector Bool 256

def deathMagnitude : Float32 := 1e-5

def slew {R : Type} [Add R] [Sub R] [Mul R] (current target alpha : R) : R :=
  current + alpha * (target - current)

def envelope (attack decay current target : Float32) : Float32 :=
  slew current target (if current < target then attack else decay)

variable {Payload : Type} {layout : ModelLayout}

private def mergeMatched (policy : TrackingPolicy) (atom : Atom Payload) (peak : AnalysisPeak)
    (logFrequency : Float32) : Atom Payload :=
  let target := if atom.magnitude ≤ peak.magnitude then
    { atom with
      targetFrequency := peak.frequency
      logFrequency
      analysisPhase := peak.phase
      lane := policy.lane (logFrequency + 10) }
    else atom
  let lane := target.lane
  { target with
    analysisMagnitude := peak.magnitude
    magnitude := envelope (policy.attack lane) (policy.decay lane) atom.magnitude peak.magnitude
    frequency := slew atom.frequency target.targetFrequency (policy.portamento lane) }

private def release (policy : TrackingPolicy) (atom : Atom Payload) (dominated : Bool) : Atom Payload :=
  if dominated then { atom with analysisMagnitude := 0, magnitude := 0 }
  else { atom with
    analysisMagnitude := 0
    magnitude := slew atom.magnitude 0 (policy.decay atom.lane)
    frequency := slew atom.frequency atom.targetFrequency (policy.portamento atom.lane) }

private def start (policy : TrackingPolicy) (peak : AnalysisPeak) (logFrequency : Float32)
    (payload : Payload) : Atom Payload :=
  let lane := policy.lane (logFrequency + 10)
  ⟨peak.frequency, logFrequency, peak.magnitude, peak.phase, lane, peak.frequency,
    max deathMagnitude (slew 0 peak.magnitude (policy.attack lane)), payload⟩

private def sortPeaks (less : AnalysisPeak → AnalysisPeak → Bool) (count : Fin 1024) :
    StateM (Model Payload layout) PUnit :=
  DSP.focus Model.extraction (fun state extraction => { state with extraction }) <|
    DSP.focus Extraction.peaks (fun state peaks => { state with peaks }) <|
      sort less count (by decide)

private def sortAtoms (less : Atom Payload → Atom Payload → Bool) (count : Fin 513) :
    StateM (Model Payload layout) PUnit :=
  DSP.focus Model.atoms (fun state atoms => { state with atoms }) (sort less count (by decide))

private def peakCount (budget : Endpoint) (count : Fin 1024) : Endpoint :=
  if h : count.val < budget.val then ⟨count.val, by omega⟩ else budget

private def prepareMatcher (policy : TrackingPolicy) (oldCount peaks : Endpoint) :
    StateM (Model Payload layout) PUnit := do
  Fin.foldlM oldCount.val (fun _ i => do
    let atom ← DSP.readState fun state => state.atoms.entries.get ⟨i.val, by have := i.isLt; omega⟩
    let value : MatchAtom Float32 := ⟨atom.logFrequency, atom.magnitude, policy.density atom.lane⟩
    modify fun state =>
      let atoms := state.matcher.atoms.set i.val value (by have := i.isLt; omega)
      { state with matcher := { state.matcher with atoms } }) PUnit.unit
  Fin.foldlM peaks.val (fun _ i => do
    let peak ← DSP.readState fun state => state.extraction.peaks.entries.get ⟨i.val, by have := i.isLt; omega⟩
    let value : MatchPeak Float32 := ⟨log232 peak.frequency, peak.magnitude⟩
    modify fun state =>
      let peaks := state.matcher.peaks.set i.val value (by have := i.isLt; omega)
      { state with matcher := { state.matcher with peaks } }
    modify fun state => { state with claimed := state.claimed.set i.val false (by have := i.isLt; omega) }) PUnit.unit

private def isDominated (atom : MatchAtom Float32) (peaks : Endpoint) : StateM (Model Payload layout) Bool := do
  let finish := atom.logFrequency + atom.density
  let (dominated, _) ← foldUntilM peaks.val (fun (cursor : Bool × Nat) => do
    let index := cursor.2
    if h : index < 256 then
      let peak ← DSP.readState fun state => state.matcher.peaks.get ⟨index, h⟩
      if finish < peak.logFrequency then pure (.done (false, index))
      else if atom.magnitude < matchTheta atom peak then pure (.done (true, index))
      else pure (.yield (false, addNat index 1 (by omega)))
    else pure (.done (false, index))) (false, 0)
  pure dominated

private def merge (policy : TrackingPolicy) (oldCount peaks : Endpoint) : StateM (Model Payload layout) PUnit :=
  Fin.foldlM oldCount.val (fun _ i => do
    have h := i.isLt
    let index : TrackIndex := ⟨i.val, by omega⟩
    let atom ← DSP.readState fun state => state.atoms.entries.get ⟨i.val, by omega⟩
    let assigned ← DSP.readState fun state => state.matcher.assignment.get index
    let next ← if found : assigned.val < peaks.val then do
      let peak ← DSP.readState fun state => state.extraction.peaks.entries.get ⟨assigned.val, by omega⟩
      let logFrequency ← DSP.readState fun state => (state.matcher.peaks.get ⟨assigned.val, by omega⟩).logFrequency
      modify fun state => { state with claimed := state.claimed.set assigned.val true (by omega) }
      pure (mergeMatched policy atom peak logFrequency)
    else do
      let density ← DSP.readState fun state => (state.matcher.atoms.get index).density
      let dominated ← isDominated ⟨atom.logFrequency, atom.magnitude, density⟩ peaks
      pure (release policy atom dominated)
    modify fun state => { state with atoms := ⟨state.atoms.entries.set i.val next (by omega)⟩ }) PUnit.unit

private def addBirths (policy : TrackingPolicy) (oldCount peaks : Endpoint) (payload : Payload) :
    StateM (Model Payload layout) (Fin 513) :=
  Fin.foldlM peaks.val (fun (count : Fin 513) i => do
    have h := i.isLt
    let peak ← DSP.readState fun state => state.extraction.peaks.entries.get ⟨i.val, by omega⟩
    let claimed ← DSP.readState fun state => state.claimed.get ⟨i.val, by omega⟩
    if !claimed && deathMagnitude ≤ peak.magnitude then
      if room : count.val < 512 then
        let logFrequency ← DSP.readState fun state => (state.matcher.peaks.get ⟨i.val, by omega⟩).logFrequency
        let atom := start policy peak logFrequency payload
        modify fun state => { state with atoms := ⟨state.atoms.entries.set count.val atom room⟩ }
        pure (addFin count.val 1 513 (by omega))
      else pure count
    else pure count) ⟨oldCount.val, by omega⟩

private def finite (x : Float32) : Bool := x.toFloat.isFinite

private def stronger (a b : Atom Payload) : Bool :=
  if finite a.magnitude then !finite b.magnitude || b.magnitude < a.magnitude else false

private def retain (budget : Endpoint) (count : Fin 513) : StateM (Model Payload layout) PUnit := do
  sortAtoms stronger count
  let limit := if h : count.val < budget.val then (⟨count.val, by omega⟩ : Endpoint) else budget
  let kept ← foldUntilM limit.val (fun (kept : Endpoint) => do
    if h : kept.val < 256 then
      let atom ← DSP.readState fun state => state.atoms.entries.get ⟨kept.val, by omega⟩
      if finite atom.magnitude && deathMagnitude ≤ atom.magnitude then
        pure (.yield (addFin kept.val 1 257 (by omega)))
      else pure (.done kept)
    else pure (.done kept)) 0
  modify fun state => { state with count := kept }

private def trackWith (policy : TrackingPolicy) (budget : Endpoint) (payload : Payload) :
    StateM (Model Payload layout) PUnit := do
  let candidates ← DSP.readState fun state => state.extraction.count
  let peaks := peakCount budget candidates
  let oldCount ← DSP.readState Model.count
  let rankingCount := if budget.val < candidates.val then candidates else 0
  sortPeaks (fun a b => b.magnitude < a.magnitude) rankingCount
  sortPeaks (fun a b => a.frequency < b.frequency) ⟨peaks.val, by omega⟩
  sortAtoms (fun a b => a.logFrequency < b.logFrequency) ⟨oldCount.val, by omega⟩
  prepareMatcher policy oldCount peaks
  DSP.focus Model.matcher (fun state matcher => { state with matcher }) (assign32 ⟨oldCount, peaks⟩)
  merge policy oldCount peaks
  let count ← addBirths policy oldCount peaks payload
  retain budget count

def trackModel (input : TrackingInput) : StateM (Model Float layout) PUnit :=
  trackWith (lanePolicy input) input.budget 0

def binFrequency (bin : Bin) : Float32 := Float32.ofNat bin.val / 4096

def residualLogFrequency (bin : Bin) : Float32 :=
  log232 (binFrequency (if bin.val == 0 then 1 else bin)) + 10

structure ResidualBinLogTable where
  values : Vector Float32 2048

def prepareBinLogs (_ : PUnit.{1}) : StateM ResidualBinLogTable PUnit :=
  modify fun _ => { values := Vector.ofFn residualLogFrequency }

def smoothResidualWith {A W L : Type} (bins : AnalysisBins A) (readLog : L → Bin → Float32)
    (input : TrackingInput) : StateM (Model Float ⟨A, W, Vector Float32 2048, L⟩) PUnit :=
  Fin.foldlM 2048 (fun _ bin => do
    let logFrequency ← DSP.readState fun state => readLog state.binLogFrequencies bin
    let lane := laneAt input.linearFrequency logFrequency
    let measured ← DSP.readState fun state => magnitude (bins.coefficient state.extraction.transform bin)
    let residual ← DSP.readState fun state => state.residual.get bin
    let value := envelope (positiveParameter input.attack lane) (positiveParameter input.decay lane)
      residual measured
    modify fun state => { state with residual := state.residual.set bin value }) PUnit.unit

structure ModelInput where
  extraction : ExtractionInput
  tracking : TrackingInput

def analyzePartial (hann : HannTable) (binLogs : ResidualBinLogTable)
    (input : ModelInput) : StateM (Model Float partialStorage) PUnit := do
  DSP.focus Model.extraction (fun state extraction => {state with extraction})
    (extractWith ownedBins (fun _ => hann) input.extraction)
  smoothResidualWith ownedBins (fun _ => binLogs.values.get) input.tracking
  trackModel input.tracking

structure VocoderTrackingInput where
  budget : Endpoint
  attack : Float32
  decay : Float32

structure VocoderInput where
  extraction : ExtractionInput
  tracking : VocoderTrackingInput

structure VocoderModel (layout : ModelLayout := modelView) where
  model : Model Endpoint layout
  previousToCurrent : Vector Endpoint 256

private def scalarPolicy (input : VocoderTrackingInput) : TrackingPolicy :=
  ⟨fun _ => ⟨0, 0⟩, fun _ => input.attack, fun _ => input.decay, fun _ => 1, fun _ => 1 / 12⟩

def trackVocoderAtoms (input : VocoderTrackingInput) : StateM (Model Endpoint layout) PUnit := do
  let count ← DSP.readState Model.count
  Fin.foldlM count.val (fun _ i => do
    have bound := i.isLt
    let index : Fin 512 := ⟨i.val, by omega⟩
    let atom ← DSP.readState fun state => state.atoms.entries.get index
    modify fun state => { state with atoms :=
      ⟨state.atoms.entries.set index { atom with payload := ⟨i.val, by omega⟩ }⟩ }) PUnit.unit
  trackWith (scalarPolicy input) input.budget 256

def remapVocoderAtoms : StateM (VocoderModel layout) PUnit := do
  -- The payload is the pre-hop position, or 256 for a newly born atom.
  let count ← DSP.readState fun state => state.model.count
  Fin.foldlM count.val (fun _ i => do
    have bound := i.isLt
    let previous ← DSP.readState fun state => (state.model.atoms.entries.get ⟨i.val, by omega⟩).payload
    if old : previous.val < 256 then
      DSP.focus VocoderModel.previousToCurrent (fun s previousToCurrent => {s with previousToCurrent}) <|
        modify fun positions => positions.set previous.val ⟨i.val, by omega⟩ old) PUnit.unit

def trackVocoder (input : VocoderTrackingInput) : StateM VocoderModel PUnit := do
  DSP.focus VocoderModel.model (fun state model => { state with model }) (trackVocoderAtoms input)
  Fin.foldlM 256 (fun _ index => do
    modify fun state => { state with previousToCurrent := state.previousToCurrent.set index 256 }) PUnit.unit
  remapVocoderAtoms

def analyzeVocoder (input : VocoderInput) : StateM VocoderModel PUnit := do
  DSP.focus VocoderModel.model (fun state model => { state with model }) <|
    DSP.focus Model.extraction (fun state extraction => { state with extraction }) (extract input.extraction)
  trackVocoder input.tracking

end DSP.SpectralModel
