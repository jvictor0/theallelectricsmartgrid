import DSP.AHD.AnalogProofs
import DSP.AHD.AnalogFeedback

namespace DSP.AHD.Analog

noncomputable section

/-- The phase coordinate of the shared integrator with unit ramp rates.
Each leg accumulates the integral of the rate of its own stage. -/
def Controls.integratedPhase (c : Controls) (trigger initial width q : ℝ) : ℝ :=
  let segment := c.segment trigger initial width
  if q ≤ segment.attackEnd then initial + (c.attack q - c.attack trigger)
  else if q ≤ segment.holdEnd then 1 + (c.hold q - c.hold segment.attackEnd)
  else 1 + width + (c.decay q - c.decay segment.holdEnd)

def integratedTiming (width : ℝ) : Travel ℝ := ⟨0, 1, width, 1⟩

private theorem integratedPhase_level (c : Controls) (trigger initial width q : ℝ)
    (widthOK : 0 ≤ width) :
    levelAtPhase (integratedTiming width) (c.integratedPhase trigger initial width q) =
      (c.segment trigger initial width).level c q := by
  let seg := c.segment trigger initial width
  change levelAtPhase (integratedTiming width)
    (if q ≤ seg.attackEnd then initial + (c.attack q - c.attack trigger)
     else if q ≤ seg.holdEnd then 1 + (c.hold q - c.hold seg.attackEnd)
     else 1 + width + (c.decay q - c.decay seg.holdEnd)) = seg.level c q
  by_cases duringAttack : q ≤ seg.attackEnd
  · have top : initial + (c.attack q - c.attack trigger) ≤ 1 := by
      have peak : c.attack seg.attackEnd - c.attack trigger = 1 - initial :=
        c.attackEnd_progress trigger initial width
      linarith [c.attack.monotone duringAttack]
    simp only [if_pos duringAttack, levelAtPhase, integratedTiming, one_div_one, mul_one, Segment.level, unit]
    rw [min_eq_left (show initial + (c.attack q - c.attack trigger) ≤
      1 - ((initial + (c.attack q - c.attack trigger)) - (1 + width)) by linarith)]
    rfl
  · by_cases duringHold : q ≤ seg.holdEnd
    · have lo := c.hold.monotone (le_of_not_ge duringAttack)
      have hi := c.hold.monotone duringHold
      have total : c.hold seg.holdEnd - c.hold seg.attackEnd = width :=
        c.holdEnd_progress trigger initial width
      simp only [if_neg duringAttack, if_pos duringHold,
        levelAtPhase, integratedTiming, one_div_one, mul_one, Segment.level]
      rw [min_eq_left (le_min (by linarith) (by linarith)), max_eq_right zero_le_one]
    · have lo := c.decay.monotone (le_of_not_ge duringHold)
      simp only [if_neg duringAttack, if_neg duringHold,
        levelAtPhase, integratedTiming, one_div_one, mul_one, Segment.level, unit]
      have cancel : (1 + width + (c.decay q - c.decay seg.holdEnd)) - (1 + width) =
          c.decay q - c.decay seg.holdEnd := by ring
      have below : 1 - (c.decay q - c.decay seg.holdEnd) ≤
          1 + width + (c.decay q - c.decay seg.holdEnd) := by linarith
      rw [cancel, min_eq_right below]

private theorem integratedPhase_floor (c : Controls) (trigger initial width q : ℝ)
    (initialOK : initial ≤ 1) (widthOK : 0 ≤ width) (afterTrigger : trigger ≤ q) :
    initial ≤ c.integratedPhase trigger initial width q := by
  simp only [Controls.integratedPhase]
  split
  · linarith [c.attack.monotone afterTrigger]
  · rename_i afterAttack
    split
    · linarith [c.hold.monotone (le_of_not_ge afterAttack)]
    · rename_i afterHold
      linarith [c.decay.monotone (le_of_not_ge afterHold)]

/-- The live core and the integrated phase describe the same envelope leg.
At stage boundaries the valid representations can have different stage tags. -/
structure RepresentsPhase (c : Controls) (trigger initial width q : ℝ) (s : Memory ℝ) : Prop where
  valid : ValidCore s
  live : ¬ (s.stage = idle ∧ s.armed = false)
  start : s.startOutput = initial
  holdWidth : s.holdFactor = width
  position : phaseAt (integratedTiming width) s = c.integratedPhase trigger initial width q
  raw : s.rawOutput = stageOutput s

theorem RepresentsPhase.level {c : Controls} {trigger initial width q : ℝ} {s : Memory ℝ}
    (aligned : RepresentsPhase c trigger initial width q s) (widthOK : 0 ≤ width) :
    s.rawOutput = (c.segment trigger initial width).level c q := by
  have observed := stageOutput_eq_levelAtPhase (integratedTiming width) s ⟨zero_lt_one, widthOK, zero_lt_one⟩
    aligned.valid.positionNonneg aligned.valid.positionAtMostOne aligned.valid.idleAge
    (by simpa only [activeStage, or_assoc] using aligned.valid.stage)
  rw [aligned.raw, observed, aligned.position, integratedPhase_level c trigger initial width q widthOK]

private def integratedInput (width delta : ℝ) : Input ℝ :=
  ⟨delta, 0, width, 1, 1, 1, 1, false, false⟩

/-- The ordinary trigger operation sets up the first attack coordinate. -/
theorem representsPhase_trigger (c : Controls) (trigger width : ℝ) (before : Memory ℝ)
    (levelOK : before.rawOutput ∈ Set.Icc 0 1) (widthOK : 0 ≤ width) :
    RepresentsPhase c trigger before.rawOutput width trigger
      (applyEvents id { integratedInput width 0 with trigger := true } before) := by
  change RepresentsPhase c trigger before.rawOutput width trigger
    { before with
      stage := attack
      position := before.rawOutput
      startOutput := before.rawOutput
      holdFactor := width
      armed := false }
  have notIdle : attack ≠ idle := by decide
  refine ⟨⟨levelOK.1, levelOK.2, levelOK.1, levelOK.2, fun _ => le_rfl, Or.inl rfl,
      fun h => False.elim (notIdle h), fun h => False.elim (notIdle h)⟩,
    fun h => notIdle h.1, rfl, rfl, ?_, ?_⟩
  · have inAttack := (c.segment_ordered trigger before.rawOutput width levelOK.2 widthOK).1
    simp [phaseAt, integratedTiming, Controls.integratedPhase, inAttack]
  · simp [stageOutput, isStage]

/-- Use the existing integrator with the change in integrated stage position
as its travel. The analog phase map supplies the stage boundary locations. -/
def Controls.integratedStep (c : Controls) (trigger initial width fromPhase toPhase : ℝ) :
    StateM (Memory ℝ) PUnit :=
  advancePhase (advance id) (integratedInput width
    (c.integratedPhase trigger initial width toPhase - c.integratedPhase trigger initial width fromPhase))

theorem RepresentsPhase.advance {c : Controls} {trigger initial width fromPhase toPhase : ℝ}
    {s : Memory ℝ} (aligned : RepresentsPhase c trigger initial width fromPhase s)
    (widthOK : 0 ≤ width) (afterTrigger : trigger ≤ toPhase) :
    RepresentsPhase c trigger initial width toPhase
      ((c.integratedStep trigger initial width fromPhase toPhase).run s).2 := by
  let delta := c.integratedPhase trigger initial width toPhase -
    c.integratedPhase trigger initial width fromPhase
  let i := integratedInput width delta
  change RepresentsPhase c trigger initial width toPhase ((advancePhase (DSP.AHD.advance id) i).run s).2
  have stage : activeStage s ∨ (s.stage = idle ∧ s.armed = true) := by
    rcases aligned.valid.stage with attackStage | holdStage | decayStage | idleStage
    · exact Or.inl (Or.inl attackStage)
    · exact Or.inl (Or.inr (Or.inl holdStage))
    · exact Or.inl (Or.inr (Or.inr decayStage))
    · cases armed : s.armed
      · exact False.elim (aligned.live ⟨idleStage, armed⟩)
      · exact Or.inr ⟨idleStage, rfl⟩
  have timingOK : TimingValid (travelFor s i) := by
    exact ⟨zero_lt_one, by simpa [travelFor, i, integratedInput, aligned.holdWidth] using widthOK,
      zero_lt_one⟩
  have geometry (m : Memory ℝ) : phaseAt (travelFor s i) m = phaseAt (integratedTiming width) m := by
    simp [phaseAt, travelFor, i, integratedInput, integratedTiming, aligned.holdWidth]
  have destination : phaseAt (travelFor s i) s + i.deltaPhase =
      c.integratedPhase trigger initial width toPhase := by
    rw [geometry, aligned.position]
    dsimp [i, integratedInput, delta]
    ring
  have floor : s.startOutput / i.attackIncrement ≤ phaseAt (travelFor s i) s + i.deltaPhase := by
    rw [destination, aligned.start]
    simpa [i, integratedInput] using integratedPhase_floor c trigger initial width toPhase
      (aligned.start ▸ aligned.valid.startAtMostOne) widthOK afterTrigger
  have preserved := advancePhase_preserves i s aligned.valid timingOK.attack_pos timingOK.hold_nonneg
    timingOK.decay_pos
  have moved := (integrated_phase i s timingOK aligned.valid stage floor).trans destination
  rw [geometry] at moved
  exact ⟨preserved.1.1, fun h => aligned.live (preserved.1.2.2.2 h),
    preserved.1.2.2.1.trans aligned.start, preserved.1.2.1.trans aligned.holdWidth,
    moved, preserved.2 aligned.raw⟩

/-- The integrated step follows the same phase-dependent envelope in either
direction, even when the two phases are in different AHD stages. -/
theorem integratedStep_rewinds {c : Controls} {trigger initial width out back : ℝ} {s : Memory ℝ}
    (aligned : RepresentsPhase c trigger initial width back s) (widthOK : 0 ≤ width)
    (outAfterTrigger : trigger ≤ out) (backAfterTrigger : trigger ≤ back) :
    let outward := ((c.integratedStep trigger initial width back out).run s).2
    let returned := ((c.integratedStep trigger initial width out back).run outward).2
    outward.rawOutput = (c.segment trigger initial width).level c out ∧
      returned.rawOutput = s.rawOutput := by
  have outward := aligned.advance widthOK outAfterTrigger
  have returned := outward.advance widthOK backAfterTrigger
  exact ⟨outward.level widthOK, (returned.level widthOK).trans (aligned.level widthOK).symm⟩

private def integratedStepTo (c : Controls) (trigger initial width : ℝ)
    (state : ℝ × Memory ℝ) (q : ℝ) : ℝ × Memory ℝ :=
  (q, ((c.integratedStep trigger initial width state.1 q).run state.2).2)

/-- Any partition of the travel gives the same level at a common phase, in
either direction, until a retrigger changes the active envelope. -/
theorem integratedTrace_levels {c : Controls} {trigger initial width fromPhase : ℝ} {s : Memory ℝ}
    (aligned : RepresentsPhase c trigger initial width fromPhase s) (widthOK : 0 ≤ width)
    (phases : List ℝ) (afterTrigger : ∀ q ∈ phases, trigger ≤ q) :
    ((phases.scanl (integratedStepTo c trigger initial width) (fromPhase, s)).map
      (fun entry => entry.2.rawOutput)) =
      (fromPhase :: phases).map ((c.segment trigger initial width).level c) := by
  induction phases generalizing fromPhase s with
  | nil => simp [aligned.level widthOK]
  | cons q rest ih =>
    have next := aligned.advance widthOK (afterTrigger q (by simp))
    have later : ∀ p ∈ rest, trigger ≤ p := fun p h => afterTrigger p (List.mem_cons_of_mem q h)
    simp only [List.scanl_cons, List.map_cons, aligned.level widthOK]
    simpa [integratedStepTo] using
      congrArg (List.cons ((c.segment trigger initial width).level c fromPhase)) (ih next later)

/-- An instantaneous self-modulating envelope follows the same waveform
along any sequence of phase positions. Phase is relative to the trigger. -/
theorem Feedback.integratedTrace_levels (f : Feedback) (before : Memory ℝ)
    (initialOK : before.rawOutput ∈ Set.Icc 0 1)
    (phases : List ℝ) (afterTrigger : ∀ q ∈ phases, 0 ≤ q) :
    let c := f.phaseControls before.rawOutput
    let width := f.holdPhase 1
    let core := applyEvents id { integratedInput width 0 with trigger := true } before
    ((phases.scanl (integratedStepTo c 0 before.rawOutput width) (0, core)).map
      (fun entry => entry.2.rawOutput)) = (0 :: phases).map (f.level before.rawOutput) := by
  dsimp only
  have aligned := representsPhase_trigger (f.phaseControls before.rawOutput) 0 (f.holdPhase 1)
    before initialOK f.holdNonnegative
  rw [DSP.AHD.Analog.integratedTrace_levels aligned f.holdNonnegative phases afterTrigger]
  apply List.map_congr_left
  intro q h
  rcases List.mem_cons.mp h with rfl | later
  · exact f.phaseControls_level initialOK le_rfl
  · exact f.phaseControls_level initialOK (afterTrigger q later)

end
end DSP.AHD.Analog
