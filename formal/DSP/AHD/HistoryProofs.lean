import DSP.AHD.Playback
import Mathlib.Data.List.Basic
import Mathlib.Algebra.Order.Ring.Defs
import Mathlib.Tactic.Linarith

namespace DSP.AHD.Playback.History

open DSP.Codegen

variable {R : Type}

/-- The independent ordered-list cutoff: precisely the live prefix survives. -/
def IsCut [LE R] (history : History R) (phase : R) (count : Nat) : Prop :=
  count ≤ history.count.val ∧
    ∀ i : Fin historyCapacity, i.val < history.count.val →
      ((history.read i).phase ≤ phase ↔ i.val < count)

private def gap (range : Search) : Nat := range.upper.val - range.lower.val

private def result (step : ForInStep Search) : Search :=
  match step with
  | .done range | .yield range => range

private theorem narrow_spec [LE R] [DecidableLE R] (history : History R) (phase : R)
    (count : Nat) (cut : history.IsCut phase count) (range : Search)
    (lower : range.lower.val ≤ count) (upper : count ≤ range.upper.val)
    (live : range.upper.val ≤ history.count.val) :
    let step := narrow history phase range
    let next := result step
    next.lower.val ≤ count ∧ count ≤ next.upper.val ∧
      next.upper.val ≤ history.count.val ∧ 2 * gap next ≤ gap range ∧
      (∀ r, step = .done r → gap r = 0) := by
  by_cases room : range.lower.val < range.upper.val
  · let mid := range.lower.val + (range.upper.val - range.lower.val) / 2
    have low : range.lower.val ≤ mid := by unfold mid; omega
    have high : mid < range.upper.val := by unfold mid; omega
    let slot : Fin historyCapacity := ⟨mid, by have := range.upper.isLt; omega⟩
    have liveSlot : slot.val < history.count.val := Nat.lt_of_lt_of_le high live
    have agrees : (history.read slot).phase ≤ phase ↔ mid < count := cut.2 slot liveSlot
    by_cases keep : (history.read slot).phase ≤ phase
    · have keepCount := agrees.mp keep
      have stepEq : narrow history phase range =
          .yield ⟨⟨mid + 1, by have := range.upper.isLt; omega⟩, range.upper⟩ := by
        simp only [narrow, room, dite_true]
        change (if (history.read slot).phase ≤ phase then _ else _) = _
        rw [if_pos keep]
        rfl
      rw [stepEq]
      refine ⟨by change mid + 1 ≤ count; omega, upper, live, ?_, by simp⟩
      change 2 * (range.upper.val - (mid + 1)) ≤ range.upper.val - range.lower.val
      unfold mid
      omega
    · have discard := fun h => keep (agrees.mpr h)
      have stepEq : narrow history phase range =
          .yield ⟨range.lower, ⟨mid, by have := range.upper.isLt; omega⟩⟩ := by
        simp only [narrow, room, dite_true]
        change (if (history.read slot).phase ≤ phase then _ else _) = _
        rw [if_neg keep]
        rfl
      rw [stepEq]
      refine ⟨lower, by change count ≤ mid; change ¬mid < count at discard; omega,
        Nat.le_trans high.le live, ?_, by simp⟩
      change 2 * (mid - range.lower.val) ≤ range.upper.val - range.lower.val
      unfold mid
      omega
  · have eq : gap range = 0 := by unfold gap; omega
    have stepEq : narrow history phase range = .done range := by simp [narrow, room]
    rw [stepEq]
    simp [result, eq, lower, upper, live]

/-- The generated bounded search returns exactly the cutoff of the ordered
history. Its bound is independent of the number of entries discarded. -/
theorem cutCount_spec [LE R] [DecidableLE R] (history : History R) (phase : R)
    (count : Nat) (cut : history.IsCut phase count) :
    (history.cutCount phase).val = count := by
  have go (fuel : Nat) (range : Search) (lower : range.lower.val ≤ count)
      (upper : count ≤ range.upper.val) (live : range.upper.val ≤ history.count.val) :
      let final := DSP.foldUntil fuel (narrow history phase) range
      final.lower.val ≤ count ∧ count ≤ final.upper.val ∧
        2 ^ fuel * gap final ≤ gap range := by
    induction fuel generalizing range with
    | zero => simp [DSP.foldUntil, lower, upper]
    | succ fuel ih =>
      have spec := narrow_spec history phase count cut range lower upper live
      cases step : narrow history phase range with
      | done final =>
        rw [step] at spec
        have exactGap := spec.2.2.2.2 final rfl
        rw [DSP.foldUntil, step]
        exact ⟨spec.1, spec.2.1, by simp [exactGap]⟩
      | yield next =>
        rw [step] at spec
        have found := ih next spec.1 spec.2.1 spec.2.2.1
        rw [DSP.foldUntil, step]
        refine ⟨found.1, found.2.1, ?_⟩
        rw [pow_succ, Nat.mul_assoc, Nat.mul_left_comm]
        exact Nat.le_trans (Nat.mul_le_mul_left 2 found.2.2) spec.2.2.2.1
  let start : Search := ⟨0, history.count⟩
  let final := DSP.foldUntil 16 (narrow history phase) start
  have h := go 16 start (Nat.zero_le _) cut.1 (Nat.le_refl _)
  have limit : gap start ≤ historyCapacity := by
    have := history.count.isLt
    change history.count.val - 0 ≤ historyCapacity
    omega
  have atZero : gap final = 0 := by
    have bounded : 65536 * gap final ≤ historyCapacity := Nat.le_trans h.2.2 limit
    unfold historyCapacity at bounded
    omega
  change final.lower.val = count
  unfold gap at atZero
  have lo : final.lower.val ≤ count := h.1
  have hi : count ≤ final.upper.val := h.2.1
  omega

theorem address_injective (first : Fin historyCapacity) :
    Function.Injective (address first) := by
  intro i j same
  have phase := congrArg Fin.val same
  change (first.val + i.val) % 32541 = (first.val + j.val) % 32541 at phase
  have hi : i.val < 32541 := i.isLt
  have hj : j.val < 32541 := j.isLt
  have hf : first.val < 32541 := first.isLt
  apply Fin.ext
  omega

/-- Advancing the oldest slot reindexes every surviving record after a wrap. -/
theorem address_advance (first slot : Fin historyCapacity) (room : slot.val + 1 < historyCapacity) :
    address (address first 1) slot = address first ⟨slot.val + 1, room⟩ := by
  apply Fin.ext
  change ((first.val + 1) % 32541 + slot.val) % 32541 =
    (first.val + (slot.val + 1)) % 32541
  rw [Nat.mod_add_mod]
  congr 1
  omega

theorem trim_cut [LE R] [DecidableLE R] (history : History R) (phase : R)
    (count : Fin (historyCapacity + 1)) (cut : history.IsCut phase count.val) :
    ((trim phase).run history).2 = { history with count } := by
  have bound := cut.1
  by_cases present : 0 < history.count.val
  · let last := history.lastIndex present
    by_cases keeps : (history.read last).phase ≤ phase
    · have h := (cut.2 last (by change history.count.val - 1 < _; omega)).mp keeps
      have equal : history.count = count := by
        apply Fin.ext
        change history.count.val - 1 < count.val at h
        omega
      have keepsLast : (history.read (history.lastIndex present)).phase ≤ phase := keeps
      simp [trim, present, keepsLast]
      cases equal
      rfl
    · have equal : history.cutCount phase = count := Fin.ext (cutCount_spec history phase _ cut)
      change ((if h : 0 < history.count.val then
        if (history.read (history.lastIndex h)).phase ≤ phase then pure ()
        else (modify (fun state => { state with count := history.cutCount phase }) : StateM (History R) Unit)
        else pure ()).run history).2 = _
      rw [dif_pos present]
      change ((if (history.read last).phase ≤ phase then pure () else
        (modify (fun state => { state with count := history.cutCount phase }) : StateM (History R) Unit)).run history).2 = _
      rw [if_neg keeps, equal]
      rfl
  · have equal : history.count = count := Fin.ext (by omega)
    simp [trim, present]
    cases equal
    rfl

theorem appendFresh (history : History R) (entry : Observation R)
    (room : history.count.val < historyCapacity) :
    ((append entry false).run history).2 =
      { history with
        data := history.data.set (address history.first ⟨history.count.val, room⟩).val entry
          (address history.first ⟨history.count.val, room⟩).isLt
        count := ⟨history.count.val + 1, by omega⟩ } := by
  simp [append, room, Nat.ne_of_lt room, DSP.focus]
  rfl

/-- A fresh append changes only the slot following the live prefix. -/
theorem append_keeps_live (history : History R) (entry : Observation R)
    (room : history.count.val < historyCapacity) (index : Fin historyCapacity)
    (live : index.val < history.count.val) :
    (((append entry false).run history).2).read index = history.read index := by
  rw [appendFresh history entry room]
  have different : address history.first index ≠ address history.first ⟨history.count.val, room⟩ := by
    intro equal
    have ident := congrArg Fin.val (address_injective history.first equal)
    exact Nat.ne_of_lt live ident
  have slots : (address history.first index).val ≠
      (address history.first ⟨history.count.val, room⟩).val := fun e => different (Fin.ext e)
  exact Vector.getElem_set_ne (address history.first ⟨history.count.val, room⟩).isLt
    (address history.first index).isLt (Ne.symm slots)

theorem appendFull (history : History R) (entry : Observation R)
    (full : history.count.val = historyCapacity) :
    ((append entry false).run history).2 =
      { history with
        data := history.data.set history.first.val entry history.first.isLt
        first := address history.first 1 } := by
  simp [append, full, DSP.focus]
  rfl

/-- At capacity a push evicts the oldest observation and keeps the live suffix. -/
theorem fullAppend_keeps_suffix (history : History R) (entry : Observation R)
    (full : history.count.val = historyCapacity) (slot : Fin historyCapacity)
    (room : slot.val + 1 < historyCapacity) :
    (((append entry false).run history).2).read slot = history.read ⟨slot.val + 1, room⟩ := by
  rw [appendFull history entry full]
  change (history.data.set history.first.val entry history.first.isLt).get
    (address (address history.first 1) slot) = _
  rw [address_advance history.first slot room]
  let index : Fin historyCapacity := ⟨slot.val + 1, room⟩
  have zero : address history.first 0 = history.first := by
    apply Fin.ext
    change (history.first.val + 0) % historyCapacity = history.first.val
    rw [Nat.add_zero, Nat.mod_eq_of_lt history.first.isLt]
  have distinct : history.first.val ≠ (address history.first index).val := by
    intro equal
    have slots := address_injective history.first (zero.trans (Fin.ext equal))
    have values : 0 = slot.val + 1 := congrArg Fin.val slots
    omega
  exact Vector.getElem_set_ne history.first.isLt (address history.first index).isLt distinct

end DSP.AHD.Playback.History

namespace DSP.AHD.Playback

/-- A turnaround and a crossing on the same sample need only one ring cut. -/
theorem turnaround_cutoff_filter {R : Type} [LinearOrder R] (history : List (Observation R))
    (sample : Sample R) (phase : R) (turn : sample.turnaroundPhase = some phase) :
    history.filter (fun e => decide (e.phase ≤ sample.crossingCutoff)) =
      (history.filter (fun e => decide (e.phase ≤ phase))).filter
        (fun e => decide (e.phase ≤ sample.edgePhase)) := by
  have cutoff : sample.crossingCutoff = min phase sample.edgePhase := by
    by_cases h : phase < sample.edgePhase
    · simp [Sample.crossingCutoff, turn, h, min_eq_left h.le]
    · simp [Sample.crossingCutoff, turn, h, min_eq_right (le_of_not_gt h)]
  rw [cutoff]
  simp [Bool.and_comm]

theorem crossHistory_noBoundary {R : Type}
    [OfNat R 0] [Mul R] [Sub R] [LE R] [LT R] [DecidableLE R] [DecidableLT R]
    (sample : Sample R) (voice : VoiceState R) (history : History R)
    (running : sample.transportRunning = true)
    (forward : sample.forwardCrossing = false) (backward : sample.backwardCrossing = false)
    (noTurn : sample.turnaroundPhase = none) :
    (crossHistory sample voice).run history = (none, history) := by
  simp [crossHistory, running, forward, backward, noTurn]
  rfl

/-- A turn without a crossing trims the history and leaves trigger selection alone. -/
theorem turnaround_reads_cut {R : Type}
    [OfNat R 0] [Mul R] [Sub R] [LE R] [LT R] [DecidableLE R] [DecidableLT R]
    (sample : Sample R) (voice : VoiceState R) (history : History R)
    (count : Fin (historyCapacity + 1)) (phase : R)
    (running : sample.transportRunning = true)
    (forward : sample.forwardCrossing = false) (backward : sample.backwardCrossing = false)
    (turn : sample.turnaroundPhase = some phase) (cut : history.IsCut phase count.val) :
    (crossHistory sample voice).run history = (none, { history with count }) := by
  simp [crossHistory, running, forward, backward, turn]
  exact congrArg (fun trimmed : History R => (none, trimmed)) (History.trim_cut history _ count cut)

/-- A reverse trigger reads the last observation of the same prefix an eager
phase-ordered list would retain. The predecessor stays available until its
phase is crossed. -/
theorem reverseCrossing_reads_cut {R : Type}
    [OfNat R 0] [Mul R] [Sub R] [LE R] [LT R] [DecidableLE R] [DecidableLT R]
    (sample : Sample R) (voice : VoiceState R) (history : History R) (count : Fin (historyCapacity + 1))
    (running : sample.transportRunning = true)
    (forward : sample.forwardCrossing = false) (backward : sample.backwardCrossing = true)
    (trigger : sample.reverseTrigger = true)
    (cut : history.IsCut sample.crossingCutoff count.val) :
    let trimmed := { history with count }
    (crossHistory sample voice).run history = (trimmed.newestStage, trimmed) := by
  simp [crossHistory, running, forward, backward, trigger]
  exact congrArg (fun trimmed : History R => (trimmed.newestStage, trimmed))
    (History.trim_cut history _ count cut)

end DSP.AHD.Playback
