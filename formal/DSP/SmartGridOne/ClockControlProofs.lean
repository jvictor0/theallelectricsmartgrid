import DSP.SmartGridOne.Nonagon
import DSP.SmartGridOne.TuningArithmeticProofs

namespace SmartGridOne.Nonagon

open DSP ParameterCurve PhaseTime.TheoryOfTimeRuntime

set_option allowUnsafeReducibility true in
attribute [local reducible] Widening.Wide LaneOps.Scalar

structure NormalizedControls (c : Controls ℝ) : Prop where
  skew : UnitPhaseBounds.contains c.skew
  mult : UnitPhaseBounds.contains c.mult
  shape : UnitPhaseBounds.contains c.shape
  center : UnitPhaseBounds.contains c.center
  slope : UnitPhaseBounds.contains c.slope
  depth : UnitPhaseBounds.contains c.depth

theorem Spec.clockTargets_normalized (spec : Spec ℝ) : NormalizedControls spec.clockTargets :=
  ⟨spec.clock.skew.property, spec.clock.mult.property, spec.clock.shape.property, spec.clock.center.property,
    spec.clock.slope.property, spec.clock.depth.property⟩

/-- Both endpoints are evaluated with the same expression as the clock update. -/
structure ModulatorBounds (m : ModulatorMemory ℝ) : Prop where
  smooth : NormalizedControls m.smooth
  multiplier : InBounds m.mult.mapped (lower 1 (DelayMath.exp2 (4 : ℝ))) (upper 1 (DelayMath.exp2 4))
  depth : InBounds m.depth.mapped (lower 0 (mappedDepth (1 : ℝ))) (upper 0 (mappedDepth (1 : ℝ)))

theorem initialMemory_bounds : ModulatorBounds (initialMemory ℝ) :=
  ⟨⟨IntervalLaws.zero, IntervalLaws.zero, IntervalLaws.zero, IntervalLaws.zero, IntervalLaws.zero, IntervalLaws.zero⟩,
   IntervalLaws.start _ _, IntervalLaws.start _ _⟩

private theorem smooth_bounded (a : KnobValue ℝ) (target prior : Controls ℝ)
    (ht : NormalizedControls target) (hp : NormalizedControls prior) :
    NormalizedControls (smoothControls a.val target prior) := by
  have blend (x y : ℝ) (hx : UnitPhaseBounds.contains x) (hy : UnitPhaseBounds.contains y) :
      UnitPhaseBounds.contains (OnePoleZOHLowPass.onePoleStep a.val x y) :=
    Reverb.realSmoothing.blend a ⟨x, hx⟩ ⟨y, hy⟩
  exact ⟨blend _ _ ht.skew hp.skew, blend _ _ ht.mult hp.mult, blend _ _ ht.shape hp.shape,
         blend _ _ ht.center hp.center, blend _ _ ht.slope hp.slope, blend _ _ ht.depth hp.depth⟩

private theorem cache_bounds {f : ℝ → ℝ} (x : ℝ) (cache : Cache ℝ) {lo hi : ℝ}
    (changed : InBounds (f x) lo hi) (unchanged : InBounds cache.mapped lo hi) :
    InBounds (cache.mapKey LaneOps.anyDifferent f x id id).mapped lo hi := by
  unfold Cache.mapKey
  split <;> assumption

/-- The production recurrence preserves the two mapped intervals on cache hits
and misses. The only live numerical premises are the targets and smoothing weight. -/
theorem controlState_bounds (settings : ModulatorSettings ℝ) (a : KnobValue ℝ) (m : ModulatorMemory ℝ)
    (ht : settings.useTargets = true → NormalizedControls settings.targets) (hm : ModulatorBounds m) :
    ModulatorBounds (controlState settings a.val m) := by
  unfold controlState
  split
  · rename_i enabled
    have hs := smooth_bounded a settings.targets m.smooth (ht enabled) hm.smooth
    exact ⟨hs, cache_bounds _ _ (MappingLaws.pow 4 ⟨_, hs.mult⟩) hm.multiplier,
      cache_bounds _ _ (MappingLaws.zeroedRaw (BinaryLog.constant (225 : ℝ)) 224 ⟨_, hs.depth⟩) hm.depth⟩
  · exact hm

end SmartGridOne.Nonagon
