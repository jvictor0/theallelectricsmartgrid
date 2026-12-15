import DSP.LissajousLFO
import DSP.SmartGridOne.FixedCurve
import DSP.Channels.Gather
import DSP.SmartGridOne.PolyXFader

namespace SmartGridOne.Pan

open DSP ParameterCurve

structure Spec (R : Type) where
  multX : R
  multY : R
  centerX : R
  centerY : R
  phaseShift : R
  radius : R

def RadiusRange {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 5] [IfLess R] [LaneOps R] (radius : R) : Prop :=
  TuningRange.allLE 0 radius ∧ TuningRange.allLE radius 5

section
variable (R : Type) [UnitPhaseBounds R] [ParameterOrder R] [IfLess R] [OfNat R 0] [OfNat R 1]
  [OfNat R 4] [OfNat R 5] [OfNat R 16] [Mul R] [Sub R] [Div R] [DelayMath R]

abbrev RadiusCache := ZeroedCache (4 : R) (16 - 1) 5

structure ProcessorState where
  core : LissajousLFO.PanState R
  spec : Spec R

structure State where
  processor : ProcessorState R
  radius : RadiusCache R
end

structure Input (R : Type) [LaneOps R] where
  phase : R
  trio : Trio
  trackDivisor : ScalarType R

structure Frame (R : Type) [LaneOps R] [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Input R

variable {R : Type} [PackedLayout R] [UnitPhaseBounds R] [LaneOps R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    [OfNat R 4] [OfNat R 5] [OfNat R 16] [OfScientific R] [Add R] [Sub R] [Mul R] [Div R]
    [DelayMath R] [IfLess R] [Trig R] [Tanh R] [ParameterOrder R] [IntervalLaws R] [AffineLaws R]

def radiusCurve (x : R) : R := ParameterCurve.zeroedPrepared 4 (16 - 1) x * 5

def init (_ : PUnit.{1}) : StateM (State R) PUnit := do
  let key : KnobValue R := ⟨0.5, AffineLaws.half⟩
  let radius := radiusCurve key.val
  focus State.radius (fun s cache => {s with radius := cache})
    (set (⟨key, radius, IntervalLaws.zeroed 4 (16 - 1) 5 key⟩ : RadiusCache R))
  focus State.processor (fun s processor => {s with processor}) <|
    focus ProcessorState.spec (fun s spec => {s with spec}) (modify fun s => {s with radius})

structure MappedSpec (R : Type) [UnitPhaseBounds R] [ParameterOrder R] [IfLess R] [OfNat R 0] [OfNat R 1]
    [OfNat R 2] [OfNat R 4] [OfNat R 5] [OfNat R 16] [Add R] [Sub R] [Mul R] [Div R] [DelayMath R] where
  multX : InRange (lower (1 : R) (4 + 1)) (upper 1 (4 + 1))
  multY : InRange (lower (1 : R) (4 + 1)) (upper 1 (4 + 1))
  centerX : InRange (lower (0 - 1 : R) (2 - 1)) (upper (0 - 1) (2 - 1))
  centerY : InRange (lower (0 - 1 : R) (2 - 1)) (upper (0 - 1) (2 - 1))
  phaseOffset : R
  phaseShift : KnobValue R
  radius : ZeroedRange (4 : R) (16 - 1) 5

instance : SetsCoefficients (ProcessorState R) (MappedSpec R) :=
  ⟨fun spec => modify fun s => {s with spec := ⟨spec.multX.val, spec.multY.val,
    spec.centerX.val, spec.centerY.val, spec.phaseOffset + spec.phaseShift.val, spec.radius.val⟩}⟩

instance : SetsCoefficients (ProcessorState R) (Spec R) :=
  ⟨fun spec => modify fun s => {s with spec}⟩

instance : StatefulProcessor (ProcessorState R) R PUnit :=
  ⟨fun phase => do
    let spec ← readState ProcessorState.spec
    let controls : LissajousLFO.Controls R :=
      ⟨spec.multX, spec.multY, spec.centerX, spec.centerY, spec.phaseShift, spec.radius, 5⟩
    focus ProcessorState.core (fun s core => {s with core}) (LissajousLFO.pan ⟨controls, phase⟩)⟩

instance [GatherScalars (laneCount R) R (ScalarType R)] [LaneOps (ScalarType R)] [Div (ScalarType R)] : Module (Encoders R) (State R) (Input R) (ProcessorState R)
    (MappedSpec R) R PUnit where
  Valid _ _ := True
  getProc := State.processor
  putProc := fun s processor => {s with processor}
  procInput := Input.phase
  makeSpec enc input _ := do
    let radius ← focus State.radius (fun s radius => {s with radius})
      (updateZeroed 4 (16 - 1) 5 (enc.getIndexed .panRadius input.trio))
    let trackOffset := LaneOps.splatNat (R := ScalarType R) input.trio.val / input.trackDivisor
    let offset := PolyXFader.laneOffsets R + GatherScalars.gather (lanes := laneCount R) (fun _ => trackOffset)
    let mult (k : KnobValue R) : InRange (lower (1 : R) (4 + 1)) (upper 1 (4 + 1)) := ⟨k.val * 4 + 1, AffineLaws.add 4 1 k⟩
    let center (k : KnobValue R) : InRange (lower (0 - 1 : R) (2 - 1)) (upper (0 - 1) (2 - 1)) := ⟨k.val * 2 - 1, AffineLaws.sub 2 1 k⟩
    return ⟨mult (enc.getIndexed .panMultX input.trio), mult (enc.getIndexed .panMultY input.trio),
      center (enc.getIndexed .panCenterX input.trio), center (enc.getIndexed .panCenterY input.trio),
      offset, enc.getIndexed .panPhaseShift input.trio, radius⟩

def process [GatherScalars (laneCount R) R (ScalarType R)] [LaneOps (ScalarType R)] [Div (ScalarType R)] (input : Frame R) :
    StateM (State R) PUnit :=
  fun state => runModule input.encoders input.live trivial state

structure Prepared (R : Type) where
  phase : R

instance : Module PUnit (State R) (Prepared R) (ProcessorState R)
    (Spec R) R PUnit where
  Valid _ _ := True
  getProc := State.processor
  putProc s processor := {s with processor}
  procInput := Prepared.phase
  makeSpec _ _ _ := readState fun s => ⟨1, 1, 0, 0, 0, s.processor.spec.radius⟩

def prepared (input : Prepared R) : StateM (State R) PUnit :=
  fun state => runModule PUnit.unit input trivial state

end SmartGridOne.Pan
