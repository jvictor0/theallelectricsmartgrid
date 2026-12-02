import DSP.AHD.AnalogRestore
import Nonagon.AHDRewindRing

namespace Nonagon.AHDHistory.Analog

noncomputable section

open DSP.AHD.Analog DSP.AHD.Playback Nonagon.ClockTopology

private def crossing (q width : ℝ) (forward triggered : Bool) : Sample ℝ :=
  sample ⟨integratedSettings, width, zero_lt_one, zero_lt_one⟩ q 0 0
    forward (!forward) (forward && triggered) (!forward && triggered) false

private def moveVoice (c : PhaseLaw) (fromPhase toPhase : ℝ) (voice : VoiceState ℝ) : VoiceState ℝ :=
  if voice.core.stage = DSP.AHD.idle ∧ voice.core.armed = false then voice
  else
    let core := voice.core
    let trigger := c.recoverTrigger core.startOutput core.holdFactor fromPhase (coreCoordinate core)
    let clocks := c.controls core.startOutput core.holdFactor
    { voice with core := ((clocks.integratedStep (c.localPhase trigger trigger) core.startOutput
      core.holdFactor (c.localPhase trigger fromPhase) (c.localPhase trigger toPhase)).run core).2 }

private def move (c : PhaseLaw) (delta : ℝ) (state : RingState) : RingState :=
  let q := state.phase + delta
  { state with phase := q, voice := moveVoice c state.phase q state.voice }

/-- Analog travel reuses the shared stage integrator. Crossings use the
unchanged history ring and trigger operation at the absolute edge phase. -/
def forward (c : PhaseLaw) (widthAt : ℝ → ℝ) (state : RingState) : Step → RingState
  | .travel amount => move c amount.val state
  | .crossing triggered =>
    let input := crossing state.phase (widthAt state.phase) true triggered
    let history := ((crossHistory input state.voice).run state.history).2
    let voice := if triggered then ((start id input).run state.voice).2 else state.voice
    { state with voice, history }

def backward (c : PhaseLaw) (state : RingState) : Step → RingState
  | .travel amount => move c (-amount.val) state
  | .crossing triggered =>
    let input := crossing state.phase 0 false triggered
    let result := (crossHistory input state.voice).run state.history
    let voice := match result.1 with
      | none => state.voice
      | some entry => restore integratedSettings entry state.phase state.voice
    { state with voice, history := result.2 }

-- The description is a witness in the proof. Playback recovers its trigger
-- phase from the current core and never adds fields to the history ring.
private structure Envelope where
  trigger : ℝ
  initial : ℝ
  width : ℝ

private def level (c : PhaseLaw) (q : ℝ) : Option Envelope → ℝ
  | none => 0
  | some e =>
    let clocks := c.controls e.initial e.width
    (clocks.segment (c.localPhase e.trigger e.trigger) e.initial e.width).level clocks
      (c.localPhase e.trigger q)

private def phaseAllowed (q : ℝ) : Option Envelope → Prop
  | none => True
  | some e => e.trigger ≤ q

private def VoiceAt (c : PhaseLaw) (q : ℝ) (voice : VoiceState ℝ) (e : Option Envelope) : Prop :=
  voice.recovery = none ∧ match e with
    | none => (voice.core.stage = DSP.AHD.idle ∧ voice.core.armed = false) ∧
        DSP.AHD.ValidCore voice.core ∧ voice.core.rawOutput = 0 ∧ 0 ≤ voice.core.holdFactor
    | some env => phaseAllowed q e ∧ 0 ≤ env.width ∧
        RepresentsPhase (c.controls env.initial env.width) (c.localPhase env.trigger env.trigger)
          env.initial env.width (c.localPhase env.trigger q) voice.core

private theorem VoiceAt.available {c : PhaseLaw} {q : ℝ} {v : VoiceState ℝ} {e : Option Envelope}
    (atPhase : VoiceAt c q v e) : phaseAllowed q e := by
  cases e with
  | none => trivial
  | some env => exact atPhase.2.1

private theorem VoiceAt.level {c : PhaseLaw} {q : ℝ} {v : VoiceState ℝ} {e : Option Envelope}
    (atPhase : VoiceAt c q v e) : v.core.rawOutput = level c q e := by
  cases e with
  | none => exact atPhase.2.2.2.1
  | some env => exact atPhase.2.2.2.level atPhase.2.2.1

private theorem VoiceAt.level_mem {c : PhaseLaw} {q : ℝ} {v : VoiceState ℝ} {e : Option Envelope}
    (atPhase : VoiceAt c q v e) : v.core.rawOutput ∈ Set.Icc 0 1 := by
  rw [atPhase.level]
  cases e with
  | none => exact ⟨le_rfl, zero_le_one⟩
  | some env => exact Segment.level_mem _ _ _

private theorem VoiceAt.unique {c : PhaseLaw} {q : ℝ} {v : VoiceState ℝ} {e d : Option Envelope}
    (first : VoiceAt c q v e) (second : VoiceAt c q v d) : e = d := by
  cases e with
  | none =>
    cases d with
    | none => rfl
    | some env => exact False.elim (second.2.2.2.live first.2.1)
  | some env =>
    cases d with
    | none => exact False.elim (first.2.2.2.live second.2.1)
    | some other =>
      have phase := (PhaseLaw.recoverCoreTrigger (law := c) first.2.2.2 first.2.2.1).symm.trans
        (PhaseLaw.recoverCoreTrigger (law := c) second.2.2.2 second.2.2.1)
      have value := first.2.2.2.start.symm.trans second.2.2.2.start
      have width := first.2.2.2.holdWidth.symm.trans second.2.2.2.holdWidth
      rcases env with ⟨p, x, w⟩
      rcases other with ⟨p', x', w'⟩
      simp only at phase value width
      rw [phase, value, width]

private theorem VoiceAt.move {c : PhaseLaw} {fromPhase toPhase : ℝ} {v : VoiceState ℝ}
    {e : Option Envelope} (atPhase : VoiceAt c fromPhase v e) (reachable : phaseAllowed toPhase e) :
    VoiceAt c toPhase (moveVoice c fromPhase toPhase v) e := by
  cases e with
  | none => simpa only [moveVoice, if_pos atPhase.2.1, VoiceAt] using atPhase
  | some env =>
    have prior := atPhase.2.2.2
    have width := atPhase.2.2.1
    have allowed : c.localPhase env.trigger env.trigger ≤ c.localPhase env.trigger toPhase :=
      sub_le_sub_right reachable _
    have next := prior.advance width allowed
    simp only [moveVoice, if_neg prior.live]
    rw [PhaseLaw.recoverCoreTrigger (law := c) prior width, prior.start, prior.holdWidth]
    exact ⟨atPhase.1, reachable, width, next⟩

private theorem VoiceAt.start {c : PhaseLaw} {q width : ℝ} {v : VoiceState ℝ} {e : Option Envelope}
    (atPhase : VoiceAt c q v e) (widthOK : 0 ≤ width) :
    VoiceAt c q ((start id (crossing q width true true)).run v).2
      (some ⟨q, v.core.rawOutput, width⟩) :=
  ⟨rfl, le_rfl, widthOK, representsPhase_trigger (c.controls v.core.rawOutput width)
    (c.localPhase q q) width v.core atPhase.level_mem widthOK⟩

private theorem VoiceAt.restore {c : PhaseLaw} {q : ℝ} {prior current : VoiceState ℝ}
    {e : Option Envelope} (atPhase : VoiceAt c q prior e)
    (sameLevel : current.core.rawOutput = prior.core.rawOutput) :
    VoiceAt c q (DSP.AHD.Playback.restore integratedSettings
      (observe prior integratedSettings q).recorded q current) e := by
  cases e with
  | none =>
    obtain ⟨silent, valid, raw, width⟩ := atPhase.2
    let next := DSP.AHD.Playback.restore integratedSettings
      (observe prior integratedSettings q).recorded q current
    have ready : ForwardVoice prior integratedSettings :=
      ⟨atPhase.1, valid.stage, valid.positionNonneg, valid.positionAtMostOne, valid.idlePosition,
        valid.idleAge, valid.attackFloor, by simpa [integratedSettings] using width,
        by simp [raw, silent.1, DSP.AHD.stageOutput, DSP.AHD.isStage]⟩
    have same := restore_observation integratedSettings q prior current ready sameLevel
    have validNext := restore_observation_valid integratedSettings q prior current valid ready sameLevel
    have silentNext : next.core.stage = DSP.AHD.idle ∧ next.core.armed = false := by
      apply (phaseMemory_silent integratedSettings _).1
      rw [same.1]
      exact (phaseMemory_silent integratedSettings _).2 silent
    exact ⟨same.2, silentNext, validNext.1,
      (congrArg DSP.AHD.Memory.rawOutput same.1).trans raw,
      (congrArg DSP.AHD.Memory.holdFactor same.1).symm ▸ width⟩
  | some env =>
    have restored := restoreObservation_represents_at atPhase.2.2.2 atPhase.1 atPhase.2.2.1 sameLevel q
    exact ⟨restored.2, atPhase.2.1, atPhase.2.2.1, restored.1⟩

private theorem phaseAllowed_later {e : Option Envelope} {p q : ℝ}
    (allowed : phaseAllowed p e) (later : p ≤ q) : phaseAllowed q e := by
  cases e with
  | none => trivial
  | some env => exact le_trans allowed later

private theorem forward_at (c : PhaseLaw) (widthAt : ℝ → ℝ) (widths : ∀ q, 0 ≤ widthAt q)
    (state : RingState) (step : Step) {e : Option Envelope}
    (ready : VoiceAt c state.phase state.voice e) :
    ∃ next, VoiceAt c (forward c widthAt state step).phase (forward c widthAt state step).voice next := by
  cases step with
  | travel amount =>
    have later : state.phase ≤ state.phase + amount.val := by linarith [amount.property]
    exact ⟨e, ready.move (phaseAllowed_later ready.available later)⟩
  | crossing triggered =>
    cases triggered
    · exact ⟨e, ready⟩
    · exact ⟨_, ready.start (widths state.phase)⟩

private def observation (state : RingState) : Observation ℝ :=
  observe state.voice integratedSettings state.phase

/-- The observations are proof witnesses for the contents of the real ring.
Coverage requires strictly ordered crossings in the supported phase window. -/
inductive CoveredTrace (c : PhaseLaw) (widthAt : ℝ → ℝ) (latest : ℝ) :
    RingState → List (Observation ℝ) → List Step → Prop where
  | done (state) (records) : CoveredTrace c widthAt latest state records []
  | travel (state) (records) (amount : {value : ℝ // 0 ≤ value}) (rest) :
    CoveredTrace c widthAt latest (forward c widthAt state (.travel amount)) records rest →
    CoveredTrace c widthAt latest state records (.travel amount :: rest)
  | crossing (state) (records) (triggered) (rest) :
    (∀ entry ∈ records, entry.phase < state.phase) → InWindow latest state.phase →
    CoveredTrace c widthAt latest (forward c widthAt state (.crossing triggered))
      (observation state :: records) rest →
    CoveredTrace c widthAt latest state records (.crossing triggered :: rest)

private def Selects (tape : List (Observation ℝ)) (state : RingState) : Step → Prop
  | .travel _ => True
  | .crossing triggered => triggered = true →
    (observationsThrough state.phase tape).head? = some (observation state)

private def Retains (c : PhaseLaw) (widthAt : ℝ → ℝ) (tape : List (Observation ℝ)) :
    RingState → List Step → Prop
  | _, [] => True
  | state, step :: rest => Selects tape state step ∧
      Retains c widthAt tape (forward c widthAt state step) rest

private theorem forward_tape {c : PhaseLaw} {widthAt : ℝ → ℝ} {latest : ℝ}
    {state : RingState} {records : List (Observation ℝ)} {steps : List Step}
    (covered : CoveredTrace c widthAt latest state records steps)
    (view : state.history.Represents records.reverse) (ordered : OrderedWindow latest records) :
    let last := steps.foldl (forward c widthAt) state
    ∃ tape, last.history.Represents tape.reverse ∧ OrderedWindow latest tape ∧
      Extends tape records ∧ Retains c widthAt tape state steps := by
  induction covered with
  | done state records =>
    exact ⟨records, view, ordered, ⟨[], rfl, by simp⟩, trivial⟩
  | travel state records amount rest _ ih =>
    obtain ⟨tape, lastView, lastOrder, extension, retained⟩ := ih view ordered
    exact ⟨tape, lastView, lastOrder, extension, trivial, retained⟩
  | crossing state records triggered rest later inWindow _ ih =>
    have newOrder := ordered.push (observation state) later inWindow
    have fresh := crossHistory_append_in_window (crossing state.phase (widthAt state.phase) true triggered)
      state.voice state.history view ordered rfl rfl rfl
      (by simpa [crossing, sample] using later)
    have newView : (forward c widthAt state (.crossing triggered)).history.Represents
        (observation state :: records).reverse := by
      simpa [forward, observation, crossing, sample] using fresh
    obtain ⟨tape, lastView, lastOrder, extension, retained⟩ := ih newView newOrder
    exact ⟨tape, lastView, lastOrder, extension.push later, fun _ => extension.atEdge, retained⟩

private def RingPrefix (latest : ℝ) (tape : List (Observation ℝ)) (state : RingState) : Prop :=
  ∃ records, state.history.Represents records.reverse ∧ OrderedWindow latest records ∧
    ObservationsAgreeThrough state.phase records tape

private theorem reverse_crossing {latest : ℝ} {tape : List (Observation ℝ)} {state : RingState}
    (c : PhaseLaw) (triggered : Bool) (compatible : RingPrefix latest tape state) :
    let result := (crossHistory (crossing state.phase 0 false triggered) state.voice).run state.history
    result.1 = (if triggered then (observationsThrough state.phase tape).head?.map Observation.recorded else none) ∧
      RingPrefix latest tape (backward c state (.crossing triggered)) := by
  obtain ⟨records, view, ordered, agrees⟩ := compatible
  let i := crossing state.phase 0 false triggered
  have ⟨kept, orderKept, selected⟩ := crossHistory_trim_in_window i state.voice state.history
    view ordered rfl rfl rfl
  have cut : i.crossingCutoff = state.phase := rfl
  rw [cut] at kept orderKept selected
  change _ ∧ RingPrefix latest tape (backward c state (.crossing triggered))
  refine ⟨?_, observationsThrough state.phase records, kept, orderKept, agrees.trim⟩
  rw [selected, agrees state.phase le_rfl]
  simp [i, crossing, sample]

private structure Matched (c : PhaseLaw) (latest : ℝ) (tape : List (Observation ℝ))
    (a b : RingState) : Prop where
  phase : a.phase = b.phase
  voice : ∃ e, VoiceAt c a.phase a.voice e ∧ VoiceAt c b.phase b.voice e
  history : RingPrefix latest tape b

private theorem Matched.level {c : PhaseLaw} {latest : ℝ} {tape : List (Observation ℝ)}
    {a b : RingState} (matched : Matched c latest tape a b) : a.voice.core.rawOutput = b.voice.core.rawOutput := by
  obtain ⟨e, left, right⟩ := matched.voice
  rw [left.level, right.level, matched.phase]

private theorem undo_matched {c : PhaseLaw} {widthAt : ℝ → ℝ} {latest : ℝ}
    {tape : List (Observation ℝ)} {a b : RingState} {e : Option Envelope} (step : Step)
    (ready : VoiceAt c a.phase a.voice e) (retained : Selects tape a step)
    (matched : Matched c latest tape (forward c widthAt a step) b) :
    Matched c latest tape a (backward c b step) := by
  cases step with
  | travel amount =>
    have forwardPhase : a.phase + amount.val = b.phase := matched.phase
    have arrived : a.phase = (backward c b (.travel amount)).phase := by
      change a.phase = b.phase + -amount.val
      linarith only [forwardPhase]
    obtain ⟨env, left, right⟩ := matched.voice
    have forwardAllowed : phaseAllowed (a.phase + amount.val) e :=
      phaseAllowed_later ready.available (by linarith [amount.property])
    have same := (ready.move forwardAllowed).unique left
    subst env
    have backAt := right.move (arrived ▸ ready.available)
    obtain ⟨records, view, ordered, agrees⟩ := matched.history
    have earlier : (backward c b (.travel amount)).phase ≤ b.phase := by
      change b.phase + -amount.val ≤ b.phase
      linarith [amount.property]
    exact ⟨arrived, ⟨e, ready, backAt⟩, records, view, ordered, agrees.earlier earlier⟩
  | crossing triggered =>
    have edge : a.phase = b.phase := matched.phase
    have ⟨selected, kept⟩ := reverse_crossing c triggered matched.history
    cases triggered
    · have voice : (backward c b (.crossing false)).voice = b.voice := by
        simp [backward, selected]
      obtain ⟨env, left, right⟩ := matched.voice
      refine ⟨edge, ⟨env, left, ?_⟩, kept⟩
      change VoiceAt c b.phase _ env
      rw [voice]
      exact right
    · have sameLevel : b.voice.core.rawOutput = a.voice.core.rawOutput := matched.level.symm
      have entry : (observationsThrough a.phase tape).head? = some (observation a) := retained rfl
      have voice : (backward c b (.crossing true)).voice =
          restore integratedSettings (observation a).recorded a.phase b.voice := by
        simp only [backward]
        rw [selected, ← edge, entry]
        rfl
      refine ⟨edge, ⟨e, ready, ?_⟩, kept⟩
      change VoiceAt c b.phase _ e
      rw [← edge, voice]
      exact ready.restore sameLevel

private theorem rewind_levels (c : PhaseLaw) (widthAt : ℝ → ℝ) (widths : ∀ q, 0 ≤ widthAt q)
    (latest : ℝ) (tape : List (Observation ℝ)) (state : RingState) (steps : List Step)
    (ready : ∃ e, VoiceAt c state.phase state.voice e)
    (retained : Retains c widthAt tape state steps)
    (history : RingPrefix latest tape (steps.foldl (forward c widthAt) state)) :
    Matched c latest tape state (steps.foldr (fun step s => backward c s step)
      (steps.foldl (forward c widthAt) state)) ∧
    ((steps.reverse.scanl (backward c) (steps.foldl (forward c widthAt) state)).map
        (·.voice.core.rawOutput)) =
      ((steps.scanl (forward c widthAt) state).map (·.voice.core.rawOutput)).reverse := by
  refine rewind_scan_levels (forward c widthAt) (backward c) (·.voice.core.rawOutput)
    (Ready := fun s rest => (∃ e, VoiceAt c s.phase s.voice e) ∧ Retains c widthAt tape s rest)
    (Final := RingPrefix latest tape) ?_ ?_ ?_ (fun h => h.level) state steps ⟨ready, retained⟩ history
  · intro s step rest h
    obtain ⟨_, atPhase⟩ := h.1
    exact ⟨forward_at c widthAt widths s step atPhase, h.2.2⟩
  · intro _ h atEnd
    exact ⟨rfl, h.1.imp (fun _ atPhase => ⟨atPhase, atPhase⟩), atEnd⟩
  · intro _ _ step _ h matched
    obtain ⟨_, atPhase⟩ := h.1
    exact undo_matched step atPhase h.2.1 matched

/-- The real ring records and restores the preceding analog envelope across
every retained retrigger. The envelope's trigger is recovered from the
restored core, with no extra history fields. -/
private theorem ring_rewinds (c : PhaseLaw) (widthAt : ℝ → ℝ)
    (widths : ∀ q, 0 ≤ widthAt q) (latest : ℝ) (steps : List Step)
    (covered : CoveredTrace c widthAt latest RingState.initial [] steps) :
    let last := steps.foldl (forward c widthAt) RingState.initial
    ((steps.reverse.scanl (backward c) last).map (·.voice.core.rawOutput)) =
      ((steps.scanl (forward c widthAt) RingState.initial).map (·.voice.core.rawOutput)).reverse := by
  have initialOrder : OrderedWindow latest [] := by simp [OrderedWindow]
  obtain ⟨tape, ringView, ordered, _, retained⟩ := forward_tape covered
    (by simpa [RingState.initial] using (History.empty_represents (R := ℝ))) initialOrder
  have valid : DSP.AHD.ValidCore (VoiceState.initial (R := ℝ)).core := by
    refine ⟨le_rfl, zero_le_one, le_rfl, zero_le_one, ?_, Or.inr (Or.inr (Or.inr rfl)),
      fun _ => rfl, fun _ => le_rfl⟩
    intro impossible
    exact False.elim ((by decide : DSP.AHD.idle ≠ DSP.AHD.attack) impossible)
  exact (rewind_levels c widthAt widths latest tape RingState.initial steps
    ⟨none, rfl, ⟨rfl, rfl⟩, valid, rfl, zero_le_one⟩ retained
    ⟨tape, ringView, ordered, fun _ _ => rfl⟩).2

theorem ring_rewinds_phase_modulated (c : Controls) (widthAt : ℝ → ℝ)
    (widths : ∀ q, 0 ≤ widthAt q) (latest : ℝ) (steps : List Step)
    (covered : CoveredTrace c.phaseLaw widthAt latest RingState.initial [] steps) :
    let last := steps.foldl (forward c.phaseLaw widthAt) RingState.initial
    ((steps.reverse.scanl (backward c.phaseLaw) last).map (·.voice.core.rawOutput)) =
      ((steps.scanl (forward c.phaseLaw widthAt) RingState.initial).map (·.voice.core.rawOutput)).reverse :=
  ring_rewinds c.phaseLaw widthAt widths latest steps covered

/-- Rewinding an instantaneous self-modulating voice across the retained
retriggers restores the original levels. The captured factor scales the hold
setting at raw level one before it is passed to the integrated core. -/
theorem ring_rewinds_self_modulated (f : Feedback) (holdFactorAt : ℝ → ℝ)
    (factors : ∀ q, 0 ≤ holdFactorAt q) (latest : ℝ) (steps : List Step)
    (covered : CoveredTrace f.phaseLaw (fun q => holdFactorAt q * f.holdPhase 1)
      latest RingState.initial [] steps) :
    let widthAt := fun q => holdFactorAt q * f.holdPhase 1
    let last := steps.foldl (forward f.phaseLaw widthAt) RingState.initial
    ((steps.reverse.scanl (backward f.phaseLaw) last).map (·.voice.core.rawOutput)) =
      ((steps.scanl (forward f.phaseLaw widthAt) RingState.initial).map (·.voice.core.rawOutput)).reverse :=
  ring_rewinds f.phaseLaw (fun q => holdFactorAt q * f.holdPhase 1)
    (fun q => mul_nonneg (factors q) f.holdNonnegative) latest steps covered

end
end Nonagon.AHDHistory.Analog
