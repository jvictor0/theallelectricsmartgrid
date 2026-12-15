import DSP.Nonlinear

namespace DSP

class UnitPhaseBounds (R : Type) where
  contains : R → Prop
  containsSigned : R → Prop

/-- A closed turn interval. The endpoint one is valid and represents the
same lookup position as zero for a full-turn periodic table. -/
abbrev UnitPhase (R : Type) [UnitPhaseBounds R] :=
  { phase : R // UnitPhaseBounds.contains phase }

instance : UnitPhaseBounds Float := ⟨fun phase => 0 ≤ phase ∧ phase ≤ 1, fun value => -1 ≤ value ∧ value ≤ 1⟩
instance : UnitPhaseBounds Float32 := ⟨fun phase => 0 ≤ phase ∧ phase ≤ 1, fun value => -1 ≤ value ∧ value ≤ 1⟩
instance {n : Nat} {R : Type} [UnitPhaseBounds R] : UnitPhaseBounds (Fin n → R) :=
  ⟨fun phase => ∀ i, UnitPhaseBounds.contains (phase i),
    fun value => ∀ i, UnitPhaseBounds.containsSigned (value i)⟩

class UnitTrig (R : Type) [UnitPhaseBounds R] where
  sin2pi : UnitPhase R → R
  cos2pi : UnitPhase R → R
  cosPi : UnitPhase R → R
  satNegCosPi : UnitPhase R → R

def UnitTrig.sineFloat (x : UnitPhase Float) : Float := Trig.sin2pi x.val
def UnitTrig.cosineFloat (x : UnitPhase Float) : Float := Trig.cos2pi x.val
def UnitTrig.halfCosineFloat (x : UnitPhase Float) : Float := Trig.cos2pi (x.val * 0.5)
def UnitTrig.saturatedFloat (x : UnitPhase Float) : Float := SatSin.sin2pi (x.val * 0.5 - 0.25)
def UnitTrig.sineFloat32 (x : UnitPhase Float32) : Float32 := Trig.sin2pi x.val
def UnitTrig.cosineFloat32 (x : UnitPhase Float32) : Float32 := Trig.cos2pi x.val
def UnitTrig.halfCosineFloat32 (x : UnitPhase Float32) : Float32 := Trig.cos2pi (x.val * 0.5)
def UnitTrig.saturatedFloat32 (x : UnitPhase Float32) : Float32 := SatSin.sin2pi (x.val * 0.5 - 0.25)

instance : UnitTrig Float :=
  ⟨UnitTrig.sineFloat, UnitTrig.cosineFloat, UnitTrig.halfCosineFloat, UnitTrig.saturatedFloat⟩
instance : UnitTrig Float32 :=
  ⟨UnitTrig.sineFloat32, UnitTrig.cosineFloat32, UnitTrig.halfCosineFloat32, UnitTrig.saturatedFloat32⟩

instance {n : Nat} {R : Type} [UnitPhaseBounds R] [UnitTrig R] : UnitTrig (Fin n → R) where
  sin2pi x i := UnitTrig.sin2pi ⟨x.val i, x.property i⟩
  cos2pi x i := UnitTrig.cos2pi ⟨x.val i, x.property i⟩
  cosPi x i := UnitTrig.cosPi ⟨x.val i, x.property i⟩
  satNegCosPi x i := UnitTrig.satNegCosPi ⟨x.val i, x.property i⟩

end DSP
