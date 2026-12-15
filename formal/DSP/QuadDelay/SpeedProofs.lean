import DSP.QuadDelay
import DSP.TapeHead.Address
import Mathlib.Tactic.FinCases
import Mathlib.Tactic.Linarith

namespace DSP.QuadDelay

open TapeHead (Binary64Arithmetic)

private theorem decimalWithin (a : Binary64Arithmetic) (m e k i : Nat)
    (hk : k ≤ 16) (hi : i ≤ 2 ^ 52) (hexact : (m : ℝ) / 10 ^ e = i / (2 : ℝ) ^ k)
    (upper : (m : ℝ) / 10 ^ e ≤ 4) (smallM : m ≤ 40 := by decide) (smallE : e ≤ 2 := by decide) :
    a.Within (OfScientific.ofScientific m true e) (-4) 4 := by
  have literal := a.decimal m e smallM smallE ⟨k, hk, i, hi, hexact⟩
  refine ⟨literal.1, ?_, ?_⟩ <;> rw [literal.2]
  · have nonneg : (0 : ℝ) ≤ (m : ℝ) / 10 ^ e := by positivity
    linarith
  · exact upper

private theorem negWithin (a : Binary64Arithmetic) {x : Float}
    (hx : a.Within x (-4) 4) : a.Within (-x) (-4) 4 := by
  have neg := a.neg x hx.1
  exact ⟨neg.1, by rw [neg.2]; linarith [hx.2.2], by rw [neg.2]; linarith [hx.2.1]⟩

private theorem divWithin (a : Binary64Arithmetic) {x y : Float} {r : ℝ}
    (xf : x.isFinite = true) (yf : y.isFinite = true) (hy : a.value y ≠ 0)
    (exactRatio : a.value x / a.value y = r) (low : -2 ≤ r) (high : r ≤ 2) :
    a.Within (x / y) (-4) 4 := by
  have rounded := a.div xf yf hy (scale := 2) (by norm_num) (by norm_num)
    (by rw [exactRatio]; exact abs_le.mpr ⟨low, high⟩)
  obtain ⟨lower, upper⟩ := abs_le.mp rounded.2
  rw [exactRatio] at lower upper
  norm_num at lower upper
  exact ⟨rounded.1, by linarith, by linarith⟩

/-- Every switch position selects a finite speed between minus four and four.
The two divisions have room for rounding within that interval. -/
theorem tapeSpeed_within (a : Binary64Arithmetic) (choice : Fin 16) :
    a.Within (tapeSpeed choice) (-4) 4 := by
  have p4 : a.Within (4.0 : Float) (-4) 4 :=
    decimalWithin a 40 1 0 4 (by norm_num) (by norm_num) (by norm_num) (by norm_num)
  have p3 : a.Within (3.0 : Float) (-4) 4 :=
    decimalWithin a 30 1 0 3 (by norm_num) (by norm_num) (by norm_num) (by norm_num)
  have p2 : a.Within (2.0 : Float) (-4) 4 :=
    decimalWithin a 20 1 0 2 (by norm_num) (by norm_num) (by norm_num) (by norm_num)
  have p15 : a.Within (1.5 : Float) (-4) 4 :=
    decimalWithin a 15 1 1 3 (by norm_num) (by norm_num) (by norm_num) (by norm_num)
  have p1 : a.Within (1.0 : Float) (-4) 4 :=
    decimalWithin a 10 1 0 1 (by norm_num) (by norm_num) (by norm_num) (by norm_num)
  have p05 : a.Within (0.5 : Float) (-4) 4 :=
    decimalWithin a 5 1 1 1 (by norm_num) (by norm_num) (by norm_num) (by norm_num)
  have p025 : a.Within (0.25 : Float) (-4) 4 :=
    decimalWithin a 25 2 2 1 (by norm_num) (by norm_num) (by norm_num) (by norm_num)
  have four : a.value (4.0 : Float) = 4 := by
    have literal := (a.decimal 40 1 (by decide) (by decide) ⟨0, by norm_num, 4, by norm_num, by norm_num⟩).2
    norm_num at literal
    exact literal
  have three : a.value (3.0 : Float) = 3 := by
    have literal := (a.decimal 30 1 (by decide) (by decide) ⟨0, by norm_num, 3, by norm_num, by norm_num⟩).2
    norm_num at literal
    exact literal
  have hn4 := a.neg (4.0 : Float) p4.1
  have divNeg : a.Within ((-4.0 : Float) / 3.0) (-4) 4 :=
    divWithin a hn4.1 p3.1 (by rw [three]; norm_num) (r := -4/3)
      (by rw [hn4.2, four, three]) (by norm_num) (by norm_num)
  have divPos : a.Within ((4.0 : Float) / 3.0) (-4) 4 :=
    divWithin a p4.1 p3.1 (by rw [three]; norm_num) (r := 4/3)
      (by rw [four, three]) (by norm_num) (by norm_num)
  fin_cases choice
  · exact negWithin a p4
  · exact negWithin a p3
  · exact negWithin a p2
  · exact negWithin a p15
  · exact divNeg
  · exact negWithin a p1
  · exact negWithin a p05
  · exact negWithin a p025
  · exact p025
  · exact p05
  · exact p1
  · exact divPos
  · exact p15
  · exact p2
  · exact p3
  · exact p4

theorem mapKnobsWithScales_speed {R : Type} [DelayMath R] [LaneOps R]
    [OfNat R 1] [OfNat R 3] [OfNat R 8] [OfNat R 10] [OfNat R 11] [OfNat R 19]
    [OfScientific R] [Sub R] [Mul R] [Div R] [IfLess R]
    (a : Binary64Arithmetic) (input : Knobs R) (scales : MappingScales R) (old : RotationFilter)
    (lane : Fin 4) : a.Within (((mapKnobsWithScales input scales).run old).1.speed.get lane) (-4) 4 := by
  rw [mapKnobsWithScales_speed_run]
  rw [show (Vector.ofFn (fun i => tapeSpeed (input.speedSwitch.get i))).get lane =
    tapeSpeed (input.speedSwitch.get lane) from Vector.getElem_ofFn lane.isLt]
  exact tapeSpeed_within a (input.speedSwitch.get lane)

end DSP.QuadDelay
