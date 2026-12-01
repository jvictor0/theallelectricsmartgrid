import PhaseTime.InverseCodegen

namespace PhaseTime.InverseRuntime.Tests

structure Owner where
  first : OwnedInverter 8 4
  second : OwnedInverter 16 8

structure OwnerInput where
  first : WriteInput
  second : WriteInput
  writeSecond : Bool

def writeOwned (input : OwnerInput) (s : Owner)
    (firstRange : input.first.InRange s.first.model)
    (secondRange : input.second.InRange s.second.model) : PUnit × Owner :=
  let next := (DSP.focusWith Owner.first (fun s first => { s with first })
    (OwnedInverter.write input.first.phase input.first.time) s firstRange).2
  if input.writeSecond then
    DSP.focusWith Owner.second (fun s second => { s with second })
      (OwnedInverter.write input.second.phase input.second.time) next secondRange
  else (⟨⟩, next)

def wrongSetter (input : OwnerInput) (s : Owner)
    (range : input.first.InRange s.first.model) : PUnit × Owner :=
  DSP.focusWith Owner.first (fun s first => { s with first, second := ⟨{}⟩ })
    (OwnedInverter.write input.first.phase input.first.time) s range

def staleParent (input : OwnerInput) (s : Owner)
    (firstRange : input.first.InRange s.first.model)
    (secondRange : input.second.InRange s.second.model) : PUnit × Owner :=
  let next := (DSP.focusWith Owner.first (fun s first => { s with first })
    (OwnedInverter.write input.first.phase input.first.time) s firstRange).2
  if input.writeSecond then
    DSP.focusWith Owner.second (fun s second => { s with second })
      (OwnedInverter.write input.second.phase input.second.time) s secondRange
  else (⟨⟩, next)

end PhaseTime.InverseRuntime.Tests
