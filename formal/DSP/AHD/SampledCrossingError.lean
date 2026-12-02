import DSP.AHD.CrossingError
import DSP.AHD.PhaseModulatedRewind
import DSP.AHD.SampledSegmentError

namespace DSP.AHD.CrossingError

open Analog SegmentError

noncomputable section

/-- Rescale progress to the timing of one sample. Age after decay is
already in global phase units. -/
private def rescale (a h d w x : ℝ) : ℝ :=
  min x 1 / a + (min (max x 1) (1 + w) - 1) * h +
    (min (max x (1 + w)) (2 + w) - (1 + w)) / d + (max x (2 + w) - (2 + w))

private theorem rescale_injective {a h d w : ℝ} (ha : 0 < a) (hh : 0 < h) (hd : 0 < d)
    (hw : 0 ≤ w) : Function.Injective (rescale a h d w) := by
  have aOrder : (1 : ℝ) ≤ 1 + w := by linarith
  have dOrder : 1 + w ≤ 2 + w := by linarith
  have parts (x : ℝ) :
      min x 1 + min (max x 1) (1 + w) + min (max x (1 + w)) (2 + w) + max x (2 + w) =
        x + 1 + (1 + w) + (2 + w) := by
    have h := min_add_max (max x 1) (1 + w)
    have d := min_add_max (max x (1 + w)) (2 + w)
    rw [max_assoc, max_eq_right aOrder] at h
    rw [max_assoc, max_eq_right dOrder] at d
    linarith only [min_add_max x (1 : ℝ), h, d]
  apply StrictMono.injective
  intro x y xy
  have al := div_le_div_of_nonneg_right (min_le_min_right (1 : ℝ) xy.le) ha.le
  have hl := mul_le_mul_of_nonneg_right
    (sub_le_sub_right (min_le_min_right (1 + w) (max_le_max_right (1 : ℝ) xy.le)) 1) hh.le
  have dl := div_le_div_of_nonneg_right
    (sub_le_sub_right (min_le_min_right (2 + w) (max_le_max_right (1 + w) xy.le)) (1 + w)) hd.le
  have il := max_le_max_right (2 + w) xy.le
  by_contra! flat
  unfold rescale at flat
  have aEq := (div_left_inj' ha.ne').mp (le_antisymm al (by linarith only [flat, hl, dl, il]))
  have hEq : (min (max x 1) (1 + w) - 1) = min (max y 1) (1 + w) - 1 :=
    mul_right_cancel₀ hh.ne' (le_antisymm hl (by linarith only [flat, al, dl, il]))
  have dEq := (div_left_inj' hd.ne').mp (le_antisymm dl (by linarith only [flat, al, hl, il]))
  have iEq := le_antisymm il (by linarith only [flat, al, hl, dl])
  linarith only [parts x, parts y, aEq, hEq, dEq, iEq, xy]

private theorem rescale_core (s : Memory ℝ) (a h d w : ℝ) (valid : ValidCore s)
    (hw : 0 ≤ w) :
    rescale a h d w (phaseAt (integratedTiming w) s) =
      phaseAt ⟨0, a, h * w, d⟩ s := by
  rcases valid.stage with stage | stage | stage | stage
  · have low : s.position ≤ 1 := valid.positionAtMostOne
    have mid : s.position ≤ 1 + w := by linarith
    have high : s.position ≤ 2 + w := by linarith
    simp only [phaseAt, integratedTiming, rescale, stage, if_true, div_one]
    rw [min_eq_left low, max_eq_right low, min_eq_left (by linarith : 1 ≤ 1 + w),
      max_eq_right mid, min_eq_left (by linarith : 1 + w ≤ 2 + w), max_eq_right high]
    ring
  · have lo : 1 ≤ 1 + s.position * w := by linarith [mul_nonneg valid.positionNonneg hw]
    have hi : 1 + s.position * w ≤ 1 + w := by
      linarith [mul_le_mul_of_nonneg_right valid.positionAtMostOne hw]
    simp only [phaseAt, integratedTiming, rescale, stage, (by decide : hold ≠ attack),
      if_true, if_false, div_one]
    rw [min_eq_right lo, max_eq_left lo, min_eq_left hi, max_eq_right hi,
      min_eq_left (by linarith : 1 + w ≤ 2 + w), max_eq_right (by linarith : _ ≤ 2 + w)]
    ring
  · have lo : 1 + w ≤ 1 + w + s.position := by linarith [valid.positionNonneg]
    have aLo : 1 ≤ 1 + w + s.position := by linarith
    have hi : 1 + w + s.position ≤ 2 + w := by linarith [valid.positionAtMostOne]
    simp only [phaseAt, integratedTiming, rescale, stage, (by decide : decay ≠ attack),
      (by decide : decay ≠ hold), if_true, if_false, div_one]
    rw [min_eq_right aLo, max_eq_left aLo, min_eq_right lo, max_eq_left lo,
      min_eq_left hi, max_eq_right hi]
    ring
  · have lo : 2 + w ≤ 1 + w + 1 + s.idlePhase := by linarith [valid.idleAge stage]
    have aLo : 1 ≤ 1 + w + 1 + s.idlePhase := by linarith
    have dLo : 1 + w ≤ 1 + w + 1 + s.idlePhase := by linarith
    simp only [phaseAt, integratedTiming, rescale, stage, (by decide : idle ≠ attack),
      (by decide : idle ≠ hold), (by decide : idle ≠ decay), if_false, div_one]
    rw [min_eq_right aLo, max_eq_left aLo, min_eq_right dLo, max_eq_left dLo,
      min_eq_right lo, max_eq_left lo]
    ring

/-- Progress while active, followed by elapsed global phase while armed idle. -/
def Controls.playbackPhase (c : Controls) (trigger initial w q : ℝ) : ℝ :=
  let seg := c.segment trigger initial w
  if q ≤ seg.decayEnd c then c.integratedPhase trigger initial w q
  else 2 + w + (q - seg.decayEnd c)

private theorem rescale_clock (c : Controls) (trigger initial w q a h d : ℝ)
    (init : initial ≤ 1) (hw : 0 ≤ w) :
    let seg := c.segment trigger initial w
    rescale a h d w (Controls.playbackPhase c trigger initial w q) =
      (initial + (c.attack (min q seg.attackEnd) - c.attack trigger)) / a +
      (c.hold (min (max q seg.attackEnd) seg.holdEnd) - c.hold seg.attackEnd) * h +
      (c.decay (min (max q seg.holdEnd) (seg.decayEnd c)) - c.decay seg.holdEnd) / d +
      (max q (seg.decayEnd c) - seg.decayEnd c) := by
  let seg := c.segment trigger initial w
  let rise := initial + (c.attack q - c.attack trigger)
  let plateau := 1 + (c.hold q - c.hold seg.attackEnd)
  let fall := 1 + w + (c.decay q - c.decay seg.holdEnd)
  have ah : seg.attackEnd ≤ seg.holdEnd := (c.segment_ordered trigger initial w init hw).2
  have hd := seg.holdEnd_le_decayEnd c
  have attackTotal : c.attack seg.attackEnd - c.attack trigger = 1 - initial :=
    c.attackEnd_progress trigger initial w
  have peak : initial + (c.attack seg.attackEnd - c.attack trigger) = 1 := by linarith
  have holdTotal : c.hold seg.holdEnd - c.hold seg.attackEnd = w := c.holdEnd_progress trigger initial w
  have decayTotal := seg.decayEnd_progress c
  have bounds : (1 : ℝ) ≤ 1 + w := by linarith
  have bounds' : 1 + w ≤ 2 + w := by linarith
  change rescale a h d w
    (if q ≤ seg.decayEnd c then
      (if q ≤ seg.attackEnd then rise else if q ≤ seg.holdEnd then plateau else fall)
      else 2 + w + (q - seg.decayEnd c)) =
    (initial + (c.attack (min q seg.attackEnd) - c.attack trigger)) / a +
      (c.hold (min (max q seg.attackEnd) seg.holdEnd) - c.hold seg.attackEnd) * h +
      (c.decay (min (max q seg.holdEnd) (seg.decayEnd c)) - c.decay seg.holdEnd) / d +
      (max q (seg.decayEnd c) - seg.decayEnd c)
  by_cases attackSide : q ≤ seg.attackEnd
  · have lo : rise ≤ 1 := by
      dsimp [rise]
      linarith only [attackTotal, c.attack.monotone attackSide]
    simp only [if_pos (attackSide.trans (ah.trans hd)), if_pos attackSide, rescale,
      min_eq_left lo, max_eq_right lo, min_eq_left bounds,
      max_eq_right (lo.trans bounds), min_eq_left bounds', max_eq_right (lo.trans (bounds.trans bounds')),
      min_eq_left attackSide, max_eq_right attackSide, min_eq_left ah,
      max_eq_right (attackSide.trans ah), min_eq_left hd, max_eq_right (attackSide.trans (ah.trans hd)),
      sub_self, zero_mul, zero_div, add_zero, rise]
  · have after := le_of_not_ge attackSide
    by_cases holdSide : q ≤ seg.holdEnd
    · have lo : 1 ≤ plateau := by dsimp [plateau]; linarith only [c.hold.monotone after]
      have hi : plateau ≤ 1 + w := by
        dsimp [plateau]
        linarith only [holdTotal, c.hold.monotone holdSide]
      simp only [if_pos (holdSide.trans hd), if_neg attackSide, if_pos holdSide, rescale,
        min_eq_right lo, max_eq_left lo, min_eq_left hi, max_eq_right hi, min_eq_left bounds',
        max_eq_right (hi.trans bounds'), min_eq_right after, max_eq_left after,
        min_eq_left holdSide, max_eq_right holdSide, min_eq_left hd, max_eq_right (holdSide.trans hd),
        sub_self, zero_div, add_zero, peak, plateau]
      ring
    · have past := le_of_not_ge holdSide
      by_cases decaySide : q ≤ seg.decayEnd c
      · have lo : 1 + w ≤ fall := by dsimp [fall]; linarith only [c.decay.monotone past]
        have hi : fall ≤ 2 + w := by dsimp [fall]; linarith only [decayTotal, c.decay.monotone decaySide]
        simp only [if_pos decaySide, if_neg attackSide, if_neg holdSide, rescale,
          min_eq_right (bounds.trans lo), max_eq_left (bounds.trans lo), min_eq_right lo,
          max_eq_left lo, min_eq_left hi, max_eq_right hi, min_eq_right after,
          max_eq_left after, min_eq_right past, max_eq_left past, min_eq_left decaySide,
          max_eq_right decaySide, peak, holdTotal, sub_self, add_zero, fall]
        ring
      · let age := 2 + w + (q - seg.decayEnd c)
        have lo : 2 + w ≤ age := by dsimp [age]; linarith [le_of_not_ge decaySide]
        change rescale a h d w (if q ≤ seg.decayEnd c then _ else age) = _
        simp only [if_neg decaySide, rescale, min_eq_right ((bounds.trans bounds').trans lo),
          max_eq_left ((bounds.trans bounds').trans lo), min_eq_right (bounds'.trans lo),
          max_eq_left (bounds'.trans lo), min_eq_right lo, max_eq_left lo, min_eq_right after,
          max_eq_left after, min_eq_right past, max_eq_left past, min_eq_right (le_of_not_ge decaySide),
          max_eq_left (le_of_not_ge decaySide), peak, holdTotal, decayTotal, age]
        ring

/-- The rates seen by the shared integrator during a sample, expressed as
affine increments of the three progress clocks on that sample. -/
structure CellClocks (c : Controls) (lo hi : ℝ) (i : Input ℝ) : Prop where
  attackPos : 0 < i.attackIncrement
  holdPos : 0 < i.holdLoops
  decayPos : 0 < i.decayIncrement
  attack : ∀ p ∈ Set.Icc lo hi, ∀ q ∈ Set.Icc lo hi,
    c.attack q - c.attack p = (q - p) * i.attackIncrement
  hold : ∀ p ∈ Set.Icc lo hi, ∀ q ∈ Set.Icc lo hi,
    c.hold q - c.hold p = (q - p) / i.holdLoops
  decay : ∀ p ∈ Set.Icc lo hi, ∀ q ∈ Set.Icc lo hi,
    c.decay q - c.decay p = (q - p) * i.decayIncrement

private theorem clipped_increment {f : ℝ → ℝ} {lo hi : ℝ} {scale : ℝ → ℝ}
    (affine : ∀ p ∈ Set.Icc lo hi, ∀ q ∈ Set.Icc lo hi, f q - f p = scale (q - p))
    (zero : scale 0 = 0) {clip : ℝ → ℝ} {p q : ℝ}
    (inside : clip p ≠ clip q → clip p ∈ Set.Icc lo hi ∧ clip q ∈ Set.Icc lo hi) :
    f (clip q) - f (clip p) = scale (clip q - clip p) := by
  by_cases same : clip p = clip q
  · simp only [same, sub_self, zero]
  · exact affine _ (inside same).1 _ (inside same).2

private theorem min_clipped_mem {lo hi p q : ℝ} (hp : p ∈ Set.Icc lo hi) (hq : q ∈ Set.Icc lo hi)
    (a : ℝ) (ne : min p a ≠ min q a) :
    min p a ∈ Set.Icc lo hi ∧ min q a ∈ Set.Icc lo hi := by
  have lower : lo ≤ a := by
    by_contra! low
    exact ne (by rw [min_eq_right (low.le.trans hp.1), min_eq_right (low.le.trans hq.1)])
  exact ⟨⟨le_min hp.1 lower, (min_le_left _ _).trans hp.2⟩,
    ⟨le_min hq.1 lower, (min_le_left _ _).trans hq.2⟩⟩

private theorem max_clipped_mem {lo hi p q : ℝ} (hp : p ∈ Set.Icc lo hi) (hq : q ∈ Set.Icc lo hi)
    (a : ℝ) (ne : max p a ≠ max q a) :
    max p a ∈ Set.Icc lo hi ∧ max q a ∈ Set.Icc lo hi := by
  have upper : a ≤ hi := by
    by_contra! high
    exact ne (by rw [max_eq_right (hp.2.trans high.le), max_eq_right (hq.2.trans high.le)])
  exact ⟨⟨hp.1.trans (le_max_left _ _), max_le hp.2 upper⟩,
    ⟨hq.1.trans (le_max_left _ _), max_le hq.2 upper⟩⟩

private theorem rescale_cell {c : Controls} {lo hi : ℝ} {i : Input ℝ}
    (cell : CellClocks c lo hi i) (trigger initial w : ℝ) (init : initial ≤ 1) (hw : 0 ≤ w)
    {p q : ℝ} (hp : p ∈ Set.Icc lo hi) (hq : q ∈ Set.Icc lo hi) :
    rescale i.attackIncrement i.holdLoops i.decayIncrement w (Controls.playbackPhase c trigger initial w q) -
      rescale i.attackIncrement i.holdLoops i.decayIncrement w (Controls.playbackPhase c trigger initial w p) =
      q - p := by
  let seg := c.segment trigger initial w
  rw [rescale_clock c trigger initial w q _ _ _ init hw,
    rescale_clock c trigger initial w p _ _ _ init hw]
  have attackDiff := clipped_increment (scale := fun x => x * i.attackIncrement)
    (clip := fun x => min x seg.attackEnd) (p := p) (q := q) cell.attack (zero_mul _)
    (min_clipped_mem hp hq seg.attackEnd)
  have holdDiff := clipped_increment (scale := fun x => x / i.holdLoops)
    (clip := fun x => min (max x seg.attackEnd) seg.holdEnd) (p := p) (q := q) cell.hold (zero_div _)
    (fun ne => by
      have inner := max_clipped_mem hp hq seg.attackEnd (fun eq => ne (congrArg (min · seg.holdEnd) eq))
      exact min_clipped_mem inner.1 inner.2 seg.holdEnd ne)
  have decayDiff := clipped_increment (scale := fun x => x * i.decayIncrement)
    (clip := fun x => min (max x seg.holdEnd) (seg.decayEnd c)) (p := p) (q := q) cell.decay (zero_mul _)
    (fun ne => by
      have inner := max_clipped_mem hp hq seg.holdEnd (fun eq => ne (congrArg (min · (seg.decayEnd c)) eq))
      exact min_clipped_mem inner.1 inner.2 (seg.decayEnd c) ne)
  change (initial + (c.attack (min q seg.attackEnd) - c.attack trigger)) / i.attackIncrement +
      (c.hold (min (max q seg.attackEnd) seg.holdEnd) - c.hold seg.attackEnd) * i.holdLoops +
      (c.decay (min (max q seg.holdEnd) (seg.decayEnd c)) - c.decay seg.holdEnd) / i.decayIncrement +
      (max q (seg.decayEnd c) - seg.decayEnd c) -
    ((initial + (c.attack (min p seg.attackEnd) - c.attack trigger)) / i.attackIncrement +
      (c.hold (min (max p seg.attackEnd) seg.holdEnd) - c.hold seg.attackEnd) * i.holdLoops +
      (c.decay (min (max p seg.holdEnd) (seg.decayEnd c)) - c.decay seg.holdEnd) / i.decayIncrement +
      (max p (seg.decayEnd c) - seg.decayEnd c)) = _
  calc
    _ = (c.attack (min q seg.attackEnd) - c.attack (min p seg.attackEnd)) / i.attackIncrement +
    (c.hold (min (max q seg.attackEnd) seg.holdEnd) - c.hold (min (max p seg.attackEnd) seg.holdEnd)) *
      i.holdLoops +
    (c.decay (min (max q seg.holdEnd) (seg.decayEnd c)) -
      c.decay (min (max p seg.holdEnd) (seg.decayEnd c))) / i.decayIncrement +
    (max q (seg.decayEnd c) - max p (seg.decayEnd c)) := by ring
    _ = _ := by
      rw [attackDiff, holdDiff, decayDiff, mul_div_cancel_right₀ _ cell.attackPos.ne',
        div_mul_cancel₀ _ cell.holdPos.ne', mul_div_cancel_right₀ _ cell.decayPos.ne']
      have ordered : seg.attackEnd ≤ seg.holdEnd := (c.segment_ordered trigger initial w init hw).2
      have afterHold := seg.holdEnd_le_decayEnd c
      have parts (x : ℝ) := min_add_max (max x seg.attackEnd) seg.holdEnd
      have lasts (x : ℝ) := min_add_max (max x seg.holdEnd) (seg.decayEnd c)
      simp only [max_assoc, max_eq_right ordered] at parts
      simp only [max_assoc, max_eq_right afterHold] at lasts
      linarith only [min_add_max q seg.attackEnd, min_add_max p seg.attackEnd, parts p, parts q, lasts p, lasts q]

/-- The core uses normalized progress while active, and global phase age
after decay. The captured hold factor can also represent a skipped hold. -/
structure SamplePosition (c : Controls) (trigger initial width q : ℝ) (s : Memory ℝ) : Prop where
  valid : ValidCore s
  live : activeStage s ∨ (s.stage = idle ∧ s.armed = true)
  start : s.startOutput = initial
  position : phaseAt (integratedTiming width) s = Controls.playbackPhase c trigger initial width q
  raw : s.rawOutput = stageOutput s

theorem SamplePosition.level {c : Controls} {trigger initial width q : ℝ} {s : Memory ℝ}
    (atPhase : SamplePosition c trigger initial width q s) (hw : 0 ≤ width) :
    s.rawOutput = (c.segment trigger initial width).level c q := by
  let seg := c.segment trigger initial width
  by_cases before : q ≤ seg.decayEnd c
  · let core := { s with holdFactor := width }
    have aligned : RepresentsPhase c trigger initial width q core := by
      have v := atPhase.valid
      refine ⟨⟨v.positionNonneg, v.positionAtMostOne, v.startNonneg, v.startAtMostOne, v.attackFloor,
        v.stage, v.idlePosition, v.idleAge⟩, ?_, atPhase.start, rfl, ?_, atPhase.raw⟩
      · intro silent
        rcases atPhase.live with (h | h | h) | ⟨_, h⟩
        · exact (by decide : attack ≠ idle) (h.symm.trans silent.1)
        · exact (by decide : hold ≠ idle) (h.symm.trans silent.1)
        · exact (by decide : decay ≠ idle) (h.symm.trans silent.1)
        · exact Bool.noConfusion (h.symm.trans silent.2)
      · exact atPhase.position.trans (if_pos before)
    exact aligned.level hw
  · have stageOrder : seg.attackEnd ≤ seg.holdEnd := (c.segment_ordered trigger initial width
      (atPhase.start ▸ atPhase.valid.startAtMostOne) hw).2
    have after := (seg.holdEnd_le_decayEnd c).trans_lt (lt_of_not_ge before)
    have analog : seg.level c q = 0 := by
      have diff := c.decay.monotone (le_of_not_ge before)
      have done := seg.decayEnd_progress c
      simp only [Segment.level, if_neg (stageOrder.trans_lt after).not_ge, if_neg after.not_ge, unit]
      have fall : 1 - (c.decay q - c.decay seg.holdEnd) ≤ 0 := by linarith only [diff, done]
      exact max_eq_left ((min_le_right _ _).trans fall)
    have output := stageOutput_eq_levelAtPhase (integratedTiming width) s ⟨zero_lt_one, hw, zero_lt_one⟩
      atPhase.valid.positionNonneg atPhase.valid.positionAtMostOne atPhase.valid.idleAge
      (by simpa only [activeStage, or_assoc] using atPhase.valid.stage)
    rw [atPhase.raw, output, atPhase.position, analog]
    have age : 0 ≤ q - seg.decayEnd c := sub_nonneg.mpr (le_of_not_ge before)
    change levelAtPhase (integratedTiming width) (if q ≤ seg.decayEnd c then _ else _) = 0
    simp only [if_neg before, levelAtPhase, integratedTiming, one_div_one, mul_one]
    exact max_eq_left ((min_le_right _ _).trans ((min_le_right _ _).trans (by linarith only [age])))

/-- Each ordinary sample follows the endpoint-held clocks exactly even when
one sample crosses several stages or arms or resumes idle. -/
theorem SamplePosition.step {c : Controls} {trigger initial width lo hi p q : ℝ} {s : Memory ℝ}
    (atPhase : SamplePosition c trigger initial width p s) (hw : 0 ≤ width)
    (controls actual : Input ℝ) (cell : CellClocks c lo hi controls)
    (sameAttack : actual.attackIncrement = controls.attackIncrement)
    (sameHold : actual.holdLoops * s.holdFactor = controls.holdLoops * width)
    (sameDecay : actual.decayIncrement = controls.decayIncrement)
    (hp : p ∈ Set.Icc lo hi) (hq : q ∈ Set.Icc lo hi) (after : trigger ≤ q) :
    SamplePosition c trigger initial width q (sample (fun _ => actual) s (p, q)) ∧
      (sample (fun _ => actual) s (p, q)).holdFactor = s.holdFactor := by
  let i := { actual with deltaPhase := q - p }
  let t := travelFor s i
  let next := (advancePhase (advance id) i).run s |>.2
  let coord := rescale controls.attackIncrement controls.holdLoops controls.decayIncrement width
  have init : initial ≤ 1 := atPhase.start ▸ atPhase.valid.startAtMostOne
  have timing : TimingValid t := by
    refine ⟨?_, ?_, ?_⟩
    · simpa only [t, travelFor, i, sameAttack] using cell.attackPos
    · simpa only [t, travelFor, i, sameHold] using mul_nonneg cell.holdPos.le hw
    · simpa only [t, travelFor, i, sameDecay] using cell.decayPos
  have geometry (m : Memory ℝ) (valid : ValidCore m) :
      coord (phaseAt (integratedTiming width) m) = phaseAt t m := by
    have core := rescale_core m controls.attackIncrement controls.holdLoops controls.decayIncrement width valid hw
    simpa only [coord, phaseAt, t, travelFor, i, sameAttack, sameDecay, sameHold] using core
  have destination : phaseAt t s + i.deltaPhase = coord (Controls.playbackPhase c trigger initial width q) := by
    rw [← geometry s atPhase.valid, atPhase.position]
    have moved := rescale_cell cell trigger initial width init hw hp hq
    change coord (Controls.playbackPhase c trigger initial width q) -
      coord (Controls.playbackPhase c trigger initial width p) = q - p at moved
    change _ + (q - p) = _
    linarith only [moved]
  have floor : s.startOutput / i.attackIncrement ≤ phaseAt t s + i.deltaPhase := by
    rw [destination, atPhase.start]
    change initial / actual.attackIncrement ≤ coord (Controls.playbackPhase c trigger initial width q)
    rw [sameAttack]
    unfold coord
    rw [rescale_clock c trigger initial width q _ _ _ init hw]
    let seg := c.segment trigger initial width
    have order := c.segment_ordered trigger initial width init hw
    have attackTravel := c.attack.monotone (le_min after order.1)
    have holdTravel := c.hold.monotone (le_min (le_max_right q seg.attackEnd) order.2)
    have decayTravel := c.decay.monotone (le_min (le_max_right q seg.holdEnd) (seg.holdEnd_le_decayEnd c))
    have aNonneg := div_nonneg (sub_nonneg.mpr attackTravel) cell.attackPos.le
    have hNonneg := mul_nonneg (sub_nonneg.mpr holdTravel) cell.holdPos.le
    have dNonneg := div_nonneg (sub_nonneg.mpr decayTravel) cell.decayPos.le
    have age := le_max_right q (seg.decayEnd c)
    rw [add_div]
    linarith only [aNonneg, hNonneg, dNonneg, age]
  have preserved := advancePhase_preserves i s atPhase.valid timing.attack_pos timing.hold_nonneg timing.decay_pos
  have moved := (integrated_phase i s timing atPhase.valid atPhase.live floor).trans destination
  have live : activeStage next ∨ (next.stage = idle ∧ next.armed = true) := by
    rcases preserved.1.1.stage with h | h | h | h
    · exact Or.inl (Or.inl h)
    · exact Or.inl (Or.inr (Or.inl h))
    · exact Or.inl (Or.inr (Or.inr h))
    · refine Or.inr ⟨h, ?_⟩
      cases armed : next.armed
      · have impossible := preserved.1.2.2.2 ⟨h, armed⟩
        rcases atPhase.live with (hs | hs | hs) | ⟨_, hs⟩
        · exact False.elim ((by decide : attack ≠ idle) (hs.symm.trans impossible.1))
        · exact False.elim ((by decide : hold ≠ idle) (hs.symm.trans impossible.1))
        · exact False.elim ((by decide : decay ≠ idle) (hs.symm.trans impossible.1))
        · exact Bool.noConfusion (hs.symm.trans impossible.2)
      · rfl
  rw [← geometry next preserved.1.1] at moved
  exact ⟨⟨preserved.1.1, live, preserved.1.2.2.1.trans atPhase.start,
    rescale_injective cell.attackPos cell.holdPos cell.decayPos hw moved,
    preserved.2 atPhase.raw⟩, preserved.1.2.1⟩

/-- The held controls match every grid cell's arriving sample. The hold
product contract also permits a zero-width analog hold if the app's hold
setting is identically zero. -/
def GridClocks {h a b : ℝ} (grid : Grid h a b) (forward : Bool) (c : Controls)
    (inputAt clockInput : ℝ → Input ℝ) (width factor : ℝ) : Prop :=
  ∀ leg ∈ grid.legs forward,
    CellClocks c (min leg.1 leg.2) (max leg.1 leg.2) (clockInput leg.2) ∧
    (inputAt leg.2).attackIncrement = (clockInput leg.2).attackIncrement ∧
    (inputAt leg.2).holdLoops * factor = (clockInput leg.2).holdLoops * width ∧
    (inputAt leg.2).decayIncrement = (clockInput leg.2).decayIncrement

/-- The ordinary generated phase integrator renders the same endpoint-held
waveform on a monotone grid in either direction. -/
theorem render_follows {h a b trigger initial width factor : ℝ} (grid : Grid h a b)
    (forward : Bool) (c : Controls) (inputAt clockInput : ℝ → Input ℝ)
    (controls : GridClocks grid forward c inputAt clockInput width factor)
    (hw : 0 ≤ width) (after : trigger ≤ a) {s : Memory ℝ}
    (atPhase : SamplePosition c trigger initial width (if forward then a else b) s)
    (captured : s.holdFactor = factor) :
    SamplePosition c trigger initial width (if forward then b else a) (grid.render inputAt forward s) ∧
      (grid.render inputAt forward s).holdFactor = factor := by
  induction grid generalizing s with
  | nil p => simpa [Grid.render, Grid.legs] using And.intro atPhase captured
  | @cons a mid b ordered _ rest ih =>
    cases forward
    · have restControls : GridClocks rest false c inputAt clockInput width factor :=
        fun leg mem => controls leg (by simp [Grid.legs, mem])
      have tail := ih restControls (after.trans ordered) atPhase captured
      obtain ⟨cell, attackEq, holdEq, decayEq⟩ := controls (mid, a) (by simp [Grid.legs])
      have held := tail.1.step hw (clockInput a) (inputAt a) cell attackEq (tail.2 ▸ holdEq) decayEq
        (by simp [ordered]) (by simp [ordered]) after
      have result := And.intro held.1 (held.2.trans tail.2)
      simpa [Grid.render, Grid.legs, List.foldl_append, sample] using result
    · have restControls : GridClocks rest true c inputAt clockInput width factor :=
        fun leg mem => controls leg (by simp [Grid.legs, mem])
      obtain ⟨cell, attackEq, holdEq, decayEq⟩ := controls (a, mid) (by simp [Grid.legs])
      have first := atPhase.step hw (clockInput mid) (inputAt mid) cell attackEq (captured ▸ holdEq) decayEq
        (by simp [ordered]) (by simp [ordered]) (after.trans ordered)
      have tail := ih restControls (after.trans ordered) first.1 (first.2.trans captured)
      simpa [Grid.render, Grid.legs, sample] using tail

/-- The trigger at the left end of a forward grid uses the shared core's
trigger update, including the pre-trigger raw level. -/
theorem samplePosition_trigger (c : Controls) (q width : ℝ) (before : Memory ℝ)
    (input : Input ℝ) (initialOK : before.rawOutput ∈ Set.Icc 0 1) (hw : 0 ≤ width) :
    SamplePosition c q before.rawOutput width q
      (applyEvents id { input with trigger := true } before) := by
  have started := representsPhase_trigger c q width before initialOK hw
  let seg := c.segment q before.rawOutput width
  have order := c.segment_ordered q before.rawOutput width initialOK.2 hw
  have beforeDecay := (order.1.trans order.2).trans (seg.holdEnd_le_decayEnd c)
  refine ⟨?_, Or.inl (Or.inl rfl), rfl, ?_, started.raw⟩
  · have v := started.valid
    exact ⟨v.positionNonneg, v.positionAtMostOne, v.startNonneg, v.startAtMostOne, v.attackFloor,
      v.stage, v.idlePosition, v.idleAge⟩
  · exact started.position.trans (if_pos beforeDecay).symm

/-- Cross-stage level error for the actual ordinary sample loop. This bound
allows the two envelopes to be in different stages at the query phase. -/
theorem render_level_error {h a b trigger x y width factor : ℝ} (grid : Grid h a b)
    (forward : Bool) {reference held : Controls} {window : Set ℝ}
    (inputAt clockInput : ℝ → Input ℝ)
    (controls : GridClocks grid forward held inputAt clockInput width factor)
    (error : EnvelopeError reference held window) (hw : 0 ≤ width)
    (after : trigger ≤ a) (xUnit : x ≤ 1) (yUnit : y ≤ 1)
    (start : trigger ∈ window) (attack : (reference.segment trigger x width).attackEnd ∈ window)
    (hold : (reference.segment trigger x width).holdEnd ∈ window)
    (query : (if forward then b else a) ∈ window)
    {s : Memory ℝ} (atPhase : SamplePosition held trigger y width (if forward then a else b) s)
    (captured : s.holdFactor = factor) :
    |(reference.segment trigger x width).level reference (if forward then b else a) -
      (grid.render inputAt forward s).rawOutput| ≤
      max (|x - y| + error.attackProgress)
        (error.decayProgress + error.decayMax * error.holdPhase |x - y|) := by
  rw [(render_follows grid forward held inputAt clockInput controls hw after atPhase captured).1.level hw]
  exact stage_crossing_level_error error _ _ _ _ _ xUnit yUnit hw start attack hold query

private def tag {h a b : ℝ} (grid : Grid h a b) (forward : Bool) (q : ℝ) : ℝ :=
  match grid with
  | .nil _ => q
  | .cons (a := a) (b := mid) _ _ rest =>
    if q ∈ Set.Ioc a mid then (if forward then mid else a) else tag rest forward q

private theorem tag_measurable {h a b : ℝ} (grid : Grid h a b) (forward : Bool) :
    Measurable (tag grid forward) := by
  induction grid with
  | nil => exact measurable_id
  | cons _ _ _ ih => exact Measurable.piecewise measurableSet_Ioc measurable_const ih

private theorem tag_close {h a b lo hi q : ℝ} (grid : Grid h a b) (forward : Bool)
    (mesh : 0 ≤ h) (loIn : lo ≤ a) (hiIn : b ≤ hi) (mem : q ∈ Set.Icc lo hi) :
    tag grid forward q ∈ Set.Icc lo hi ∧ |tag grid forward q - q| ≤ h := by
  induction grid with
  | nil => simpa [tag] using And.intro mem mesh
  | @cons a mid b ordered step rest ih =>
    by_cases first : q ∈ Set.Ioc a mid
    · cases forward
      · simp only [tag, if_pos first, Bool.false_eq_true, if_false]
        refine ⟨⟨loIn, (ordered.trans rest.ordered).trans hiIn⟩, abs_le.mpr ?_⟩
        exact ⟨by linarith [first.2], by linarith [first.1]⟩
      · simp only [tag, if_pos first, if_true]
        refine ⟨⟨loIn.trans ordered, rest.ordered.trans hiIn⟩, abs_le.mpr ?_⟩
        exact ⟨by linarith [first.2], by linarith [first.1]⟩
    · simpa only [tag, if_neg first] using ih (loIn.trans ordered) hiIn

private theorem tag_on_cell {h a b : ℝ} (grid : Grid h a b) (forward : Bool)
    {leg : ℝ × ℝ} (member : leg ∈ grid.legs forward) {q : ℝ}
    (inside : q ∈ Set.uIoo leg.1 leg.2) : tag grid forward q = leg.2 := by
  have tailOrder {s t : ℝ} (tail : Grid h s t) (dir : Bool) (l : ℝ × ℝ)
      (mem : l ∈ tail.legs dir) : s ≤ min l.1 l.2 := by
    induction tail with
    | nil => simp [Grid.legs] at mem
    | @cons s mid b ordered _ rest ih =>
      cases dir
      · simp only [Grid.legs, Bool.false_eq_true, if_false, List.mem_append, List.mem_singleton] at mem
        rcases mem with later | rfl
        · exact ordered.trans (ih later)
        · exact le_min ordered le_rfl
      · simp only [Grid.legs, if_true, List.mem_cons] at mem
        rcases mem with rfl | later
        · exact le_min le_rfl ordered
        · exact ordered.trans (ih later)
  induction grid with
  | nil => simp [Grid.legs] at member
  | @cons a mid b ordered _ rest ih =>
    have later (dir : Bool) (tail : leg ∈ rest.legs dir) : ¬q ∈ Set.Ioc a mid :=
      fun mem => (not_lt_of_ge mem.2) ((tailOrder rest dir leg tail).trans_lt inside.1)
    cases forward
    · simp only [Grid.legs, Bool.false_eq_true, if_false, List.mem_append, List.mem_singleton] at member
      rcases member with tail | rfl
      · simpa only [tag, if_neg (later false tail)] using ih tail
      · have cell : q ∈ Set.Ioc a mid := by
          exact ⟨by simpa only [min_eq_right ordered] using inside.1,
            (by simpa only [max_eq_left ordered] using inside.2 : q < mid).le⟩
        simp [tag, cell]
    · simp only [Grid.legs, if_true, List.mem_cons] at member
      rcases member with rfl | tail
      · have cell : q ∈ Set.Ioc a mid := ⟨by simpa only [min_eq_left ordered] using inside.1,
          (by simpa only [max_eq_right ordered] using inside.2 : q < mid).le⟩
        simp [tag, cell]
      · simpa only [tag, if_neg (later true tail)] using ih tail

open MeasureTheory in
/-- A phase-derived rate with bounds in AHD progress units. The hold rate is
the reciprocal of hold loops. -/
structure PhaseRate where
  value : ℝ → ℝ
  continuous : Continuous value
  lower : ℝ
  upper : ℝ
  positive : 0 < lower
  boundedBelow : ∀ q, lower ≤ value q
  boundedAbove : ∀ q, value q ≤ upper

private def PhaseRate.clock (r : PhaseRate) : Clock :=
  clockOfRate r.value r.continuous r.lower r.positive r.boundedBelow

open MeasureTheory in
private theorem PhaseRate.held_integrable (r : PhaseRate) {h a b : ℝ}
    (grid : Grid h a b) (forward : Bool) (p q : ℝ) :
    IntervalIntegrable (r.value ∘ tag grid forward) volume p q := by
  rw [intervalIntegrable_iff]
  have constant : IntegrableOn (fun _ : ℝ => r.upper) (Set.uIoc p q) :=
    intervalIntegrable_iff.mp intervalIntegrable_const
  exact constant.mono' (r.continuous.measurable.comp (tag_measurable grid forward)).aestronglyMeasurable
    (Filter.Eventually.of_forall fun x => by
      have pos := r.positive.le.trans (r.boundedBelow (tag grid forward x))
      simpa only [Function.comp_apply, Real.norm_eq_abs, abs_of_nonneg pos] using
        r.boundedAbove (tag grid forward x))

private def PhaseRate.heldClock (r : PhaseRate) {h a b : ℝ} (grid : Grid h a b) (forward : Bool) : Clock :=
  clockOfIntegrableRate (r.value ∘ tag grid forward) (r.held_integrable grid forward)
    r.lower r.positive (fun q => r.boundedBelow (tag grid forward q))

private theorem PhaseRate.cell_increment (r : PhaseRate) {h a b : ℝ} (grid : Grid h a b) (forward : Bool)
    {leg : ℝ × ℝ} (member : leg ∈ grid.legs forward)
    {p q : ℝ} (hp : p ∈ Set.uIcc leg.1 leg.2) (hq : q ∈ Set.uIcc leg.1 leg.2) :
    r.heldClock grid forward q - r.heldClock grid forward p = (q - p) * r.value leg.2 := by
  apply sample_cell_progress (r.held_integrable grid forward) r.positive
  intro t ht
  have inside : t ∈ Set.uIoo leg.1 leg.2 :=
    ⟨(le_min hp.1 hq.1).trans_lt ht.1, ht.2.trans_le (max_le hp.2 hq.2)⟩
  change r.value (tag grid forward t) = _
  rw [tag_on_cell grid forward member inside]

/-- Attack, inverse hold loops, and decay as pure functions of global phase. -/
structure PhaseRates where
  attack : PhaseRate
  hold : PhaseRate
  decay : PhaseRate

def PhaseRates.reference (rates : PhaseRates) : Controls :=
  ⟨rates.attack.clock, rates.hold.clock, rates.decay.clock⟩

def PhaseRates.held (rates : PhaseRates) {h a b : ℝ} (grid : Grid h a b) (forward : Bool) : Controls :=
  ⟨rates.attack.heldClock grid forward, rates.hold.heldClock grid forward,
    rates.decay.heldClock grid forward⟩

def PhaseRates.input (rates : PhaseRates) (q : ℝ) : Input ℝ :=
  ⟨0, 0, 0, rates.attack.value q, 1 / rates.hold.value q, rates.decay.value q, 0, false, false⟩

theorem PhaseRates.gridClocks (rates : PhaseRates) {h a b width factor : ℝ}
    (grid : Grid h a b) (forward : Bool) (inputAt : ℝ → Input ℝ)
    (sampled : ∀ q, (inputAt q).attackIncrement = rates.attack.value q ∧
      (inputAt q).holdLoops * factor = (1 / rates.hold.value q) * width ∧
      (inputAt q).decayIncrement = rates.decay.value q) :
    GridClocks grid forward (rates.held grid forward) inputAt rates.input width factor := by
  intro leg mem
  have attack := rates.attack.positive.trans_le (rates.attack.boundedBelow leg.2)
  have hold := rates.hold.positive.trans_le (rates.hold.boundedBelow leg.2)
  have decay := rates.decay.positive.trans_le (rates.decay.boundedBelow leg.2)
  refine ⟨⟨attack, one_div_pos.mpr hold, decay, ?_, ?_, ?_⟩, sampled leg.2⟩
  · exact fun _ hp _ hq => rates.attack.cell_increment grid forward mem hp hq
  · intro p hp q hq
    change _ = (q - p) / (1 / rates.hold.value leg.2)
    simp only [one_div, div_inv_eq_mul]
    exact rates.hold.cell_increment grid forward mem hp hq
  · exact fun _ hp _ hq => rates.decay.cell_increment grid forward mem hp hq

private theorem PhaseRate.progressError (rate : PhaseRate) {h a b lo hi error : ℝ}
    (grid : Grid h a b) (forward : Bool) (errorOK : 0 ≤ error)
    (close : ∀ q ∈ Set.Icc lo hi, |rate.value q - rate.value (tag grid forward q)| ≤ error) :
    ProgressErrorOn rate.clock (rate.heldClock grid forward) (Set.Icc lo hi) (error * (hi - lo)) :=
  progress_error_of_rate_error rate.continuous.intervalIntegrable (rate.held_integrable grid forward)
    rate.positive rate.positive rate.boundedBelow (fun _ => rate.boundedBelow _) errorOK close

/-- Any monotone oscillation modulus of a phase-derived rate gives a uniform
progress budget for its held clock on the comparison window. -/
theorem PhaseRate.modulusError (rate : PhaseRate) {h a b lo hi : ℝ}
    (grid : Grid h a b) (forward : Bool) (mesh : 0 ≤ h) (loIn : lo ≤ a) (hiIn : b ≤ hi)
    (modulus : ℝ → ℝ) (monotone : MonotoneOn modulus (Set.Ici 0))
    (oscillation : HasModulus rate.value modulus lo hi) :
    ProgressErrorOn rate.clock (rate.heldClock grid forward) (Set.Icc lo hi)
      (modulus h * (hi - lo)) := by
  have start : a ∈ Set.Icc lo hi := ⟨loIn, grid.ordered.trans hiIn⟩
  have nonnegative : 0 ≤ modulus h := by
    have nonneg := oscillation a start a start
    simp only [sub_self, abs_zero] at nonneg
    exact nonneg.trans (monotone (by simp) mesh mesh)
  refine rate.progressError grid forward nonnegative (fun q mem => ?_)
  have tagMem := tag_close grid forward mesh loIn hiIn mem
  exact (oscillation q mem _ tagMem.1).trans
    (monotone (Set.mem_Ici.mpr (abs_nonneg _)) mesh (by rw [abs_sub_comm]; exact tagMem.2))

/-- The three clocks can use independent Lipschitz or Hölder moduli. -/
def PhaseRates.comparison (rates : PhaseRates) {h a b lo hi : ℝ}
    (grid : Grid h a b) (forward : Bool) (mesh : 0 ≤ h) (loIn : lo ≤ a) (hiIn : b ≤ hi)
    (ma mh md : ℝ → ℝ) (am : MonotoneOn ma (Set.Ici 0)) (hm : MonotoneOn mh (Set.Ici 0))
    (dm : MonotoneOn md (Set.Ici 0)) (ao : HasModulus rates.attack.value ma lo hi)
    (ho : HasModulus rates.hold.value mh lo hi) (decayOscillation : HasModulus rates.decay.value md lo hi) :
    EnvelopeError rates.reference (rates.held grid forward) (Set.Icc lo hi) where
  attackProgress := ma h * (hi - lo)
  holdProgress := mh h * (hi - lo)
  decayProgress := md h * (hi - lo)
  attackMin := rates.attack.lower
  attackMax := rates.attack.upper
  holdMin := rates.hold.lower
  holdMax := rates.hold.upper
  decayMin := rates.decay.lower
  decayMax := rates.decay.upper
  attack := rates.attack.modulusError grid forward mesh loIn hiIn ma am ao
  hold := rates.hold.modulusError grid forward mesh loIn hiIn mh hm ho
  decay := rates.decay.modulusError grid forward mesh loIn hiIn md dm decayOscillation
  attackSpeed := speed_bounds_of_rate _ (rates.attack.held_integrable grid forward)
    rates.attack.positive (fun _ => rates.attack.boundedBelow _) (fun _ => rates.attack.boundedAbove _)
  holdSpeed := speed_bounds_of_rate _ (rates.hold.held_integrable grid forward)
    rates.hold.positive (fun _ => rates.hold.boundedBelow _) (fun _ => rates.hold.boundedAbove _)
  decaySpeed := speed_bounds_of_rate _ (rates.decay.held_integrable grid forward)
    rates.decay.positive (fun _ => rates.decay.boundedBelow _) (fun _ => rates.decay.boundedAbove _)
  attackPositive := rates.attack.positive
  holdPositive := rates.hold.positive
  decayPositive := rates.decay.positive

/-- Bounds ordinary AHD playback with phase-pure endpoint sampling, across
all stages of a monotone leg between retriggers. The comparison interval
contains the reference attack and hold endpoints and the sampled grid. -/
theorem PhaseRates.sampled_error (rates : PhaseRates) {h a b lo hi trigger x y width factor : ℝ}
    (grid : Grid h a b) (forward : Bool) (mesh : 0 ≤ h) (loIn : lo ≤ a) (hiIn : b ≤ hi)
    (inputAt : ℝ → Input ℝ)
    (sampled : ∀ q, (inputAt q).attackIncrement = rates.attack.value q ∧
      (inputAt q).holdLoops * factor = (1 / rates.hold.value q) * width ∧
      (inputAt q).decayIncrement = rates.decay.value q)
    (ma mh md : ℝ → ℝ) (am : MonotoneOn ma (Set.Ici 0)) (hm : MonotoneOn mh (Set.Ici 0))
    (dm : MonotoneOn md (Set.Ici 0)) (ao : HasModulus rates.attack.value ma lo hi)
    (ho : HasModulus rates.hold.value mh lo hi) (decayOscillation : HasModulus rates.decay.value md lo hi)
    (hw : 0 ≤ width) (after : trigger ≤ a) (xUnit : x ≤ 1) (yUnit : y ≤ 1)
    (start : trigger ∈ Set.Icc lo hi)
    (attack : (rates.reference.segment trigger x width).attackEnd ∈ Set.Icc lo hi)
    (hold : (rates.reference.segment trigger x width).holdEnd ∈ Set.Icc lo hi)
    {s : Memory ℝ}
    (atPhase : SamplePosition (rates.held grid forward) trigger y width (if forward then a else b) s)
    (captured : s.holdFactor = factor) :
    let eA := ma h * (hi - lo)
    let eH := mh h * (hi - lo)
    let eD := md h * (hi - lo)
    let tA := (eA + |x - y|) / rates.attack.lower
    let tH := (eH + rates.hold.upper * tA) / rates.hold.lower
    |(rates.reference.segment trigger x width).level rates.reference (if forward then b else a) -
      (grid.render inputAt forward s).rawOutput| ≤
      max (|x - y| + eA) (eD + rates.decay.upper * tH) := by
  have query : (if forward then b else a) ∈ Set.Icc lo hi := by
    cases forward
    · exact ⟨loIn, grid.ordered.trans hiIn⟩
    · exact ⟨loIn.trans grid.ordered, hiIn⟩
  exact render_level_error grid forward inputAt rates.input (rates.gridClocks grid forward inputAt sampled)
    (rates.comparison grid forward mesh loIn hiIn ma mh md am hm dm ao ho decayOscillation)
    hw after xUnit yUnit start attack hold query atPhase captured

/-- From a common trigger, the shared trigger and ordinary playback need no
initial alignment hypothesis beyond the incoming raw level being in range. -/
theorem PhaseRates.sampled_error_from_trigger (rates : PhaseRates) {h a b lo hi width : ℝ}
    (grid : Grid h a b) (mesh : 0 ≤ h) (loIn : lo ≤ a) (hiIn : b ≤ hi)
    (inputAt : ℝ → Input ℝ)
    (sampled : ∀ q, (inputAt q).attackIncrement = rates.attack.value q ∧
      (inputAt q).holdLoops * (inputAt a).holdFactor = (1 / rates.hold.value q) * width ∧
      (inputAt q).decayIncrement = rates.decay.value q)
    (ma mh md : ℝ → ℝ) (am : MonotoneOn ma (Set.Ici 0)) (hm : MonotoneOn mh (Set.Ici 0))
    (dm : MonotoneOn md (Set.Ici 0)) (ao : HasModulus rates.attack.value ma lo hi)
    (ho : HasModulus rates.hold.value mh lo hi) (decayOscillation : HasModulus rates.decay.value md lo hi)
    (hw : 0 ≤ width) (before : Memory ℝ) (incoming : before.rawOutput ∈ Set.Icc 0 1)
    (attack : (rates.reference.segment a before.rawOutput width).attackEnd ∈ Set.Icc lo hi)
    (hold : (rates.reference.segment a before.rawOutput width).holdEnd ∈ Set.Icc lo hi) :
    let eA := ma h * (hi - lo)
    let eH := mh h * (hi - lo)
    let eD := md h * (hi - lo)
    let tA := eA / rates.attack.lower
    let tH := (eH + rates.hold.upper * tA) / rates.hold.lower
    let triggered := applyEvents id { inputAt a with trigger := true } before
    |(rates.reference.segment a before.rawOutput width).level rates.reference b -
      (grid.render inputAt true triggered).rawOutput| ≤ max eA (eD + rates.decay.upper * tH) := by
  have start := samplePosition_trigger (rates.held grid true) a width before (inputAt a) incoming hw
  have bound := rates.sampled_error grid true mesh loIn hiIn inputAt sampled ma mh md am hm dm
    ao ho decayOscillation hw le_rfl incoming.2 incoming.2 ⟨loIn, grid.ordered.trans hiIn⟩
    attack hold start rfl
  simpa only [if_true, sub_self, abs_zero, add_zero, zero_add] using bound

end
end DSP.AHD.CrossingError
