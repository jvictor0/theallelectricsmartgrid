import DSP.Filters.OnePoleZOHLowPass.Sampling
import Mathlib.Analysis.Calculus.Deriv.Prod
import Mathlib.Analysis.Calculus.Deriv.MeanValue
import Mathlib.Tactic.LinearCombination
import Mathlib.Tactic.Ring

namespace DSP.OnePoleZOHLowPass.Reference

export DSP.OnePoleZOHLowPass
  (digital digitalRun digitalRun_zero digitalRun_succ AnalogOnePoleLowPass analog coefficient_bounds)

/-- Multiplying the residual by exp(t / τ) gives a function with derivative
zero. The mean value theorem then identifies its endpoint values. -/
theorem onePole_implements_interval (T τ input initial : ℝ)
    (hT : 0 < T) (y : AnalogSignal)
    (hcont : ContinuousOn y (Set.Icc 0 T)) (hinit : y 0 = initial)
    (hode : ∀ t ∈ Set.Ioo 0 T, HasDerivAt y ((input - y t) / τ) t) :
    y T = onePoleStep (1 - Real.exp (-T / τ)) input initial := by
  let g : ℝ → ℝ := fun t => Real.exp (t / τ) * (y t - input)
  have hg : ContinuousOn g (Set.Icc 0 T) :=
    (Real.continuous_exp.comp (continuous_id.div_const τ)).continuousOn.mul
      (hcont.sub continuousOn_const)
  have hd : ∀ t ∈ Set.Ioo 0 T, HasDerivAt g 0 t := by
    intro t ht
    exact ((((hasDerivAt_id t).div_const τ).exp).mul
      ((hode t ht).sub_const input)).congr_deriv (by ring)
  obtain ⟨t, ht, hslope⟩ := exists_hasDerivAt_eq_slope g (fun _ => 0) hT hg hd
  have hconstant : g T = g 0 := by
    have h := (eq_div_iff (ne_of_gt hT)).mp (by simpa using hslope)
    linarith
  have hexp : Real.exp (-T / τ) * Real.exp (T / τ) = 1 := by
    rw [← Real.exp_add, neg_div, neg_add_cancel, Real.exp_zero]
  have hresidual : y T - input = Real.exp (-T / τ) * (initial - input) := by
    calc
      y T - input = (Real.exp (-T / τ) * Real.exp (T / τ)) * (y T - input) := by
        rw [hexp, one_mul]
      _ = Real.exp (-T / τ) * g T := by dsimp [g]; ring
      _ = Real.exp (-T / τ) * g 0 := by rw [hconstant]
      _ = Real.exp (-T / τ) * (initial - input) := by simp [g, hinit]
  simp only [onePoleStep_eq, fma_eq]
  linear_combination hresidual

/-- The exported step's real specialization returns the analog endpoint. -/
theorem step_matches_interval (T τ input initial : ℝ)
    (hT : 0 < T) (y : AnalogSignal)
    (hcont : ContinuousOn y (Set.Icc 0 T)) (hinit : y 0 = initial)
    (hode : ∀ t ∈ Set.Ioo 0 T, HasDerivAt y ((input - y t) / τ) t) :
    (step { alpha := 1 - Real.exp (-T / τ), y := initial } { x := input }).y = y T := by
  exact (onePole_implements_interval T τ input initial hT y hcont hinit hode).symm

/-- Translate the nth interval to [0, T], preserving continuity and the ODE. -/
theorem onePole_step_at (T τ : ℝ) (hT : 0 < T)
    (u : DigitalSignal) (y : AnalogSignal)
    (hcont : ContinuousOn y (Set.Ici 0))
    (hode : ∀ (n : ℕ) (t : ℝ),
      sampleTime T n < t → t < sampleTime T (n + 1) →
        HasDerivAt y ((u n - y t) / τ) t)
    (n : ℕ) :
    y (sampleTime T (n + 1)) =
      onePoleStep (1 - Real.exp (-T / τ)) (u n) (y (sampleTime T n)) :=
  step_at_of_interval T τ hT (fun input initial y hc hi hd =>
    onePole_implements_interval T τ input initial hT y hc hi hd) u y hcont hode n

/-- Every analog solution with the specified initial state has exactly the
same samples as the recurrence, for arbitrary (including changing) input. -/
theorem analog_matches_digital (T τ : ℝ) (hT : 0 < T)
    (u : DigitalSignal) (initial : ℝ) (y : AnalogSignal)
    (hy : AnalogOnePoleLowPass T τ u initial y) :
    ExactAtSamples T y (digitalRun (1 - Real.exp (-T / τ)) u initial) :=
  samples_of_steps T τ (onePole_step_at T τ hT) u initial y hy

theorem implements (T τ : ℝ) (hT : 0 < T) :
    Implements T (analog τ) (digital (1 - Real.exp (-T / τ))) := by
  intro u initial y hy
  exact analog_matches_digital T τ hT u initial y hy

end DSP.OnePoleZOHLowPass.Reference
