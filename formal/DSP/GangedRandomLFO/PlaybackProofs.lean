import DSP.GangedRandomLFO.RoundProofs

namespace DSP.GangedRandomLFO

noncomputable section

local instance : LaneOps (WideType ℝ) := inferInstanceAs (LaneOps ℝ)
local instance : OfNat (WideType ℝ) 0 := inferInstanceAs (OfNat ℝ 0)
local instance : OfNat (WideType ℝ) 1 := inferInstanceAs (OfNat ℝ 1)
local instance : Sub (WideType ℝ) := inferInstanceAs (Sub ℝ)
local instance : Mul (WideType ℝ) := inferInstanceAs (Mul ℝ)
local instance : IfLess (WideType ℝ) := inferInstanceAs (IfLess ℝ)

/-- One projected lane of the app wrapper, retaining the shared native
random state and the rounded targets that the next round will read. -/
structure PlaybackRun where
  seed : UInt64
  targets : Vector Float32 4
  playback : PlaybackState ℝ

def PlaybackRun.start (seed : UInt64) : PlaybackRun where
  seed := seed
  targets := Vector.replicate 4 0
  playback := {
    source := 0
    target := 0
    shape := 0
    waitingSamples := 0
    movingIncrement := 0
    frameStart := 0
    frameEnd := 0
    frameDelta := 0
    output := 0
    framePosition := ⟨frameSize, Nat.lt_succ_self _⟩
    frameStartSamples := ⟨0, by decide⟩
    roundSamples := 0
    sampleRate := 0
    hasRound := false }

private def roundBuffer (count : Fin 5) (state : PlaybackRun) : RoundState where
  seed := state.seed
  source := Vector.replicate 4 0
  target := Vector.ofFn fun lane => if lane.val < count.val then state.targets.get lane else 0
  shape := Vector.replicate 4 0
  waitingIncrement := Vector.replicate 4 0
  movingIncrement := Vector.replicate 4 0
  waitingSamples := Vector.replicate 4 0
  laneEndSamples := Vector.replicate 4 0
  roundSamples := 0
  initialFrameStart := ⟨0, by decide⟩
  initialPosition := ⟨0, by decide⟩

/-- The active lane projection of LoadRound. Shared clock and cursor data
remain the values produced by the native round preparation action. -/
def laneInstall (native : RoundNative) (round : RoundState) (lane : Lane) : Install ℝ where
  source := native.read32 (round.source.get lane)
  target := native.read32 (round.target.get lane)
  shape := native.read32 (round.shape.get lane)
  waitingSamples := native.read64 (round.waitingSamples.get lane)
  movingIncrement := native.read64 (round.movingIncrement.get lane)
  frameStartSamples := round.initialFrameStart
  position := round.initialPosition
  roundSamples := round.roundSamples

/-- The playback projection of BeginRound, including the seed handoff. -/
def PlaybackRun.beginRound (native : RoundNative) (count : Fin 5) (lane : Lane)
    (params : Parameters) (state : PlaybackRun) : PlaybackRun :=
  let round := ((prepareRound ⟨params, state.playback.sampleRate, count, !state.playback.hasRound⟩).run
    (roundBuffer count state)).2
  ⟨round.seed, round.target, ((install (laneInstall native round lane)).run state.playback).2⟩

structure PlaybackInput where
  period : Float
  params : Parameters

def PlaybackInput.accepted (input : PlaybackInput) : Prop :=
  input.period.isFinite = true ∧ 0 < input.period

instance (input : PlaybackInput) : Decidable input.accepted :=
  inferInstanceAs (Decidable (input.period.isFinite = true ∧ 0 < input.period))

private def PlaybackRun.render (state : PlaybackRun) : PlaybackRun :=
  { state with playback := ((tick (R := ℝ) ⟨⟩).run state.playback).2 }

/-- Process and ProcessFrame, projected to the playback state of one lane.
The wrapper's history write observes this state after the second tick. -/
def PlaybackRun.process (native : RoundNative) (count : Fin 5) (lane : Lane)
    (input : PlaybackInput) (state : PlaybackRun) : PlaybackRun :=
  if input.accepted then
    let first := (tick (R := ℝ) ⟨⟩).run state.playback
    if first.1 then { state with playback := first.2 }
    else
      let renewed := (renewFrame (R := ℝ) ⟨input.period⟩).run state.playback
      let ready := { state with playback := renewed.2 }
      let ready := if renewed.1 then ready.beginRound native count lane input.params else ready
      ready.render
  else state

structure InstalledLane (native : RoundNative) (lane : Lane) (state : PlaybackRun) : Prop where
  frame : FrameInvariant state.playback
  targetUnit : native.Unit32 (state.targets.get lane)
  targetValue : state.playback.target = native.read32 (state.targets.get lane)

structure PlaybackInvariant (native : RoundNative) (lane : Lane) (state : PlaybackRun) : Prop where
  output : 0 ≤ state.playback.output ∧ state.playback.output ≤ 1
  cold : state.playback.hasRound = false → state.playback.framePosition.val = frameSize
  installed : state.playback.hasRound = true → InstalledLane native lane state

theorem playback_start (native : RoundNative) (lane : Lane) (seed : UInt64) :
    PlaybackInvariant native lane (PlaybackRun.start seed) := by
  constructor
  · exact ⟨le_rfl, zero_le_one⟩
  · intro _; rfl
  · intro impossible; cases impossible

private theorem id_pure {A : Type} (a : A) : (pure a : Id A) = a := rfl
private theorem id_bind {A B : Type} (a : Id A) (f : A → Id B) : a >>= f = f a := rfl

private theorem renewFrame_controls (input : Sample) (state : PlaybackState ℝ) :
    let next := (renewFrame input).run state
    next.2.sampleRate = 1 / input.period ∧ next.2.hasRound = state.hasRound ∧
    next.2.target = state.target ∧ (state.hasRound = false → next.1 = true) := by
  unfold renewFrame
  simp only [StateT.run_bind, StateT.run_get, id_pure, id_bind]
  split
  · split
    · rename_i advances
      exact ⟨rfl, rfl, rfl, fun h => by cases (h.symm.trans advances.1)⟩
    · exact ⟨rfl, rfl, rfl, fun _ => rfl⟩
  · exact ⟨rfl, rfl, rfl, fun _ => rfl⟩

private theorem beginRound_ready (native : RoundNative) (count : Fin 5) (lane : Lane)
    (active : lane.val < count.val) (params : Parameters) (state : PlaybackRun)
    (safe : RoundHeadroom native params state.playback.sampleRate)
    (previous : state.playback.hasRound = true → InstalledLane native lane state) :
    let next := state.beginRound native count lane params
    next.playback.hasRound = true ∧ next.playback.framePosition.val < frameSize ∧
      InstalledLane native lane next := by
  let input : RoundInput := ⟨params, state.playback.sampleRate, count, !state.playback.hasRound⟩
  let round := ((prepareRound input).run (roundBuffer count state)).2
  have prior (h : input.initial = false) : native.Unit32 ((roundBuffer count state).target.get lane) := by
    have on : state.playback.hasRound = true := by
      cases found : state.playback.hasRound
      · simp [input, found] at h
      · rfl
    simpa [roundBuffer, Vector.get, active] using (previous on).targetUnit
  have prepared := (prepareRound_playback native input (roundBuffer count state) safe lane active prior).1
  have frame := install_invariant (laneInstall native round lane) state.playback
    prepared.source.2 prepared.target.2 prepared.shape.2 prepared.moveNonneg
  have pos := (install_position (laneInstall native round lane) state.playback).2
  exact ⟨rfl, pos.symm ▸ round.initialPosition.isLt, frame, prepared.target, rfl⟩

private theorem render_ready (native : RoundNative) (lane : Lane) (state : PlaybackRun)
    (warm : state.playback.hasRound = true) (valid : InstalledLane native lane state)
    (h : state.playback.framePosition.val < frameSize) :
    PlaybackInvariant native lane state.render ∧ state.render.playback.hasRound = true := by
  have bound := tick_sample_unit state.playback valid.frame h
  have step := tick_step state.playback h
  have stays : state.render.playback.hasRound = true := by
    unfold PlaybackRun.render
    rw [step]
    exact warm
  refine ⟨⟨bound.2.2, ?_, fun _ => ⟨bound.1, valid.targetUnit, ?_⟩⟩, stays⟩
  · intro cold
    cases cold.symm.trans stays
  · unfold PlaybackRun.render
    rw [step]
    exact valid.targetValue

/-- An accepted wrapper call renders a sample, from the current frame, a
renewed frame, or a newly prepared round. A rejected period leaves the
invariant intact. -/
theorem playback_process (native : RoundNative) (count : Fin 5) (lane : Lane)
    (active : lane.val < count.val) (input : PlaybackInput) (state : PlaybackRun)
    (safe : input.accepted → frameSize ≤ state.playback.framePosition.val →
      ((renewFrame (R := ℝ) ⟨input.period⟩).run state.playback).1 = true →
      RoundHeadroom native input.params (1 / input.period))
    (before : PlaybackInvariant native lane state) :
    let next := state.process native count lane input
    PlaybackInvariant native lane next ∧ (input.accepted → next.playback.hasRound = true) := by
  unfold PlaybackRun.process
  split
  next accepted =>
    by_cases pos : state.playback.framePosition.val < frameSize
    · have warm : state.playback.hasRound = true := by
        cases h : state.playback.hasRound
        · rw [before.cold h] at pos
          exact (Nat.lt_irrefl _ pos).elim
        · rfl
      have did := congrArg Prod.fst (tick_step state.playback pos)
      change ((tick (R := ℝ) ⟨⟩).run state.playback).1 = true at did
      simp only [did, if_true]
      have checked := render_ready native lane state warm (before.installed warm) pos
      exact ⟨checked.1, fun _ => checked.2⟩
    · simp only [tick_exhausted state.playback (Nat.le_of_not_gt pos), Bool.false_eq_true, if_false]
      let renewed := (renewFrame (R := ℝ) ⟨input.period⟩).run state.playback
      let ready := { state with playback := renewed.2 }
      change let next := (if renewed.1 then ready.beginRound native count lane input.params else ready).render
        PlaybackInvariant native lane next ∧ (input.accepted → next.playback.hasRound = true)
      have control := renewFrame_controls ⟨input.period⟩ state.playback
      split
      next newRound =>
        have headroom : RoundHeadroom native input.params ready.playback.sampleRate := by
          change RoundHeadroom native input.params renewed.2.sampleRate
          rw [control.1]
          exact safe accepted (Nat.le_of_not_gt pos) newRound
        have prev (warm : ready.playback.hasRound = true) : InstalledLane native lane ready := by
          have old := before.installed (control.2.1.symm.trans warm)
          exact ⟨(renewFrame_step ⟨input.period⟩ state.playback old.frame).1, old.targetUnit,
            control.2.2.1.trans old.targetValue⟩
        obtain ⟨warm, pos, installed⟩ := beginRound_ready native count lane active input.params ready headroom prev
        have checked := render_ready native lane _ warm installed pos
        exact ⟨checked.1, fun _ => checked.2⟩
      next newRound =>
        have advanced : renewed.1 = false := by
          cases branch : renewed.1
          · rfl
          · exact (newRound branch).elim
        have warm : state.playback.hasRound = true := by
          cases h : state.playback.hasRound
          · exact (newRound (control.2.2.2 h)).elim
          · rfl
        have old := before.installed warm
        have renew := renewFrame_step ⟨input.period⟩ state.playback old.frame
        have cursor : ready.playback.framePosition.val < frameSize := by
          change renewed.2.framePosition.val < frameSize
          rw [(renew.2 advanced).1]
          decide
        have installed : InstalledLane native lane ready :=
          ⟨renew.1, old.targetUnit, control.2.2.1.trans old.targetValue⟩
        have checked := render_ready native lane ready (control.2.1.trans warm) installed cursor
        exact ⟨checked.1, fun _ => checked.2⟩
  next rejected =>
    exact ⟨before, fun accepted => (rejected accepted).elim⟩

/-- From construction or SetSeed, every prefix of the production playback
sequence preserves the lane invariant and has exact output in [0, 1]. -/
theorem playback_from_start (native : RoundNative) (count : Fin 5) (lane : Lane)
    (active : lane.val < count.val) (seed : UInt64) (inputs : List PlaybackInput)
    (safe : ∀ input ∈ inputs, input.accepted → RoundHeadroom native input.params (1 / input.period)) :
    PlaybackInvariant native lane
      (inputs.foldl (fun state input => state.process native count lane input) (PlaybackRun.start seed)) := by
  suffices ∀ (inputs : List PlaybackInput) (state : PlaybackRun),
      (∀ input ∈ inputs, input.accepted → RoundHeadroom native input.params (1 / input.period)) →
      PlaybackInvariant native lane state →
      PlaybackInvariant native lane
        (inputs.foldl (fun state input => state.process native count lane input) state) by
    exact this inputs _ safe (playback_start native lane seed)
  intro samples
  induction samples with
  | nil => intro state _ before; exact before
  | cons input rest ih =>
    intro state safe before
    have next := playback_process native count lane active input state
      (fun accepted _ _ => safe input (List.mem_cons_self ..) accepted) before
    exact ih _ (fun i h => safe i (List.mem_cons_of_mem _ h)) next.1

end
end DSP.GangedRandomLFO
