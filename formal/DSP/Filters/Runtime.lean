import DSP.Filters.TPTSVF.Runtime
import DSP.StateFocus

/-! Compact representations of the existing proved filter steps. Only memories
needed by later samples are persistent; observations are projected at export.
Every recurrence and tuner is reused from its original model. -/
namespace DSP

namespace OnePoleTPTLowPass.Runtime
structure State (R : Type) where
  G : R
  s : R

def save {R : Type} (s : OnePoleTPTLowPass R) : State R := ⟨s.G,s.s⟩

def restore {R : Type} [OfNat R 0] (s : State R) : OnePoleTPTLowPass R := ⟨s.G,s.s,0⟩

def observe {R : Type} (s : OnePoleTPTLowPass R) : Sample R := ⟨s.y⟩

section Processing
variable {R : Type} [OfNat R 0] [Sub R] [FMA R]

def model : Processor (OnePoleTPTLowPass R) (Sample R) (Sample R) :=
  fun state input => let next := OnePoleTPTLowPass.step state input; (next, observe next)

def process : Processor (State R) (Sample R) (Sample R) :=
  Processor.compact model save restore

instance : StatefulProcessor (State R) (Sample R) (Sample R) := ⟨Processor.action process⟩

@[simp] theorem step_restore (s : OnePoleTPTLowPass R) (x : Sample R) :
    OnePoleTPTLowPass.step (restore (save s)) x = OnePoleTPTLowPass.step s x := by
  rfl

theorem simulation : Processor.Simulation (model (R := R)) process (fun s m => m = save s) := by
  apply Processor.compact_simulation
  intro s x
  simp only [model, step_restore]

end Processing

def tune {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Div R] [Trig R]
    (spec : LogicalSpec R) (s : State R) : State R :=
  save (OnePoleTPTLowPass.computeCoefficients spec (restore s))

def tuneFloat := tune (R := Float)

section Coefficients
variable {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R] [LaneOps R]
  [Add R] [Div R] [Trig R]

instance : SetsCoefficients (State R) (CutoffSpec R) :=
  ⟨fun spec => modify (tune ⟨spec.val.value⟩)⟩

def tuneCertified (spec : CertifiedSpec (LogicalSpec R) (fun spec => TuningRange.cutoff ⟨spec.cutoff⟩))
    (state : State R) : State R :=
  Processor.install (⟨⟨spec.val.cutoff⟩, spec.property⟩ : CutoffSpec R) state

def tuneCertifiedFloat := tuneCertified (R := Float)

end Coefficients

theorem tune_save {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Div R] [Trig R]
    (spec : LogicalSpec R) (s : OnePoleTPTLowPass R) :
    tune spec (save s) = save (OnePoleTPTLowPass.computeCoefficients spec s) := rfl

def processFloat := process (R := Float)
end OnePoleTPTLowPass.Runtime

namespace OnePoleTPTHighPass.Runtime
structure State (R : Type) where
  lowPass : OnePoleTPTLowPass.Runtime.State R

def save {R : Type} (s : OnePoleTPTHighPass R) : State R := ⟨OnePoleTPTLowPass.Runtime.save s.lowPass⟩

def restore {R : Type} [OfNat R 0] (s : State R) : OnePoleTPTHighPass R := ⟨OnePoleTPTLowPass.Runtime.restore s.lowPass,0⟩

def observe {R : Type} (s : OnePoleTPTHighPass R) : Sample R := ⟨s.y⟩

section Processing
variable {R : Type} [OfNat R 0] [Sub R] [FMA R]

def model : Processor (OnePoleTPTHighPass R) (Sample R) (Sample R) :=
  fun state input => let next := OnePoleTPTHighPass.step state input; (next, observe next)

def process : Processor (State R) (Sample R) (Sample R) :=
  Processor.compact model save restore

instance : StatefulProcessor (State R) (Sample R) (Sample R) := ⟨Processor.action process⟩

@[simp] theorem step_restore (s : OnePoleTPTHighPass R) (x : Sample R) :
    OnePoleTPTHighPass.step (restore (save s)) x = OnePoleTPTHighPass.step s x := by
  simp only [save, restore, OnePoleTPTHighPass.step, OnePoleTPTLowPass.Runtime.step_restore]

theorem simulation : Processor.Simulation (model (R := R)) process (fun s m => m = save s) := by
  apply Processor.compact_simulation
  intro s x
  simp only [model, step_restore]

end Processing

def tune {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Div R] [Trig R]
    (spec : LogicalSpec R) (s : State R) : State R :=
  save (OnePoleTPTHighPass.computeCoefficients spec (restore s))

def tuneFloat := tune (R := Float)

section Coefficients
variable {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R] [LaneOps R]
  [Add R] [Div R] [Trig R]

instance : SetsCoefficients (State R) (CutoffSpec R) :=
  ⟨fun spec => modify (tune ⟨spec.val.value⟩)⟩

def tuneCertified (spec : CertifiedSpec (LogicalSpec R) (fun spec => TuningRange.cutoff ⟨spec.cutoff⟩))
    (state : State R) : State R :=
  Processor.install (⟨⟨spec.val.cutoff⟩, spec.property⟩ : CutoffSpec R) state

def tuneCertifiedFloat := tuneCertified (R := Float)

end Coefficients

theorem tune_save {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Div R] [Trig R]
    (spec : LogicalSpec R) (s : OnePoleTPTHighPass R) :
    tune spec (save s) = save (OnePoleTPTHighPass.computeCoefficients spec s) := rfl

def processFloat := process (R := Float)
end OnePoleTPTHighPass.Runtime

namespace TPTBaseWidth.Runtime
structure State (R : Type) where
  highPass : OnePoleTPTHighPass.Runtime.State R
  lowPass : OnePoleTPTLowPass.Runtime.State R

def save {R : Type} (s : TPTBaseWidth R) : State R := ⟨OnePoleTPTHighPass.Runtime.save s.highPass,OnePoleTPTLowPass.Runtime.save s.lowPass⟩

def restore {R : Type} [OfNat R 0] (s : State R) : TPTBaseWidth R := ⟨OnePoleTPTHighPass.Runtime.restore s.highPass,OnePoleTPTLowPass.Runtime.restore s.lowPass⟩

def observe {R : Type} (s : TPTBaseWidth R) : Sample R := ⟨s.lowPass.y⟩

section Processing
variable {R : Type} [OfNat R 0] [Sub R] [FMA R]

def model : Processor (TPTBaseWidth R) (Sample R) (Sample R) :=
  fun state input => let next := TPTBaseWidth.step state input; (next, observe next)

def process : Processor (State R) (Sample R) (Sample R) :=
  Processor.compact model save restore

instance : StatefulProcessor (State R) (Sample R) (Sample R) := ⟨Processor.action process⟩

@[simp] theorem step_restore (s : TPTBaseWidth R) (x : Sample R) :
    TPTBaseWidth.step (restore (save s)) x = TPTBaseWidth.step s x := by
  simp only [save, restore, TPTBaseWidth.step, OnePoleTPTHighPass.Runtime.step_restore, OnePoleTPTLowPass.Runtime.step_restore]

theorem simulation : Processor.Simulation (model (R := R)) process (fun s m => m = save s) := by
  apply Processor.compact_simulation
  intro s x
  simp only [model, step_restore]

end Processing

def tune {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Div R] [Trig R]
    (spec : LogicalSpec R) (s : State R) : State R :=
  save (TPTBaseWidth.computeCoefficients spec (restore s))

def tuneFloat := tune (R := Float)

section Coefficients
variable {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R] [LaneOps R]

structure CoefficientSpec (R : Type) [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R] [LaneOps R] where
  highPass : CutoffSpec R
  lowPass : CutoffSpec R

def validSpec (spec : LogicalSpec R) : Prop :=
  TuningRange.cutoff ⟨spec.highPass.cutoff⟩ ∧ TuningRange.cutoff ⟨spec.lowPass.cutoff⟩

def CoefficientSpec.ofLogical (spec : LogicalSpec R) (valid : validSpec spec) : CoefficientSpec R :=
  ⟨⟨⟨spec.highPass.cutoff⟩, valid.1⟩, ⟨⟨spec.lowPass.cutoff⟩, valid.2⟩⟩

variable [Add R] [Div R] [Trig R]

instance : SetsCoefficients (State R) (CoefficientSpec R) := ⟨fun spec => do
  focus State.highPass (fun s highPass => {s with highPass}) (SetsCoefficients.setCoefficients spec.highPass)
  focus State.lowPass (fun s lowPass => {s with lowPass}) (SetsCoefficients.setCoefficients spec.lowPass)⟩

def tuneCertified (spec : CertifiedSpec (LogicalSpec R) validSpec) (state : State R) : State R :=
  Processor.install (CoefficientSpec.ofLogical spec.val spec.property) state

def tuneCertifiedFloat := tuneCertified (R := Float)
end Coefficients

theorem tune_save {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Div R] [Trig R]
    (spec : LogicalSpec R) (s : TPTBaseWidth R) :
    tune spec (save s) = save (TPTBaseWidth.computeCoefficients spec s) := rfl

def processFloat := process (R := Float)
end TPTBaseWidth.Runtime

namespace MorphingTPTSVF.Runtime
structure State (R : Type) where
  svf : TPTSVF.Runtime.State R
  cosine : R
  sine : R
  blend : R

def save {R : Type} (s : MorphingTPTSVF R) : State R := ⟨TPTSVF.Runtime.save s.svf,s.cosine,s.sine,s.blend⟩

def restore {R : Type} [OfNat R 0] (s : State R) : MorphingTPTSVF R := ⟨TPTSVF.Runtime.restore s.svf,s.cosine,s.sine,s.blend,0⟩

def observe {R : Type} (s : MorphingTPTSVF R) : Sample R := ⟨s.output⟩

section Processing
variable {R : Type} [OfNat R 0] [OfNat R 2] [OfScientific R] [Add R] [Sub R] [Neg R] [Mul R] [FMA R] [IfLess R]

def model : Processor (MorphingTPTSVF R) (Sample R) (Sample R) :=
  fun state input => let next := MorphingTPTSVF.step state input; (next, observe next)

def process : Processor (State R) (Sample R) (Sample R) :=
  Processor.compact model save restore

instance : StatefulProcessor (State R) (Sample R) (Sample R) := ⟨Processor.action process⟩

@[simp] theorem step_restore (s : MorphingTPTSVF R) (x : Sample R) :
    MorphingTPTSVF.step (restore (save s)) x = MorphingTPTSVF.step s x := by
  simp only [save, restore, MorphingTPTSVF.step, TPTSVF.Runtime.step_restore]

theorem simulation : Processor.Simulation (model (R := R)) process (fun s m => m = save s) := by
  apply Processor.compact_simulation
  intro s x
  simp only [model, step_restore]

end Processing

def tune {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 2] [Add R] [Sub R] [Mul R]
    [Div R] [FMA R] [IfLess R] [Trig R] (spec : LogicalSpec R) (s : State R) : State R :=
  let svf := TPTSVF.Runtime.tune spec.svf s.svf
  let phase := MorphingTPTSVF.blendPhase spec.blend
  ⟨svf, Trig.cos2pi phase, Trig.sin2pi phase, spec.blend⟩

def tuneFloat := tune (R := Float)

def validSpec {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R] [LaneOps R]
    (spec : LogicalSpec R) : Prop :=
  TPTSVF.Runtime.validSpec spec.svf ∧ TuningRange.unitInterval spec.blend

section Coefficients
variable {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 2] [OfScientific R] [IfLess R] [LaneOps R]
  [Add R] [Sub R] [Mul R] [Div R] [FMA R] [Trig R]

instance : SetsCoefficients (State R) (CertifiedSpec (LogicalSpec R) validSpec) := ⟨fun spec => do
  focus State.svf (fun s svf => {s with svf})
    (SetsCoefficients.setCoefficients (TPTSVF.Runtime.CoefficientSpec.ofLogical spec.val.svf spec.property.1))
  let blend := spec.val.blend
  let phase := MorphingTPTSVF.blendPhase blend
  modify fun s => {s with blend, cosine := Trig.cos2pi phase, sine := Trig.sin2pi phase}⟩

def tuneCertified (spec : CertifiedSpec (LogicalSpec R) validSpec) (state : State R) : State R :=
  Processor.install spec state

def tuneCertifiedFloat := tuneCertified (R := Float)

theorem tuneCertified_save (spec : CertifiedSpec (LogicalSpec R) validSpec) (s : MorphingTPTSVF R) :
    tuneCertified spec (save s) = save (MorphingTPTSVF.computeCoefficients spec.val s) := rfl
end Coefficients

theorem tune_save {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 2] [Add R] [Sub R] [Mul R]
    [Div R] [FMA R] [IfLess R] [Trig R] (spec : LogicalSpec R) (s : MorphingTPTSVF R) :
    tune spec (save s) = save (MorphingTPTSVF.computeCoefficients spec s) := rfl

def processFloat := process (R := Float)
end MorphingTPTSVF.Runtime

namespace TPTLadder.Runtime
structure State (R : Type) where
  k : R
  stage1 : OnePoleTPTLowPass.Runtime.State R
  stage2 : OnePoleTPTLowPass.Runtime.State R
  stage3 : OnePoleTPTLowPass.Runtime.State R
  stage4 : OnePoleTPTLowPass.Runtime.State R

def save {R : Type} (s : TPTLadder R) : State R := ⟨s.k,OnePoleTPTLowPass.Runtime.save s.stage1,OnePoleTPTLowPass.Runtime.save s.stage2,OnePoleTPTLowPass.Runtime.save s.stage3,OnePoleTPTLowPass.Runtime.save s.stage4⟩

def restore {R : Type} [OfNat R 0] (s : State R) : TPTLadder R := ⟨s.k,0,OnePoleTPTLowPass.Runtime.restore s.stage1,OnePoleTPTLowPass.Runtime.restore s.stage2,OnePoleTPTLowPass.Runtime.restore s.stage3,OnePoleTPTLowPass.Runtime.restore s.stage4⟩

def observe {R : Type} (s : TPTLadder R) : Sample R := ⟨s.stage4.y⟩

section Processing
variable {R : Type} [OfNat R 0] [OfNat R 1] [Sub R] [Neg R] [Mul R] [Div R] [FMA R]

def model : Processor (TPTLadder R) (Sample R) (Sample R) :=
  fun state input => let next := TPTLadder.step state input; (next, observe next)

def process : Processor (State R) (Sample R) (Sample R) :=
  Processor.compact model save restore

instance : StatefulProcessor (State R) (Sample R) (Sample R) := ⟨Processor.action process⟩

@[simp] theorem step_restore (s : TPTLadder R) (x : Sample R) :
    TPTLadder.step (restore (save s)) x = TPTLadder.step s x := by
  simp only [save, restore, TPTLadder.step, OnePoleTPTLowPass.Runtime.step_restore]
  rfl

theorem simulation : Processor.Simulation (model (R := R)) process (fun s m => m = save s) := by
  apply Processor.compact_simulation
  intro s x
  simp only [model, step_restore]

end Processing

def tune {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Div R] [Trig R]
    (spec : LogicalSpec R) (s : State R) : State R :=
  save (TPTLadder.computeCoefficients spec (restore s))

def tuneFloat := tune (R := Float)

section Coefficients
variable {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 4] [OfScientific R] [IfLess R] [LaneOps R]
  [Add R] [Div R] [Trig R]

structure CoefficientSpec (R : Type) [OfNat R 0] [OfNat R 1] [OfNat R 4] [OfScientific R]
    [IfLess R] [LaneOps R] where
  cutoff : CutoffSpec R
  feedback : CertifiedSpec R (fun k => TuningRange.allLE 0 k ∧ TuningRange.allLT k 4)

def validSpec (spec : LogicalSpec R) : Prop :=
  TuningRange.cutoff ⟨spec.cutoff⟩ ∧ TuningRange.allLE 0 spec.feedback ∧ TuningRange.allLT spec.feedback 4

instance : SetsCoefficients (State R) (CoefficientSpec R) :=
  ⟨fun spec => modify (tune ⟨spec.cutoff.val.value, spec.feedback.val⟩)⟩

def tuneCertified (spec : CertifiedSpec (LogicalSpec R) validSpec) (state : State R) : State R :=
  Processor.install (⟨⟨⟨spec.val.cutoff⟩, spec.property.1⟩, ⟨spec.val.feedback, spec.property.2⟩⟩ :
    CoefficientSpec R) state

def tuneCertifiedFloat := tuneCertified (R := Float)
end Coefficients

theorem tune_save {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Div R] [Trig R]
    (spec : LogicalSpec R) (s : TPTLadder R) :
    tune spec (save s) = save (TPTLadder.computeCoefficients spec s) := rfl

def processFloat := process (R := Float)
end TPTLadder.Runtime

namespace TPTSVF4Pole.Runtime
structure State (R : Type) where
  stage1 : TPTSVF.Runtime.State R
  stage2 : TPTSVF.Runtime.State R

def save {R : Type} (s : TPTSVF4Pole R) : State R :=
  ⟨TPTSVF.Runtime.save s.stage1,TPTSVF.Runtime.save s.stage2⟩
def restore {R : Type} [OfNat R 0] (s : State R) : TPTSVF4Pole R :=
  ⟨TPTSVF.Runtime.restore s.stage1,TPTSVF.Runtime.restore s.stage2⟩

section
variable {R : Type} [OfNat R 0] [OfNat R 2] [Add R] [Sub R] [Neg R] [Mul R] [FMA R]
def modelLowPass : Processor (TPTSVF4Pole R) (Sample R) (Sample R) :=
  fun state input => let next := TPTSVF4Pole.stepLowPass state input; (next, ⟨next.stage2.lowPass⟩)
def processLowPass : Processor (State R) (Sample R) (Sample R) :=
  Processor.compact modelLowPass save restore

theorem simulationLowPass : Processor.Simulation (modelLowPass (R := R)) processLowPass (fun s m => m = save s) := by
  apply Processor.compact_simulation
  intro s x
  simp only [modelLowPass, TPTSVF4Pole.stepLowPass, restore, save, TPTSVF.Runtime.step_restore]
end

def processLowPassFloat := processLowPass (R := Float)

section
variable {R : Type} [OfNat R 0] [OfNat R 2] [Add R] [Sub R] [Neg R] [Mul R] [FMA R]
def modelHighPass : Processor (TPTSVF4Pole R) (Sample R) (Sample R) :=
  fun state input => let next := TPTSVF4Pole.stepHighPass state input; (next, ⟨next.stage2.highPass⟩)
def processHighPass : Processor (State R) (Sample R) (Sample R) :=
  Processor.compact modelHighPass save restore

structure HighPassOutput (R : Type) where
  highPass : R

instance : StatefulProcessor (State R) (Sample R) (HighPassOutput R) :=
  ⟨Processor.action (Processor.mapOutput (fun sample => ⟨sample.x⟩) processHighPass)⟩

theorem simulationHighPass : Processor.Simulation (modelHighPass (R := R)) processHighPass (fun s m => m = save s) := by
  apply Processor.compact_simulation
  intro s x
  simp only [modelHighPass, TPTSVF4Pole.stepHighPass, restore, save, TPTSVF.Runtime.step_restore]
end

def processHighPassFloat := processHighPass (R := Float)

section
variable {R : Type} [OfNat R 0] [OfNat R 2] [Add R] [Sub R] [Neg R] [Mul R] [FMA R]
def modelBandPass : Processor (TPTSVF4Pole R) (Sample R) (Sample R) :=
  fun state input => let next := TPTSVF4Pole.stepBandPass state input; (next, ⟨next.stage2.bandPass⟩)
def processBandPass : Processor (State R) (Sample R) (Sample R) :=
  Processor.compact modelBandPass save restore

theorem simulationBandPass : Processor.Simulation (modelBandPass (R := R)) processBandPass (fun s m => m = save s) := by
  apply Processor.compact_simulation
  intro s x
  simp only [modelBandPass, TPTSVF4Pole.stepBandPass, restore, save, TPTSVF.Runtime.step_restore]
end

def processBandPassFloat := processBandPass (R := Float)

def tune {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R] [Trig R]
    (spec : LogicalSpec R) (s : State R) : State R :=
  ⟨TPTSVF.Runtime.tune spec.stage1 s.stage1, TPTSVF.Runtime.tune spec.stage2 s.stage2⟩

def tuneFloat := tune (R := Float)

section Coefficients
variable {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R] [LaneOps R]
  [Add R] [Mul R] [Div R] [FMA R] [Trig R]

def validSpec (spec : LogicalSpec R) : Prop :=
  TPTSVF.Runtime.validSpec spec.stage1 ∧ TPTSVF.Runtime.validSpec spec.stage2

instance : SetsCoefficients (State R) (CertifiedSpec (LogicalSpec R) validSpec) := ⟨fun spec => do
  focus State.stage1 (fun s stage1 => {s with stage1})
    (SetsCoefficients.setCoefficients (TPTSVF.Runtime.CoefficientSpec.ofLogical spec.val.stage1 spec.property.1))
  focus State.stage2 (fun s stage2 => {s with stage2})
    (SetsCoefficients.setCoefficients (TPTSVF.Runtime.CoefficientSpec.ofLogical spec.val.stage2 spec.property.2))⟩

def tuneCertified (spec : CertifiedSpec (LogicalSpec R) validSpec) (state : State R) : State R :=
  Processor.install spec state

def tuneCertifiedFloat := tuneCertified (R := Float)

theorem tuneCertified_save (spec : CertifiedSpec (LogicalSpec R) validSpec) (s : TPTSVF4Pole R) :
    tuneCertified spec (save s) = save (TPTSVF4Pole.computeCoefficients spec.val s) := rfl
end Coefficients

theorem tune_save {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R] [Trig R]
    (spec : LogicalSpec R) (s : TPTSVF4Pole R) :
    tune spec (save s) = save (TPTSVF4Pole.computeCoefficients spec s) := rfl


end TPTSVF4Pole.Runtime

end DSP
