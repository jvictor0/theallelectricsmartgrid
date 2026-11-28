import Nonagon.AHDPlaybackProofs

noncomputable section

namespace Nonagon.AHDReverse

theorem Timing.attackEnd_pos (t : Timing) : 0 < t.attackEnd :=
  div_pos zero_lt_one t.attackIncrement_pos

theorem Timing.holdEnd_ge_attackEnd (t : Timing) : t.attackEnd ≤ t.holdEnd :=
  le_add_of_nonneg_right t.holdDuration_nonneg

theorem Timing.decayEnd_gt_holdEnd (t : Timing) : t.holdEnd < t.decayEnd :=
  lt_add_of_pos_right _ (div_pos zero_lt_one t.decayIncrement_pos)

theorem Timing.decayEnd_pos (t : Timing) : 0 < t.decayEnd :=
  t.attackEnd_pos.trans_le (t.holdEnd_ge_attackEnd.trans t.decayEnd_gt_holdEnd.le)

theorem level_after_decay (t : Timing) {p : ℝ} (after : t.decayEnd ≤ p) :
    (Envelope.known p).level t = 0 := by
  have pastHold := t.decayEnd_gt_holdEnd.trans_le after
  have pastAttack := t.holdEnd_ge_attackEnd.trans_lt pastHold
  have distance : 1 / t.decayIncrement ≤ p - t.holdEnd := by
    unfold Timing.decayEnd at after
    linarith
  have zero : 1 - (p - t.holdEnd) * t.decayIncrement ≤ 0 := by
    have := (div_le_iff₀ t.decayIncrement_pos).mp distance
    linarith
  simp [Envelope.level, if_neg (not_le_of_gt pastAttack), if_neg (not_le_of_gt pastHold),
    unitLevel, max_eq_left zero]

/-- With an envelope that fits a cell, that cell owns its own backward
decay endpoint, including a decay that ends exactly at the upper edge. -/
theorem forecast_oneCell (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick)
    (fits : t.decayEnd ≤ t.cellWidth) :
    forecast t f cell t.decayEnd false =
      if f cell then some (t.cellPhase cell + t.decayEnd) else none := by
  have loc : ⌊(t.cellPhase (cell + 1) - t.decayEnd) / t.cellWidth⌋ = cell := by
    apply Int.floor_eq_iff.mpr
    rw [le_div_iff₀ t.cellWidth_pos, div_lt_iff₀ t.cellWidth_pos, t.cellPhase_step, add_mul, one_mul]
    have pos := t.decayEnd_pos
    unfold Timing.cellPhase
    constructor <;> linarith
  simp [forecast, forecastSource, loc]

/-- Forward reference for an isolated cell, with the level measured from its
trigger boundary. The full duration hypothesis makes the previous cell silent. -/
def cellLevel (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick) (phase : ℝ) : ℝ :=
  if f cell then (Envelope.known (phase - t.cellPhase cell)).level t else 0

/-- A reverse traversal can still be waiting in the silent tail of this cell. -/
def replay (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick) (phase : ℝ) : Envelope :=
  if f cell && phase ≤ t.cellPhase cell + t.decayEnd then
    .known (phase - t.cellPhase cell)
  else planIdle t f cell

theorem replay_level (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick) (phase : ℝ) :
    (replay t f cell phase).level t = cellLevel t f cell phase := by
  cases fired : f cell
  · simp [replay, fired, cellLevel, planIdle, Envelope.level]
  · by_cases ended : phase ≤ t.cellPhase cell + t.decayEnd
    · simp [replay, fired, ended, cellLevel]
    · have after : t.decayEnd ≤ phase - t.cellPhase cell := by linarith [le_of_not_ge ended]
      have tail : (planIdle t f cell).level t = 0 := rfl
      simpa [replay, fired, ended, cellLevel, tail] using (level_after_decay t after).symm

theorem replay_tick (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick)
    (phase delta : ℝ) (nonneg : 0 ≤ delta) (fits : t.decayEnd ≤ t.cellWidth) :
    (backwardTick t ⟨cell, phase, replay t f cell phase⟩ delta).envelope =
      replay t f cell (phase - delta) := by
  have plan : planIdle t f cell = .waitingIdle
      (if f cell then some (t.cellPhase cell + t.decayEnd) else none) := by
    simp only [planIdle, forecast_oneCell t f cell fits]
  cases fired : f cell
  · simp [replay, fired, plan, backwardTick]
  · by_cases active : phase ≤ t.cellPhase cell + t.decayEnd
    · have still : phase - delta ≤ t.cellPhase cell + t.decayEnd := by linarith
      simp [replay, fired, active, still, backwardTick]
      ring
    · have past : t.cellPhase cell + t.decayEnd ≤ phase := le_of_not_ge active
      by_cases arrived : phase - delta ≤ t.cellPhase cell + t.decayEnd
      · simp [replay, fired, active, arrived, past, plan, backwardTick]
        ring
      · simp [replay, fired, active, arrived, plan, backwardTick]

/-- The first reverse sample may start in waiting idle even when the nominal
decay ends at the very edge of the cell. -/
theorem replay_entry_tick (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick)
    (delta : ℝ) (fits : t.decayEnd ≤ t.cellWidth) :
    (backwardTick t ⟨cell, t.cellPhase (cell + 1), planIdle t f cell⟩ delta).envelope =
      replay t f cell (t.cellPhase (cell + 1) - delta) := by
  have bound : t.cellPhase cell + t.decayEnd ≤ t.cellPhase (cell + 1) := by
    rw [t.cellPhase_step]
    exact add_le_add_right fits _
  cases fired : f cell
  · simp [replay, planIdle, backwardTick, forecast_oneCell t f cell fits, fired]
  · by_cases arrived : t.cellPhase (cell + 1) - delta ≤ t.cellPhase cell + t.decayEnd
    · simp [replay, planIdle, backwardTick, forecast_oneCell t f cell fits, fired, bound, arrived]
      ring
    · simp [replay, planIdle, backwardTick, forecast_oneCell t f cell fits, fired, arrived]

theorem replay_crossing (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick) :
    backwardCell t f ⟨cell, t.cellPhase cell, replay t f cell (t.cellPhase cell)⟩ =
      ⟨cell - 1, t.cellPhase cell, planIdle t f (cell - 1)⟩ := by
  have active := le_add_of_nonneg_right (a := t.cellPhase cell) t.decayEnd_pos.le
  have zero := attack_level t 0 (le_refl 0) zero_le_one
  rw [zero_div] at zero
  cases fired : f cell
  · simp [replay, fired, planIdle, backwardCell, planWaiting]
  · simp [replay, fired, active, backwardCell, State.level, zero, undoTrigger]

/-- The relative playback primitive used by C++ produces the same value as
forward playback after the reverse sample enters an aligned cell. -/
theorem reverse_entry_matches_forward (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick)
    {delta : ℝ} (pos : 0 < delta) (fits : t.decayEnd ≤ t.cellWidth) :
    let phase := t.cellPhase (cell + 1)
    (DSP.AHD.Playback.travel t.curve (-delta) (relative phase (planIdle t f cell))).level t.curve =
      cellLevel t f cell (phase - delta) := by
  dsimp only
  rw [relative_backwardTick t ⟨cell, t.cellPhase (cell + 1), planIdle t f cell⟩ pos,
    relative_level, replay_entry_tick t f cell delta fits, replay_level]

theorem forward_cellLevel (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick)
    (previous delta : ℝ) (ended : t.decayEnd ≤ previous) (forward : 0 ≤ delta) :
    (forwardTick t (forwardCell t f ⟨cell - 1, t.cellPhase cell, .known previous⟩) delta).level t =
      cellLevel t f cell (t.cellPhase cell + delta) := by
  cases fired : f cell
  · have tail : t.decayEnd ≤ previous + delta := ended.trans (le_add_of_nonneg_right forward)
    simp [forwardTick, forwardCell, fired, State.level, planWaiting, cellLevel, level_after_decay t tail]
  · simp [forwardTick, forwardCell, fired, State.level, cellLevel, level_after_decay t ended]

/-- If the whole envelope fits, the reverse sample in a cell gives the level
rendered by the forward sample at the same phase, on an aligned clock trace. -/
theorem forward_backward_same_phase (t : Timing) (f : VoiceTick → Bool) (cell : VoiceTick)
    {previous delta : ℝ} (ended : t.decayEnd ≤ previous) (positive : 0 < delta)
    (inCell : delta ≤ t.cellWidth) (fits : t.decayEnd ≤ t.cellWidth) :
    let upper := t.cellPhase (cell + 1)
    let forward := forwardCell t f ⟨cell - 1, t.cellPhase cell, .known previous⟩
    (DSP.AHD.Playback.travel t.curve (-delta) (relative upper (planIdle t f cell))).level t.curve =
      (forwardTick t forward (t.cellWidth - delta)).level t := by
  dsimp only
  rw [reverse_entry_matches_forward t f cell positive fits,
    forward_cellLevel t f cell previous _ ended (sub_nonneg.mpr inCell),
    t.cellPhase_step]
  congr 1
  ring

end Nonagon.AHDReverse
