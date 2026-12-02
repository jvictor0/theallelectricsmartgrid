import AHDModel.Analog
import DSP.AHD.AnalogFeedback

namespace DSP.AHD.Analog

noncomputable section

/-- Given the current level inside attack, signed phase travel determines
the next level by inverting the same reciprocal-rate integral. -/
theorem Feedback.attack_signed_travel (f : Feedback) (initial p q : ℝ)
    (level : 0 ≤ initial) (pIn : 0 ≤ p ∧ p ≤ f.attackEnd initial)
    (qIn : 0 ≤ q ∧ q ≤ f.attackEnd initial) :
    f.attack.clock.symm (f.attack.clock (f.level initial p) + (q - p)) =
      f.level initial q := by
  rw [f.level_attack initial p level pIn.1 pIn.2, f.level_attack initial q level qIn.1 qIn.2]
  apply f.attack.clock.injective
  simp only [Feedback.rise, OrderIso.apply_symm_apply]
  ring

/-- During decay, signed phase travel subtracts progress from the
reciprocal-rate coordinate of the raw level. -/
theorem Feedback.decay_signed_travel (f : Feedback) (initial p q : ℝ)
    (pIn : f.holdEnd initial ≤ p ∧ p ≤ f.decayEnd initial)
    (qIn : f.holdEnd initial ≤ q ∧ q ≤ f.decayEnd initial) :
    f.decay.clock.symm (f.decay.clock (f.level initial p) - (q - p)) =
      f.level initial q := by
  rw [f.level_decay initial p pIn.1 pIn.2, f.level_decay initial q qIn.1 qIn.2]
  apply f.decay.clock.injective
  simp only [Feedback.fall, OrderIso.apply_symm_apply]
  ring

namespace FeedbackRewind

structure Envelope where
  trigger : ℝ
  initial : Set.Icc (0 : ℝ) 1
  holdWidth : ℝ

def Envelope.level (f : Feedback) (e : Envelope) (phase : ℝ) : ℝ :=
  (f.withHoldWidth e.holdWidth).level e.initial (phase - e.trigger)

theorem Envelope.modulates_itself (f : Feedback) (e : Envelope) :
    SelfConsistent (f.withHoldWidth e.holdWidth) e.initial
      ((f.withHoldWidth e.holdWidth).level e.initial) :=
  (f.withHoldWidth e.holdWidth).selfConsistent e.initial.property

abbrev State := TraceState Envelope

def start (f : Feedback) (s : State) (width : ℝ) : Envelope where
  trigger := s.phase
  initial := ⟨s.level (Envelope.level f), s.level_mem
    (fun e q => (f.withHoldWidth e.holdWidth).level_mem e.initial (q - e.trigger))⟩
  holdWidth := width

def forward (f : Feedback) : State → Step → State :=
  TraceState.forward (start f)

theorem forward_trigger_level (f : Feedback) (s : State) (width : ℝ) :
    (forward f s (.trigger width)).level (Envelope.level f) = s.level (Envelope.level f) := by
  change (f.withHoldWidth width).level (s.level (Envelope.level f)) (s.phase - s.phase) = _
  rw [sub_self]
  exact (f.withHoldWidth width).level_initial (start f s width).initial.property

/-- The exact zero-delay self-modulating envelope produces the same levels
when the same phase travel and retained triggers are replayed backward. -/
theorem rewind_replays_self_modulated (f : Feedback) (s : State) (steps : List Step) :
    (steps.reverse.scanl backward (steps.foldl (forward f) s)).map
        (fun state => state.level (Envelope.level f)) =
      ((steps.scanl (forward f) s).map (fun state => state.level (Envelope.level f))).reverse := by
  rw [forward, TraceState.rewind_states, List.map_reverse]

end FeedbackRewind
end
end DSP.AHD.Analog
