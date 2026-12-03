import DSP.Resynthesis.SpectrumStorage
import DSP.Resynthesis.StorageSimulation

namespace DSP.Resynthesis.SpectrumStorage

variable {S R P : Type} [Access S R P] {embed : Scene R P → S}

local macro "spectrumStep" get:ident putLaw:ident : tactic =>
  `(tactic| focus (
    intro state
    dsimp only [RenderStorage.controls, RenderStorage.graphSize, RenderStorage.visitAt,
      RenderStorage.gate, RenderStorage.analysisPhase, RenderStorage.omega, RenderStorage.setOmega,
      RenderStorage.synthesisMagnitude, RenderStorage.phase, RenderStorage.setPhase, RenderStorage.clearOutput,
      RenderStorage.coefficient, RenderStorage.setCoefficient, RenderStorage.polar, RenderStorage.ratio,
      RenderStorage.round, modelRenderStorage, renderSynthesisMath]
    simp [controls, graphSize, visitAt, gate, analysisPhase, omega, setOmega,
      synthesisMagnitude, phase, setPhase, clearOutput, coefficient, setCoefficient,
      polar, ratio, round, inSpectrum, StateT.run, project_self, replace_self, ($get), ($putLaw)]
    done))

set_option maxRecDepth 2048 in
set_option maxHeartbeats 500000 in
set_option backward.isDefEq.respectTransparency false in
/-- All reads and writes in the emitted spectrum action use the borrowed
scene, including both coefficient accumulation paths. -/
theorem synthesize_storageRun [Add R] [Sub R] [Mul R] [Div R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
    [OfNat R 3] [Max R] [Add P] [Sub P] [Mul P] [Div P] [Neg P]
    [OfScientific P] [LT P] [DecidableLT P]
    (get : ∀ state, Access.project (embed state) = state)
    (put : ∀ state next, Access.replace (embed state) next = embed next)
    (widen : R → P) (natSample : Nat → R) (natPhase : Nat → P) (sqrt : R → R)
    (count : Fin 5) :
    StorageRun embed (synthesize widen natSample natPhase sqrt count)
      (synthesize widen natSample natPhase sqrt count) := by
  have visits (lane : Lane) {left : Visit P → StateM S PUnit}
      {right : Visit P → StateM (Scene R P) PUnit}
      (body : ∀ visit, StorageRun embed (left visit) (right visit)) :
      StorageRun embed (forVisits lane left) (forVisits lane right) := by
    unfold forVisits
    apply StorageRun.bind
    · spectrumStep get put
    intro size
    apply StorageRun.finFold
    intro _ _
    apply StorageRun.bind
    · spectrumStep get put
    · exact body
  have fixupStep (lane : Lane) (osc : Oscillator) (detune : R) :
      StorageRun embed (fixup widen lane osc detune) (fixup widen lane osc detune) := by
    unfold fixup
    apply visits
    intro visit
    dsimp only
    split
    all_goals repeat' first | spectrumStep get put | apply StorageRun.bind | intro _
  have scatterStep (lane : Lane) (bin : Bin) (radius : R) (angle : P) :
      StorageRun embed (scatter lane bin radius angle) (scatter lane bin radius angle) := by
    unfold scatter
    repeat' first | spectrumStep get put | apply StorageRun.bind | intro _
  have dry (lane : Lane) (osc : Oscillator) (gain : R) :
      StorageRun embed (accumulateDry lane osc gain) (accumulateDry lane osc gain) := by
    unfold accumulateDry
    apply StorageRun.finFold
    intro _ _
    repeat' first | apply scatterStep | spectrumStep get put | apply StorageRun.bind | intro _
  have shifted (lane : Lane) (osc : Oscillator) (gain : R) (shift : PitchRatio) :
      StorageRun embed (accumulateShifted widen natSample natPhase lane osc gain shift)
        (accumulateShifted widen natSample natPhase lane osc gain shift) := by
    unfold accumulateShifted
    apply StorageRun.bind
    · spectrumStep get put
    intro scale
    apply visits
    intro visit
    split
    · exact StorageRun.pure _
    · apply StorageRun.bind
      · spectrumStep get put
      intro frequency
      apply StorageRun.bind
      · spectrumStep get put
      intro rounded
      apply StorageRun.bind
      · spectrumStep get put
      intro phase
      dsimp only
      split
      · exact StorageRun.pure _
      · apply StorageRun.bind
        · spectrumStep get put
        · intro _
          apply scatterStep
  have accumulateStep (lane : Lane) (osc : Oscillator) (gain : R) (shift : PitchRatio) :
      StorageRun embed (accumulate widen natSample natPhase lane osc gain shift)
        (accumulate widen natSample natPhase lane osc gain shift) := by
    unfold accumulate
    split
    · exact dry _ _ _
    · exact shifted _ _ _ _
  unfold synthesize
  apply StorageRun.bind
  · spectrumStep get put
  intro _
  unfold forLanes
  apply StorageRun.finFold
  intro _ lane
  apply StorageRun.bind
  · spectrumStep get put
  intro controls
  apply StorageRun.bind
  · apply StorageRun.finFold
    intro _ _
    apply fixupStep
  intro _
  apply StorageRun.finFold
  intro _ osc
  exact StorageRun.bind (dry _ _ _) (fun _ => accumulateStep _ _ _ _)

end DSP.Resynthesis.SpectrumStorage
