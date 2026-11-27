import DSP.AHD
import Mathlib.Data.Real.Basic
import Mathlib.Tactic.Linarith

namespace DSP.AHD

theorem completionRetainsOvershoot (s : Memory ℝ) (remaining delta : ℝ) :
    advanceIdle (finishDecay s remaining) delta = remaining + delta := rfl

theorem reverseEndpoint (s : Memory ℝ) (i : Input ℝ) (delta : ℝ) :
    advanceIdle (prepareReverse s i) delta =
      (i.phaseSinceForwardStart + delta) - reverseEnvelopePhase i := by
  change i.phaseSinceForwardStart - reverseEnvelopePhase i + delta = _
  linarith

theorem reverseDecayValue (s : Memory ℝ) (travel : Travel ℝ) (delta : ℝ)
    (hd : delta < 0) (hi : 0 < travel.decayIncrement)
    (hInside : 0 < 1 + delta * travel.decayIncrement) :
    let next := ((advanceOne travel delta).run (resumeDecay s)).2
    next.stage = decay ∧ stageOutput next = -(delta * travel.decayIncrement) := by
  have hHold : isStage decay hold = false := by decide
  have hAttack : isStage decay attack = false := by decide
  have hDecay : isStage decay decay = true := by decide
  have hStep : ((advanceOne travel delta).run (resumeDecay s)).2 =
      { resumeDecay s with position := 1 + delta * travel.decayIncrement } := by
    simp [advanceOne, resumeDecay, below, atMost, hHold, hAttack,
      not_le.mpr hd, not_lt.mpr hd.le, not_le.mpr hi, hInside]; rfl
  change ((advanceOne travel delta).run (resumeDecay s)).2.stage = decay ∧
    stageOutput ((advanceOne travel delta).run (resumeDecay s)).2 =
      -(delta * travel.decayIncrement)
  rw [hStep]
  simp [resumeDecay, stageOutput, hHold, hAttack, hDecay]

end DSP.AHD
