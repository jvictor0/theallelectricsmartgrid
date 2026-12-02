import DSP.AHD.IntegratorProofs
import Mathlib.MeasureTheory.Integral.IntervalIntegral.FundThmCalculus

namespace DSP.AHD

noncomputable section

/-- The phase rate of stage progress, composed with the phase clock and
multiplied by its signed velocity, gives the time rate of progress.
The integral depends only on the endpoint phases, even if the clock turns. -/
theorem integral_phaseRate_eq_integral_timeRate (rate phase velocity : ℝ → ℝ)
    (rateContinuous : Continuous rate) (velocityContinuous : Continuous velocity)
    (phaseDeriv : ∀ time, HasDerivAt phase (velocity time) time) (start finish : ℝ) :
    (∫ q in phase start..phase finish, rate q) =
      ∫ time in start..finish, rate (phase time) * velocity time := by
  let progress : ℝ → ℝ := fun q => ∫ u in phase start..q, rate u
  have progressDeriv (q : ℝ) : HasDerivAt progress (rate q) q :=
    intervalIntegral.integral_hasDerivAt_right (rateContinuous.intervalIntegrable _ _)
      rateContinuous.stronglyMeasurable.stronglyMeasurableAtFilter rateContinuous.continuousAt
  have phaseContinuous : Continuous phase :=
    continuous_iff_continuousAt.mpr fun time => (phaseDeriv time).continuousAt
  have total := intervalIntegral.integral_eq_sub_of_hasDerivAt
    (fun time _ => (progressDeriv (phase time)).comp time (phaseDeriv time))
    (((rateContinuous.comp phaseContinuous).mul velocityContinuous).intervalIntegrable start finish)
  simpa [progress] using total.symm

/-- Within a stage, supplying its phase-average rate to the actual update
integrates the time derivative exactly. The product form also covers zero
net phase travel, for which both integrals vanish. -/
theorem advanceOne_eq_integral_rate (t : Travel ℝ) (s : Memory ℝ)
    (rate phase velocity : ℝ → ℝ) (rateContinuous : Continuous rate)
    (velocityContinuous : Continuous velocity)
    (phaseDeriv : ∀ time, HasDerivAt phase (velocity time) time) (start finish : ℝ)
    (holdPositive : s.stage = hold → 0 < t.holdPhase)
    (ratePositive : 0 < t.positionRate s.stage) :
    let delta := phase finish - phase start
    let position := s.position + delta * t.positionRate s.stage
    delta * t.positionRate s.stage = (∫ q in phase start..phase finish, rate q) →
    (0 < position ∧ position < 1) → (s.stage = attack → s.startOutput ≤ position) →
    ((advanceOne t delta).run s).2.position =
      s.position + ∫ time in start..finish, rate (phase time) * velocity time := by
  intro delta position average inside floor
  have attackFloor (stage : s.stage = attack) :
      s.startOutput ≤ s.position + delta * t.attackIncrement := by
    simpa [position, Travel.positionRate, stage] using floor stage
  rw [advanceOne_position t s delta holdPositive ratePositive inside attackFloor, average,
    integral_phaseRate_eq_integral_timeRate rate phase velocity rateContinuous velocityContinuous
      phaseDeriv start finish]

/-- With the rates held for this call, the shared phase advance renders the
continuous attack, hold and decay shape at the arriving phase. The call may
consume more than one stage. -/
theorem advancePhase_eq_levelAtPhase (i : Input ℝ) (s : Memory ℝ)
    (timing : TimingValid (travelFor s i)) (valid : ValidCore s)
    (stage : activeStage s ∨ (s.stage = idle ∧ s.armed = true))
    (raw : s.rawOutput = stageOutput s)
    (floor : s.startOutput / i.attackIncrement ≤ phaseAt (travelFor s i) s + i.deltaPhase) :
    ((advancePhase (advance id) i).run s).2.rawOutput =
      levelAtPhase (travelFor s i) (phaseAt (travelFor s i) s + i.deltaPhase) := by
  have preserved := advancePhase_preserves i s valid timing.attack_pos timing.hold_nonneg
    timing.decay_pos
  have next := preserved.1.1
  have level := stageOutput_eq_levelAtPhase (travelFor s i)
    ((advancePhase (advance id) i).run s).2 timing next.positionNonneg next.positionAtMostOne
    next.idleAge (by simpa only [activeStage, or_assoc] using next.stage)
  rw [preserved.2 raw, level, integrated_phase i s timing valid stage floor]

/-- The sampled input is the integral of phase velocity over the sample.
For held controls the production update evaluates the exact continuous
phase shape at that endpoint, including when it crosses a stage boundary. -/
theorem advancePhase_eq_integral_velocity (i : Input ℝ) (s : Memory ℝ)
    (timing : TimingValid (travelFor s i)) (valid : ValidCore s)
    (stage : activeStage s ∨ (s.stage = idle ∧ s.armed = true))
    (raw : s.rawOutput = stageOutput s)
    (floor : s.startOutput / i.attackIncrement ≤ phaseAt (travelFor s i) s + i.deltaPhase)
    (phase velocity : ℝ → ℝ) (start finish : ℝ)
    (velocityContinuous : Continuous velocity)
    (phaseDeriv : ∀ time, HasDerivAt phase (velocity time) time)
    (delta : i.deltaPhase = phase finish - phase start) :
    ((advancePhase (advance id) i).run s).2.rawOutput =
      levelAtPhase (travelFor s i)
        (phaseAt (travelFor s i) s + ∫ time in start..finish, velocity time) := by
  have travel := intervalIntegral.integral_eq_sub_of_hasDerivAt (fun time _ => phaseDeriv time)
    (velocityContinuous.intervalIntegrable start finish)
  rw [advancePhase_eq_levelAtPhase i s timing valid stage raw floor, travel, ← delta]

end
end DSP.AHD
