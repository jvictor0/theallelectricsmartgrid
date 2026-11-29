import DSP.AHD.HistoryProofs

namespace DSP.AHD.Playback.History

variable {R : Type}

/-- Only the live slots participate in the list view. The oldest record is first. -/
structure Represents (history : History R) (records : List (Observation R)) : Prop where
  length : records.length = history.count.val
  read : ∀ (i : Fin historyCapacity), i.val < history.count.val →
    records[i.val]? = some (history.read i)

theorem empty_represents [Inhabited R] : (empty : History R).Represents [] := by
  exact ⟨rfl, fun _ h => False.elim (by exact Nat.not_lt_zero _ h)⟩

theorem Represents.newest {history : History R} {records : List (Observation R)}
    (view : history.Represents records) :
    history.newestStage = records.getLast?.map Observation.recorded := by
  by_cases present : 0 < history.count.val
  · have live : (history.lastIndex present).val < history.count.val := by
      change history.count.val - 1 < history.count.val
      omega
    rw [newestStage, dif_pos present, List.getLast?_eq_getElem?, view.length]
    exact congrArg (Option.map Observation.recorded) (view.read _ live).symm
  · have nil : records = [] := List.length_eq_zero_iff.mp (by rw [view.length]; omega)
    simp [newestStage, present, nil]

private theorem splitCut [LinearOrder R] (phase : R) (records : List (Observation R))
    (ordered : records.Pairwise (fun a b => a.phase < b.phase)) :
    ∃ kept dropped, records = kept ++ dropped ∧
      (∀ entry ∈ kept, entry.phase ≤ phase) ∧ (∀ entry ∈ dropped, phase < entry.phase) := by
  induction records with
  | nil => exact ⟨[], [], rfl, by simp, by simp⟩
  | cons entry rest ih =>
    obtain ⟨later, orderedRest⟩ := List.pairwise_cons.mp ordered
    by_cases keep : entry.phase ≤ phase
    · obtain ⟨kept, dropped, split, hKept, hDropped⟩ := ih orderedRest
      exact ⟨entry :: kept, dropped, congrArg (entry :: ·) split,
        by simpa [keep] using hKept, hDropped⟩
    · refine ⟨[], entry :: rest, rfl, by simp, ?_⟩
      intro item member
      rcases List.mem_cons.mp member with eq | inRest
      · exact eq ▸ lt_of_not_ge keep
      · exact (lt_of_not_ge keep).trans (later item inRest)

/-- The implementation derives the length of the ordered prefix itself. Its
list view agrees with discarding all strictly later observations at once. -/
theorem Represents.cut [LinearOrder R] {history : History R} {records : List (Observation R)}
    (view : history.Represents records) (ordered : records.Pairwise (fun a b => a.phase < b.phase))
    (phase : R) :
    ∃ count : Fin (historyCapacity + 1), history.IsCut phase count.val ∧
      ({ history with count }).Represents
        (records.filter fun entry => decide (entry.phase ≤ phase)) := by
  obtain ⟨kept, dropped, split, hKept, hDropped⟩ := splitCut phase records ordered
  have prefixLength : kept.length ≤ history.count.val := by
    rw [← view.length, split, List.length_append]
    omega
  let count : Fin (historyCapacity + 1) := ⟨kept.length, prefixLength.trans_lt history.count.isLt⟩
  have cut : history.IsCut phase count.val := by
    refine ⟨prefixLength, fun i live => ?_⟩
    have found := view.read i live
    rw [split] at found
    constructor
    · intro phaseLe
      by_contra outside
      rw [List.getElem?_append_right (Nat.le_of_not_gt outside)] at found
      exact (hDropped _ (List.mem_of_getElem? found)).not_ge phaseLe
    · intro inside
      rw [List.getElem?_append_left inside] at found
      exact hKept _ (List.mem_of_getElem? found)
  refine ⟨count, cut, ?_⟩
  have keepAll : kept.filter (fun entry => decide (entry.phase ≤ phase)) = kept :=
    List.filter_eq_self.mpr (fun entry h => decide_eq_true (hKept entry h))
  have dropAll : dropped.filter (fun entry => decide (entry.phase ≤ phase)) = [] :=
    List.filter_eq_nil_iff.mpr (fun entry h => by simp [(hDropped entry h).not_ge])
  rw [split, List.filter_append, keepAll, dropAll, List.append_nil]
  refine ⟨rfl, fun i live => ?_⟩
  have found := view.read i (live.trans_le prefixLength)
  rwa [split, List.getElem?_append_left live] at found

theorem Represents.trim [LinearOrder R] {history : History R} {records : List (Observation R)}
    (view : history.Represents records) (ordered : records.Pairwise (fun a b => a.phase < b.phase))
    (phase : R) :
    ((History.trim phase).run history).2.Represents
      (records.filter fun entry => decide (entry.phase ≤ phase)) := by
  obtain ⟨count, cut, kept⟩ := view.cut ordered phase
  rw [History.trim_cut _ _ count cut]
  exact kept

/-- During backward travel, intervening cuts discard only records that the
final boundary will already discard. -/
theorem Represents.defer_trim [LinearOrder R] {history : History R} {records : List (Observation R)}
    (view : history.Represents records) (ordered : records.Pairwise (fun a b => a.phase < b.phase))
    (intermediate edge : R) (backward : edge ≤ intermediate) :
    ((History.trim edge).run (((History.trim intermediate).run history).2)).2.Represents
      (records.filter fun entry => decide (entry.phase ≤ edge)) := by
  have eager := (view.trim ordered intermediate).trim (ordered.filter _) edge
  rw [List.filter_filter] at eager
  have predicate :
      (fun entry : Observation R => decide (entry.phase ≤ edge) && decide (entry.phase ≤ intermediate)) =
        (fun entry => decide (entry.phase ≤ edge)) := by
    funext entry
    by_cases remains : entry.phase ≤ edge
    · simp [remains, remains.trans backward]
    · simp [remains]
  rwa [predicate] at eager

private theorem address_last_after_wrap (first : Fin historyCapacity)
    (i : Fin historyCapacity) (last : i.val + 1 = historyCapacity) :
    address (address first 1) i = first := by
  apply Fin.ext
  change ((first.val + 1) % 32541 + i.val) % 32541 = first.val
  rw [Nat.mod_add_mod]
  change i.val + 1 = 32541 at last
  have sum : first.val + 1 + i.val = 32541 + first.val := by omega
  rw [sum, Nat.add_mod_left, Nat.mod_eq_of_lt first.isLt]

theorem Represents.append {history : History R} {records : List (Observation R)}
    (view : history.Represents records) (entry : Observation R) :
    ((History.append entry false).run history).2.Represents
      (records.drop (if records.length = historyCapacity then 1 else 0) ++ [entry]) := by
  by_cases room : history.count.val < historyCapacity
  · have notFull : records.length ≠ historyCapacity := by rw [view.length]; omega
    simp only [notFull, if_false, List.drop_zero]
    constructor
    · rw [appendFresh history entry room]
      simp [view.length]
    · intro i live
      by_cases prior : i.val < history.count.val
      · rw [List.getElem?_append_left (by simpa [view.length] using prior), view.read i prior,
          append_keeps_live history entry room i prior]
      · have last : i.val = history.count.val := by
          rw [appendFresh history entry room] at live
          change i.val < history.count.val + 1 at live
          omega
        rw [List.getElem?_append_right (by rw [last, view.length]), last, view.length, Nat.sub_self]
        rw [appendFresh history entry room]
        have same : i = ⟨history.count.val, room⟩ := Fin.ext last
        subst i
        let target := address history.first ⟨history.count.val, room⟩
        change some entry = some ((history.data.set target.val entry target.isLt)[target.val])
        simp
  · have full : history.count.val = historyCapacity := by
      have := history.count.isLt
      omega
    have lengthFull := view.length.trans full
    simp only [lengthFull, if_true]
    constructor
    · rw [appendFull history entry full]
      simp only [List.length_append, List.length_drop, List.length_singleton, lengthFull]
      rw [full]
      decide
    · intro i live
      by_cases prior : i.val + 1 < historyCapacity
      · have inSuffix : i.val < (records.drop 1).length := by
          rw [List.length_drop, lengthFull]
          omega
        rw [List.getElem?_append_left inSuffix,
          List.getElem?_drop, Nat.add_comm 1,
          view.read ⟨i.val + 1, prior⟩ (by simpa [full]),
          fullAppend_keeps_suffix history entry full i prior]
      · have last : i.val + 1 = historyCapacity := by have := i.isLt; omega
        have atEnd : (records.drop 1).length = i.val := by
          rw [List.length_drop, lengthFull]
          omega
        rw [List.getElem?_append_right atEnd.le, atEnd, Nat.sub_self, appendFull history entry full]
        change some entry = some ((history.data.set history.first.val entry history.first.isLt).get
          (address (address history.first 1) i))
        rw [address_last_after_wrap history.first i last]
        change some entry = some ((history.data.set history.first.val entry history.first.isLt)[history.first.val])
        simp

theorem Represents.replaceNewest {history : History R} {records : List (Observation R)}
    (view : history.Represents records) (entry : Observation R) (present : 0 < history.count.val) :
    ((History.append entry true).run history).2.Represents
      (records.set (records.length - 1) entry) := by
  let last := history.lastIndex present
  let target := address history.first last
  have replaced : ((History.append entry true).run history).2 =
      { history with data := history.data.set target.val entry target.isLt } := by
    simp [History.append, present, DSP.focus]
    rfl
  rw [replaced]
  refine ⟨by simp [view.length], fun i live => ?_⟩
  have lastAt : records.length - 1 = last.val := by rw [view.length]; rfl
  rw [lastAt]
  by_cases same : i = last
  · subst i
    rw [List.getElem?_set_self (by simpa [view.length] using live)]
    change some entry = some ((history.data.set target.val entry target.isLt)[target.val])
    simp
  · rw [List.getElem?_set_ne (fun h => same (Fin.ext h.symm)), view.read i live]
    change some (history.read i) =
      some ((history.data.set target.val entry target.isLt)[(address history.first i).val])
    have different : (address history.first last).val ≠ (address history.first i).val :=
      fun h => same ((address_injective history.first (Fin.ext h)).symm)
    rw [Vector.getElem_set_ne _ _ different]
    rfl

end DSP.AHD.Playback.History

namespace DSP.AHD.Playback

variable {R : Type} [LinearOrder R] [OfNat R 0] [Mul R] [Sub R]

/-- Both reverse directions use the ordered tape after the same cutoff. A
matched trigger selects its newest surviving record. -/
theorem crossHistory_backward_refines (i : Sample R) (voice : VoiceState R)
    (history : History R) (records : List (Observation R)) (view : history.Represents records)
    (ordered : records.Pairwise (fun a b => a.phase < b.phase))
    (running : i.transportRunning = true) (forward : i.forwardCrossing = false)
    (backward : i.backwardCrossing = true) :
    let kept := records.filter fun entry => decide (entry.phase ≤ i.crossingCutoff)
    let result := (crossHistory i voice).run history
    result.2.Represents kept ∧
      result.1 = if i.reverseTrigger then kept.getLast?.map Observation.recorded else none := by
  have trimmed := view.trim ordered i.crossingCutoff
  cases trigger : i.reverseTrigger <;>
    simp only [crossHistory, running, forward, backward, trigger, Bool.not_true, Bool.false_eq_true,
      Bool.false_or, ↓reduceIte, bind, StateT.bind, StateT.run, get, pure, StateT.pure]
  · exact ⟨trimmed, rfl⟩
  · exact ⟨trimmed, trimmed.newest⟩

/-- For a strictly later forward edge there is no replacement, even if the
full ring needs to evict its oldest observation. -/
theorem crossHistory_fresh_refines (i : Sample R) (voice : VoiceState R)
    (history : History R) (records : List (Observation R)) (view : history.Represents records)
    (ordered : records.Pairwise (fun a b => a.phase < b.phase))
    (running : i.transportRunning = true) (forward : i.forwardCrossing = true)
    (noTurn : i.turnaroundPhase = none) (later : ∀ entry ∈ records, entry.phase < i.edgePhase) :
    ((crossHistory i voice).run history).2.Represents
      (records.drop (if records.length = historyCapacity then 1 else 0) ++
        [observe voice i.settings i.edgePhase]) := by
  have cutoff : i.crossingCutoff = i.edgePhase := by simp [Sample.crossingCutoff, noTurn]
  let trimmed := ((History.trim i.crossingCutoff).run history).2
  have agrees : trimmed.Represents records := by
    have cut := view.trim ordered i.crossingCutoff
    rw [cutoff, List.filter_eq_self.mpr (fun entry member =>
      decide_eq_true (later entry member).le)] at cut
    simpa only [trimmed, cutoff] using cut
  have fresh : (if present : 0 < trimmed.count.val then
      AHD.atMost i.edgePhase (trimmed.read (trimmed.lastIndex present)).phase else false) = false := by
    by_cases present : 0 < trimmed.count.val
    · have live : (trimmed.lastIndex present).val < trimmed.count.val := by
        change trimmed.count.val - 1 < trimmed.count.val
        omega
      have old := later _ (List.mem_of_getElem? (agrees.read _ live))
      simp [present, AHD.atMost, old.not_ge]
    · simp [present]
  simp only [crossHistory, running, forward, Bool.not_true, Bool.false_eq_true, Bool.true_or,
    ↓reduceIte, bind, StateT.bind, StateT.run, get, pure, StateT.pure]
  change (((History.append (observe voice i.settings i.edgePhase)
    (if present : 0 < trimmed.count.val then
      AHD.atMost i.edgePhase (trimmed.read (trimmed.lastIndex present)).phase else false)).run
    trimmed).2).Represents _
  rw [fresh]
  exact agrees.append _

end DSP.AHD.Playback
