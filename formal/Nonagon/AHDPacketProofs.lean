import Nonagon.AHDRecoveryProofs
import Nonagon.AHDTraceProofs

noncomputable section

namespace Nonagon.AHDReverse

open DSP.AHD

/-- The exact handoff from integer clock crossings to the envelope's phase
coordinates. Reverse recovery uses the already-routed start of the entered cell. -/
inductive PacketBoundary (width : PeriodTicks) (oracle : VoiceTick → Bool) (s : State) :
    Option VoiceCellCrossing → Option Bool → Bool → Bool → Prop
  | none (cached : Option Bool) : PacketBoundary width oracle s none cached false false
  | forward (edge : VoiceCellCrossing) (cached : Option Bool) (direction : edge.direction = .forward)
      (tick : edge.tick.val = (s.cell + 1) * width.toInt)
      (room : ClockTick.Fits (arpHistory + 1) edge.tick.val) :
      PacketBoundary width oracle s (some edge) cached true false
  | backward (edge : VoiceCellCrossing) (direction : edge.direction = .backward)
      (tick : edge.tick.val = s.cell * width.toInt) :
      PacketBoundary width oracle s (some edge) (some (oracle (s.cell - 1))) false true

/-- Exact specialization of the generation source for the per-voice AHD entry
point. Knob retiming and transport rebases delimit the fixed-config trace. -/
theorem playback_matches_veil {S : Type} [SelectorMath S] (input : PlaybackInput ℝ S)
    (t : Timing) (s next : State) (factor delta : ℝ) (forward backward : Bool)
    (fits : t.decayEnd ≤ t.cellWidth)
    (curve : input.settings.curve factor = t.curve)
    (live : ∀ y, s.envelope ≠ .releasing y)
    (unrebased : input.change.any (·.rebased) = false)
    (width : phaseAtTick input.config.time (voiceCellWidth input.config (trioOf input.voice)).toInt =
      t.cellWidth)
    (actions : SampleActions t (routedOracle input.config input.routing input.voice)
      s delta forward backward next) :
    let trio := trioOf input.voice
    let lane : Fin 3 := ⟨input.voice.val % 3, Nat.mod_lt _ (by decide)⟩
    let control := input.controls.ahd trio
    let f := routedOracle input.config input.routing input.voice
    let crossing := input.change.bind fun change => change.crossings trio
    let cached := input.change.bind fun change => (change.enteredCellTrigger trio).map (· lane)
    PacketBoundary (voiceCellWidth input.config trio) f s crossing cached forward backward →
    control.deltas.deltaPhase = delta →
    control.events.subsampleTrigger = (if backward then delta else 0) →
    control.events.trigger lane = (forward && f (s.cell + 1)) →
    (backward = true → input.change.any (fun change => change.noteStarted input.voice) = f s.cell) →
    control.events.release lane = false →
    ((forward && f (s.cell + 1)) = true → control.events.holdFactor = factor) →
    let result := playback input (playbackMemory t factor s)
    result.1 = playbackMemory t factor next ∧ result.2.level = next.level t := by
  dsimp only
  intro boundary signed subsample trigger undo release capture
  let trio := trioOf input.voice
  let lane : Fin 3 := ⟨input.voice.val % 3, Nat.mod_lt _ (by decide)⟩
  let control := input.controls.ahd trio
  let f := routedOracle input.config input.routing input.voice
  let crossing := input.change.bind fun change => change.crossings trio
  let cached := input.change.bind fun change => (change.enteredCellTrigger trio).map (· lane)
  let eval (edgeAt : Option VoiceCellCrossing) (entered : Option Bool) :
      Playback.Recovery ℝ := fun direction duration => do
    let edge ← edgeAt
    recoveryEndpoint ⟨input.config, input.routing, edge, input.voice, direction, duration, entered⟩
  let query := eval crossing cached
  have boundary' : PacketBoundary (voiceCellWidth input.config trio) f s crossing cached forward backward :=
    boundary
  have flags : crossing.any (fun e => e.direction == .forward) = forward ∧
      crossing.any (fun e => e.direction == .backward) = backward := by
    have flag (edgeAt : Option VoiceCellCrossing) (entered : Option Bool) (up down : Bool)
        (h : PacketBoundary (voiceCellWidth input.config trio) f s edgeAt entered up down) :
        edgeAt.any (fun e => e.direction == .forward) = up ∧
          edgeAt.any (fun e => e.direction == .backward) = down := by
      cases h <;> simp_all
    exact flag _ _ _ _ boundary'
  have undo' : (backward && input.change.any (fun c => c.noteStarted input.voice)) =
      (backward && f s.cell) := by
    cases backward
    · rfl
    · exact congrArg (true && ·) (undo rfl)
  have queryEq : SameRecovery t query (sampleForecast t f s delta forward backward) := by
    have duration (edgeAt : Option VoiceCellCrossing) (entered : Option Bool) (up down : Bool)
        (h : PacketBoundary (voiceCellWidth input.config trio) f s edgeAt entered up down)
        (steps : SampleActions t f s delta up down next)
        (direction : Bool) (d : ℝ) (positive : 0 < d) (bound : d ≤ t.cellWidth)
        (strict : direction = true → d < t.cellWidth) :
        eval edgeAt entered direction d = sampleForecast t f s delta up down direction d := by
      have aux (edgeAt : Option VoiceCellCrossing) (entered : Option Bool) (edge : VoiceCellCrossing) (dir : CellDirection) (anchor : VoiceTick)
          (crossed : edgeAt = some edge) (dirAt : edge.direction = dir)
          (tick : edge.tick.val = anchor * (voiceCellWidth input.config trio).toInt)
          (room : dir = .forward → ClockTick.Fits (arpHistory + 1) edge.tick.val)
          (hit : dir = .backward → entered = some (f (anchor - 1)))
          (atPhase : t.cellPhase anchor =
            (if dir == .backward then s.phase else s.phase + delta)) :
          eval edgeAt entered direction d =
            relativeForecast t f (anchor + if dir == .forward then 0 else -1)
              (if dir == .backward then s.phase else s.phase + delta) direction d := by
        have origin : phaseAtTick input.config.time edge.tick.val = t.cellPhase anchor := by
          rw [tick, Timing.cellPhase, ← width]
          simp only [phaseAtTick, Int.cast_mul]
          ring
        have recovery := recoveryEndpoint_oneCell
          (⟨input.config, input.routing, edge, input.voice, direction, d, entered⟩ : AHDRecoveryInput ℝ S)
          t anchor (if dir == .backward then s.phase else s.phase + delta) tick width positive bound strict
          (fun h => room (dirAt.symm.trans h)) (fun h => hit (dirAt.symm.trans h))
        unfold eval
        rw [crossed]
        change recoveryEndpoint ⟨input.config, input.routing, edge, input.voice, direction, d, entered⟩ = _
        rw [dirAt] at recovery
        cases found : recoveryEndpoint (⟨input.config, input.routing, edge, input.voice, direction, d, entered⟩ :
          AHDRecoveryInput ℝ S) <;>
          simpa only [found, Option.map_none, Option.map_some, origin, atPhase, sub_self, add_zero] using recovery
      cases h with
      | none cached => rfl
      | forward edge cached dir tick room =>
        have result := aux (some edge) entered edge .forward (s.cell + 1) rfl dir tick
          (fun _ => room) (by intro h; cases h) (by simpa using steps.forwardEndpoint.symm)
        simpa only [show (CellDirection.forward == CellDirection.backward) = false by decide,
          show (CellDirection.forward == CellDirection.forward) = true by decide, Bool.false_eq_true,
          ↓reduceIte, add_zero, sampleForecast] using result
      | backward edge dir tick =>
        have result := aux (some edge) (some (f (s.cell - 1))) edge .backward s.cell rfl dir tick
          (by intro h; cases h) (fun _ => rfl) (by simpa using steps.backwardEndpoint.symm)
        simpa only [show (CellDirection.backward == CellDirection.backward) = true by decide,
          show (CellDirection.backward == CellDirection.forward) = false by decide, Bool.false_eq_true,
          ↓reduceIte, ← sub_eq_add_neg, sampleForecast] using result
    exact ⟨duration _ _ _ _ boundary' actions false _ t.decayEnd_pos fits (by intro h; cases h),
      duration _ _ _ _ boundary' actions false _ t.attackEnd_pos
        (t.holdEnd_ge_attackEnd.trans (t.decayEnd_gt_holdEnd.le.trans fits)) (by intro h; cases h),
      duration _ _ _ _ boundary' actions true _ (t.attackEnd_pos.trans_le t.holdEnd_ge_attackEnd)
        (t.decayEnd_gt_holdEnd.le.trans fits) (fun _ => t.decayEnd_gt_holdEnd.trans_le fits)⟩
  have packet : playback input (playbackMemory t factor s) =
      Playback.step ⟨input.settings, ⟨delta, control.deltas.releaseDelta⟩, control.events.holdFactor,
        forward, backward, forward && f (s.cell + 1), backward && f s.cell, false,
        if backward then delta else 0⟩
        query (playbackMemory t factor s) := by
    unfold playback
    change Playback.step
      ⟨input.settings, control.deltas, control.events.holdFactor,
        crossing.any (fun e => e.direction == .forward), crossing.any (fun e => e.direction == .backward),
        control.events.trigger lane,
        crossing.any (fun e => e.direction == .backward) &&
          input.change.any (fun c => c.noteStarted input.voice), control.events.release lane,
        control.events.subsampleTrigger⟩
      query _ = _
    simp only [unrebased, Bool.false_eq_true, ↓reduceIte, flags.1, flags.2, undo']
    change control.events.trigger lane = _ at trigger
    change control.events.release lane = _ at release
    rw [trigger, release, subsample]
    have deltas : control.deltas = ⟨delta, control.deltas.releaseDelta⟩ := by
      change control.deltas.deltaPhase = delta at signed
      cases h : control.deltas with
      | mk p releaseDelta =>
        rw [h] at signed
        change p = delta at signed
        subst p
        rfl
    rw [deltas]
  rw [packet, step_recovery_congr t _ _ curve queryEq]
  exact step_matches_actions t f s next input.settings factor control.events.holdFactor delta
    control.deltas.releaseDelta forward backward curve capture live actions

/-- A release sample follows the Veil release action irrespective of the signed
phase step or what recovery data accompany that sample. -/
theorem playback_matches_release {S : Type} [SelectorMath S] (input : PlaybackInput ℝ S)
    (t : Timing) (s : State) (factor elapsed : ℝ)
    (curve : input.settings.curve factor = t.curve)
    (unrebased : input.change.any (·.rebased) = false)
    (nonneg : 0 ≤ elapsed) :
    let lane : Fin 3 := ⟨input.voice.val % 3, Nat.mod_lt _ (by decide)⟩
    let control := input.controls.ahd (trioOf input.voice)
    control.events.trigger lane = false →
    (control.events.release lane = true ∨ ∃ y, s.envelope = .releasing y) →
    (control.deltas.releaseDelta * input.settings.releaseFactor) * t.decayIncrement =
      elapsed * t.releaseIncrement →
    let result := playback input (playbackMemory t factor s)
    let next := release t s elapsed
    result.1 = playbackMemory t factor next ∧ result.2.level = next.level t := by
  dsimp only
  intro noTrigger releasing rate
  unfold playback
  simp only [unrebased, Bool.false_eq_true, ↓reduceIte]
  exact ⟨(step_matches_release t s _ _ factor elapsed curve noTrigger releasing nonneg rate).1,
    (step_matches_release t s _ _ factor elapsed curve noTrigger releasing nonneg rate).2.1⟩


/-- Compose the two generated entry points on an aligned voice crossing in
an active, fixed-config trace. Theory of Time supplies the accepted tick span. -/
theorem process_playback_matches_veil
    (settings : NonagonSettings ℝ) (change : TimeChange) (sample : SampleTime ℝ)
    (state : NonagonState ℝ ℝ) (travel : TickSpan change.time.history)
    (travelAt : change.travel = some travel)
    (running : sample.transportRunning = true) (clock : sample.clockRunning = true)
    (unrebased : change.rebased = false)
    (voice : Voice) (unmuted : settings.routing.muted voice = false)
    (envelopeSettings : Playback.Settings ℝ) (t : Timing) (s next : State)
    (edge : VoiceCellCrossing change.time.history)
    (fits : t.decayEnd ≤ t.cellWidth) (curve : envelopeSettings.curve t.cellWidth = t.curve)
    (live : ∀ y, s.envelope ≠ .releasing y)
    (phase : sample.modulatedPhase = s.phase + sample.deltas.deltaPhase)
    (accepted : change.MatchesAcceptedGrid change.time s.phase sample.modulatedPhase)
    (small : smallPhaseStep change.time (sample.modulatedPhase - s.phase)) :
    let processed := (process settings true change sample).run state
    let config := processed.2.evaluationConfig settings change.time
    let w := voiceCellWidth config (trioOf voice)
    let f := routedOracle config settings.routing voice
    voiceCellCrossing w travel = some edge →
    phaseAtTick change.time w.toInt = t.cellWidth →
    SampleActions t f s sample.deltas.deltaPhase (edge.direction == .forward)
      (edge.direction == .backward) next →
    let input : PlaybackInput ℝ ℝ := ⟨config, settings.routing, processed.1.change, processed.1.controls,
      voice, envelopeSettings⟩
    let result := (processPlayback input).run (playbackMemory t t.cellWidth s)
    result.2 = playbackMemory t t.cellWidth next ∧ result.1.level = next.level t := by
  let processed := (process settings true change sample).run state
  let config := processed.2.evaluationConfig settings change.time
  let w := voiceCellWidth config (trioOf voice)
  let anchor := if edge.direction == .forward then s.cell + 1 else s.cell
  let f := routedOracle config settings.routing voice
  dsimp only
  intro crossing phaseWidth actions
  have ticks : change.previousTick = some travel.previous ∧ change.currentTick = travel.current := by
    unfold TimeChange.travel at travelAt
    cases h : change.previousTick with
    | none => simp [h] at travelAt
    | some earlier =>
      rw [h] at travelAt
      have same := Option.some.inj travelAt
      exact ⟨congrArg (some ∘ TickSpan.previous) same, congrArg TickSpan.current same⟩
  have prev : travel.previous.val = tickAtPhase change.time s.phase := by
    have h := accepted.2.1
    rw [ticks.1] at h
    exact Option.some.inj h
  have curr : travel.current.val = tickAtPhase change.time sample.modulatedPhase := by
    have h := accepted.2.2.1
    rw [ticks.2] at h
    exact h
  have room : travel.current.val / change.time.globalCellWidth.toInt -
      travel.previous.val / change.time.globalCellWidth.toInt ≤ 1 := by
    rw [prev, curr]
    exact (abs_le.mp (smallPhaseStep_cell_distance change.time s.phase sample.modulatedPhase small)).2
  have ff : (CellDirection.forward == CellDirection.forward) = true := by decide
  have fb : (CellDirection.forward == CellDirection.backward) = false := by decide
  have bf : (CellDirection.backward == CellDirection.forward) = false := by decide
  have bb : (CellDirection.backward == CellDirection.backward) = true := by decide
  have lattice (cell : Int) : tickAtPhase change.time (t.cellPhase cell) = cell * w.toInt := by
    have period : ((change.time.period globalLoop).val : ℝ) ≠ 0 := by
      exact_mod_cast (change.time.period globalLoop).property.1.ne'
    rw [Timing.cellPhase, ← phaseWidth]
    change ⌊((cell : ℝ) * ((w.toInt : ℝ) / ((change.time.period globalLoop).val : ℝ))) *
      ((change.time.period globalLoop).val : ℝ)⌋ = _
    rw [mul_assoc, div_mul_cancel₀ _ period, ← Int.cast_mul, Int.floor_intCast]
  have endpoint : (if edge.direction == .forward then travel.current.val else travel.previous.val) =
      anchor * w.toInt := by
    cases dir : edge.direction
    · have a : SampleActions t f s sample.deltas.deltaPhase true false next := by
        simpa only [dir, ff, fb] using actions
      rw [curr, phase, a.forwardEndpoint]
      simpa only [anchor, dir, ff, ↓reduceIte] using lattice (s.cell + 1)
    · have a : SampleActions t f s sample.deltas.deltaPhase false true next := by
        simpa only [dir, bf, bb] using actions
      rw [prev, a.backwardEndpoint]
      simpa only [anchor, dir, bf, Bool.false_eq_true, ↓reduceIte] using lattice s.cell
  have aligned : edge.tick.val = anchor * w.toInt := by
    apply voiceCellCrossing_atEndpoint w travel edge crossing _ anchor endpoint
    rw [prev, curr]
    exact smallPhaseStep_voice_distance config (trioOf voice) s.phase sample.modulatedPhase small
  let tick := edge.tick.weaken (reserve := arpHistory + 1)
    (Nat.add_le_add_right (Nat.le_add_left ..) 1)
  let entered := edge.previousCellTick (reserve := arpHistory) w
    (Nat.add_le_add_right (config.time.cellWidth_le_globalPeriod _) _)
  have tickAt : tick.val = anchor * w.toInt := aligned
  have enteredAt : entered.val = (anchor - 1) * w.toInt := by
    change edge.tick.val - w.toInt = _
    change edge.tick.val = anchor * w.toInt at aligned
    rw [aligned, sub_mul, one_mul]
  obtain ⟨atEdge, fires, cached, trigger, hold, subsample⟩ :=
    process_crossing_routing settings change sample state travel travelAt running clock room voice edge crossing
  rw [routedOracle_at config settings.routing voice anchor tick tickAt] at fires trigger hold
  rw [routedOracle_at config settings.routing voice (anchor - 1) entered enteredAt] at cached
  let input : PlaybackInput ℝ ℝ := ⟨config, settings.routing, processed.1.change, processed.1.controls,
    voice, envelopeSettings⟩
  change (playback input (playbackMemory t t.cellWidth s)).1 = playbackMemory t t.cellWidth next ∧
    (playback input (playbackMemory t t.cellWidth s)).2.level = next.level t
  have steady : input.change.any (·.rebased) = false := unrebased
  apply playback_matches_veil input t s next _ _ _ _ fits curve live steady phaseWidth actions
  · change PacketBoundary w f s (_ : Option VoiceCellCrossing) _ _ _
    rw [atEdge, cached]
    cases dir : edge.direction
    · have anchorAt : anchor = s.cell + 1 := by simp [anchor, dir]
      have h : edge.forgetHistory.tick.val = (s.cell + 1) * w.toInt :=
        tickAt.trans (congrArg (· * w.toInt) anchorAt)
      exact .forward edge.forgetHistory _ dir h tick.property
    · have anchorAt : anchor = s.cell := by simp [anchor, dir]
      have h : edge.forgetHistory.tick.val = s.cell * w.toInt :=
        tickAt.trans (congrArg (· * w.toInt) anchorAt)
      rw [anchorAt]
      exact .backward edge.forgetHistory dir h
  · rfl
  · change (processed.1.controls.ahd (trioOf voice)).events.subsampleTrigger = _
    rw [subsample]
    have origin : phaseAtTick change.time edge.tick.val = t.cellPhase anchor := by
      rw [aligned, Timing.cellPhase, ← phaseWidth]
      simp only [phaseAtTick, Int.cast_mul]
      ring
    rw [origin, phase]
    cases dir : edge.direction
    · have a : SampleActions t f s sample.deltas.deltaPhase true false next := by
        simpa only [dir, ff, fb] using actions
      simp only [anchor, dir, ff, fb, Bool.false_eq_true, ↓reduceIte,
        a.forwardEndpoint, sub_self]
    · have a : SampleActions t f s sample.deltas.deltaPhase false true next := by
        simpa only [dir, bf, bb] using actions
      simp only [anchor, dir, bf, bb, Bool.false_eq_true, ↓reduceIte,
        ← a.backwardEndpoint, add_sub_cancel_left]
  · change _ = ((edge.direction == .forward) && f (s.cell + 1))
    rw [trigger]
    cases dir : edge.direction
    · simp only [anchor, dir, ff, ↓reduceIte, f]
    · simp only [bf, Bool.false_and]
  · intro back
    have direction : edge.direction = .backward := by simpa using back
    change _ = f s.cell
    rw [fires]
    change f anchor = f s.cell
    simp [anchor, direction]
  · exact process_active_release settings change sample state voice running clock unmuted
  · intro fired
    have direction : edge.direction = .forward := by
      cases dir : edge.direction
      · rfl
      · rw [dir] at fired
        contradiction
    have hf : f anchor = true := by simpa [anchor, direction] using fired
    exact (hold hf direction).trans phaseWidth


end Nonagon.AHDReverse
