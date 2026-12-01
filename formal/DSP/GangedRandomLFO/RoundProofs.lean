import DSP.GangedRandomLFO.Proofs

namespace DSP.GangedRandomLFO

noncomputable section

private abbrev Finite64 (x : Float) := x.isFinite = true
private abbrev Finite32 (x : Float32) := x.isFinite = true

/-- The value of finite native round data and the native operations used to
establish its range. Rounded division is used only through its sign. -/
structure RoundNative where
  read64 : Float → ℝ
  read32 : Float32 → ℝ
  zero64 : Finite64 0 ∧ read64 0 = 0
  one64 : Finite64 1 ∧ read64 1 = 1
  lt64 : ∀ x y, Finite64 x → Finite64 y → (x < y ↔ read64 x < read64 y)
  recipPos : ∀ x, Finite64 x → Finite64 (1 / x) → 0 < read64 x → 0 < read64 (1 / x)
  ceilFinite : ∀ x, Finite64 x → Finite64 x.ceil
  narrowUnit : ∀ x, Finite64 x → 0 ≤ read64 x → read64 x ≤ 1 →
    Finite32 x.toFloat32 ∧ 0 ≤ read32 x.toFloat32 ∧ read32 x.toFloat32 ≤ 1
  uniform : ∀ seed, Finite64 (WanderingRandomLFO.drawUnit seed).1 ∧
    0 ≤ read64 (WanderingRandomLFO.drawUnit seed).1 ∧
    read64 (WanderingRandomLFO.drawUnit seed).1 < 1

def RoundNative.Unit32 (native : RoundNative) (x : Float32) : Prop :=
  Finite32 x ∧ 0 ≤ native.read32 x ∧ native.read32 x ≤ 1

/-- Headroom for the moving and waiting Box–Muller draws at their actual
call sites, including the subsequent division by sample rate. -/
def TimingHeadroom (sampleRate : Float) (timing : Timing) : Prop :=
  ∀ centerSeed rateSeed : UInt64,
    let center := (drawNormal timing.muSeconds (nonnegative timing.sigmaSeconds) centerSeed).1
    let centerRate := 1 / maximum (1 / sampleRate) (absolute center)
    let rate := (drawNormal centerRate (nonnegative timing.internalSigmaHz) rateSeed).1
    Finite64 rate ∧ Finite64 (absolute rate / sampleRate)

/-- Input and intermediate finiteness at round preparation. The lower bound
used for the measured wait is the actual rounded increment floor. -/
structure RoundHeadroom (native : RoundNative) (params : Parameters) (sampleRate : Float) : Prop where
  scaledRateFinite : Finite64 (sampleRate * 3600)
  scaledRatePositive : 0 < native.read64 (sampleRate * 3600)
  epsilonFinite : Finite64 (1 / (sampleRate * 3600))
  waitReciprocal : ∀ x, Finite64 x → native.read64 (1 / (sampleRate * 3600)) ≤ native.read64 x →
    Finite64 (1 / x)
  waiting : TimingHeadroom sampleRate params.waiting
  moving : TimingHeadroom sampleRate params.moving
  targets : ∀ centerSeed valueSeed : UInt64,
    Finite64 (drawNormal (WanderingRandomLFO.drawUnit centerSeed).1
      (nonnegative params.targetInternalSigma.toFloat) valueSeed).1

private theorem clipped_unit (native : RoundNative) (x : Float) (finite : Finite64 x) :
    native.Unit32 (unit x).toFloat32 := by
  unfold unit
  split
  · exact native.narrowUnit 0 native.zero64.1 (by rw [native.zero64.2]) (by rw [native.zero64.2]; norm_num)
  · rename_i notBelow
    split
    · exact native.narrowUnit 1 native.one64.1 (by rw [native.one64.2]; norm_num) (by rw [native.one64.2])
    · rename_i notAbove
      have hlo := not_lt.mp (fun h => notBelow ((native.lt64 x 0 finite native.zero64.1).2 h))
      have hhi := not_lt.mp (fun h => notAbove ((native.lt64 1 x native.one64.1 finite).2 h))
      exact native.narrowUnit x finite (native.zero64.2 ▸ hlo) (native.one64.2 ▸ hhi)

private theorem maximum_lower (native : RoundNative) (x y : Float)
    (hx : Finite64 x) (hy : Finite64 y) :
    Finite64 (maximum x y) ∧ native.read64 x ≤ native.read64 (maximum x y) := by
  unfold maximum
  split
  · rename_i h
    exact ⟨hy, ((native.lt64 x y hx hy).1 h).le⟩
  · exact ⟨hx, le_rfl⟩

private theorem run_bind {S A B : Type} (action : StateM S A) (next : A → StateM S B) (state : S) :
    (action >>= next).run state = (next (action.run state).1).run (action.run state).2 := rfl

private theorem run_modify {S : Type} (f : S → S) (s : S) :
    ((modify f : StateM S PUnit).run s).2 = f s := rfl

private theorem id_pure {A : Type} (a : A) : (pure a : Id A) = a := rfl
private theorem id_bind {A B : Type} (a : Id A) (f : A → Id B) : a >>= f = f a := rfl

private theorem run_normal (mean deviation : Float) (state : RoundState) :
    (normal mean deviation).run state = ((drawNormal mean deviation state.seed).1,
      { state with seed := (drawNormal mean deviation state.seed).2 }) := by
  change (let (value, seed) := drawNormal mean deviation state.seed
    (value, { state with seed })) = _
  cases drawNormal mean deviation state.seed
  rfl

private theorem run_uniform (state : RoundState) :
    uniform.run state = ((WanderingRandomLFO.drawUnit state.seed).1,
      { state with seed := (WanderingRandomLFO.drawUnit state.seed).2 }) := rfl

private theorem uniform_state (state : RoundState) :
    ∃ seed, (uniform.run state).2 = { state with seed } := by
  rw [run_uniform]
  exact ⟨_, rfl⟩

private theorem uniform_shape (native : RoundNative) (state : RoundState) :
    native.Unit32 (uniform.run state).1.toFloat32 := by
  obtain ⟨finite, lower, upper⟩ := native.uniform state.seed
  rw [run_uniform]
  exact native.narrowUnit _ finite lower upper.le

private theorem forLanes_preserves (count : Fin 5) (step : Lane → StateM RoundState PUnit)
    (P : RoundState → Prop) (preserve : ∀ s i, P s → P ((step i).run s).2)
    (s : RoundState) (hs : P s) : P (((forLanes count step).run s).2) := by
  suffices ∀ (n : Nat) (a : Fin n → Lane) (s : RoundState) (u : PUnit),
      P s → P (((Fin.foldlM n (fun _ i => step (a i)) u).run s).2) by
    exact this _ _ _ _ hs
  intro n
  induction n with
  | zero => intro a s u hs; rw [Fin.foldlM_zero]; exact hs
  | succ n ih =>
    intro a s u hs
    rw [Fin.foldlM_succ, run_bind]
    exact ih (fun i => a i.succ) _ _ (preserve s (a 0) hs)

private theorem forLanes_writes {A : Type} (count : Fin 5) (lane : Lane) (active : lane.val < count.val)
    (step : Lane → StateM RoundState PUnit) (observe : RoundState → A) (P : A → Prop)
    (writes : ∀ s, P (observe ((step lane).run s).2))
    (other : ∀ s i, i ≠ lane → observe ((step i).run s).2 = observe s)
    (state : RoundState) : P (observe ((forLanes count step).run state).2) := by
  suffices ∀ (n : Nat) (a : Fin n → Lane) (s : RoundState) (u : PUnit),
      ((∃ i, a i = lane) ∨ P (observe s)) →
      P (observe ((Fin.foldlM n (fun _ i => step (a i)) u).run s).2) by
    exact this _ _ _ _ (Or.inl ⟨⟨lane.val, active⟩, rfl⟩)
  intro n
  induction n with
  | zero =>
    intro a s u h
    rw [Fin.foldlM_zero]
    rcases h with ⟨i, _⟩ | h
    · exact Fin.elim0 i
    · exact h
  | succ n ih =>
    intro a s u h
    rw [Fin.foldlM_succ, run_bind]
    apply ih (fun i => a i.succ)
    by_cases eq : a 0 = lane
    · rw [eq]
      exact Or.inr (writes s)
    · rcases h with ⟨i, hit⟩ | old
      · exact Fin.cases (fun h => False.elim (eq h)) (fun j h => Or.inl ⟨j, h⟩) i hit
      · exact Or.inr (by rw [other s (a 0) eq]; exact old)

private theorem get_set_other {A : Type} (xs : Vector A 4) (i j : Lane) (x : A) (h : i ≠ j) :
    (xs.set i.val x i.isLt).get j = xs.get j :=
  Vector.getElem_set_ne i.isLt j.isLt (fun eq => h (Fin.ext eq))

private theorem get_set_same {A : Type} (xs : Vector A 4) (i : Lane) (x : A) :
    (xs.set i.val x i.isLt).get i = x :=
  Vector.getElem_set_self i.isLt

private theorem sampleTargets_from_center (native : RoundNative) (count : Fin 5) (lane : Lane)
    (active : lane.val < count.val) (center deviation : Float)
    (finiteDraw : ∀ seed, Finite64 (drawNormal center deviation seed).1)
    (source : Bool) (state before : RoundState)
    (prior : before.source = state.source ∧ before.target = state.target ∧ before.shape = state.shape ∧
      before.waitingIncrement = state.waitingIncrement ∧ before.movingIncrement = state.movingIncrement) :
    let action := forLanes count fun lane => do
      let value ← normal center deviation
      let target := (unit value).toFloat32
      modify fun s =>
        if source then { s with source := s.source.set lane.val target lane.isLt }
        else { s with target := s.target.set lane.val target lane.isLt }
    let next := (action.run before).2
    (if source then native.Unit32 (next.source.get lane) else native.Unit32 (next.target.get lane)) ∧
    (if source then next.target = state.target else next.source = state.source) ∧
    next.shape = state.shape ∧ next.waitingIncrement = state.waitingIncrement ∧
    next.movingIncrement = state.movingIncrement := by
  cases source <;> simp only [Bool.false_eq_true, if_false, if_true] <;> constructor
  case false.left =>
    refine forLanes_writes count lane active _ (fun s => s.target.get lane) native.Unit32 ?_ ?_ _
    · intro s
      simpa only [run_bind, run_normal, run_modify, get_set_same] using
        clipped_unit native _ (finiteDraw s.seed)
    · intro s i hi
      simp only [run_bind, run_normal, run_modify, get_set_other _ _ _ _ hi]
  case false.right =>
    refine forLanes_preserves count _ (fun s => s.source = state.source ∧ s.shape = state.shape ∧
      s.waitingIncrement = state.waitingIncrement ∧ s.movingIncrement = state.movingIncrement) ?_ _ ?_
    · intro s i h
      simpa only [run_bind, run_normal, run_modify] using h
    · exact ⟨prior.1, prior.2.2.1, prior.2.2.2.1, prior.2.2.2.2⟩
  case true.left =>
    refine forLanes_writes count lane active _ (fun s => s.source.get lane) native.Unit32 ?_ ?_ _
    · intro s
      simpa only [run_bind, run_normal, run_modify, get_set_same] using
        clipped_unit native _ (finiteDraw s.seed)
    · intro s i hi
      simp only [run_bind, run_normal, run_modify, get_set_other _ _ _ _ hi]
  case true.right =>
    refine forLanes_preserves count _ (fun s => s.target = state.target ∧ s.shape = state.shape ∧
      s.waitingIncrement = state.waitingIncrement ∧ s.movingIncrement = state.movingIncrement) ?_ _ ?_
    · intro s i h
      simpa only [run_bind, run_normal, run_modify] using h
    · exact ⟨prior.2.1, prior.2.2.1, prior.2.2.2.1, prior.2.2.2.2⟩

private theorem sampleTargets_after_draw (native : RoundNative) (count : Fin 5) (lane : Lane)
    (active : lane.val < count.val) (draw : StateM RoundState Float) (deviation : Float)
    (drawOk : ∀ s seed, Finite64 (drawNormal (draw.run s).1 deviation seed).1)
    (drawState : ∀ s, ∃ seed, (draw.run s).2 = { s with seed })
    (source : Bool) (state : RoundState) :
    let action : StateM RoundState PUnit := do
      let center ← draw
      forLanes count fun lane => do
        let value ← normal center deviation
        let target := (unit value).toFloat32
        modify fun s =>
          if source then { s with source := s.source.set lane.val target lane.isLt }
          else { s with target := s.target.set lane.val target lane.isLt }
    let next := (action.run state).2
    (if source then native.Unit32 (next.source.get lane) else native.Unit32 (next.target.get lane)) ∧
    (if source then next.target = state.target else next.source = state.source) ∧
    next.shape = state.shape ∧ next.waitingIncrement = state.waitingIncrement ∧
    next.movingIncrement = state.movingIncrement := by
  have prior : let before := (draw.run state).2
      before.source = state.source ∧ before.target = state.target ∧ before.shape = state.shape ∧
      before.waitingIncrement = state.waitingIncrement ∧ before.movingIncrement = state.movingIncrement := by
    obtain ⟨seed, uniformState⟩ := drawState state
    dsimp only
    rw [uniformState]
    exact ⟨rfl, rfl, rfl, rfl, rfl⟩
  simpa only [run_bind] using
    sampleTargets_from_center native count lane active _ _ (drawOk state) source state (draw.run state).2 prior

private theorem sampleTargets_run (native : RoundNative) (params : Parameters) (sampleRate : Float)
    (safe : RoundHeadroom native params sampleRate) (count : Fin 5) (lane : Lane)
    (active : lane.val < count.val) (source : Bool) (state : RoundState) :
    let next := ((sampleTargets count params.targetInternalSigma source).run state).2
    (if source then native.Unit32 (next.source.get lane) else native.Unit32 (next.target.get lane)) ∧
    (if source then next.target = state.target else next.source = state.source) ∧
    next.shape = state.shape ∧ next.waitingIncrement = state.waitingIncrement ∧
    next.movingIncrement = state.movingIncrement :=
  sampleTargets_after_draw native count lane active uniform (nonnegative params.targetInternalSigma.toFloat)
    (fun s seed => by rw [run_uniform]; exact safe.targets s.seed seed) uniform_state source state

private theorem sampleTiming_run (native : RoundNative) (params : Parameters) (sampleRate : Float)
    (safe : RoundHeadroom native params sampleRate) (count : Fin 5) (lane : Lane)
    (active : lane.val < count.val) (timing : Timing) (draws : TimingHeadroom sampleRate timing)
    (waiting : Bool) (state : RoundState) :
    let next := ((sampleTiming count sampleRate timing waiting).run state).2
    let increment := if waiting then next.waitingIncrement.get lane else next.movingIncrement.get lane
    (Finite64 increment ∧ native.read64 (1 / (sampleRate * 3600)) ≤ native.read64 increment) ∧
    (if waiting then next.movingIncrement = state.movingIncrement
      else next.waitingIncrement = state.waitingIncrement) ∧
    next.source = state.source ∧ next.target = state.target ∧ next.shape = state.shape := by
  have sampled : ∀ seed : UInt64,
      let center := (drawNormal timing.muSeconds (nonnegative timing.sigmaSeconds) state.seed).1
      let centerRate := 1 / maximum (1 / sampleRate) (absolute center)
      let rate := (drawNormal centerRate (nonnegative timing.internalSigmaHz) seed).1
      let inc := maximum (1 / (sampleRate * 3600)) (absolute rate / sampleRate)
      Finite64 inc ∧ native.read64 (1 / (sampleRate * 3600)) ≤ native.read64 inc := by
    intro seed
    exact maximum_lower native _ _ safe.epsilonFinite (draws state.seed seed).2
  let Good (inc : Float) := Finite64 inc ∧ native.read64 (1 / (sampleRate * 3600)) ≤ native.read64 inc
  cases waiting <;> simp only [sampleTiming, run_bind, Bool.false_eq_true, if_false, if_true] <;> constructor
  case false.left =>
    refine forLanes_writes count lane active _ (fun s => s.movingIncrement.get lane) Good ?_ ?_ _
    · intro s
      simpa only [Good, run_bind, run_normal, run_modify, get_set_same] using sampled s.seed
    · intro s i hi
      simp only [run_bind, run_normal, run_modify, get_set_other _ _ _ _ hi]
  case false.right =>
    refine forLanes_preserves count _ (fun s => s.waitingIncrement = state.waitingIncrement ∧
      s.source = state.source ∧ s.target = state.target ∧ s.shape = state.shape) ?_ _ ?_
    · intro s i h
      simpa only [run_bind, run_normal, run_modify] using h
    · rw [run_normal]
      exact ⟨rfl, rfl, rfl, rfl⟩
  case true.left =>
    refine forLanes_writes count lane active _ (fun s => s.waitingIncrement.get lane) Good ?_ ?_ _
    · intro s
      simpa only [Good, run_bind, run_normal, run_modify, get_set_same] using sampled s.seed
    · intro s i hi
      simp only [run_bind, run_normal, run_modify, get_set_other _ _ _ _ hi]
  case true.right =>
    refine forLanes_preserves count _ (fun s => s.movingIncrement = state.movingIncrement ∧
      s.source = state.source ∧ s.target = state.target ∧ s.shape = state.shape) ?_ _ ?_
    · intro s i h
      simpa only [run_bind, run_normal, run_modify] using h
    · rw [run_normal]
      exact ⟨rfl, rfl, rfl, rfl⟩

private theorem sampleShapes_from_uniform (native : RoundNative) (count : Fin 5) (lane : Lane)
    (active : lane.val < count.val) (draw : StateM RoundState Float)
    (drawUnit : ∀ s, native.Unit32 (draw.run s).1.toFloat32)
    (drawState : ∀ s, ∃ seed, (draw.run s).2 = { s with seed }) (state : RoundState) :
    let action := forLanes count fun lane => do
      let shape ← draw
      modify fun s => { s with shape := s.shape.set lane.val shape.toFloat32 lane.isLt }
    let next := (action.run state).2
    native.Unit32 (next.shape.get lane) ∧
    next.source = state.source ∧ next.target = state.target ∧
    next.waitingIncrement = state.waitingIncrement ∧ next.movingIncrement = state.movingIncrement := by
  constructor
  · refine forLanes_writes count lane active _ (fun s => s.shape.get lane) native.Unit32 ?_ ?_ _
    · intro s
      simpa only [run_bind, run_modify, get_set_same] using drawUnit s
    · intro s i hi
      obtain ⟨seed, uniformState⟩ := drawState s
      simp only [run_bind, run_modify, get_set_other _ _ _ _ hi, uniformState]
  · refine forLanes_preserves count _ (fun s => s.source = state.source ∧ s.target = state.target ∧
      s.waitingIncrement = state.waitingIncrement ∧ s.movingIncrement = state.movingIncrement) ?_ _ ?_
    · intro s i h
      obtain ⟨seed, uniformState⟩ := drawState s
      simpa only [run_bind, run_modify, uniformState] using h
    · exact ⟨rfl, rfl, rfl, rfl⟩

private theorem sampleShapes_run (native : RoundNative) (count : Fin 5) (lane : Lane)
    (active : lane.val < count.val) (state : RoundState) :
    let next := ((sampleShapes count).run state).2
    native.Unit32 (next.shape.get lane) ∧
    next.source = state.source ∧ next.target = state.target ∧
    next.waitingIncrement = state.waitingIncrement ∧ next.movingIncrement = state.movingIncrement :=
  sampleShapes_from_uniform native count lane active uniform (uniform_shape native) uniform_state state

/-- Measuring preserves the lane data and initializes the cursor for a
round that starts at its beginning. Each measured wait comes from that lane. -/
theorem measureRound_playback (count : Fin 5) (lane : Lane) (active : lane.val < count.val)
    (state : RoundState) :
    let next := ((measureRound ⟨count⟩).run state).2
    next.waitingSamples.get lane = (1 / state.waitingIncrement.get lane).ceil ∧
    next.source = state.source ∧ next.target = state.target ∧ next.shape = state.shape ∧
    next.waitingIncrement = state.waitingIncrement ∧ next.movingIncrement = state.movingIncrement ∧
    next.initialFrameStart.val = 0 ∧ next.initialPosition.val = 0 := by
  unfold measureRound
  simp only [run_bind]
  have preserved : let next := ((measureRound ⟨count⟩).run state).2
      next.source = state.source ∧ next.target = state.target ∧ next.shape = state.shape ∧
      next.waitingIncrement = state.waitingIncrement ∧ next.movingIncrement = state.movingIncrement ∧
      next.initialFrameStart.val = 0 ∧ next.initialPosition.val = 0 := by
    simp only [measureRound, run_bind]
    refine forLanes_preserves count _ (fun s => s.source = state.source ∧ s.target = state.target ∧
      s.shape = state.shape ∧ s.waitingIncrement = state.waitingIncrement ∧
      s.movingIncrement = state.movingIncrement ∧ s.initialFrameStart.val = 0 ∧
      s.initialPosition.val = 0) ?_ _ ?_
    · intro s i h
      simpa only [run_modify] using h
    · exact ⟨rfl, rfl, rfl, rfl, rfl, rfl, rfl⟩
  refine ⟨?_, preserved⟩
  rw [← preserved.2.2.2.1]
  refine forLanes_writes count lane active _
    (fun s => (s.waitingIncrement.get lane, s.waitingSamples.get lane))
    (fun p => p.2 = (1 / p.1).ceil) ?_ ?_ _
  · intro s
    simp only [run_modify, get_set_same]
  · intro s i hi
    simp only [run_modify, get_set_other _ _ _ _ hi]

structure PreparedLane (native : RoundNative) (round : RoundState) (lane : Lane) : Prop where
  source : native.Unit32 (round.source.get lane)
  target : native.Unit32 (round.target.get lane)
  shape : native.Unit32 (round.shape.get lane)
  waitFinite : Finite64 (round.waitingSamples.get lane)
  moveFinite : Finite64 (round.movingIncrement.get lane)
  moveNonneg : 0 ≤ native.read64 (round.movingIncrement.get lane)

private theorem setInitialPosition_preserves (native : RoundNative) (state : RoundState)
    (lane : Lane) (phase : Float) (prior : PreparedLane native state lane) :
    PreparedLane native ((setInitialPosition phase).run state).2 lane := by
  unfold setInitialPosition
  simp only [run_modify]
  cases startupFloatCoordinates phase state.roundSamples with
  | mk start position =>
    cases boundedStartup start position with
    | mk start' position' =>
      exact ⟨prior.source, prior.target, prior.shape, prior.waitFinite, prior.moveFinite, prior.moveNonneg⟩

private theorem finishRound_after_draw (native : RoundNative) (lane : Lane) (initial : Bool)
    (draw : StateM RoundState Float) (drawState : ∀ s, ∃ seed, (draw.run s).2 = { s with seed })
    (measured : RoundState) (oldTarget : Float32) (prepared : PreparedLane native measured lane)
    (later : initial = false → measured.source.get lane = oldTarget ∧
      measured.initialFrameStart.val = 0 ∧ measured.initialPosition.val = 0) :
    let next := ((if initial then do
      let phase ← draw
      setInitialPosition phase
    else pure ()).run measured).2
    PreparedLane native next lane ∧ (initial = false →
      next.source.get lane = oldTarget ∧ next.initialFrameStart.val = 0 ∧ next.initialPosition.val = 0) := by
  cases initial
  · exact ⟨prepared, later⟩
  · have seeded : PreparedLane native (draw.run measured).2 lane := by
      obtain ⟨seed, uniformState⟩ := drawState measured
      rw [uniformState]
      exact ⟨prepared.source, prepared.target, prepared.shape, prepared.waitFinite,
        prepared.moveFinite, prepared.moveNonneg⟩
    simp only [if_true, run_bind]
    exact ⟨setInitialPosition_preserves native _ lane _ seeded, by simp⟩

private theorem finishRound_playback (native : RoundNative) (lane : Lane) (initial : Bool)
    (measured : RoundState) (oldTarget : Float32) (prepared : PreparedLane native measured lane)
    (later : initial = false → measured.source.get lane = oldTarget ∧
      measured.initialFrameStart.val = 0 ∧ measured.initialPosition.val = 0) :
    let next := ((if initial then do
      let phase ← uniform
      setInitialPosition phase
    else pure ()).run measured).2
    PreparedLane native next lane ∧ (initial = false →
      next.source.get lane = oldTarget ∧ next.initialFrameStart.val = 0 ∧ next.initialPosition.val = 0) :=
  finishRound_after_draw native lane initial uniform uniform_state measured oldTarget prepared later

private theorem run_round_stages (initial : Bool)
    (sampleSource copySource wait move target shapes measure startup : StateM RoundState PUnit)
    (state : RoundState) :
    let sourced := ((if initial then sampleSource else copySource).run state).2
    let timedWaiting := (wait.run sourced).2
    let timedMoving := (move.run timedWaiting).2
    let targeted := (target.run timedMoving).2
    let shaped := (shapes.run targeted).2
    let measured := (measure.run shaped).2
    let finish := ((if initial then startup else pure ()).run measured).2
    ((prepareRoundWith initial sampleSource copySource wait move target shapes measure startup).run state).2 =
      finish := by
  cases initial <;> simp [prepareRoundWith, id_bind, id_pure]

/-- Preparation establishes the lane premises for exact playback. Later
rounds start at cursor zero and carry over the previous round's target. -/
theorem prepareRound_playback (native : RoundNative) (input : RoundInput) (state : RoundState)
    (safe : RoundHeadroom native input.parameters input.sampleRate)
    (lane : Lane) (active : lane.val < input.count.val)
    (previous : input.initial = false → native.Unit32 (state.target.get lane)) :
    let next := ((prepareRound input).run state).2
    PreparedLane native next lane ∧ (input.initial = false →
      next.source.get lane = state.target.get lane ∧
      next.initialFrameStart.val = 0 ∧ next.initialPosition.val = 0) := by
  let starting : StateM RoundState PUnit := if input.initial then
    sampleTargets input.count input.parameters.targetInternalSigma true
    else modify fun s => { s with source := s.target }
  let sourced := (starting.run state).2
  let timedWaiting := ((sampleTiming input.count input.sampleRate input.parameters.waiting true).run sourced).2
  let timedMoving := ((sampleTiming input.count input.sampleRate input.parameters.moving false).run timedWaiting).2
  let targeted := ((sampleTargets input.count input.parameters.targetInternalSigma false).run timedMoving).2
  let shaped := ((sampleShapes input.count).run targeted).2
  let measuredState := ((measureRound ⟨input.count⟩).run shaped).2
  let finish := ((if input.initial then do
    let phase ← uniform
    setInitialPosition phase
  else pure ()).run measuredState).2
  simp only [prepareRound, run_round_stages]
  change PreparedLane native finish lane ∧ (input.initial = false →
    finish.source.get lane = state.target.get lane ∧
    finish.initialFrameStart.val = 0 ∧ finish.initialPosition.val = 0)
  have aSource : native.Unit32 (sourced.source.get lane) := by
    cases h : input.initial
    · simpa only [sourced, starting, h, Bool.false_eq_true, if_false, run_modify] using previous h
    · simpa [sourced, starting, h] using
        (sampleTargets_run native _ _ safe _ lane active true state).1
  have aSourceCopy (h : input.initial = false) : sourced.source.get lane = state.target.get lane := by
    simp only [sourced, starting, h, Bool.false_eq_true, if_false, run_modify]
  have wait := sampleTiming_run native _ _ safe _ lane active _ safe.waiting true sourced
  have move := sampleTiming_run native _ _ safe _ lane active _ safe.moving false timedWaiting
  have target := sampleTargets_run native _ _ safe _ lane active false timedMoving
  have shape := sampleShapes_run native _ lane active targeted
  have measured := measureRound_playback input.count lane active shaped
  have sourceEq : measuredState.source = sourced.source :=
    measured.2.1.trans (shape.2.1.trans (target.2.1.trans (move.2.2.1.trans wait.2.2.1)))
  have targetEq : measuredState.target = targeted.target := measured.2.2.1.trans shape.2.2.1
  have shapeEq : measuredState.shape = shaped.shape := measured.2.2.2.1
  have waitEq : shaped.waitingIncrement = timedWaiting.waitingIncrement :=
    shape.2.2.2.1.trans (target.2.2.2.1.trans move.2.1)
  have moveEq : measuredState.movingIncrement = timedMoving.movingIncrement :=
    measured.2.2.2.2.2.1.trans (shape.2.2.2.2.trans target.2.2.2.2)
  have epsilonPos := native.recipPos _ safe.scaledRateFinite safe.epsilonFinite safe.scaledRatePositive
  have prepared : PreparedLane native measuredState lane := by
    refine ⟨?_, ?_, ?_, ?_, ?_, ?_⟩
    · rw [sourceEq]; exact aSource
    · rw [targetEq]; exact target.1
    · rw [shapeEq]; exact shape.1
    · rw [measured.1, waitEq]
      exact native.ceilFinite _ (safe.waitReciprocal _ wait.1.1 wait.1.2)
    · rw [moveEq]; exact move.1.1
    · rw [moveEq]; exact (epsilonPos.le.trans move.1.2)
  refine finishRound_playback native lane input.initial measuredState (state.target.get lane) prepared ?_
  intro h
  exact ⟨by rw [sourceEq, aSourceCopy h], measured.2.2.2.2.2.2.1, measured.2.2.2.2.2.2.2⟩

end
end DSP.GangedRandomLFO
