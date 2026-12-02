import Nonagon.AHDHistoryModel

namespace Nonagon.AHDHistory

open DSP.AHD.Playback

noncomputable section

def observationsThrough (phase : ℝ) (records : List (Observation ℝ)) : List (Observation ℝ) :=
  records.filter (fun entry => decide (entry.phase ≤ phase))

theorem observationsThrough_trim {p q : ℝ} (earlier : p ≤ q) (records : List (Observation ℝ)) :
    observationsThrough p (observationsThrough q records) = observationsThrough p records := by
  unfold observationsThrough
  rw [List.filter_filter]
  congr 1
  funext entry
  by_cases h : entry.phase ≤ p
  · simp [h, h.trans earlier]
  · simp [h]

def ObservationsAgreeThrough (phase : ℝ) (records tape : List (Observation ℝ)) : Prop :=
  ∀ p ≤ phase, observationsThrough p records = observationsThrough p tape

theorem ObservationsAgreeThrough.earlier {p q : ℝ} {records tape : List (Observation ℝ)}
    (agrees : ObservationsAgreeThrough q records tape) (earlier : p ≤ q) :
    ObservationsAgreeThrough p records tape := fun r le => agrees r (le.trans earlier)

theorem ObservationsAgreeThrough.trim {phase : ℝ} {records tape : List (Observation ℝ)}
    (agrees : ObservationsAgreeThrough phase records tape) :
    ObservationsAgreeThrough phase (observationsThrough phase records) tape := fun p le =>
  (observationsThrough_trim le records).trans (agrees p le)

def HistoryPrefix (tape : List (Observation ℝ)) (state : State) : Prop :=
  ObservationsAgreeThrough state.phase state.history tape

theorem backward_preserves_prefix (tape : List (Observation ℝ)) (t : SteadyTiming)
    (step : Step) (state : State) (valid : HistoryPrefix tape state) :
    HistoryPrefix tape (backward t step state) := by
  cases step with
  | travel amount =>
    have phaseLe : state.phase + -amount.val ≤ state.phase := by linarith [amount.property]
    exact ObservationsAgreeThrough.earlier valid phaseLe
  | crossing triggered => exact ObservationsAgreeThrough.trim valid

/-- Undo the steps in reverse order. Each envelope law supplies its own
state invariant and single-step inverse. The list argument is shared. -/
theorem rewind_scan_levels {S : Type} (forward backward : S → Step → S) (level : S → ℝ)
    {Ready : S → List Step → Prop} {Final : S → Prop} {Matched : S → S → Prop}
    (forwardReady : ∀ s step rest, Ready s (step :: rest) → Ready (forward s step) rest)
    (finish : ∀ s, Ready s [] → Final s → Matched s s)
    (undo : ∀ s b step rest, Ready s (step :: rest) → Matched (forward s step) b →
      Matched s (backward b step))
    (observe : ∀ {a b}, Matched a b → level a = level b)
    (s : S) (steps : List Step) (ready : Ready s steps) (final : Final (steps.foldl forward s)) :
    let last := steps.foldl forward s
    Matched s (steps.foldr (fun step state => backward state step) last) ∧
      ((steps.reverse.scanl backward last).map level) = ((steps.scanl forward s).map level).reverse := by
  induction steps generalizing s with
  | nil => exact ⟨finish s ready final, rfl⟩
  | cons step rest ih =>
    obtain ⟨matched, levels⟩ := ih (forward s step) (forwardReady s step rest ready) final
    have undone := undo s _ step rest ready matched
    constructor
    · exact undone
    · simp only [List.foldl_cons, List.scanl_cons, List.reverse_cons, List.scanl_append,
        List.map_append, List.map_cons]
      rw [← levels]
      simp [observe undone, List.foldl_reverse]

end
end Nonagon.AHDHistory
