import DSP.Filters.SquiggleBoyQuadReverb.Runtime

namespace DSP.Tests.QuadReverb

open SquiggleBoyQuadReverb.Runtime
open WanderingRandomLFO (QuadClock FramedStream Stream)

/-- Native test lanes are stored eagerly, so a ring read never re-evaluates
the processing that produced the stored sample. -/
structure Packed (R : Type) where
  lanes : Vector R 4

namespace Packed

variable {R : Type}

def ofFn (f : Fin 4 → R) : Packed R := ⟨Vector.ofFn f⟩
def get (x : Packed R) (i : Fin 4) : R := x.lanes[i]
private def splat (x : R) : Packed R := ofFn (fun _ => x)
private def map (f : R → R) (x : Packed R) : Packed R := ofFn (f ∘ x.get)
private def zip (f : R → R → R) (x y : Packed R) : Packed R :=
  ofFn fun i => f (x.get i) (y.get i)

instance {n : Nat} [OfNat R n] : OfNat (Packed R) n := ⟨splat (OfNat.ofNat n)⟩
instance [OfScientific R] : OfScientific (Packed R) :=
  ⟨fun m s e => splat (OfScientific.ofScientific m s e)⟩
instance [Add R] : Add (Packed R) := ⟨zip (· + ·)⟩
instance [Sub R] : Sub (Packed R) := ⟨zip (· - ·)⟩
instance [Mul R] : Mul (Packed R) := ⟨zip (· * ·)⟩
instance [Div R] : Div (Packed R) := ⟨zip (· / ·)⟩
instance [Neg R] : Neg (Packed R) := ⟨map Neg.neg⟩
instance [FMA R] : FMA (Packed R) :=
  ⟨fun a b c => ofFn fun i => FMA.fma (a.get i) (b.get i) (c.get i)⟩
instance [IfLess R] : IfLess (Packed R) :=
  ⟨fun a b x y => ofFn fun i => IfLess.ifLess (a.get i) (b.get i) (x.get i) (y.get i)⟩
instance [Tanh R] : Tanh (Packed R) := ⟨map Tanh.tanh⟩
instance [Trig R] : Trig (Packed R) := ⟨map Trig.sin2pi, map Trig.cos2pi, map Trig.tanPi⟩
instance [DelayMath R] : DelayMath (Packed R) :=
  ⟨map DelayMath.exp2, map DelayMath.floor, zip DelayMath.phaseTurns, map DelayMath.decay⟩
instance [DelayBuffer.SampleIndex R] : DelayBuffer.SampleIndex (Packed R) :=
  ⟨splat ∘ DelayBuffer.SampleIndex.ofNat, fun x => DelayBuffer.SampleIndex.toNat (x.get 0)⟩
instance [DelayBuffer.SampleIndex R] : DelayBuffer.SampleAges 4 (Packed R) :=
  ⟨fun x => DelayBuffer.SampleAges.toAges (lanes := 4) x.get⟩
instance [WanderingRandomLFO.SampleValue R] : WanderingRandomLFO.SampleValue (Packed R) :=
  ⟨splat ∘ WanderingRandomLFO.SampleValue.fromDouble⟩
instance : Gather 4 (Packed R) := ⟨fun read => ofFn fun i => (read i).get i⟩
instance : BroadcastLane 4 (Packed R) := ⟨fun x i => splat (x.get i)⟩

end Packed

private def emptyDiffusion {R Clock : Type} [OfNat R 0] (clock : Clock) :
    (order : List (Fin 8)) → Diffusion R Clock order
  | [] => ⟨⟩
  | stage :: rest =>
    have positive : ∀ i : Fin 8, 0 < squiggleBoyReverbIntroAPFCapacity i := by decide
    (⟨DelayBuffer.empty (positive stage), clock⟩, emptyDiffusion clock rest)

/-- Allocate the storage needed to run the runtime initializer in native Lean. -/
def emptyState {R Clock : Type} [OfNat R 0] (placeholder : Clock) : State R (QuadClock Clock) :=
  let clock : QuadClock Clock := ⟨placeholder, placeholder, placeholder, placeholder⟩
  { diffusion := emptyDiffusion clock squiggleBoyReverbIntroOrder
    delay := DelayBuffer.empty (by decide)
    settings := ⟨0, 0, 0⟩
    first := ⟨DelayBuffer.empty (by decide), clock⟩
    damping := ⟨⟨⟨⟨0, 0⟩⟩, ⟨0, 0⟩⟩, ⟨⟨0⟩, ⟨0⟩⟩⟩
    second := ⟨DelayBuffer.empty (by decide), clock⟩
    wet := 0 }

private def close (a b : Float) : Bool := (a - b).abs < 1.0e-12

private def checkCubicTap : IO Unit := do
  let initial : DelayBuffer squiggleBoyReverbDelayCapacity (Packed Float) :=
    DelayBuffer.empty (by decide)
  let mut buffer := { initial with
    head := ⟨squiggleBoyReverbDelayCapacity - 4, by decide⟩
    data := initial.data.set 2 4 (by decide) }
  for n in [:6] do
    let x := n.toFloat
    buffer := buffer.push (Packed.ofFn ![x * x, 3 * x - 2, x * x, 3 * x - 2])
  let read := fun samples => ((SquiggleBoyQuadReverb.readMainDelay ⟨samples⟩).run buffer).1
  let interpolated := read (Packed.ofFn ![2.5, 2.75, 2.5, 2.75])
  unless close (interpolated.get 0) 12.25 && close (interpolated.get 1) 7.75 do
    throw (IO.userError "Reverb cubic taps failed on independent fractional delays")
  let offset := read 2.5
  unless close (offset.get 0) 12.25 && close (offset.get 1) 8.5 do
    throw (IO.userError "Reverb fractional offset failed on a wrapped ring")
  let newest := read 1
  unless close (newest.get 0) 25 && close (newest.get 1) 13 do
    throw (IO.userError "Integer reverb delay failed at the wrapped write head")
  let oldest := read (Packed.ofFn fun _ => squiggleBoyReverbDelayCapacity.toFloat)
  unless close (oldest.get 0) 4 && close (oldest.get 1) 4 do
    throw (IO.userError "Reverb cubic delay failed at full capacity")

private def checkTank {Clock : Type} (empty : State (Packed Float) Clock)
    (init : Initial (Packed Float) → StateM (State (Packed Float) Clock) PUnit)
    (process : Sample (Packed Float) → StateM (State (Packed Float) Clock) (Packed Float)) :
    IO Unit := do
  let spec : Spec (Packed Float) :=
    { delaySamples := 2, feedback := 0.8, dampingBase := 0.1, dampingWidth := 2, saturatorGain := 3 }
  let initial := ((init ⟨spec, 0⟩).run empty).2
  let silence : Packed Float := 0
  let noFeedback := { spec with feedback := 0 }
  let tick := fun (state : State (Packed Float) Clock) tuning (audio : Packed Float) =>
    let tuned := ((tune tuning).run state).2
    ((process ⟨audio⟩).run tuned).2
  let first := tick initial noFeedback (Packed.ofFn ![1, 0, 0, 0])
  let second := tick first noFeedback silence
  let fourth := tick (tick second spec silence) spec silence
  let fourthDry := tick (tick second noFeedback silence) noFeedback silence
  let high := Trig.tanPi (0.1 : Float)
  let low := Trig.tanPi (0.2 : Float)
  let dampingGain := (1 - high / (1 + high)) * (low / (1 + low))
  let throughTank := fun (x : Fin 4 → Float) (ch : Fin 4) =>
    -0.6 * (dampingGain * Tanh.tanh (-0.6 * x ch * spec.saturatorGain.get ch))
  -- The first sample multiplies the eight direct coefficients (-0.6)^8.
  let mixed := squiggleBoyReverbMix (![0.01679616, 0, 0, 0] : Fin 4 → Float)
  let feedback := squiggleBoyReverbMix (second.wet * spec.feedback).get
  for ch in List.finRange 4 do
    let expected := throughTank mixed ch
    unless first.wet.get ch == 0 && close (second.wet.get ch) expected && (second.wet.get ch).abs > 1.0e-5 do
      throw (IO.userError s!"Reverb first pass failed at channel {ch}")
    unless close (fourth.wet.get ch - fourthDry.wet.get ch) (throughTank feedback ch) do
      throw (IO.userError s!"Reverb did not feed the previous output back into APF 1, SAT, and damping at channel {ch}")

def check : IO Unit := do
  checkCubicTap
  checkTank (emptyState (FramedStream.init 1 0)) initializeFramed processFramed
  checkTank (emptyState (Stream.init 1 0)) initializeSample processSample
  IO.println "Quad reverb: cubic delay, four-channel first pass and internal feedback checks passed."

end DSP.Tests.QuadReverb
