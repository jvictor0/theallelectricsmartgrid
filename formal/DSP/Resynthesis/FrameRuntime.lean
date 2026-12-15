import DSP.DelayMath
import DSP.FourierStorage
import DSP.PriorityQueueStorage
import DSP.Processor
import DSP.Random
import DSP.Resynthesis.FrameStorage
import DSP.Resynthesis.StorageSimulation
import DSP.StateFocus

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Bin Lane Oscillator)
open FrameStorage (Measurement RuntimeInput)

abbrev Lanes (R : Type) := Vector R 4
abbrev Coefficients (R : Type) := Vector (Lanes R) 2048
abbrev GraphColumn (R : Type) := Lanes (Vector R 2048)
abbrev Transform (R : Type) := FourierStorage.View (Lanes R) 4096 16384

/-- The graph's live prefix is in visit order. Lookup entries may be stale
after a reset, so membership is checked against the live prefix and its bins. -/
structure Graph (P : Type) where
  size : Lanes (Fin 2048)
  gates : GraphColumn GateState
  lookup : GraphColumn (Fin 2048)
  bins : GraphColumn (Fin 2048)
  roots : GraphColumn (Fin 2048)
  deltas : GraphColumn P
  small : GraphColumn Bool

abbrev StoredBin := Codegen.Index.StoredFin 2048 true
abbrev StoredSlot := Codegen.Index.StoredFin 2048 false
abbrev StoredGate := Codegen.Index.StoredTag GateState

structure GraphVisit (P : Type) where
  bin : StoredBin
  parent : StoredBin
  delta : P
  small : Bool

structure GraphLane (P : Type) where
  gates : Vector StoredGate 2048
  visits : Vector (GraphVisit P) 2048
  lookup : Vector StoredSlot 2048
  size : Fin 2048

/-- Views borrow the frame buffers and the persistent state of the vocoder.
Only the transforms and the traversal heap have native implementations. -/
structure Frame (R P W G : Type) (samples : Nat := 16384) (owned : Bool := false) where
  previousTransform : if owned then PUnit else Transform R
  transform : if owned then FourierStorage.Shared (Lanes R) 4096 samples else Transform R
  analysisMagnitude : Coefficients R
  previousMagnitude : Coefficients R
  analysisPhase : Coefficients R
  previousPhase : Coefficients R
  omega : Coefficients P
  synthesisMagnitude : Coefficients R
  oscillatorPhase : Vector (Coefficients P) 3
  graph : if owned then Lanes (GraphLane P) else Graph P
  rng : Lanes G
  slew : Lanes R
  queue : PriorityQueueStorage.View R (Fin 4094) 4096
  windowCosine : if owned then PUnit else Vector W 16384
  controls : if owned then PUnit else Lanes (Controls R)
  drive : if owned then PUnit else Lanes R

abbrev NativeFrame (R : Type) := Frame R Float Float32 UInt64
abbrev OwnedFrame (R : Type) (samples : Nat) := Frame R Float Float32 UInt64 samples true

variable {R P W G : Type} {samples : Nat} {owned : Bool}

private def inspect {S A : Type} (read : S → A) : StateM S A := do
  pure (read (← get))

private def readField {A B : Type} (getField : Frame R P W G samples owned → A)
    (putField : Frame R P W G samples owned → A → Frame R P W G samples owned)
    (read : A → B) : StateM (Frame R P W G samples owned) B :=
  if owned then DSP.focus getField putField (inspect read)
  else inspect fun state => read (getField state)

def readBin (table : Coefficients R) (lane : Lane) (bin : Bin) : R :=
  (table.get bin.coefficient).get lane

private def writeLane {A : Type} {n : Nat} (table : Vector (Lanes A) n)
    (lane : Lane) (index : Fin n) (value : A) : Vector (Lanes A) n :=
  table.set index ((table.get index).set lane value)

def writeBin (table : Coefficients R) (lane : Lane) (bin : Bin) (value : R) : Coefficients R :=
  let index := bin.coefficient
  writeLane table lane index value

theorem readBin_write (table : Coefficients R) (lane other : Lane) (bin target : Bin) (value : R) :
    readBin (writeBin table lane bin value) other target =
      if lane = other ∧ bin = target then value else readBin table other target := by
  by_cases sameBin : bin = target
  · subst target
    by_cases sameLane : lane = other
    · subst other
      simp [readBin, writeBin, writeLane, Vector.get]
    · have different : lane.val ≠ other.val := fun eq => sameLane (Fin.ext eq)
      simp [readBin, writeBin, writeLane, Vector.get, sameLane, different]
  · have different : bin.coefficient.val ≠ target.coefficient.val := by
      intro equal
      change bin.val + 1 = target.val + 1 at equal
      exact sameBin (Fin.ext (by omega))
    simp [readBin, writeBin, writeLane, Vector.get, sameBin, different]

private def withGraph {A : Type} (action : StateM (Graph P) A) : StateM (Frame R P W G samples false) A :=
  DSP.focus Frame.graph (fun state graph => { state with graph }) action

private def withOwnedGraph {A : Type} (action : StateM (Lanes (GraphLane P)) A) :
    StateM (Frame R P W G samples true) A :=
  DSP.focus Frame.graph (fun state graph => {state with graph}) action

private def withQueue {A : Type} (action : StateM (PriorityQueueStorage.View R (Fin 4094) 4096) A) :
    StateM (Frame R P W G samples owned) A :=
  DSP.focus Frame.queue (fun state queue => { state with queue }) action

private def withTransform {A : Type} (action : StateM (Transform R) A) : StateM (Frame R P W G) A :=
  DSP.focus Frame.transform (fun state transform => { state with transform }) action

private def withPreviousTransform {A : Type} (action : StateM (Transform R) A) : StateM (Frame R P W G) A :=
  DSP.focus Frame.previousTransform (fun state transform => { state with previousTransform := transform }) action

private def writeGraphColumn {A : Type} (column : GraphColumn A)
    (lane : Lane) (index : Fin 2048) (value : A) : GraphColumn A :=
  column.set lane ((column.get lane).set index value)

private def gate (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples owned) GateState :=
  match owned with
  | false => withGraph <| inspect fun graph => (graph.gates.get lane).get bin.coefficient
  | true => withOwnedGraph <| inspect fun graph => ((graph.get lane).gates.get bin.coefficient).tag

private def setGateAt (lane : Lane) (bin : Fin 2048) (gate : GateState) : StateM (Frame R P W G samples owned) PUnit :=
  match owned with
  | false => withGraph <| modify fun graph => {graph with gates := writeGraphColumn graph.gates lane bin gate}
  | true => withOwnedGraph <| modify fun graph =>
    let row := graph.get lane
    graph.set lane {row with gates := row.gates.set bin ⟨gate⟩}

private def setGate (lane : Lane) (bin : Bin) (gate : GateState) : StateM (Frame R P W G samples owned) PUnit :=
  setGateAt lane bin.coefficient gate

def activeBin (coefficient : Fin 2048) : Bin :=
  if h : 0 < coefficient.val then
    ⟨Codegen.Index.subNat coefficient.val 1 h, by
      change coefficient.val - 1 < 2047
      have := coefficient.isLt
      omega⟩
  else 0

def computed (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples owned) Bool :=
  match owned with
  | false => withGraph <| inspect fun graph =>
    let slot := (graph.lookup.get lane).get bin.coefficient
    slot.val < (graph.size.get lane).val && ((graph.bins.get lane).get slot).val == bin.coefficient.val
  | true => withOwnedGraph <| inspect fun graph =>
    let row := graph.get lane
    let slot := (row.lookup.get bin.coefficient).index
    slot.val < row.size.val && (row.visits.get slot).bin.index.val == bin.coefficient.val

def readLink (graph : Graph P) (lane : Lane) (slot : Fin 2048) : PhaseLink P 4096 :=
  ⟨activeBin ((graph.roots.get lane).get slot), (graph.deltas.get lane).get slot, (graph.small.get lane).get slot⟩

private def readOwnedLink (visit : GraphVisit P) : PhaseLink P 4096 :=
  ⟨activeBin visit.parent.index, visit.delta, visit.small⟩

def link (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples owned) (PhaseLink P 4096) :=
  match owned with
  | false => withGraph <| inspect fun graph => readLink graph lane ((graph.lookup.get lane).get bin.coefficient)
  | true => withOwnedGraph <| inspect fun graph =>
    let row := graph.get lane
    readOwnedLink (row.visits.get (row.lookup.get bin.coefficient).index)

def put (lane : Lane) (bin : Bin) (link : PhaseLink P 4096) : StateM (Frame R P W G samples owned) PUnit :=
  match owned with
  | false => withGraph do
    let slot ← inspect fun graph => graph.size.get lane
    if h : slot.val < 2047 then
      modify fun graph => { graph with
        size := graph.size.set lane (Codegen.Index.addFin slot.val 1 2048 (by omega))
        lookup := writeGraphColumn graph.lookup lane bin.coefficient slot
        bins := writeGraphColumn graph.bins lane slot bin.coefficient
        roots := writeGraphColumn graph.roots lane slot link.root.coefficient
        deltas := writeGraphColumn graph.deltas lane slot link.delta
        small := writeGraphColumn graph.small lane slot link.small }
  | true => withOwnedGraph do
    let slot ← inspect fun graph => (graph.get lane).size
    if h : slot.val < 2047 then
      modify fun graph =>
        let row := graph.get lane
        let visit := GraphVisit.mk ⟨bin.coefficient, by decide⟩ ⟨link.root.coefficient, by decide⟩ link.delta link.small
        graph.set lane {
          size := Codegen.Index.addFin slot.val 1 2048 (by omega)
          lookup := row.lookup.set bin.coefficient ⟨slot, by decide⟩
          visits := row.visits.set slot visit
          gates := row.gates }

def graphSize (lane : Lane) : StateM (Frame R P W G samples owned) (Fin 2048) :=
  match owned with
  | false => withGraph <| inspect fun graph => graph.size.get lane
  | true => withOwnedGraph <| inspect fun graph => (graph.get lane).size

def visitAt (lane : Lane) (index : Bin) : StateM (Frame R P W G samples owned) (SpectrumStorage.Visit P) :=
  match owned with
  | false => withGraph <| inspect fun graph =>
    let slot : Fin 2048 := ⟨index.val, by have := index.isLt; omega⟩
    ⟨activeBin ((graph.bins.get lane).get slot), readLink graph lane slot⟩
  | true => withOwnedGraph <| inspect fun graph =>
    let slot : Fin 2048 := ⟨index.val, by have := index.isLt; omega⟩
    let visit := (graph.get lane).visits.get slot
    ⟨activeBin visit.bin.index, readOwnedLink visit⟩

def clearOrder (lane : Lane) : StateM (Frame R P W G samples owned) PUnit :=
  match owned with
  | false => withGraph <| modify fun graph => {graph with size := graph.size.set lane 0}
  | true => withOwnedGraph <| modify fun graph => graph.set lane {(graph.get lane) with size := 0}

def packEntry (entry : PVDR.Entry R 4096) : PriorityQueueStorage.Item R (Fin 4094) :=
  let payload : Fin 4094 :=
    if entry.previous then Codegen.Index.addFin entry.bin.val 2047 4094 (by have := entry.bin.isLt; omega)
    else ⟨entry.bin.val, by have := entry.bin.isLt; omega⟩
  ⟨entry.magnitude, payload⟩

def unpackEntry (item : PriorityQueueStorage.Item R (Fin 4094)) : PVDR.Entry R 4096 :=
  if h : 2047 ≤ item.payload.val then
    let bin : Bin := ⟨Codegen.Index.subNat item.payload.val 2047 h, by
      change item.payload.val - 2047 < 2047
      have := item.payload.isLt
      omega⟩
    ⟨bin, true, item.priority⟩
  else ⟨⟨item.payload.val, by omega⟩, false, item.priority⟩

def push [LT R] [DecidableLT R] (entry : PVDR.Entry R 4096) : StateM (Frame R P W G samples owned) PUnit :=
  let item := packEntry entry
  withQueue fun queue =>
    if room : queue.size.val < 4096 then
      PriorityQueueStorage.push item.priority item.payload queue room
    else (⟨⟩, queue)

def pop [LT R] [DecidableLT R] : StateM (Frame R P W G samples owned) (Option (PVDR.Entry R 4096)) := do
  match ← withQueue PriorityQueueStorage.pop with
  | none => pure none
  | some item => pure (some (unpackEntry item))

private def nextPhase (draw : G → R × G) (lane : Lane) : StateM (Frame R P W G samples owned) R :=
  modifyGet fun state =>
    let (phase, next) := draw (state.rng.get lane)
    (phase, { state with rng := state.rng.set lane next })

private def magnitude (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples owned) R :=
  readField Frame.analysisMagnitude (fun state table => {state with analysisMagnitude := table})
    (fun table => readBin table lane bin)

private def previousMagnitude (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples owned) R :=
  readField Frame.previousMagnitude (fun state table => {state with previousMagnitude := table})
    (fun table => readBin table lane bin)

private def analysisPhase (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples owned) R :=
  readField Frame.analysisPhase (fun state table => {state with analysisPhase := table})
    (fun table => readBin table lane bin)

private def previousPhase (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples owned) R :=
  readField Frame.previousPhase (fun state table => {state with previousPhase := table})
    (fun table => readBin table lane bin)

private def omegaAt (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples owned) P :=
  readField Frame.omega (fun state table => {state with omega := table})
    (fun table => readBin table lane bin)

private def setOmega (lane : Lane) (bin : Bin) (value : P) : StateM (Frame R P W G samples owned) PUnit :=
  modify fun state => { state with omega := writeBin state.omega lane bin value }

@[implicit_reducible] def traversal [LT R] [DecidableLT R] (draw : G → R × G) :
    PVDR.Storage.Traversal (Frame R P W G samples owned) R P 4096 where
  magnitude := magnitude
  previousMagnitude := previousMagnitude
  phase := analysisPhase
  omega := omegaAt
  gate := gate
  setGate := setGate
  computed := computed
  link := link
  put := put
  push _ := push
  pop _ := pop
  nextPhase := nextPhase draw

private def spectrumMagnitude (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples owned) R :=
  readField Frame.synthesisMagnitude (fun state table => {state with synthesisMagnitude := table})
    (fun table => readBin table lane bin)

private def setSpectrumMagnitude (lane : Lane) (bin : Bin) (value : R) : StateM (Frame R P W G samples owned) PUnit :=
  modify fun state => { state with synthesisMagnitude := writeBin state.synthesisMagnitude lane bin value }

private def phase (lane : Lane) (osc : Oscillator) (bin : Bin) : StateM (Frame R P W G samples owned) P :=
  readField Frame.oscillatorPhase (fun state table => {state with oscillatorPhase := table})
    (fun table => readBin (table.get osc) lane bin)

private def setPhase (lane : Lane) (osc : Oscillator) (bin : Bin) (value : P) : StateM (Frame R P W G samples owned) PUnit :=
  modify fun state =>
    let phases := state.oscillatorPhase.get osc
    { state with oscillatorPhase := state.oscillatorPhase.set osc (writeBin phases lane bin value) }

private def withOutputSpectrum {A : Type} (action : StateM (FourierStorage.Spectrum (Lanes R) 4096) A) :
    StateM (Frame R P W G) A :=
  withTransform <| DSP.focus FourierStorage.View.synthesis (fun state synthesis => { state with synthesis }) action

private def coefficient (lane : Lane) (bin : Bin) : StateM (Frame R P W G) (ComplexValue R) :=
  withOutputSpectrum <| inspect fun spectrum => ⟨readBin spectrum.real lane bin, readBin spectrum.imag lane bin⟩

private def setCoefficient (lane : Lane) (bin : Bin) (value : ComplexValue R) : StateM (Frame R P W G) PUnit :=
  withOutputSpectrum <| modify fun spectrum => { spectrum with
    real := writeBin spectrum.real lane bin value.real
    imag := writeBin spectrum.imag lane bin value.imag }

theorem setCoefficient_read (lane : Lane) (bin : Bin) (state : Frame R P W G) :
    (setCoefficient lane bin ((coefficient lane bin).run state).1).run state = (⟨⟩, state) := by
  have writeRead (table : Coefficients R) : writeBin table lane bin (readBin table lane bin) = table := by
    simp [writeBin, writeLane, readBin, Vector.get]
  let spectrum := state.transform.synthesis
  change (PUnit.unit, { state with transform.synthesis := { spectrum with
    real := writeBin spectrum.real lane bin (readBin spectrum.real lane bin)
    imag := writeBin spectrum.imag lane bin (readBin spectrum.imag lane bin) } }) = _
  rw [writeRead, writeRead]
  cases state
  rfl

private def clearOutput [OfNat R 0] : StateM (Frame R P W G) PUnit :=
  withOutputSpectrum <|
    let zero : Lanes R := Vector.ofFn fun _ => 0
    Fin.foldlM 2048 (fun _ bin =>
      modify fun spectrum => { spectrum with
        real := spectrum.real.set bin zero
        imag := spectrum.imag.set bin zero }) PUnit.unit

@[implicit_reducible] private def renderStorageWith
    (math : SpectrumStorage.SynthesisMath (Frame R P W G samples owned) R P)
    (readControls : Lane → StateM (Frame R P W G samples owned) (Controls R))
    (clear : [OfNat R 0] → StateM (Frame R P W G samples owned) PUnit)
    (read : Lane → Bin → StateM (Frame R P W G samples owned) (ComplexValue R))
    (write : Lane → Bin → ComplexValue R → StateM (Frame R P W G samples owned) PUnit) :
    SpectrumStorage.RenderStorage (Frame R P W G samples owned) R P where
  controls := readControls
  graphSize := graphSize
  visitAt := visitAt
  gate := gate
  analysisPhase := analysisPhase
  omega := omegaAt
  setOmega := setOmega
  synthesisMagnitude := spectrumMagnitude
  phase := phase
  setPhase := setPhase
  clearOutput := clear
  coefficient := read
  setCoefficient := write
  polar := math.polar
  round := math.round
  ratio := math.ratio

@[implicit_reducible] def renderStorage (math : SpectrumStorage.SynthesisMath (Frame R P W G) R P) :
    SpectrumStorage.RenderStorage (Frame R P W G) R P :=
  renderStorageWith math (fun lane => inspect fun state => state.controls.get lane) clearOutput coefficient setCoefficient

private def measure [Add R] [Mul R] (sqrt : R → R) (angle : R → R → R) (lane : Lane) (bin : Bin) :
    StateM (Transform R) (Measurement R) :=
  DSP.focus FourierStorage.View.analysis (fun state analysis => { state with analysis }) <|
    inspect fun spectrum =>
      let real := readBin spectrum.real lane bin
      let imag := readBin spectrum.imag lane bin
      ⟨sqrt (real * real + imag * imag), angle imag real⟩

private def current (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples owned) (Measurement R) :=
  if owned then do
    let mag ← magnitude lane bin
    let phase ← analysisPhase lane bin
    pure ⟨mag, phase⟩
  else inspect fun state => ⟨readBin state.analysisMagnitude lane bin, readBin state.analysisPhase lane bin⟩

private def setPrevious (lane : Lane) (bin : Bin) (value : Measurement R) : StateM (Frame R P W G samples owned) PUnit :=
  modify fun state => { state with
    previousMagnitude := writeBin state.previousMagnitude lane bin value.magnitude
    previousPhase := writeBin state.previousPhase lane bin value.phase }

private def setCurrent (lane : Lane) (bin : Bin) (value : Measurement R) (omega : P) : StateM (Frame R P W G samples owned) PUnit :=
  modify fun state => { state with
    analysisMagnitude := writeBin state.analysisMagnitude lane bin value.magnitude
    analysisPhase := writeBin state.analysisPhase lane bin value.phase
    omega := writeBin state.omega lane bin omega }

private def setSlew (lane : Lane) (cutoff : R) : StateM (Frame R P W G samples owned) PUnit :=
  modify fun state => { state with slew := state.slew.set lane cutoff }

private def readSlew (lane : Lane) : StateM (Frame R P W G samples owned) R :=
  readField Frame.slew (fun state slew => {state with slew}) (·.get lane)

private def clearGraphLane (lane : Lane) : StateM (Frame R P W G samples owned) PUnit :=
  match owned with
  | false => withGraph <| Fin.foldlM 2048 (fun _ bin =>
      modify fun graph => {graph with gates := writeGraphColumn graph.gates lane bin .low}) PUnit.unit
  | true => Fin.foldlM 2048 (fun _ bin => setGateAt lane bin .low) PUnit.unit

private def clearLane [OfNat R 0] [OfNat P 0] (lane : Lane) : StateM (Frame R P W G samples owned) PUnit := do
  let _ ← Fin.foldlM 2048 (fun _ bin =>
    modify fun state => { state with
      analysisMagnitude := writeLane state.analysisMagnitude lane bin 0
      previousMagnitude := writeLane state.previousMagnitude lane bin 0
      analysisPhase := writeLane state.analysisPhase lane bin 0
      previousPhase := writeLane state.previousPhase lane bin 0
      omega := writeLane state.omega lane bin 0 }) PUnit.unit
  let _ ← Fin.foldlM 3 (fun _ osc =>
    Fin.foldlM 2048 (fun _ bin => modify fun state =>
      let phases := state.oscillatorPhase.get osc
      { state with oscillatorPhase := state.oscillatorPhase.set osc (writeLane phases lane bin 0) }) PUnit.unit) PUnit.unit
  clearGraphLane lane
  clearOrder lane

private def clearMagnitude [OfNat R 0] (lane : Lane) : StateM (Frame R P W G samples owned) PUnit :=
  Fin.foldlM 2048 (fun _ bin =>
    modify fun state => { state with synthesisMagnitude := writeLane state.synthesisMagnitude lane bin 0 }) PUnit.unit

private def withSamples {A : Type} (action : StateM (FourierStorage.Samples (Lanes R) 16384) A) :
    StateM (Frame R P W G) A :=
  withTransform <| DSP.focus FourierStorage.View.output (fun state output => { state with output }) action

@[implicit_reducible] def frameAccess [OfNat R 0] [OfNat P 0] [Add R] [Mul R]
    [FourierStorage.Transform (Lanes R) 4096 16384]
    (sqrt : R → R) (angle : R → R → R) (windowWeight : W → R) (slewAlpha : R → R) : FrameStorage.FrameAccess (Frame R P W G) R P (samples := 16384) where
  fft previous := if previous then withPreviousTransform FourierStorage.fft else withTransform FourierStorage.fft
  ifft := withTransform FourierStorage.ifft
  measurement lane bin := withTransform (measure sqrt angle lane bin)
  previousMeasurement lane bin := withPreviousTransform (measure sqrt angle lane bin)
  previousPhase := previousPhase
  current := current
  setPrevious := setPrevious
  setCurrent := setCurrent
  magnitude := spectrumMagnitude
  setMagnitude := setSpectrumMagnitude
  slewCutoff := readSlew
  setSlewCutoff := setSlew
  slewCoefficient cutoff := pure (slewAlpha cutoff)
  getSample lane index := withSamples <| inspect fun output => (output.table.get index).get lane
  putSample lane index value := withSamples <| modify fun output =>
    { output with table := writeLane output.table lane index value }
  window index := inspect fun state => windowWeight (state.windowCosine.get index)
  clearLane := clearLane
  clearMagnitude := clearMagnitude
  clearOrder := clearOrder
  drive lane := inspect fun state => state.drive.get lane

/-- The frame action over the packed storage layout. The exact and native
interpretations supply numerical primitives to the same storage actions. -/
def run [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3]
    [LE R] [DecidableLE R] [LT R] [DecidableLT R] [Max R]
    [Div R] [Sub R] [Add R] [Mul R] [IfLess R]
    [OfNat P 0] [OfNat P 1] [Add P] [Sub P] [Mul P] [Div P] [Neg P]
    [OfScientific P] [LT P] [DecidableLT P] [IfLess P]
    [FourierStorage.Transform (Lanes R) 4096 16384]
    (widen : R → P) (narrow : P → R) (natSample : Nat → R) (natPhase : Nat → P) (floor : P → P)
    (sqrt : R → R) (angle : R → R → R) (windowWeight : W → R) (slewAlpha : R → R)
    (draw : G → R × G) (math : SpectrumStorage.SynthesisMath (Frame R P W G) R P)
    (input : RuntimeInput R P) : StateM (Frame R P W G) PUnit :=
  FrameStorage.runRuntime
    (frame := frameAccess sqrt angle windowWeight slewAlpha)
    (render := renderStorage math)
    (graph := traversal draw)
    widen narrow natSample natPhase floor sqrt input math

private def runNative [BEq R] [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3]
    [LE R] [DecidableLE R] [LT R] [DecidableLT R] [Max R]
    [Div R] [Sub R] [Add R] [Mul R] [Neg R] [IfLess R]
    [FourierStorage.Transform (Lanes R) 4096 16384]
    (widen : R → Float) (narrow : Float → R) (natSample : Nat → R)
    (sqrt : R → R) (angle : R → R → R) (from32 : Float32 → R) (to32 : R → Float32)
    (input : RuntimeInput R Float) : StateM (NativeFrame R) PUnit :=
  run widen narrow natSample Float.ofNat Float.floor sqrt angle
    (fun cosine => from32 (0.5 * (1 - cosine))) FrameStorage.approximateSlewAlpha
    (fun seed => let (phase, next) := Random.drawPhase seed; (from32 phase, next))
    (FrameStorage.nativeSynthesisMath (FrameStorage.polarInTurns to32 from32)) input

def run32 [FourierStorage.Transform (Lanes Float32) 4096 16384] (input : RuntimeInput Float32 Float) :=
  runNative Float32.toFloat Float.toFloat32 Float32.ofNat Float32.sqrt DelayMath.phaseFloat32Wide id id input

def run64 [FourierStorage.Transform (Lanes Float) 4096 16384] (input : RuntimeInput Float Float) :=
  runNative id id Float.ofNat Float.sqrt DelayMath.phaseFloat Float32.toFloat Float.toFloat32 input

instance [FourierStorage.Transform (Lanes Float32) 4096 16384] :
    StatefulProcessor (NativeFrame Float32) (RuntimeInput Float32 Float) PUnit := ⟨run32⟩

instance [FourierStorage.Transform (Lanes Float) 4096 16384] :
    StatefulProcessor (NativeFrame Float) (RuntimeInput Float Float) PUnit := ⟨run64⟩

def onShared {A : Type} (action : StateM (FourierStorage.Shared (Lanes R) 4096 samples) A) :
    StateM (Frame R P W G samples true) A :=
  DSP.focus Frame.transform (fun s transform => {s with transform}) action

private def withSharedSpectrum {A : Type} (chooseAnalysis : Bool)
    (action : StateM (FourierStorage.OwnedSpectrum (Lanes R) 4096) A) :
    StateM (Frame R P W G samples true) A :=
  onShared <| if chooseAnalysis then
    DSP.focus FourierStorage.Shared.analysis (fun s analysis => {s with analysis}) action
  else
    DSP.focus FourierStorage.Shared.synthesis (fun s synthesis => {s with synthesis}) action

private def sharedCoefficient (analysis : Bool) (lane : Lane) (bin : Bin) :
    StateM (Frame R P W G samples true) (ComplexValue R) :=
  withSharedSpectrum analysis do
    let real ← FourierStorage.OwnedSpectrum.readReal bin.coefficient lane
    let imag ← FourierStorage.OwnedSpectrum.readImag bin.coefficient lane
    pure ⟨real, imag⟩

private def setSharedCoefficient (lane : Lane) (bin : Bin) (value : ComplexValue R) :
    StateM (Frame R P W G samples true) PUnit :=
  withSharedSpectrum false do
    FourierStorage.OwnedSpectrum.writeReal bin.coefficient lane value.real
    FourierStorage.OwnedSpectrum.writeImag bin.coefficient lane value.imag

private def clearSharedOutput [OfNat R 0] : StateM (Frame R P W G samples true) PUnit :=
  withSharedSpectrum false <|
    Fin.foldlM 2048 (fun _ bin => FourierStorage.OwnedSpectrum.clearBin bin) PUnit.unit

private def sharedMeasure [Add R] [Mul R] (sqrt : R → R) (angle : R → R → R)
    (lane : Lane) (bin : Bin) : StateM (Frame R P W G samples true) (Measurement R) := do
  let sample ← sharedCoefficient true lane bin
  pure ⟨sqrt (sample.real * sample.real + sample.imag * sample.imag), angle sample.imag sample.real⟩

def onSharedOutput {A : Type} (action : StateM (FourierStorage.OwnedSamples (Lanes R) samples) A) :
    StateM (Frame R P W G samples true) A :=
  onShared <| DSP.focus FourierStorage.Shared.output (fun s output => {s with output}) action

@[implicit_reducible] def ownedFrameAccess [FourierStorage.Transform (Lanes R) 4096 samples]
    [OfNat R 0] [OfNat R 1] [OfScientific R] [Add R] [Sub R] [Mul R]
    (sqrt : R → R) (angle : R → R → R) (slewAlpha : R → R) (cosine : Fin samples → R) :
    FrameStorage.FrameAccess (Frame R P W G samples true) R P (samples := samples) where
  fft previous := onShared (if previous then FourierStorage.forwardPrevious else FourierStorage.forwardCurrent)
  ifft := onShared FourierStorage.inverseShared
  measurement := sharedMeasure sqrt angle
  previousMeasurement := sharedMeasure sqrt angle
  previousPhase := previousPhase
  current := current
  setPrevious := setPrevious
  setCurrent := setCurrent
  magnitude := spectrumMagnitude
  setMagnitude := setSpectrumMagnitude
  slewCutoff := readSlew
  setSlewCutoff := setSlew
  slewCoefficient cutoff := pure (slewAlpha cutoff)
  getSample lane index := onSharedOutput (FourierStorage.OwnedSamples.readLane index lane)
  putSample lane index value := onSharedOutput (FourierStorage.OwnedSamples.writeLane index lane value)
  window index := pure (0.5 * (1 - cosine index))
  clearLane := clearLane
  clearMagnitude := clearMagnitude
  clearOrder := clearOrder
  drive _ := pure 0

def initOwnedFrame (seed : UInt64) : StateM (OwnedFrame Float32 samples) PUnit := do
  let seeds := Vector.ofFn fun lane : Lane =>
    if lane.val == 0 then seed
    else if lane.val == 1 then UInt64.add seed (UInt64.ofNat 1)
    else if lane.val == 2 then UInt64.add seed (UInt64.ofNat 2)
    else UInt64.add seed (UInt64.ofNat 3)
  modify fun state => {state with
    rng := seeds
    slew := Vector.ofFn fun _ => 0
    synthesisMagnitude := Vector.ofFn fun _ => Vector.ofFn fun _ => 0}
  let empty : GraphLane Float :=
    ⟨Vector.ofFn fun _ => ⟨.low⟩,
      Vector.ofFn fun _ => ⟨⟨0, by decide⟩, ⟨0, by decide⟩, 0, false⟩,
      Vector.ofFn fun _ => ⟨0, by decide⟩, 0⟩
  let graph : Lanes (GraphLane Float) := Vector.ofFn fun _ => empty
  withOwnedGraph (set graph)
  Fin.foldlM 4 (fun _ lane => clearLane lane) PUnit.unit

structure CaptureInput (R : Type) where
  controls : Lanes (Controls R)
  present : Lanes Bool

abbrev OwnedCaptureInput := CaptureInput Float32

structure CaptureMath (R P G S : Type) where
  widen : R → P
  narrow : P → R
  natSample : Nat → R
  natPhase : Nat → P
  floor : P → P
  sqrt : R → R
  angle : R → R → R
  slewAlpha : R → R
  draw : G → R × G
  synthesis : SpectrumStorage.SynthesisMath S R P

section OwnedCapture

variable [OfNat R 0] [OfNat P 0]

def resetLane (present : Bool) (lane : Lane) (any : Bool) : StateM (Frame R P W G samples true) Bool := do
  if present then pure true
  else
    clearLane lane
    clearMagnitude lane
    setSlew lane 0
    pure any

def resetUnavailable (present : Lanes Bool) : StateM (Frame R P W G samples true) Bool :=
  Fin.foldlM 4 (fun any lane => resetLane (present.get lane) lane any) false

@[simp] theorem resetLane_ready (present : Bool) (lane : Lane) (any : Bool) (state : Frame R P W G samples true) :
    ((resetLane present lane any).run state).1 = (present || any) := by
  cases present <;> rfl

theorem resetUnavailable_preserves_storage (present : Lanes Bool) :
    Preserves (fun state : Frame R P W G samples true => (state.transform, state.queue))
      (resetUnavailable present) := by
  unfold resetUnavailable
  apply Preserves.finFold
  intro any lane
  unfold resetLane
  split
  · exact Preserves.pure true
  · let keep (state : Frame R P W G samples true) := (state.transform, state.queue)
    have cleared : Preserves keep (clearLane lane) := by
      unfold clearLane
      apply Preserves.bind (Preserves.finFold (fun _ _ _ => rfl) PUnit.unit)
      intro _
      apply Preserves.bind (Preserves.finFold (fun _ _ => Preserves.finFold (fun _ _ _ => rfl) PUnit.unit) PUnit.unit)
      intro _
      apply Preserves.bind (Preserves.finFold (fun _ _ _ => rfl) PUnit.unit)
      exact fun _ _ => rfl
    have magnitude : Preserves keep (clearMagnitude lane) :=
      Preserves.finFold (fun _ _ _ => rfl) PUnit.unit
    have slew : Preserves keep (setSlew lane 0) := fun _ => rfl
    exact Preserves.bind cleared (fun _ => Preserves.bind magnitude
      (fun _ => Preserves.bind slew (fun _ => Preserves.pure any)))

theorem resetUnavailable_preserves_transform (present : Lanes Bool) :
    Preserves (Frame.transform (R := R) (P := P) (W := W) (G := G) (samples := samples) (owned := true))
      (resetUnavailable present) := fun state =>
  congrArg Prod.fst (resetUnavailable_preserves_storage present state)

variable [FourierStorage.Transform (Lanes R) 4096 samples]
  [OfScientific R] [OfNat R 1] [OfNat R 2] [OfNat R 3]
  [Add R] [Sub R] [Mul R] [Div R] [IfLess R] [LT R] [DecidableLT R] [LE R] [DecidableLE R] [Max R]
  [OfScientific P] [OfNat P 1] [OfNat P 1024]
  [Add P] [Sub P] [Mul P] [Div P] [Neg P] [IfLess P] [LT P] [DecidableLT P]

def analyzeOwned (math : CaptureMath R P G (Frame R P W G samples true)) (controls : Lanes (Controls R)) :
    StateM (Frame R P W G samples true) PUnit :=
  FrameStorage.analyzeFrame (frame := ownedFrameAccess math.sqrt math.angle math.slewAlpha (fun _ => 0))
    math.widen math.natSample math.natPhase math.floor 4
    (fun lane => setSlew lane (controls.get lane).slewUp) (fun cutoff => pure (math.slewAlpha cutoff))

def trackOwned (math : CaptureMath R P G (Frame R P W G samples true)) :
    StateM (Frame R P W G samples true) PUnit :=
  SpectrumStorage.forLanes 4
    (FrameStorage.trackLane (frame := ownedFrameAccess math.sqrt math.angle math.slewAlpha (fun _ => 0))
      (graph := traversal math.draw) math.widen math.narrow 1024 true 0)

@[implicit_reducible] def ownedRenderStorage
    (math : SpectrumStorage.SynthesisMath (Frame R P W G samples true) R P) (controls : Lanes (Controls R)) :
    SpectrumStorage.RenderStorage (Frame R P W G samples true) R P :=
  renderStorageWith math (fun lane => pure (controls.get lane))
    clearSharedOutput (sharedCoefficient false) setSharedCoefficient

def synthesizeOwnedSpectrum (math : CaptureMath R P G (Frame R P W G samples true))
    (controls : Lanes (Controls R)) : StateM (Frame R P W G samples true) PUnit :=
  SpectrumStorage.synthesize
    (render := ownedRenderStorage math.synthesis controls)
    math.widen math.natSample math.natPhase math.sqrt 4 math.synthesis

/-- The spectral pass stops at the synthesis spectrum. Its caller owns the inverse transform. -/
def synthesizeOwned (math : CaptureMath R P G (Frame R P W G samples true)) (controls : Lanes (Controls R)) :
    StateM (Frame R P W G samples true) PUnit := do
  analyzeOwned math controls
  trackOwned math
  synthesizeOwnedSpectrum math controls

/-- Drive is unused in the live process stage. Both time windows are measured
before the next transform overwrites their common spectrum. -/
def renderOwnedWith (math : CaptureMath R P G (Frame R P W G samples true))
    (input : CaptureInput R) : StateM (Frame R P W G samples true) Bool :=
  PriorityQueueStorage.withEmpty Frame.queue (fun s queue => {s with queue}) ⟨0, 0⟩ do
    let available ← resetUnavailable input.present
    if available then
      synthesizeOwned math input.controls
      onShared FourierStorage.inverseShared
    pure available

/-- Every launched frame runs the common analysis, tracking, synthesis and
inverse schedule with the same four lanes and owned storage as the export. -/
theorem renderOwnedWith_runs_frame (math : CaptureMath R P G (Frame R P W G samples true))
    (input : CaptureInput R) :
    renderOwnedWith math input =
      PriorityQueueStorage.withEmpty Frame.queue (fun s queue => {s with queue}) ⟨0, 0⟩ (do
        let available ← resetUnavailable input.present
        if available then
          FrameStorage.processFrame
            (frame := ownedFrameAccess math.sqrt math.angle math.slewAlpha (fun _ => 0))
            math.widen math.natSample math.natPhase math.floor 4
            (fun lane => setSlew lane (input.controls.get lane).slewUp)
            (FrameStorage.trackLane
              (frame := ownedFrameAccess math.sqrt math.angle math.slewAlpha (fun _ => 0))
              (graph := traversal math.draw) math.widen math.narrow 1024 true 0)
            (fun count => SpectrumStorage.synthesize
              (render := renderStorageWith math.synthesis (fun lane => pure (input.controls.get lane))
                clearSharedOutput (sharedCoefficient false) setSharedCoefficient)
              math.widen math.natSample math.natPhase math.sqrt count math.synthesis)
            (fun cutoff => pure (math.slewAlpha cutoff))
        pure available) := by
  rfl

end OwnedCapture

def ownedFloatMath : CaptureMath Float32 Float UInt64 (OwnedFrame Float32 samples) :=
  ⟨Float32.toFloat, Float.toFloat32, Float32.ofNat, Float.ofNat, Float.floor, Float32.sqrt,
    DelayMath.phaseFloat32Wide, FrameStorage.approximateSlewAlpha, Random.drawPhase,
    FrameStorage.nativeSynthesisMath (FrameStorage.polarInTurns id id)⟩

def renderOwnedCapture [FourierStorage.Transform (Lanes Float32) 4096 samples]
    (input : OwnedCaptureInput) : StateM (OwnedFrame Float32 samples) Bool :=
  renderOwnedWith ownedFloatMath input

def renderOwned4 [FourierStorage.Transform (Lanes Float32) 4096 16384] (input : OwnedCaptureInput) :
    StateM (OwnedFrame Float32 16384) Bool := renderOwnedCapture input

def renderOwned1 [FourierStorage.Transform (Lanes Float32) 4096 4096] (input : OwnedCaptureInput) :
    StateM (OwnedFrame Float32 4096) Bool := renderOwnedCapture input

def windowOwnedWith [FourierStorage.Transform (Lanes R) 4096 samples]
    [OfNat R 0] [OfNat R 1] [OfScientific R] [Add R] [Sub R] [Mul R]
    (sqrt : R → R) (angle : R → R → R) (slewAlpha : R → R)
    (size : Fin (samples + 1)) (cosine : Vector R samples) : StateM (Frame R P W G samples true) PUnit :=
  FrameStorage.applyWindow
    (frame := ownedFrameAccess sqrt angle slewAlpha cosine.get) 4 size

def windowOwned [FourierStorage.Transform (Lanes Float32) 4096 samples]
    (size : Fin (samples + 1)) (cosine : Vector Float32 samples) : StateM (OwnedFrame Float32 samples) PUnit :=
  windowOwnedWith Float32.sqrt DelayMath.phaseFloat32Wide FrameStorage.approximateSlewAlpha size cosine

end DSP.Resynthesis.FrameRuntime
