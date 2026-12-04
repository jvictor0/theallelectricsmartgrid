import DSP.FMA
import DSP.IfLess
import DSP.Processor
import DSP.Transcendental
import DSP.Widening

namespace DSP.VectorPhaseShaper

section Warp

variable {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfScientific R]
    [Add R] [Sub R] [Mul R] [Div R] [Neg R] [IfLess R] [FMA R]

/-- Evaluate the symmetric Hermite elbow at a distance from its center. -/
def quarticElbow (anchor slope change halfWidth distance : R) : R :=
  let u := (distance + halfWidth) / (halfWidth + halfWidth)
  let hinge := (u * u) * (u * halfWidth) * (2 - u)
  FMA.fma change hinge (FMA.fma slope distance anchor)

/-- A lift of the warped phase on one input cycle. The late seam elbow is the
early seam elbow translated by one turn. Height may exceed one. -/
def warpWithWidth (x height duty halfWidth : R) : R :=
  let slopeLeft := height / duty
  let slopeRight := (1 - height) / (1 - duty)
  let leftB := halfWidth
  let midA := duty - halfWidth
  let midB := duty + halfWidth
  let rightA := 1 - halfWidth
  let lineLeft := slopeLeft * x
  let lineRight := height + slopeRight * (x - duty)
  let shifted := IfLess.ifLess midB x (x - 1) x
  let distance := IfLess.ifLess leftB shifted (shifted - duty) shifted
  let slope := IfLess.ifLess leftB shifted slopeLeft slopeRight
  let difference := slopeRight - slopeLeft
  let change := IfLess.ifLess leftB shifted difference (-difference)
  let anchor := IfLess.ifLess leftB shifted height 0
  let rounded := quarticElbow anchor slope change halfWidth distance
  let rounded := IfLess.ifLess midB x (rounded + 1) rounded
  let result := IfLess.ifLess x rightA lineRight rounded
  let result := IfLess.ifLess midB x result rounded
  let result := IfLess.ifLess x midA lineLeft result
  IfLess.ifLess leftB x result rounded

def width (duty : R) : R :=
  IfLess.ifLess (1 - duty) duty (1 - duty) duty * 0.25

structure WarpInput (R : Type) where
  phase : R
  height : R
  duty : R

structure Warped (R : Type) where
  phase : R

def warp (input : WarpInput R) : Warped R :=
  ⟨warpWithWidth input.phase input.height input.duty (width input.duty)⟩

structure ReadPhaseInput (R : Type) where
  phase : R
  phaseMod : R
  height : R
  duty : R
  dutyScale : R

/-- Move a rounded full turn to zero before handing the phase to the wavetable. -/
def readPhase [OfNat R 0] [LaneOps R] (input : ReadPhaseInput R) : Warped R :=
  let duty := (input.duty - 0.5) * input.dutyScale + 0.5
  let phase := input.phase + input.phaseMod
  let phase := phase - LaneOps.floor phase
  let warped := (warp ⟨phase, input.height, duty⟩).phase
  let wrapped := warped - LaneOps.floor warped
  ⟨IfLess.ifLess wrapped 1 wrapped 0⟩

end Warp

structure DutyScaleInput (R : Type) where
  frequency : R
  scalePerFrequency : R

structure DutyScale (R : Type) where
  scale : R

def prepareDutyScale {R : Type} [OfNat R 0] [OfNat R 1] [Mul R] [Sub R] [IfLess R]
    (input : DutyScaleInput R) : DutyScale R :=
  let scale := 1 - input.frequency * input.scalePerFrequency
  ⟨IfLess.ifLess 0 scale scale 0⟩

structure Knobs (R : Type) where
  dKnob : R
  vKnob : R

structure Controls (R : Type) where
  dKnob : R
  d : R
  vKnob : R
  v : R

/-- A changed knob updates all lanes. Return the mapped duty for this sample
directly so the caller can use it while retaining the duty cache. -/
def updateControls {R : Type} [OfNat R 1] [OfNat R 4] [OfScientific R] [Sub R] [Mul R]
    [Trig R] [LaneOps R] (input : Knobs R) : StateM (Controls R) R := do
  let state ← get
  let duty ← if LaneOps.anyDifferent input.dKnob state.dKnob then do
      let duty := (1 - Trig.cos2pi (input.dKnob * 0.5)) * 0.5
      set {state with dKnob := input.dKnob, d := duty}
      pure duty
    else do pure (← get).d
  if LaneOps.anyDifferent input.vKnob state.vKnob then
    modify fun current => {current with vKnob := input.vKnob, v := input.vKnob * 4}
  pure duty

def setControls {R : Type} [OfNat R 1] [OfNat R 4] [OfScientific R] [Sub R] [Mul R]
    [Trig R] [LaneOps R] (input : Knobs R) : StateM (Controls R) PUnit := do
  let _ ← updateControls input
  pure ⟨⟩

instance controlsSetter {R : Type} [OfNat R 1] [OfNat R 4] [OfScientific R] [Sub R] [Mul R]
    [Trig R] [LaneOps R] : SetsCoefficients (Controls R) (Knobs R) := ⟨setControls⟩

structure Clock (R : Type) where
  phase : R

structure ClockInput (R : Type) where
  frequency : R

structure CycleTop (R : Type) [Widening R] where
  crossed : R
  offset : WideType R

/-- Advance before evaluating the waveform. A top describes the unwarped cycle
crossing, with its offset measured in engine samples at wide precision. -/
def advance {R : Type} [Widening R] [LaneOps R] [OfNat R 0] [OfNat R 1] [Add R] [Sub R]
    [IfLess R] [OfNat (WideType R) 0] [OfNat (WideType R) 1] [Neg (WideType R)]
    [Div (WideType R)] [IfLess (WideType R)]
    (input : ClockInput R) : StateM (Clock R) (CycleTop R) := do
  let clock ← get
  let next := clock.phase + input.frequency
  let wrapped := next - LaneOps.floor next
  let crossed := IfLess.ifLess next 1 0 1
  set (Clock.mk (IfLess.ifLess next 1 next wrapped))
  if LaneOps.anyDifferent crossed 0 then
    let wide := Widening.widen crossed
    let distance := -(Widening.widen wrapped)
    let increment := Widening.widen input.frequency
    let numerator := IfLess.ifLess 0 wide distance 0
    let denominator := IfLess.ifLess 0 wide increment 1
    pure ⟨crossed, numerator / denominator⟩
  else
    pure ⟨crossed, 0⟩

end DSP.VectorPhaseShaper
