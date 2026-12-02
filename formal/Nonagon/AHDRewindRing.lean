import Nonagon.AHDTracePrefix
import Nonagon.HistoryCapacity
import DSP.AHD.HistoryRefinement

namespace Nonagon.AHDHistory

open DSP.AHD.Playback Nonagon.ClockTopology

noncomputable section

def InWindow (latest : ℝ) (phase : ℝ) : Prop :=
  (latest - 2 < phase ∧ phase ≤ latest) ∧ SupportedPhase phase

def OrderedWindow (latest : ℝ) (records : List (Observation ℝ)) : Prop :=
  records.Pairwise (fun a b => b.phase < a.phase) ∧
    ∀ entry ∈ records, InWindow latest entry.phase

theorem OrderedWindow.room {latest : ℝ} {records : List (Observation ℝ)}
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

theorem OrderedWindow.push {latest : ℝ} {records : List (Observation ℝ)}
    (valid : OrderedWindow latest records) (entry : Observation ℝ)
    (later : ∀ previous ∈ records, previous.phase < entry.phase)
    (inWindow : InWindow latest entry.phase) :
    OrderedWindow latest (entry :: records) := by
  rw [OrderedWindow, List.pairwise_cons]
  exact ⟨⟨later, valid.1⟩, by simpa using ⟨inWindow, valid.2⟩⟩

theorem OrderedWindow.through {latest : ℝ} {records : List (Observation ℝ)}
    (valid : OrderedWindow latest records) (phase : ℝ) :
    OrderedWindow latest (observationsThrough phase records) :=
  ⟨valid.1.filter _, fun entry mem => valid.2 entry (List.mem_filter.mp mem).1⟩

def Extends (tape prior : List (Observation ℝ)) : Prop :=
  ∃ added, tape = added ++ prior ∧
    ∀ entry ∈ added, ∀ old ∈ prior, old.phase < entry.phase

theorem Extends.push {tape prior : List (Observation ℝ)} {entry : Observation ℝ}
    (h : Extends tape (entry :: prior)) (later : ∀ old ∈ prior, old.phase < entry.phase) :
    Extends tape prior := by
  obtain ⟨added, eq, newer⟩ := h
  exact ⟨added ++ [entry], by simpa using eq, fun fresh mem old oldMem => by
    rcases List.mem_append.mp mem with inAdded | atEdge
    · exact newer fresh inAdded old (List.mem_cons_of_mem _ oldMem)
    · exact (List.mem_singleton.mp atEdge) ▸ later old oldMem⟩

theorem Extends.atEdge {tape prior : List (Observation ℝ)} {entry : Observation ℝ}
    (h : Extends tape (entry :: prior)) :
    (tape.filter (fun old => decide (old.phase ≤ entry.phase))).head? = some entry := by
  obtain ⟨added, eq, newer⟩ := h
  rw [eq, List.filter_append]
  have discard : added.filter (fun old => decide (old.phase ≤ entry.phase)) = [] :=
    List.filter_eq_nil_iff.mpr (fun old mem => by simp [(newer old mem entry (by simp)).not_ge])
  simp [discard]

/-- Phase-domain replay using the same ring operations as sampled playback.
Travel and crossings are separate actions at the corresponding phase. -/
structure RingState where
  phase : ℝ
  voice : VoiceState ℝ
  history : History ℝ

def RingState.initial : RingState := ⟨0, VoiceState.initial, History.empty⟩

/-- A fresh forward observation fits when the older records are in the supported window. -/
theorem crossHistory_append_in_window {latest : ℝ} (input : Sample ℝ) (voice : VoiceState ℝ)
    (history : History ℝ) {records : List (Observation ℝ)}
    (view : history.Represents records.reverse) (ordered : OrderedWindow latest records)
    (running : input.transportRunning = true) (forward : input.forwardCrossing = true)
    (noTurn : input.turnaroundPhase = none) (later : ∀ entry ∈ records, entry.phase < input.edgePhase) :
    ((crossHistory input voice).run history).2.Represents
      (observe voice input.settings input.edgePhase :: records).reverse := by
  have fresh := crossHistory_fresh_refines input voice history records.reverse view
    (List.pairwise_reverse.mpr ordered.1) running forward noTurn (by simpa using later)
  simpa only [List.length_reverse, if_neg ordered.room.ne, List.drop_zero, List.reverse_cons] using fresh

/-- The reverse crossing trims the ring and selects the newest surviving record.
The tape is written newest first in the rewind proofs. -/
theorem crossHistory_trim_in_window {latest : ℝ} (input : Sample ℝ) (voice : VoiceState ℝ)
    (history : History ℝ) {records : List (Observation ℝ)}
    (view : history.Represents records.reverse) (ordered : OrderedWindow latest records)
    (running : input.transportRunning = true) (forward : input.forwardCrossing = false)
    (backward : input.backwardCrossing = true) :
    let kept := observationsThrough input.crossingCutoff records
    let result := (crossHistory input voice).run history
    result.2.Represents kept.reverse ∧ OrderedWindow latest kept ∧
      result.1 = if input.reverseTrigger then kept.head?.map Observation.recorded else none := by
  have ⟨kept, selected⟩ := crossHistory_backward_refines input voice history records.reverse view
    (List.pairwise_reverse.mpr ordered.1) running forward backward
  rw [List.filter_reverse] at kept
  rw [List.filter_reverse, List.getLast?_reverse] at selected
  exact ⟨kept, ordered.through input.crossingCutoff, selected⟩

end
end Nonagon.AHDHistory
