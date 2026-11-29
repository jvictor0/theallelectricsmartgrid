import Nonagon.AHDSteadyRewind
import Nonagon.HistoryCapacity
import DSP.AHD.HistoryRefinement

namespace Nonagon.AHDHistory

open DSP.AHD.Playback Nonagon.ClockTopology

noncomputable section

private def InWindow (latest : ℝ) (phase : ℝ) : Prop :=
  (latest - 2 < phase ∧ phase ≤ latest) ∧ SupportedPhase phase

private def OrderedWindow (latest : ℝ) (records : List (Observation ℝ)) : Prop :=
  records.Pairwise (fun a b => b.phase < a.phase) ∧
    ∀ entry ∈ records, InWindow latest entry.phase

private theorem OrderedWindow.room {latest : ℝ} {records : List (Observation ℝ)}
    (valid : OrderedWindow latest records) : records.length < historyCapacity := by
  classical
  let phases := records.map Observation.phase
  have unique : phases.Nodup := by
    rw [List.nodup_iff_pairwise_ne, List.pairwise_map]
    exact valid.1.imp (fun h => ne_of_gt h)
  have attrs (phase : ℝ) (mem : phase ∈ phases.toFinset) : InWindow latest phase := by
    obtain ⟨entry, member, eq⟩ := List.mem_map.mp (List.mem_toFinset.mp mem)
    exact eq ▸ valid.2 entry member
  have size := twoCycleHistory_room latest phases.toFinset
    (fun p mem => (attrs p mem).1) (fun p mem => (attrs p mem).2)
  rw [List.toFinset_card_of_nodup unique, List.length_map] at size
  omega

private theorem recent_prefix (latest : ℝ) (records : List (Observation ℝ))
    (ordered : records.Pairwise (fun a b => b.phase < a.phase)) :
    (records.takeWhile fun entry => decide (latest - 2 < entry.phase)) =
      (records.filter fun entry => decide (latest - 2 < entry.phase)) := by
  induction records with
  | nil => rfl
  | cons entry rest ih =>
    obtain ⟨earlier, sorted⟩ := List.pairwise_cons.mp ordered
    by_cases recent : latest - 2 < entry.phase
    · simp [recent, ih sorted]
    · have older : rest.filter (fun o => decide (latest - 2 < o.phase)) = [] :=
        List.filter_eq_nil_iff.mpr (fun o mem => by
          simp [(earlier o mem).le.trans (le_of_not_gt recent)])
      simp [recent, older]

/-- Even after older observations have been evicted, the newest-capacity
suffix in chronological order (a prefix here) has every record in two
global cycles and the nearest record at or before the start of that window. -/
theorem ringCapacity_retains_window (latest : ℝ) (records : List (Observation ℝ))
    (ordered : records.Pairwise (fun a b => b.phase < a.phase))
    (supported : ∀ entry ∈ records, entry.phase ≤ latest ∧ SupportedPhase entry.phase) :
    let recent := records.takeWhile fun entry => decide (latest - 2 < entry.phase)
    let older := records.dropWhile fun entry => decide (latest - 2 < entry.phase)
    ((records.take historyCapacity).take (recent.length + 1)) = recent ++ older.take 1 := by
  let near := fun entry : Observation ℝ => decide (latest - 2 < entry.phase)
  let recent := records.takeWhile near
  let older := records.dropWhile near
  have split : recent ++ older = records := List.takeWhile_append_dropWhile
  have orderRecent : OrderedWindow latest recent := by
    rw [show recent = records.filter near from recent_prefix latest records ordered]
    refine ⟨ordered.filter _, ?_⟩
    intro entry member
    obtain ⟨existed, nearEntry⟩ := List.mem_filter.mp member
    exact ⟨⟨of_decide_eq_true nearEntry, (supported entry existed).1⟩, (supported entry existed).2⟩
  have room : recent.length + 1 ≤ historyCapacity := orderRecent.room
  change ((records.take historyCapacity).take (recent.length + 1)) = recent ++ older.take 1
  rw [List.take_take, Nat.min_eq_left room, ← split, List.take_append, Nat.add_sub_cancel_left]
  rw [List.take_of_length_le (Nat.le_succ _)]

/-- Regular steady replay uses one observation for each visited forward
boundary. Each observed edge belongs to the supported two-cycle window. -/
inductive CoveredTrace (t : SteadyTiming) (latest : ℝ) : State → List Step → Prop
  | done (state) : CoveredTrace t latest state []
  | travel (state) (amount : {value : ℝ // 0 ≤ value}) (rest) :
      CoveredTrace t latest (forward t (.travel amount) state) rest →
      CoveredTrace t latest state (.travel amount :: rest)
  | crossing (state) (triggered) (rest) :
      (∀ entry ∈ state.history, entry.phase < state.phase) →
      InWindow latest state.phase →
      CoveredTrace t latest (forward t (.crossing triggered) state) rest →
      CoveredTrace t latest state (.crossing triggered :: rest)

private theorem forward_records (t : SteadyTiming) (latest : ℝ) (state : State) (triggered : Bool)
    (valid : OrderedWindow latest state.history)
    (later : ∀ entry ∈ state.history, entry.phase < state.phase) :
    (forward t (.crossing triggered) state).history =
      observe state.voice t.settings state.phase :: state.history := by
  simp only [forward, crossedHistory, turnaround]
  rw [List.filter_eq_self.mpr (fun entry h => decide_eq_true (later entry h).le)]
  rw [List.filter_eq_self.mpr (fun entry h => decide_eq_true (later entry h))]
  have fits : (observe state.voice t.settings state.phase :: state.history).length ≤
      historyCapacity := by simpa using valid.room
  exact List.take_of_length_le fits

private def Extends (tape prior : List (Observation ℝ)) : Prop :=
  ∃ added, tape = added ++ prior ∧
    ∀ entry ∈ added, ∀ old ∈ prior, old.phase < entry.phase

private theorem Extends.push {tape prior : List (Observation ℝ)} {entry : Observation ℝ}
    (h : Extends tape (entry :: prior)) (later : ∀ old ∈ prior, old.phase < entry.phase) :
    Extends tape prior := by
  obtain ⟨added, eq, newer⟩ := h
  exact ⟨added ++ [entry], by simpa using eq, fun fresh mem old oldMem => by
    rcases List.mem_append.mp mem with inAdded | atEdge
    · exact newer fresh inAdded old (List.mem_cons_of_mem _ oldMem)
    · exact (List.mem_singleton.mp atEdge) ▸ later old oldMem⟩

private theorem Extends.atEdge {tape prior : List (Observation ℝ)} {entry : Observation ℝ}
    (h : Extends tape (entry :: prior)) :
    (tape.filter (fun old => decide (old.phase ≤ entry.phase))).head? = some entry := by
  obtain ⟨added, eq, newer⟩ := h
  rw [eq, List.filter_append]
  have discard : added.filter (fun old => decide (old.phase ≤ entry.phase)) = [] :=
    List.filter_eq_nil_iff.mpr (fun old mem => by simp [(newer old mem entry (by simp)).not_ge])
  simp [discard]

/-- The forward replay supplies its own tape. Coverage and distinct ordered
edges imply that every recorded observation is still available on rewind. -/
private theorem retained_of_covered (t : SteadyTiming) (latest : ℝ) (state : State)
    (steps : List Step) (covered : CoveredTrace t latest state steps)
    (valid : OrderedWindow latest state.history) :
    let last := steps.foldl (fun state step => forward t step state) state
    Extends last.history state.history ∧ Retained t last.history state steps := by
  induction covered with
  | done state =>
    exact ⟨⟨[], rfl, by simp⟩, fun _ _ => rfl⟩
  | travel state amount rest _ ih =>
    exact ih valid
  | crossing state triggered rest later inWindow _ ih =>
    let entry := observe state.voice t.settings state.phase
    have records : (forward t (.crossing triggered) state).history = entry :: state.history :=
      forward_records t latest state triggered valid later
    have next : OrderedWindow latest (forward t (.crossing triggered) state).history := by
      rw [records, OrderedWindow, List.pairwise_cons]
      exact ⟨⟨later, valid.1⟩, by simpa using ⟨inWindow, valid.2⟩⟩
    obtain ⟨extension, retained⟩ := ih next
    rw [records] at extension
    exact ⟨extension.push later, fun _ => extension.atEdge, retained⟩

/-- On a matched, steady trace in the clock's supported window, rewind
replays the level at each position. The theorem constructs the retained
tape from the forward trace instead of requiring a trigger lookup premise. -/
theorem rewind_covered_from_start (t : SteadyTiming) (latest : ℝ)
    (hold : 0 ≤ t.settings.holdLoops) (width : 0 ≤ t.holdFactor)
    (steps : List Step) (covered : CoveredTrace t latest initial steps) :
    let last := steps.foldl (fun state step => forward t step state) initial
    let levels := (steps.scanl (fun state step => forward t step state) initial).map (·.voice.core.rawOutput)
    let rewoundLevels := (steps.reverse.scanl (fun state step => backward t step state) last).map
      (·.voice.core.rawOutput)
    rewoundLevels = levels.reverse := by
  exact rewind_from_start t _ hold width steps
    (retained_of_covered t latest initial steps covered (by simp [OrderedWindow, initial])).2

/-- Phase-domain replay using the same ring operations as sampled playback.
Travel and crossings are separate actions at the corresponding phase. -/
structure RingState where
  phase : ℝ
  voice : VoiceState ℝ
  history : History ℝ

def RingState.initial : RingState := ⟨0, VoiceState.initial, History.empty⟩

def RingState.move (t : SteadyTiming) (delta : ℝ) (state : RingState) : RingState :=
  let moved := AHDHistory.move t delta ⟨state.phase, state.voice, []⟩
  { state with phase := moved.phase, voice := moved.voice }

def RingState.forward (t : SteadyTiming) (step : Step) (state : RingState) : RingState :=
  match step with
  | .travel amount => state.move t amount.val
  | .crossing triggered =>
    let input := sample t state.phase 0 0 true false triggered false false
    let result := (crossHistory input state.voice).run state.history
    let voice := if triggered then ((start id input).run state.voice).2 else state.voice
    { state with voice, history := result.2 }

def RingState.backward (t : SteadyTiming) (step : Step) (state : RingState) : RingState :=
  match step with
  | .travel amount => state.move t (-amount.val)
  | .crossing triggered =>
    let input := sample t state.phase 0 0 false true false triggered false
    let result := (crossHistory input state.voice).run state.history
    let voice := match result.1 with
      | none => state.voice
      | some entry => restore t.settings entry state.phase state.voice
    { state with voice, history := result.2 }

private def RingState.Agrees (ring : RingState) (state : State) : Prop :=
  ring.phase = state.phase ∧ ring.voice = state.voice ∧ ring.history.Represents state.history.reverse

private theorem OrderedWindow.push {latest : ℝ} {records : List (Observation ℝ)}
    (valid : OrderedWindow latest records) (entry : Observation ℝ)
    (later : ∀ previous ∈ records, previous.phase < entry.phase)
    (inWindow : InWindow latest entry.phase) :
    OrderedWindow latest (entry :: records) := by
  rw [OrderedWindow, List.pairwise_cons]
  exact ⟨⟨later, valid.1⟩, by simpa using ⟨inWindow, valid.2⟩⟩

private theorem forward_ring (t : SteadyTiming) (latest : ℝ) (state : State)
    (steps : List Step) (covered : CoveredTrace t latest state steps)
    (valid : OrderedWindow latest state.history) (ring : RingState) (agrees : ring.Agrees state) :
    let last := steps.foldl (fun state step => forward t step state) state
    let ringLast := steps.foldl (fun state step => state.forward t step) ring
    ringLast.Agrees last ∧ OrderedWindow latest last.history := by
  induction covered generalizing ring with
  | done => exact ⟨agrees, valid⟩
  | travel state amount rest _ ih =>
    exact ih valid (ring.forward t (.travel amount))
      ⟨by simp [RingState.forward, RingState.move, move, forward, agrees.1],
        by simp [RingState.forward, RingState.move, move, forward, agrees.1, agrees.2.1], agrees.2.2⟩
  | crossing state triggered rest later inWindow _ ih =>
    let entry := observe state.voice t.settings state.phase
    have records : (forward t (.crossing triggered) state).history = entry :: state.history :=
      forward_records t latest state triggered valid later
    have next := valid.push entry later inWindow
    have ordered : state.history.reverse.Pairwise (fun a b => a.phase < b.phase) :=
      List.pairwise_reverse.mpr valid.1
    have newRing := crossHistory_fresh_refines
      (sample t ring.phase 0 0 true false triggered false false) ring.voice
      ring.history state.history.reverse agrees.2.2 ordered rfl rfl rfl
      (by simpa [sample, agrees.1] using later)
    have notFull : state.history.length ≠ historyCapacity := valid.room.ne
    have newView : (ring.forward t (.crossing triggered)).history.Represents
        ((forward t (.crossing triggered) state).history.reverse) := by
      rw [records]
      simpa [RingState.forward, List.length_reverse, notFull, sample, agrees.1, agrees.2.1, entry]
        using newRing
    refine ih (records ▸ next) (ring.forward t (.crossing triggered)) ⟨agrees.1, ?_, newView⟩
    simp [RingState.forward, forward, agrees.1, agrees.2.1]

private theorem backward_ring (t : SteadyTiming) (latest : ℝ) (step : Step) (state : State)
    (valid : OrderedWindow latest state.history) (ring : RingState) (agrees : ring.Agrees state) :
    (ring.backward t step).Agrees (backward t step state) ∧
      OrderedWindow latest (backward t step state).history := by
  cases step with
  | travel amount =>
    exact ⟨⟨by simp [RingState.backward, RingState.move, move, backward, agrees.1],
        by simp [RingState.backward, RingState.move, move, backward, agrees.1, agrees.2.1],
        agrees.2.2⟩, valid⟩
  | crossing triggered =>
    let input := sample t ring.phase 0 0 false true false triggered false
    have ordered : state.history.reverse.Pairwise (fun a b => a.phase < b.phase) :=
      List.pairwise_reverse.mpr valid.1
    have ⟨kept, selected⟩ := crossHistory_backward_refines input ring.voice ring.history
      state.history.reverse agrees.2.2 ordered rfl rfl rfl
    have cutoff : input.crossingCutoff = state.phase := agrees.1
    change ((crossHistory input ring.voice).run ring.history).2.Represents _ at kept
    rw [cutoff, List.filter_reverse] at kept selected
    have filtered : OrderedWindow latest (crossedHistory state) :=
      ⟨valid.1.filter _, fun entry mem => valid.2 entry (List.mem_filter.mp mem).1⟩
    refine ⟨⟨agrees.1, ?_, kept⟩, filtered⟩
    change (match ((crossHistory input ring.voice).run ring.history).1 with
      | none => ring.voice
      | some record => restore t.settings record ring.phase ring.voice) = _
    rw [selected, List.getLast?_reverse, agrees.1, agrees.2.1]
    change (match (if triggered then (crossedHistory state).head?.map Observation.recorded else none) with
      | none => state.voice
      | some record => restore t.settings record state.phase state.voice) = _
    cases triggered <;> cases h : crossedHistory state <;> simp [backward, h]

private theorem backward_ring_levels (t : SteadyTiming) (latest : ℝ) (steps : List Step)
    (state : State) (valid : OrderedWindow latest state.history) (ring : RingState)
    (agrees : ring.Agrees state) :
    (steps.scanl (fun state step => state.backward t step) ring).map (·.voice.core.rawOutput) =
      (steps.scanl (fun state step => backward t step state) state).map (·.voice.core.rawOutput) := by
  induction steps generalizing state ring with
  | nil => simp [agrees.2.1]
  | cons step rest ih =>
    obtain ⟨next, ordered⟩ := backward_ring t latest step state valid ring agrees
    simp [List.scanl_cons, agrees.2.1, ih _ ordered _ next]

/-- The ring records the forward trace and selects its rewind observations
itself. The covered steady trace has equal levels at all matched phases. -/
theorem ring_rewinds_covered_levels (t : SteadyTiming) (latest : ℝ)
    (hold : 0 ≤ t.settings.holdLoops) (width : 0 ≤ t.holdFactor)
    (steps : List Step) (covered : CoveredTrace t latest initial steps) :
    let ring := steps.foldl (fun state step => state.forward t step) RingState.initial
    let levels := (steps.scanl (fun state step => forward t step state) initial).map (·.voice.core.rawOutput)
    let rewound := (steps.reverse.scanl (fun state step => state.backward t step) ring).map
      (·.voice.core.rawOutput)
    rewound = levels.reverse := by
  have ⟨agrees, ordered⟩ := forward_ring t latest initial steps covered
    (by simp [OrderedWindow, initial]) RingState.initial ⟨rfl, rfl, History.empty_represents⟩
  exact (backward_ring_levels t latest steps.reverse _ ordered _ agrees).trans
    (rewind_covered_from_start t latest hold width steps covered)

end
end Nonagon.AHDHistory
