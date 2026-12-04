import DSP.DelayMath
import DSP.Nonlinear
import DSP.HasSnapshot
import DSP.Processor

namespace DSP.LissajousLFO

structure Controls (R : Type) where
  multX : R
  multY : R
  centerX : R
  centerY : R
  phaseShift : R
  radius : R
  maxRadius : R

structure Coordinates (R : Type) where
  x : R
  y : R

structure Cycle (R : Type) where
  phase : R
  amplitude : R

section Figure

variable {R : Type} [OfNat R 1] [Sub R] [Mul R] [Div R] [DelayMath R] [IfLess R]

def fractionalPart (x : R) : R := x - DelayMath.floor x

/-- Fit the trailing partial cycle into the remaining phase and scale its
amplitude by the same fraction. Whole cycles use a nonzero divisor so both
arms of the packed selection can be evaluated. -/
def cycle (phase multiplier : R) : Cycle R :=
  let scaled := fractionalPart phase * multiplier
  let whole := DelayMath.floor multiplier
  let amplitude := IfLess.ifLess whole scaled (multiplier - whole) 1
  ⟨IfLess.ifLess whole scaled ((scaled - whole) / amplitude) (fractionalPart scaled), amplitude⟩

def axis [Add R] [Trig R] [Tanh R] (wrapped : Cycle R) (radius centerWeight center : R) : R :=
  Tanh.tanh (radius * wrapped.amplitude * Trig.sin2pi wrapped.phase + centerWeight * center)

/-- Evaluate the two axes at a shared phase in turns. X leads Y by a quarter turn. -/
def evaluate [OfScientific R] [Add R] [Trig R] [Tanh R] (controls : Controls R) (phase : R) :
    Coordinates R :=
  let t := phase + controls.phaseShift
  let shiftedX := t + 0.25
  let centerWeight := 1 - controls.radius / controls.maxRadius
  -- Prepare both wrapped phases before either sine lookup so their arithmetic can overlap.
  let cycleX := cycle shiftedX controls.multX
  let cycleY := cycle t controls.multY
  ⟨axis cycleX controls.radius centerWeight controls.centerX,
    axis cycleY controls.radius centerWeight controls.centerY⟩

end Figure

structure PanState (R : Type) where
  position : Coordinates R

structure PanInput (R : Type) where
  controls : Controls R
  phase : R

instance {R : Type} : HasSnapshot (PanState R) (Coordinates R) :=
  ⟨PanState.position⟩

def pan {R : Type} [OfNat R 1] [OfScientific R] [Add R] [Sub R] [Mul R] [Div R]
    [DelayMath R] [IfLess R] [Trig R] [Tanh R] (input : PanInput R) :
    StateM (PanState R) PUnit := do
  let xy := evaluate input.controls input.phase
  set (PanState.mk ⟨xy.x * 0.5 + 0.5, xy.y * 0.5 + 0.5⟩)

instance {R : Type} [OfNat R 1] [OfScientific R] [Add R] [Sub R] [Mul R] [Div R]
    [DelayMath R] [IfLess R] [Trig R] [Tanh R] : StatefulProcessor (PanState R) (PanInput R) PUnit :=
  ⟨pan⟩

def capturePan {R : Type} (_ : PUnit.{1}) : StateM (PanState R) (Coordinates R) := do
  let state ← get
  pure (HasSnapshot.snapshot state)

structure Clock (R : Type) where
  phase : R

/-- Advance once per sample. Phase and increment are each in [0, 1). -/
def advance {R : Type} [OfNat R 1] [Add R] [Sub R] [LE R] [DecidableLE R]
    (increment : R) : StateM (Clock R) PUnit := do
  let previous ← get
  let next := previous.phase + increment
  set (Clock.mk (if 1 ≤ next then next - 1 else next))

def advance64 (increment : Float) : StateM (Clock Float) PUnit := advance increment

instance : StatefulProcessor (Clock Float) Float PUnit := ⟨advance64⟩

end DSP.LissajousLFO
