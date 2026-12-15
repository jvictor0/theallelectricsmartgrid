import DSP.UnitPhase
import DSP.Resynthesis.SpectrumStorage
import DSP.Resynthesis.PVDRStorage

namespace DSP.Resynthesis.FrameStorage

open SpectrumStorage (Lane Bin forLanes)

abbrev FrameIndex := Fin 16384

structure Measurement (R : Type) where
  magnitude : R
  phase : R

abbrev GraphHeap (R : Type) := Array (PVDR.Entry R 4096)

structure GraphTraversal (R P : Type) where
  spectrumBefore : SpectrumStorage.Scene R P
  storage : PVDR.Storage R P (GraphHeap R) Nat 4096

structure Scene (R P : Type) where
  spectrum : SpectrumStorage.Scene R P
  forward : Bool → Lane → DFT R 4096
  inverse : (Lane → DFT R 4096) → Lane → FrameIndex → R
  window : FrameIndex → R
  draw : StateM Nat R
  rng : Vector Nat 4
  dft : Lane → DFT R 4096
  frame : Lane → FrameIndex → R
  prevPhase : Lane → BinTable R 4096
  slew : Lane → R
  traversal : Option (GraphTraversal R P) := none

variable {R P : Type}

instance : SpectrumStorage.Access (Scene R P) R P where
  project := Scene.spectrum
  replace state spectrum := { state with spectrum }

def graphQueue [LT R] [DecidableLT R] : PVDR.Queue R (GraphHeap R) 4096 :=
  let queue := PVDR.binaryQueue (n := 4096) (fun (a b : R) => decide (a < b))
  ⟨#[], fun array entry => (queue.push ⟨array⟩ entry).arr,
    fun array => let (entry, next) := queue.pop ⟨array⟩; (entry, next.arr)⟩

def traversalHeap (state : Scene R P) : GraphHeap R :=
  (state.traversal.map fun traversal => traversal.storage.work.queue).getD #[]

/-- A fresh traversal has no recorded links. The native representation stores
only the active prefix, so its inactive entries carry no logical link. -/
def startTraversal [LT R] [DecidableLT R] [OfNat P 0]
    (state : Scene R P) (lane : Lane) : PVDR.Storage R P (GraphHeap R) Nat 4096 :=
  ⟨state.spectrum.input lane, graphQueue, state.draw, state.rng.get lane,
    ⟨state.spectrum.gates lane, BinTable.ofFn fun _ => false,
      BinTable.ofFn fun bin => ⟨bin, 0, true⟩, [], traversalHeap state⟩⟩

def installTraversal (state : Scene R P) (before : SpectrumStorage.Scene R P) (lane : Lane)
    (next : PVDR.Storage R P (GraphHeap R) Nat 4096) : Scene R P :=
  let graph : Thunk (PVDRGraph P 4096) := Thunk.mk fun _ =>
    ⟨next.work.reverseOrder.reverse, next.work.links⟩
  { state with
    rng := state.rng.set lane next.rng
    traversal := some ⟨before, next⟩
    spectrum := { state.spectrum with
      gates := Function.update before.gates lane next.work.gates
      graph := Function.update before.graph lane graph.get } }

instance [LT R] [DecidableLT R] [OfNat P 0] :
    PVDR.Storage.Access (Scene R P) R P (GraphHeap R) Nat 4096 where
  project state lane := (state.traversal.map GraphTraversal.storage).getD (startTraversal state lane)
  replace state lane next :=
    installTraversal state ((state.traversal.map GraphTraversal.spectrumBefore).getD state.spectrum) lane next

def fft (previous : Bool) : StateM (Scene R P) PUnit :=
  fun state => (⟨⟩, {state with dft := state.forward previous})

def ifft [OfNat R 0] : StateM (Scene R P) PUnit := fun state =>
  let spectrum := fun lane =>
    (⟨fun (k : Fin 2048) => if h : 0 < k.val then
      (state.spectrum.output lane).get ⟨k.val - 1, by have := k.isLt; omega⟩
      else ⟨0, 0⟩⟩ : DFT R 4096)
  (⟨⟩, {state with frame := state.inverse spectrum})

def measurement (lane : Lane) (bin : Bin) : StateM (Scene R P) (Measurement R) := fun state =>
  let value := (state.dft lane).coeff bin.coefficient
  (⟨state.spectrum.math.magnitude value, state.spectrum.math.phase value⟩, state)

def previousPhase (lane : Lane) (bin : Bin) : StateM (Scene R P) R :=
  fun state => ((state.prevPhase lane).get bin, state)


def current (lane : Lane) (bin : Bin) : StateM (Scene R P) (Measurement R) := fun state =>
  let input := state.spectrum.input lane
  (⟨input.magnitude.get bin, input.phase.get bin⟩, state)

def setPrevious (lane : Lane) (bin : Bin) (value : Measurement R) : StateM (Scene R P) PUnit := fun state =>
  let input := state.spectrum.input lane
  let updated := Function.update state.spectrum.input lane
    {input with prevMagnitude := input.prevMagnitude.set bin value.magnitude}
  (⟨⟩, {state with
    spectrum.input := updated
    prevPhase := Function.update state.prevPhase lane ((state.prevPhase lane).set bin value.phase)})

def setCurrent (lane : Lane) (bin : Bin) (value : Measurement R) (omega : P) :
    StateM (Scene R P) PUnit := fun state =>
  let input := state.spectrum.input lane
  let updated := {input with
    magnitude := input.magnitude.set bin value.magnitude
    phase := input.phase.set bin value.phase
    omega := input.omega.set bin omega}
  (⟨⟩, {state with spectrum.input := Function.update state.spectrum.input lane updated})

def magnitude (lane : Lane) (bin : Bin) : StateM (Scene R P) R :=
  fun state => ((state.spectrum.magnitudes lane).get bin, state)

def setMagnitude (lane : Lane) (bin : Bin) (value : R) : StateM (Scene R P) PUnit := fun state =>
  let magnitudes := Function.update state.spectrum.magnitudes lane ((state.spectrum.magnitudes lane).set bin value)
  (⟨⟩, {state with spectrum.magnitudes := magnitudes})

def slewCutoff (lane : Lane) : StateM (Scene R P) R :=
  fun state => (state.slew lane, state)

def setSlewCutoff (lane : Lane) (cutoff : R) : StateM (Scene R P) PUnit := fun state =>
  (⟨⟩, {state with slew := Function.update state.slew lane cutoff})

def prepareSlew (lane : Lane) : StateM (Scene R P) PUnit :=
  fun state => (setSlewCutoff lane (state.spectrum.controls lane).slewUp).run state

def slewCoefficient (cutoff : R) : StateM (Scene R P) R :=
  fun state => (state.spectrum.math.slewCoefficient cutoff, state)

def getSample (lane : Lane) (sample : FrameIndex) : StateM (Scene R P) R :=
  fun state => (state.frame lane sample, state)

def putSample (lane : Lane) (sample : FrameIndex) (value : R) : StateM (Scene R P) PUnit := fun state =>
  let frame := Function.update state.frame lane (Function.update (state.frame lane) sample value)
  (⟨⟩, {state with frame})

def window (sample : FrameIndex) : StateM (Scene R P) R :=
  fun state => (state.window sample, state)

def synthesize [Add R] [Sub R] [Mul R] [Div R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    [OfNat R 3] [Max R] [Add P] [Sub P] [Mul P] [Div P] [Neg P]
    [OfScientific P] [LT P] [DecidableLT P] (count : Fin 5) : StateM (Scene R P) PUnit := fun state =>
  let math := state.spectrum.math
  let next := (SpectrumStorage.synthesize math.widen math.natSample math.natPhase math.sqrt count).run state.spectrum
  (next.1, {state with spectrum := next.2})

def clearAnalysisMagnitude [OfNat R 0] (lane : Lane) : StateM (Scene R P) PUnit := fun state =>
  let input := state.spectrum.input lane
  let updated := {input with magnitude := BinTable.ofFn fun _ => 0}
  (⟨⟩, {state with spectrum.input := Function.update state.spectrum.input lane updated})

def clearPreviousMagnitude [OfNat R 0] (lane : Lane) : StateM (Scene R P) PUnit := fun state =>
  let input := state.spectrum.input lane
  let updated := {input with prevMagnitude := BinTable.ofFn fun _ => 0}
  (⟨⟩, {state with spectrum.input := Function.update state.spectrum.input lane updated})

def clearAnalysisPhase [OfNat R 0] (lane : Lane) : StateM (Scene R P) PUnit := fun state =>
  let input := state.spectrum.input lane
  let updated := {input with phase := BinTable.ofFn fun _ => 0}
  (⟨⟩, {state with spectrum.input := Function.update state.spectrum.input lane updated})

def clearPreviousPhase [OfNat R 0] (lane : Lane) : StateM (Scene R P) PUnit := fun state =>
  let phases := Function.update state.prevPhase lane (BinTable.ofFn fun _ => 0)
  (⟨⟩, {state with prevPhase := phases})

def clearOmega [OfNat P 0] (lane : Lane) : StateM (Scene R P) PUnit := fun state =>
  let input := state.spectrum.input lane
  let updated := {input with omega := BinTable.ofFn fun _ => 0}
  (⟨⟩, {state with spectrum.input := Function.update state.spectrum.input lane updated})

def clearOscillatorPhase [OfNat P 0] (lane : Lane) (osc : Fin 3) : StateM (Scene R P) PUnit := fun state =>
  let phases := Function.update (state.spectrum.phases lane) osc (BinTable.ofFn fun _ => 0)
  (⟨⟩, {state with spectrum.phases := Function.update state.spectrum.phases lane phases})

def clearGates (lane : Lane) : StateM (Scene R P) PUnit := fun state =>
  let gates := Function.update state.spectrum.gates lane (BinTable.ofFn fun _ => .low)
  (⟨⟩, {state with spectrum.gates := gates})

def clearOrder [LT R] [DecidableLT R] [OfNat P 0] (lane : Lane) : StateM (Scene R P) PUnit :=
  fun state => (⟨⟩, installTraversal state state.spectrum lane (startTraversal state lane))

def clearMagnitude [OfNat R 0] (lane : Lane) : StateM (Scene R P) PUnit := fun state =>
  let magnitudes := Function.update state.spectrum.magnitudes lane (BinTable.ofFn fun _ => 0)
  (⟨⟩, {state with spectrum.magnitudes := magnitudes})

def clearLane [OfNat R 0] [OfNat P 0] [LT R] [DecidableLT R]
    (lane : Lane) : StateM (Scene R P) PUnit := do
  clearAnalysisMagnitude lane
  clearPreviousMagnitude lane
  clearAnalysisPhase lane
  clearPreviousPhase lane
  clearOmega lane
  let _ ← Fin.foldlM 3 (fun _ osc => clearOscillatorPhase lane osc) (⟨⟩ : PUnit)
  clearGates lane
  clearOrder lane

def forBins {S : Type} (step : Bin → StateM S PUnit) : StateM S PUnit :=
  Fin.foldlM 2047 (fun _ bin => step bin) ⟨⟩

/-- The buffer and state operations of the frame schedule. -/
class FrameAccess (S : Type) (R P : outParam Type) {samples : outParam Nat} where
  fft : Bool → StateM S PUnit
  ifft : [OfNat R 0] → StateM S PUnit
  measurement : Lane → Bin → StateM S (Measurement R)
  previousMeasurement : Lane → Bin → StateM S (Measurement R)
  previousPhase : Lane → Bin → StateM S R
  current : Lane → Bin → StateM S (Measurement R)
  setPrevious : Lane → Bin → Measurement R → StateM S PUnit
  setCurrent : Lane → Bin → Measurement R → P → StateM S PUnit
  magnitude : Lane → Bin → StateM S R
  setMagnitude : Lane → Bin → R → StateM S PUnit
  slewCutoff : Lane → StateM S R
  setSlewCutoff : Lane → R → StateM S PUnit
  slewCoefficient : R → StateM S R
  getSample : Lane → Fin samples → StateM S R
  putSample : Lane → Fin samples → R → StateM S PUnit
  window : Fin samples → StateM S R
  clearLane : [OfNat R 0] → [OfNat P 0] → [LT R] → [DecidableLT R] → Lane → StateM S PUnit
  clearMagnitude : [OfNat R 0] → Lane → StateM S PUnit
  clearOrder : [LT R] → [DecidableLT R] → [OfNat P 0] → Lane → StateM S PUnit
  drive : Lane → StateM S R

instance modelFrameAccess : FrameAccess (Scene R P) R P (samples := 16384) where
  fft := FrameStorage.fft
  ifft := FrameStorage.ifft
  measurement := FrameStorage.measurement
  previousMeasurement := FrameStorage.measurement
  previousPhase := FrameStorage.previousPhase
  current := FrameStorage.current
  setPrevious := FrameStorage.setPrevious
  setCurrent := FrameStorage.setCurrent
  magnitude := FrameStorage.magnitude
  setMagnitude := FrameStorage.setMagnitude
  slewCutoff := FrameStorage.slewCutoff
  setSlewCutoff := FrameStorage.setSlewCutoff
  slewCoefficient := FrameStorage.slewCoefficient
  getSample := FrameStorage.getSample
  putSample := FrameStorage.putSample
  window := FrameStorage.window
  clearLane := FrameStorage.clearLane
  clearMagnitude := FrameStorage.clearMagnitude
  clearOrder := FrameStorage.clearOrder
  drive := SpectrumStorage.drive

section FrameAlgorithm
variable {S : Type} {samples : Nat} [frame : FrameAccess S R P (samples := samples)]

def primeCoefficients (count : Fin 5)
    (measure : Lane → Bin → StateM S (Measurement R) := FrameAccess.measurement) : StateM S PUnit :=
  forLanes count fun lane => forBins fun bin => do
    let value ← measure lane bin
    FrameAccess.setPrevious lane bin value

def copyCoefficients (count : Fin 5) : StateM S PUnit :=
  forLanes count fun lane => forBins fun bin => do
    let value ← FrameAccess.current lane bin
    FrameAccess.setPrevious lane bin value

def frequency [Div R] [Add P] [Sub P] [Mul P] [Div P] [OfNat P 1] [OfScientific P] [IfLess P]
    (widen : R → P) (natSample : Nat → R) (natPhase : Nat → P) (floor : P → P)
    (bin : Bin) (phase previous : R) : P :=
  let center := widen (natSample bin.coefficient.val / natSample 4096)
  instantaneousFrequency floor center (natPhase 1024) (widen phase) (widen previous)

def analyzeCoefficients [OfScientific R] [OfNat R 1] [LE R] [DecidableLE R] [Div R]
    [Sub R] [Add R] [Mul R] [IfLess R]
    [Add P] [Sub P] [Mul P] [Div P] [OfNat P 1] [OfScientific P] [IfLess P]
    (widen : R → P) (natSample : Nat → R) (natPhase : Nat → P) (floor : P → P) (count : Fin 5)
    (slewAlpha : R → StateM S R := FrameAccess.slewCoefficient) :
    StateM S PUnit :=
  forLanes count fun lane => do
    let cutoff ← FrameAccess.slewCutoff lane
    let alpha ← if (0.5 : R) ≤ cutoff then pure 1 else slewAlpha cutoff
    forBins fun bin => do
      let value ← FrameAccess.measurement lane bin
      let previous ← FrameAccess.previousPhase lane bin
      FrameAccess.setCurrent lane bin value (frequency widen natSample natPhase floor bin value.phase previous)
      let old ← FrameAccess.magnitude lane bin
      FrameAccess.setMagnitude lane bin (slewMagnitude old value.magnitude alpha)

/-- The coefficient-analysis prefix of the process stage. -/
def analyzeFrame [OfScientific R] [OfNat R 1] [LE R] [DecidableLE R] [Div R]
    [Sub R] [Add R] [Mul R] [IfLess R]
    [Add P] [Sub P] [Mul P] [Div P] [OfNat P 1] [OfScientific P] [IfLess P]
    (widen : R → P) (natSample : Nat → R) (natPhase : Nat → P) (floor : P → P)
    (count : Fin 5) (prepareLane : Lane → StateM S PUnit)
    (slewAlpha : R → StateM S R := FrameAccess.slewCoefficient) : StateM S PUnit := do
  forLanes count prepareLane
  FrameAccess.fft true
  primeCoefficients count FrameAccess.previousMeasurement
  FrameAccess.fft false
  analyzeCoefficients widen natSample natPhase floor count slewAlpha

def applyWindow [Mul R] (count : Fin 5) (frameSize : Fin (samples + 1)) : StateM S PUnit :=
  Fin.foldlM frameSize.val (fun _ i => do
    let sample : Fin samples := ⟨i.val, by have := i.isLt; have := frameSize.isLt; omega⟩
    let weight ← FrameAccess.window sample
    forLanes count fun lane => do
      let value ← FrameAccess.getSample lane sample
      FrameAccess.putSample lane sample (value * weight)) ⟨⟩

def processFrame [OfScientific R] [OfNat R 0] [OfNat R 1] [LE R] [DecidableLE R] [Div R]
    [Sub R] [Add R] [Mul R] [IfLess R]
    [Add P] [Sub P] [Mul P] [Div P] [OfNat P 1] [OfScientific P] [IfLess P]
    (widen : R → P) (natSample : Nat → R) (natPhase : Nat → P) (floor : P → P)
    (count : Fin 5) (prepareLane trackLane : Lane → StateM S PUnit)
    (renderSpectrum : Fin 5 → StateM S PUnit) (slewAlpha : R → StateM S R) : StateM S PUnit := do
  analyzeFrame widen natSample natPhase floor count prepareLane slewAlpha
  forLanes count trackLane
  renderSpectrum count
  FrameAccess.ifft

inductive Stage where
  | process | analyze | prime | primeSpectrum | measure | copy | updateFrequency
  | clear | clearChannel | renderCurrent | track | fixup | dry

structure Input (samples : Nat := 16384) where
  stage : Stage
  count : Fin 5
  frameSize : Fin (samples + 1)
  lane : Lane
  bin : Bin

def run [SpectrumStorage.RenderStorage S R P] [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3]
    [LE R] [DecidableLE R] [LT R] [DecidableLT R] [Max R]
    [Div R] [Sub R] [Add R] [Mul R] [IfLess R]
    [OfNat P 0] [OfNat P 1] [Add P] [Sub P] [Mul P] [Div P] [Neg P]
    [OfScientific P] [LT P] [DecidableLT P] [IfLess P]
    (widen : R → P) (natSample : Nat → R) (natPhase : Nat → P) (floor : P → P)
    (input : Input samples) (prepareLane : Lane → StateM S PUnit)
    (trackLane : Lane → StateM S PUnit)
    (renderSpectrum : Fin 5 → StateM S PUnit)
    (oscillator : SpectrumStorage.Oscillator)
    (slewAlpha : R → StateM S R := FrameAccess.slewCoefficient)
    (toPolar : R → P → StateM S (ComplexValue R) := SpectrumStorage.RenderStorage.polar) :
    StateM S PUnit := do
  let count := input.count
  let measure := analyzeCoefficients widen natSample natPhase floor count slewAlpha
  match input.stage with
  | .process =>
    processFrame widen natSample natPhase floor count prepareLane trackLane renderSpectrum slewAlpha
    applyWindow count input.frameSize
  | .analyze =>
    FrameAccess.fft false
    measure
    forLanes count trackLane
  | .prime =>
    FrameAccess.fft true
    primeCoefficients count FrameAccess.previousMeasurement
  | .primeSpectrum => primeCoefficients count
  | .measure => measure
  | .copy => copyCoefficients count
  | .updateFrequency => forLanes count fun lane => do
    let value ← FrameAccess.current lane input.bin
    let previous ← FrameAccess.previousPhase lane input.bin
    FrameAccess.setCurrent lane input.bin value (frequency widen natSample natPhase floor input.bin value.phase previous)
  | .clear => forLanes count FrameAccess.clearLane
  | .clearChannel =>
    FrameAccess.clearLane input.lane
    FrameAccess.clearMagnitude input.lane
    FrameAccess.setSlewCutoff input.lane 0
  | .renderCurrent =>
    forLanes count prepareLane
    FrameAccess.fft false
    measure
    forLanes count trackLane
    renderSpectrum count
    FrameAccess.ifft
    applyWindow count input.frameSize
  | .track => forLanes count trackLane
  | .fixup => forLanes count fun lane => do
    let detune ← FrameAccess.drive lane
    SpectrumStorage.fixup widen lane oscillator detune
  | .dry => forLanes count fun lane => do
    let gain ← FrameAccess.drive lane
    SpectrumStorage.accumulateDry lane oscillator gain toPolar

end FrameAlgorithm

structure RuntimeInput (R P : Type) (samples : Nat := 16384) where
  frame : Input samples
  slewUp : Vector R 4
  oscillator : SpectrumStorage.Oscillator
  schmitt : Bool
  fixedFloor : P

def RuntimeInput.prepareLane {S : Type} {samples : Nat} [FrameAccess S R P (samples := samples)]
    (input : RuntimeInput R P samples) (lane : Lane) : StateM S PUnit :=
  FrameAccess.setSlewCutoff lane (input.slewUp.get lane)

def graphThresholds [Mul P] [OfScientific P] (widen : R → P) (narrow : P → R)
    (schmitt : Bool) (fixedFloor : P) (peak : R) : R × R :=
  let lowRatio := if schmitt then 0.000251188643150958 else fixedFloor
  (narrow (widen peak * lowRatio), narrow (widen peak * 0.001))

def trackLane {S : Type} {samples : Nat} [frame : FrameAccess S R P (samples := samples)]
    [graph : PVDR.Storage.Traversal S R P 4096]
    [OfNat R 0] [Max R] [Sub R] [LT R] [LE R] [DecidableLT R] [DecidableLE R]
    [OfNat P 0] [Add P] [Mul P] [OfScientific P]
    (widen : R → P) (narrow : P → R) (hop : P) (schmitt : Bool) (fixedFloor : P)
    (lane : Lane) : StateM S PUnit := do
  FrameAccess.clearOrder lane
  PVDR.Storage.analyzeWith (PVDR.Storage.classify schmitt) lane widen hop
    (graphThresholds widen narrow schmitt fixedFloor)

def runRuntime {S : Type} {samples : Nat} [frame : FrameAccess S R P (samples := samples)] [render : SpectrumStorage.RenderStorage S R P]
    [graph : PVDR.Storage.Traversal S R P 4096] [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfNat R 3]
    [LE R] [DecidableLE R] [LT R] [DecidableLT R] [Max R]
    [Div R] [Sub R] [Add R] [Mul R] [IfLess R]
    [OfNat P 0] [OfNat P 1] [Add P] [Sub P] [Mul P] [Div P] [Neg P]
    [OfScientific P] [LT P] [DecidableLT P] [IfLess P]
    (widen : R → P) (narrow : P → R) (natSample : Nat → R) (natPhase : Nat → P)
    (floor : P → P) (sqrt : R → R) (input : RuntimeInput R P samples)
    (math : SpectrumStorage.SynthesisMath S R P := SpectrumStorage.renderSynthesisMath)
    (slewAlpha : R → StateM S R := FrameAccess.slewCoefficient) : StateM S PUnit :=
  run widen natSample natPhase floor input.frame input.prepareLane
    (trackLane widen narrow (natPhase 1024) input.schmitt input.fixedFloor)
    (fun count => SpectrumStorage.synthesize widen natSample natPhase sqrt count math)
    input.oscillator slewAlpha math.polar

private def roundBin (value : Float) : Int :=
  let limited := minValue (maxValue value (-4096)) 4096
  let magnitude := if limited < 0 then -limited else limited
  let whole := magnitude.floor
  -- Compare the fraction to preserve ties without rounding an addition by one half.
  let rounded := if 0.5 ≤ magnitude - whole then whole + 1 else whole
  (if limited < 0 then -rounded else rounded).toInt64.toInt

def polarInTurns (narrow : R → Float32) (widen : Float32 → R)
    (radius : R) (angle : Float) : ComplexValue R :=
  let wrapped := (angle - angle.floor).toFloat32
  let magnitude := narrow radius
  let nonnegative := decide (0 ≤ wrapped)
  let atMostOne := decide (wrapped ≤ 1)
  if bounded : (nonnegative && atMostOne) = true then
    have bounds := Bool.and_eq_true_iff.mp bounded
    let phase : UnitPhase Float32 := ⟨wrapped, of_decide_eq_true bounds.1, of_decide_eq_true bounds.2⟩
    ⟨widen (magnitude * UnitTrig.cosineFloat32 phase), widen (magnitude * UnitTrig.sineFloat32 phase)⟩
  else
    -- A nonfinite phase has no table index. Use the zero-phase coefficient.
    ⟨widen magnitude, widen (magnitude * 0)⟩

def nativeSynthesisMath {S : Type} [BEq R] [OfNat R 0] (toPolar : R → Float → ComplexValue R) :
    SpectrumStorage.SynthesisMath S R Float where
  ratio shift := pure ((Int64.ofInt shift.numerator).toFloat / (Int64.ofInt shift.denominator).toFloat)
  round value := pure (roundBin value)
  polar radius angle := pure (toPolar radius angle)
  -- With finite magnitudes, zero gain adds only signed zero to the
  -- cleared spectrum. Oscillator phase updates precede these passes.
  silentGain gain := gain == 0

def approximateSlewAlpha [OfScientific R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    [LE R] [DecidableLE R] [Neg R] [Add R] [Sub R] [Mul R] [Div R] [IfLess R] (cutoff : R) : R :=
  let omega := minValue 0.499 cutoff * 6.283185307179586476925286766559
  if omega ≤ 0.05 then
    let polynomial := (-1 / 24.0) * omega + 1 / 6.0
    let polynomial := polynomial * omega - 0.5
    omega * (polynomial * omega + 1)
  else
    let x := omega * 0.125
    let polynomial := (-1 / 720.0) * x + 1 / 120.0
    let polynomial := polynomial * x - 1 / 24.0
    let polynomial := polynomial * x + 1 / 6.0
    let polynomial := polynomial * x - 0.5
    let alpha := x * (polynomial * x + 1)
    let doubleStep := fun alpha : R => alpha * (2 - alpha)
    doubleStep (doubleStep (doubleStep alpha))

end DSP.Resynthesis.FrameStorage
