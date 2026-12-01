import DSP.DelayBuffer.Quad
import DSP.Filters.SquiggleBoyQuadReverb
import DSP.Filters.SquiggleBoyQuadReverb.Mixing
import DSP.Nonlinear

namespace DSP

/-- Feedback-chain taps in 192 kHz samples, from the 30× and 20× targets. -/
def squiggleBoyReverbLoopAPFsDelayTime : Fin 2 → Fin 4 → Nat :=
  ![![2039, 3719, 6359, 2753], ![11923, 16879, 9041, 23447]]

def squiggleBoyReverbDelayCapacity : Nat := 262144
def squiggleBoyReverbFirstCapacity : Nat := 8192
def squiggleBoyReverbSecondCapacity : Nat := 32768

def squiggleBoyReverbLoopAPFCapacity (stage : Fin 2) : Nat :=
  if stage = 0 then squiggleBoyReverbFirstCapacity else squiggleBoyReverbSecondCapacity

theorem squiggleBoyReverbLoopWanderFits (stage : Fin 2) (channel : Fin 4) :
    DelayBuffer.CubicOffsetFits (squiggleBoyReverbLoopAPFCapacity stage)
      (squiggleBoyReverbLoopAPFsDelayTime stage channel) squiggleBoyReverbWanderSpec.depth := by
  have all : ∀ (s : Fin 2) (ch : Fin 4),
      DelayBuffer.CubicOffsetFits (squiggleBoyReverbLoopAPFCapacity s)
        (squiggleBoyReverbLoopAPFsDelayTime s ch) squiggleBoyReverbWanderSpec.depth := by decide
  exact all stage channel

namespace SquiggleBoyQuadReverb

def dampingCutoffs {R : Type} [OfScientific R] [Mul R] [IfLess R]
    (base width : R) : R × R :=
  (minValue 0.499 base, minValue 0.499 (base * width))

def allPassGain {R : Type} [OfScientific R] : R := 0.6

def sumFeedback {R : Type} [Add R] [Mul R] (input previous feedback : R) : R :=
  input + previous * feedback

def saturate {R : Type} [Mul R] [Tanh R] (gain sample : R) : R :=
  Tanh.tanh (sample * gain)

def readMainDelay {R : Type} [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5]
    [OfScientific R] [Neg R] [Sub R] [Mul R] [FMA R] [DelayMath R]
    [DelayBuffer.SampleAges 4 R] [Gather 4 R]
    (input : Sample R) : StateM (DelayBuffer squiggleBoyReverbDelayCapacity R) R := do
  let (rounded, fraction) := DelayBuffer.fractionalPosition input.x
  DelayBuffer.readCubicAges (DelayBuffer.SampleAges.toAges (lanes := 4) rounded) fraction

end SquiggleBoyQuadReverb
end DSP
