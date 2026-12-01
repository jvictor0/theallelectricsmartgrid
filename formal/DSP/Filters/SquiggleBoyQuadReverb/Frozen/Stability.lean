import DSP.Filters.SquiggleBoyQuadReverb.Frozen.DiskBounds
import DSP.Filters.SquiggleBoyQuadReverb.Frozen.StabilityMode

namespace DSP.SquiggleBoyQuadReverb.Frozen

open ResponseMeasurement
open scoped Matrix.Norms.L2Operator

noncomputable section

private def autonomous {K : Type} [Field K] [OfScientific K] (p : Spec K) :
    History K →ₗ[K] History K :=
  (tangent p).comp (LinearMap.inl K (History K) (Lanes K))

private theorem autonomous_apply {K : Type} [Field K] [OfScientific K] (p : Spec K)
    (h : History K) : autonomous p h = tangent p (h, 0) := rfl

set_option maxHeartbeats 800000 in
private theorem statePart_eq (p : Spec ℝ) (j : Fin 4) :
    (LocalDynamics.statePart (columnTangent p j)).toLinearMap = autonomous p := by
  apply LinearMap.ext
  intro h
  change LocalDynamics.statePart (columnTangent p j) h = autonomous p h
  simp only [LocalDynamics.statePart, columnTangent, ContinuousLinearMap.comp_apply,
    ContinuousLinearMap.inl_apply, columnInput_apply, zero_smul, autonomous_apply]
  rfl

private def embedLanes (x : Lanes ℝ) : Lanes ℂ := fun i => (x i : ℂ)

private def embedTape {n : ℕ} (x : Tape n ℝ) : Tape n ℂ := fun i => embedLanes (x i)

private def embed (x : History ℝ) : History ℂ :=
  (fun j => embedTape (x.1 j), embedTape x.2.1, embedTape x.2.2.1,
    (embedLanes x.2.2.2.1.1, embedLanes x.2.2.2.1.2), embedTape x.2.2.2.2.1, embedLanes x.wet)

set_option maxRecDepth 2500 in
private def embedHistory : History ℝ →ₗ[ℝ] History ℂ where
  toFun := embed
  map_add' x y := by
    ext <;> simp [embed, embedTape, embedLanes, History.wet, Complex.ofReal_add]
  map_smul' r x := by
    ext <;> simp [embed, embedTape, embedLanes, History.wet]

private theorem embed_norm (x : History ℝ) : ‖embedHistory x‖ = ‖x‖ := by
  have laneNorm (u : Lanes ℝ) : ‖embedLanes u‖₊ = ‖u‖₊ := by
    apply Subtype.ext
    change ‖embedLanes u‖ = ‖u‖
    simp [embedLanes, Pi.norm_def]
  have tapeNorm {n : ℕ} (u : Tape n ℝ) : ‖embedTape u‖₊ = ‖u‖₊ := by
    apply Subtype.ext
    change ‖embedTape u‖ = ‖u‖
    simp [embedTape, Pi.norm_def, laneNorm]
  change ‖embed x‖ = ‖x‖
  simp [embed, embedTape, embedLanes, History.wet, Prod.norm_def, Pi.norm_def, laneNorm, tapeNorm]

private theorem real_embed (x : History ℝ) : realHistory (embedHistory x) = x := rfl

private theorem imaginary_embed (x : History ℝ) :
    realHistory (Complex.I • embedHistory x) = 0 := by
  change historyRe (Complex.I • embed x) = _
  ext <;> simp [historyRe, tapeRe, lanesRe, embed, embedTape, embedLanes,
    History.wet, Pi.smul_apply, smul_eq_mul, Complex.mul_re]

private theorem complex_eq_of_parts {x y : History ℂ}
    (hR : realHistory x = realHistory y)
    (hI : realHistory (Complex.I • x) = realHistory (Complex.I • y)) : x = y := by
  have same (z w : ℂ) (hr : z.re = w.re) (hi : (Complex.I * z).re = (Complex.I * w).re) : z = w := by
    apply Complex.ext hr
    simpa [Complex.mul_re] using hi
  have get (F : ∀ K : Type, History K → K)
      (hre : ∀ x : History ℂ, F ℝ (realHistory x) = (F ℂ x).re)
      (hsmul : ∀ x : History ℂ, F ℂ (Complex.I • x) = Complex.I * F ℂ x) :
      F ℂ x = F ℂ y := by
    apply same
    · simpa only [hre] using congrArg (F ℝ) hR
    · simpa only [hre, hsmul] using congrArg (F ℝ) hI
  refine Prod.ext ?_ (Prod.ext ?_ (Prod.ext ?_ (Prod.ext (Prod.ext ?_ ?_) (Prod.ext ?_ ?_))))
  · exact funext fun j => funext fun k => funext fun i => get (fun _ h => h.1 j k i) (fun _ => rfl) (fun _ => rfl)
  · exact funext fun k => funext fun i => get (fun _ h => h.2.1 k i) (fun _ => rfl) (fun _ => rfl)
  · exact funext fun k => funext fun i => get (fun _ h => h.2.2.1 k i) (fun _ => rfl) (fun _ => rfl)
  · exact funext fun i => get (fun _ h => h.2.2.2.1.1 i) (fun _ => rfl) (fun _ => rfl)
  · exact funext fun i => get (fun _ h => h.2.2.2.1.2 i) (fun _ => rfl) (fun _ => rfl)
  · exact funext fun k => funext fun i => get (fun _ h => h.2.2.2.2.1 k i) (fun _ => rfl) (fun _ => rfl)
  · exact funext fun i => get (fun _ h => h.wet i) (fun _ => rfl) (fun _ => rfl)

private theorem real_autonomous (p : Spec ℝ) (h : History ℂ) :
    realHistory (autonomous p.complex h) = autonomous p (realHistory h) := by
  simp only [autonomous_apply, realHistory_tangent]
  rfl

private theorem embed_autonomous (p : Spec ℝ) (h : History ℝ) :
    embedHistory (autonomous p h) = autonomous p.complex (embedHistory h) := by
  apply complex_eq_of_parts
  · rw [real_embed, real_autonomous, real_embed]
  · rw [imaginary_embed, ← map_smul, real_autonomous, imaginary_embed, map_zero]

private theorem spectrum_autonomous_lt_one (s : FrozenState)
    (hfit : MainDelayFits s.settings.delaySamples) (hd : DampingInterior (prepared s))
    (hg : ‖(prepared s).complex.satGain‖ * ‖(prepared s).complex.feedback‖ < 1) :
    ∀ z ∈ spectrum ℂ (autonomous (prepared s).complex).toContinuousLinearMap, ‖z‖ < 1 := by
  intro z hz
  let A := autonomous (prepared s).complex
  have he : Module.End.HasEigenvalue A z := by
    apply Module.End.HasEigenvalue.of_mem_spectrum
    change z ∈ spectrum ℂ ((Module.End.toContinuousLinearMap (𝕜 := ℂ) (History ℂ)) A) at hz
    rwa [AlgEquiv.spectrum_eq] at hz
  obtain ⟨x, hx, hne⟩ := he.exists_hasEigenvector
  by_contra! hz1
  have hz0 : z ≠ 0 := by intro h; norm_num [h] at hz1
  have hq : ‖z⁻¹‖ ≤ 1 := by
    rw [norm_inv]
    exact inv_le_one_of_one_le₀ hz1
  have hb := norm_prepared_loopReturn_le s hfit hd hq (inv_ne_zero hz0)
  have hdet := returnDen_isUnit_det_of_norm_lt_one _ _ (hb.trans_lt hg)
  have hm := Module.End.mem_eigenspace_iff.mp hx
  change tangent (prepared s).complex (x, 0) = z • x at hm
  exact hne (homogeneousMode_eq_zero _ _ (inv_ne_zero hz0)
    (prepared_blockDenominators s hq hd) hdet x (by simpa only [inv_inv] using hm))

/-- A uniform sufficient control regime for Schur stability of the full
frozen tangent, including the intro, tape, damping and saved wet histories. -/
def preparedStabilityGauge (s : FrozenState) (j : Fin 4)
    (hfit : MainDelayFits s.settings.delaySamples) (hd : DampingInterior (prepared s))
    (hg : ‖(prepared s).complex.satGain‖ * ‖(prepared s).complex.feedback‖ < 1) :
    StabilityGauge (LocalDynamics.statePart (columnTangent (prepared s) j)).toLinearMap := by
  rw [statePart_eq]
  exact (StabilityGauge.ofSpectrum (autonomous (prepared s).complex).toContinuousLinearMap
    (spectrum_autonomous_lt_one s hfit hd hg)).comap embedHistory embed_norm
      (embed_autonomous (prepared s))

/-- The exact frozen response from rest in the uniform small-gain regime.
The same control bound supplies both the state-space gauge and the
frequency-local invertibility of the return equation. -/
theorem hasSmallSignalResponse_of_uniformGain (s : FrozenState) (rest : histories s = 0)
    (i j : Fin 4) (theta : Phase)
    (hfreq : star (fourier 1 theta) * star (fourier 1 theta) ≠ 1)
    (hfit : MainDelayFits s.settings.delaySamples) (hd : DampingInterior (prepared s))
    (hg : ‖(prepared s).complex.satGain‖ * ‖(prepared s).complex.feedback‖ < 1) :
    HasSmallSignalResponse (fourier 1 theta)
      (fun amplitude n => (Processor.run processor
        (fun k => (amplitude * ((fourier 1 theta)^k).re) • basisLane j) s n) i)
      (transfer (prepared s).complex (fourier 1 theta)⁻¹ i j) := by
  have hz : ‖(fourier 1 theta : ℂ)‖ = 1 := Circle.norm_coe _
  have hq : ‖(fourier 1 theta : ℂ)⁻¹‖ ≤ 1 := by rw [norm_inv, hz, inv_one]
  have hz0 : (fourier 1 theta : ℂ) ≠ 0 := by
    intro h
    simp [h] at hz
  have hb := norm_prepared_loopReturn_le s hfit hd hq (inv_ne_zero hz0)
  exact hasSmallSignalResponse s rest i j theta hfreq
    (preparedStabilityGauge s j hfit hd hg) (prepared_blockDenominators s hq hd)
    (returnDen_isUnit_det_of_norm_lt_one _ _ (hb.trans_lt hg))

/-- A response stated directly at the logical-spec handoff of the tuner. -/
theorem hasSmallSignalResponse_after_tune (s : FrozenState) (spec : Runtime.Spec (Lanes ℝ))
    (rest : histories s = 0)
    (i j : Fin 4) (theta : Phase)
    (hfreq : star (fourier 1 theta) * star (fourier 1 theta) ≠ 1)
    (hfit : MainDelayFits spec.delaySamples) (hd : PositiveDampingControls spec)
    (hg : ‖spec.saturatorGain‖ * ‖spec.feedback‖ < 1) :
    let next := ((Runtime.tune spec).run s).2
    HasSmallSignalResponse (fourier 1 theta)
      (fun amplitude n => (Processor.run processor
        (fun k => (amplitude * ((fourier 1 theta)^k).re) • basisLane j) next n) i)
      (transfer (prepared next).complex (fourier 1 theta)⁻¹ i j) := by
  let next := ((Runtime.tune spec).run s).2
  obtain ⟨hs, hd'⟩ := prepared_tune s spec hd
  have hfit' : MainDelayFits next.settings.delaySamples := by
    change next.settings = _ at hs
    rw [hs]
    exact hfit
  have hnorm (x : Lanes ℝ) : ‖(fun i => (x i : ℂ))‖ = ‖x‖ := by
    simp [Pi.norm_def]
  have hg' : ‖(prepared next).complex.satGain‖ * ‖(prepared next).complex.feedback‖ < 1 := by
    change ‖(fun i => (next.settings.saturatorGain i : ℂ))‖ *
      ‖(fun i => (next.settings.feedback i : ℂ))‖ < 1
    rwa [hs, hnorm, hnorm]
  have hrest : histories next = 0 := (histories_tune s spec).trans rest
  exact hasSmallSignalResponse_of_uniformGain next hrest i j theta hfreq hfit' hd' hg'

end

end DSP.SquiggleBoyQuadReverb.Frozen
