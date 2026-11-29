import Nonagon.AHDHistoryModel

namespace Nonagon.AHDHistory

open DSP.AHD.Playback

noncomputable section

def HistoryPrefix (tape : List (Observation ℝ)) (state : State) : Prop :=
  ∀ p ≤ state.phase,
    state.history.filter (fun entry => decide (entry.phase ≤ p)) =
      tape.filter (fun entry => decide (entry.phase ≤ p))

theorem backward_preserves_prefix (tape : List (Observation ℝ)) (t : SteadyTiming)
    (step : Step) (state : State) (valid : HistoryPrefix tape state) :
    HistoryPrefix tape (backward t step state) := by
  cases step with
  | travel amount =>
    intro p le
    have phaseLe : state.phase + -amount.val ≤ state.phase := by linarith [amount.property]
    exact valid p (le.trans phaseLe)
  | crossing triggered =>
    intro p le
    change p ≤ state.phase at le
    change ((crossedHistory state).filter fun entry => decide (entry.phase ≤ p)) = _
    rw [crossedHistory, turnaround, List.filter_filter, ← valid p le]
    congr 1
    funext entry
    by_cases h : entry.phase ≤ p
    · simp [h, h.trans le]
    · simp [h]

end
end Nonagon.AHDHistory
