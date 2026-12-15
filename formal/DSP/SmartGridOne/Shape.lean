import DSP.SmartGridOne.TuningArithmetic
import DSP.VoiceShape
import DSP.Transcendental

namespace SmartGridOne.Shape

open DSP ParameterCurve

structure Sample (R : Type) where
  sample : R
  baseFreq : R
  trackingPivot : R
  hostNyquist : R
  trio : Trio

structure Tracking (R : Type) where
  baseFreq : R
  trackingPivot : R
  hostNyquist : R

private def Sample.tracking {R : Type} (input : Sample R) : Tracking R :=
  ⟨input.baseFreq, input.trackingPivot, input.hostNyquist⟩

structure Input (R : Type) [UnitPhaseBounds R] where
  encoders : Encoders R
  live : Sample R

structure Knobs (R : Type) [UnitPhaseBounds R] where
  lowCutoff : KnobValue R
  highCutoff : KnobValue R
  lowResonance : KnobValue R
  highResonance : KnobValue R
  drive : KnobValue R
  reducer : KnobValue R

variable {R : Type} [UnitPhaseBounds R] [OfNat R 0] [OfNat R 1] [OfNat R 2]
  [OfNat R 10] [OfNat R 11] [OfNat R 12] [OfNat R 49]
  [OfScientific R] [Add R] [Sub R] [Neg R] [Mul R] [Div R] [FMA R]
  [IfLess R] [Tanh R] [LaneOps R] [Trig R] [DelayMath R] [BinaryLog R]

variable [ParameterOrder R] [IntervalLaws R] [TuningArithmetic R]

def readKnobs (enc : Encoders R) (trio : Trio) : Knobs R :=
  ⟨enc.getIndexed .lpCutoff trio, enc.getIndexed .hpCutoff trio, enc.getIndexed .lpResonance trio,
    enc.getIndexed .hpResonance trio, enc.getIndexed .filterDrive trio, enc.getIndexed .sampleRateReduction trio⟩

structure Mapping (start : R) where
  lowCutoff : ExpCache start 12
  highCutoff : ExpCache (0.25 : R) 10
  lowResonance : ExpParam.Fixed R 0 1
  highResonance : ExpParam.Fixed R 0 1
  drive : ExpCache (0.25 : R) 4.321928094887363
  reducer : ExpCache (1 : R) 11

structure Mapped (start : R) where
  lowCutoff : ExpRange start 12
  highCutoff : ExpRange (0.25 : R) 10
  lowResonance : KnobValue R
  highResonance : KnobValue R
  drive : ExpRange (0.25 : R) 4.321928094887363
  reducer : ExpRange (1 : R) 11

private def mapKnobs {start : R} (knobs : Knobs R) : StateM (Mapping start) (Mapped start) := do
  let low ← focus Mapping.lowCutoff (fun s lowCutoff => {s with lowCutoff}) (updateExp start 12 knobs.lowCutoff)
  let high ← focus Mapping.highCutoff (fun s highCutoff => {s with highCutoff}) (updateExp 0.25 10 knobs.highCutoff)
  let base : R := OfScientific.ofScientific 49 false 0
  have above : TuningRange.allLT 1 base := TuningArithmetic.aboveOne 49 (by decide)
  let lowRes ← focus Mapping.lowResonance (fun s lowResonance => {s with lowResonance})
    (updateZeroedUnit base above knobs.lowResonance)
  let highRes ← focus Mapping.highResonance (fun s highResonance => {s with highResonance})
    (updateZeroedUnit base above knobs.highResonance)
  let drive ← focus Mapping.drive (fun s drive => {s with drive}) (updateExp 0.25 4.321928094887363 knobs.drive)
  let reducer ← focus Mapping.reducer (fun s reducer => {s with reducer}) (updateExp 1 11 knobs.reducer)
  pure ⟨low, high, asKnob lowRes, asKnob highRes, drive, reducer⟩

private def lowFreq {start : R} (input : Tracking R) (mapped : Mapped start) (limit : R) : R :=
  let lowBase := DelayMath.exp2 (BinaryLog.log2 (input.baseFreq / input.trackingPivot) * 0.707)
    * input.trackingPivot
  let cutoff := lowBase * mapped.highCutoff.val * mapped.lowCutoff.val
  minValue limit cutoff

private def highFreq {start : R} (input : Tracking R) (mapped : Mapped start) : R :=
  let cutoff := input.baseFreq * mapped.highCutoff.val
  let hostCutoff := minValue input.hostNyquist cutoff
  minValue 0.499 hostCutoff

private def ladderStart : R := 0.25 * (1 / 0.43497944204608224)

private def ladderSpec (input : Tracking R) (mapped : Mapped (ladderStart (R := R))) (highQ : R) :
    VoiceShape.LadderControls R :=
  ⟨⟨lowFreq input mapped 0.5, mapped.lowResonance.val, mapped.drive.val⟩,
    ⟨highFreq input mapped, highQ⟩, input.baseFreq * mapped.reducer.val⟩

private def svfSpec (input : Tracking R) (mapped : Mapped (0.25 : R)) (highQ lowQ : R) :
    VoiceShape.SVFControls R :=
  let cutoff := lowFreq input mapped input.hostNyquist
  ⟨⟨minValue 0.499 cutoff, lowQ⟩,
    ⟨highFreq input mapped, highQ⟩, input.baseFreq * mapped.reducer.val, mapped.drive.val⟩

structure Tracking.Valid (t : Tracking R) : Prop where
  base : Positive t.baseFreq
  pivot : Positive t.trackingPivot
  nyquist : Positive t.hostNyquist

section
omit [OfNat R 2] [OfNat R 49] [Add R] [Neg R] [FMA R] [Tanh R] [Trig R] [IntervalLaws R]

private theorem lowPos {start limit : R} (input : Tracking R) (mapped : Mapped start)
    (h : input.Valid) (hs : Positive start) (hl : Positive limit) : Positive (lowFreq input mapped limit) :=
  TuningArithmetic.minPos hl (TuningArithmetic.mulPos (TuningArithmetic.mulPos
    (TuningArithmetic.mulPos (TuningArithmetic.expPos _) h.pivot)
    (expRange_positive (TuningArithmetic.decimalPos _ _ _ (by decide)) mapped.highCutoff))
    (expRange_positive hs mapped.lowCutoff))

private theorem highCutoff {start : R} (input : Tracking R) (mapped : Mapped start) (h : input.Valid) :
    TuningRange.cutoff ⟨highFreq input mapped⟩ :=
  TuningArithmetic.minCutoff (TuningArithmetic.minPos h.nyquist (TuningArithmetic.mulPos h.base
    (expRange_positive (TuningArithmetic.decimalPos _ _ _ (by decide)) mapped.highCutoff)))

private theorem ratePos {start : R} (input : Tracking R) (mapped : Mapped start) (h : input.Valid) :
    Positive (input.baseFreq * mapped.reducer.val) :=
  TuningArithmetic.mulPos h.base (expRange_positive TuningArithmetic.onePos mapped.reducer)

end

variable (R) in
structure LadderProcessor where
  core : VoiceShape.LadderState R
  knobs : Mapping (ladderStart (R := R))
  highQ : ExpCache (0.5 : R) 3.4594316186372973

variable (R) in
structure SVFProcessor where
  core : VoiceShape.SVFState R
  knobs : Mapping (0.25 : R)
  highQ : ExpCache (0.5 : R) 3.4594316186372973
  lowQ : ExpCache (0.5 : R) 3.4594316186372973

structure PreparedTuning (start : R) where
  tracking : Tracking R
  mapped : Mapped start

structure Prepared (start : R) where
  sample : R
  tuning : PreparedTuning start

abbrev PreparedLadderRequest := CertifiedSpec (PreparedTuning (ladderStart (R := R)))
  (fun t => t.tracking.Valid)
abbrev PreparedSVFRequest := CertifiedSpec (PreparedTuning (0.25 : R))
  (fun t => t.tracking.Valid)

instance [SquareRoot R] : SetsCoefficients (LadderProcessor R) (PreparedLadderRequest (R := R)) where
  setCoefficients spec := do
    let mapped := spec.val.mapped
    let high ← focus LadderProcessor.highQ (fun s highQ => {s with highQ})
      (updateExp 0.5 3.4594316186372973 mapped.highResonance)
    focus LadderProcessor.core (fun s core => {s with core})
      (VoiceShape.tuneLadder (ladderSpec spec.val.tracking mapped high.val)
        (by
          have hs : Positive (ladderStart (R := R)) := TuningArithmetic.mulPos
            (TuningArithmetic.decimalPos _ _ _ (by decide))
            (TuningArithmetic.divPos TuningArithmetic.onePos (TuningArithmetic.decimalPos _ _ _ (by decide)))
          have half : Positive (0.5 : R) := TuningArithmetic.decimalPos _ _ _ (by decide)
          exact ⟨⟨TuningArithmetic.minPos half (lowPos _ mapped spec.property hs half),
            TuningArithmetic.unit mapped.lowResonance,
            expRange_positive (TuningArithmetic.decimalPos _ _ _ (by decide)) mapped.drive⟩,
            ⟨highCutoff _ mapped spec.property, expRange_positive half high⟩,
            ratePos _ mapped spec.property⟩))

instance : SetsCoefficients (SVFProcessor R) (PreparedSVFRequest (R := R)) where
  setCoefficients spec := do
    let mapped := spec.val.mapped
    let high ← focus SVFProcessor.highQ (fun s highQ => {s with highQ})
      (updateExp 0.5 3.4594316186372973 mapped.highResonance)
    let low ← focus SVFProcessor.lowQ (fun s lowQ => {s with lowQ})
      (updateExp 0.5 3.4594316186372973 mapped.lowResonance)
    focus SVFProcessor.core (fun s core => {s with core})
      (VoiceShape.tuneSVF (svfSpec spec.val.tracking mapped high.val low.val)
        (by
          have half : Positive (0.5 : R) := TuningArithmetic.decimalPos _ _ _ (by decide)
          exact ⟨⟨TuningArithmetic.minCutoff (lowPos _ mapped spec.property
            (TuningArithmetic.decimalPos _ _ _ (by decide)) spec.property.nyquist), expRange_positive half low⟩,
            ⟨highCutoff _ mapped spec.property, expRange_positive half high⟩, ratePos _ mapped spec.property⟩))

instance : StatefulProcessor (LadderProcessor R) R R :=
  ⟨fun sample => focus LadderProcessor.core (fun s core => {s with core}) (VoiceShape.processLadder sample)⟩

instance : StatefulProcessor (SVFProcessor R) R R :=
  ⟨fun sample => focus SVFProcessor.core (fun s core => {s with core}) (VoiceShape.processSVF sample)⟩

variable (R) in
structure Ladder where
  processor : LadderProcessor R

variable (R) in
structure SVF where
  processor : SVFProcessor R

private def initialMapping (start : R) : Mapping start :=
  ⟨initialExp start 12, initialExp 0.25 10, initialUnit, initialUnit,
    initialExp 0.25 4.321928094887363, initialExp 1 11⟩

def initializeLadder [SquareRoot R] (controls : VoiceShape.LadderControls R) (valid : controls.Valid) :
    StateM (Ladder R) PUnit :=
  focus Ladder.processor (fun s processor => {s with processor}) do
    modify fun s => {s with knobs := initialMapping _, highQ := initialExp 0.5 3.4594316186372973}
    focus LadderProcessor.core (fun s core => {s with core}) (VoiceShape.tuneLadder controls valid)

def initializeSVF (controls : VoiceShape.SVFControls R) (valid : controls.Valid) : StateM (SVF R) PUnit :=
  focus SVF.processor (fun s processor => {s with processor}) do
    modify fun s =>
      {s with knobs := initialMapping _, highQ := initialExp 0.5 3.4594316186372973, lowQ := initialExp 0.5 3.4594316186372973}
    focus SVFProcessor.core (fun s core => {s with core}) (VoiceShape.tuneSVF controls valid)

instance : Module (Encoders R) (Ladder R) (Sample R) (LadderProcessor R) (PreparedLadderRequest (R := R)) R R where
  Valid _ input := input.tracking.Valid
  getProc := Ladder.processor
  putProc s processor := {s with processor}
  procInput := Sample.sample
  makeSpec enc input valid := do
    let mapped ← focus Ladder.processor (fun s processor => {s with processor}) <|
      focus LadderProcessor.knobs (fun s knobs => {s with knobs}) (mapKnobs (readKnobs enc input.trio))
    pure ⟨⟨input.tracking, mapped⟩, valid⟩

instance : Module (Encoders R) (SVF R) (Sample R) (SVFProcessor R) (PreparedSVFRequest (R := R)) R R where
  Valid _ input := input.tracking.Valid
  getProc := SVF.processor
  putProc s processor := {s with processor}
  procInput := Sample.sample
  makeSpec enc input valid := do
    let mapped ← focus SVF.processor (fun s processor => {s with processor}) <|
      focus SVFProcessor.knobs (fun s knobs => {s with knobs}) (mapKnobs (readKnobs enc input.trio))
    pure ⟨⟨input.tracking, mapped⟩, valid⟩

def ladder [SquareRoot R] (input : Input R) (valid : input.live.tracking.Valid) : StateM (Ladder R) R :=
  fun state => runModule input.encoders input.live valid state

def svf (input : Input R) (valid : input.live.tracking.Valid) : StateM (SVF R) R :=
  fun state => runModule input.encoders input.live valid state

instance : Module PUnit (Ladder R) (Prepared (ladderStart (R := R)))
    (LadderProcessor R) (PreparedLadderRequest (R := R)) R R where
  Valid _ input := input.tuning.tracking.Valid
  getProc := Ladder.processor
  putProc s processor := {s with processor}
  procInput := Prepared.sample
  makeSpec _ input valid := pure ⟨input.tuning, valid⟩

instance : Module PUnit (SVF R) (Prepared (0.25 : R))
    (SVFProcessor R) (PreparedSVFRequest (R := R)) R R where
  Valid _ input := input.tuning.tracking.Valid
  getProc := SVF.processor
  putProc s processor := {s with processor}
  procInput := Prepared.sample
  makeSpec _ input valid := pure ⟨input.tuning, valid⟩

def ladderPrepared [SquareRoot R] (input : Prepared (ladderStart (R := R)))
    (valid : input.tuning.tracking.Valid) : StateM (Ladder R) R :=
  fun state => runModule PUnit.unit input valid state

def svfPrepared (input : Prepared (0.25 : R)) (valid : input.tuning.tracking.Valid) :
    StateM (SVF R) R :=
  fun state => runModule PUnit.unit input valid state

structure DCBlocker (R : Type) where
  alpha : R
  output : R
  previous : R

structure DCState (R : Type) where
  processor : DCBlocker R

structure DCInput (R : Type) where
  sample : R

instance : StatefulProcessor (DCBlocker R) R R :=
  ⟨fun sample => do
    let state ← get
    let output := state.alpha * (state.output + sample - state.previous)
    modify fun s => {s with previous := sample}
    modify fun s => {s with output}
    pure output⟩

instance : SetsCoefficients (DCBlocker R) PUnit := ⟨fun _ => pure ⟨⟩⟩

instance : Module PUnit (DCState R) (DCInput R) (DCBlocker R) PUnit R R where
  Valid _ _ := True
  getProc := DCState.processor
  putProc s processor := {s with processor}
  procInput := DCInput.sample
  makeSpec _ _ _ := pure ⟨⟩

def blockDC (input : DCInput R) : StateM (DCState R) R :=
  fun state => runModule PUnit.unit input trivial state

variable (R) in
structure Machines where
  dc : DCState R
  ladder : Ladder R
  svf : SVF R

structure MachineInput (R : Type) where
  sample : BorrowedInput R
  baseFreq : R
  rates : BorrowedInput (Vector R 3)
  trio : Trio
  useLadder : Bool
  thru : Bool

private def MachineInput.voice (input : MachineInput R) (filtered : R) : Sample R :=
  let rates := input.rates.value
  ⟨filtered, if input.thru then rates.get 0 else input.baseFreq, rates.get 1, rates.get 2, input.trio⟩

structure MachineFrame (R : Type) [UnitPhaseBounds R] where
  encoders : Encoders R
  live : MachineInput R

def processMachines [SquareRoot R] (frame : MachineFrame R)
    (valid : (frame.live.voice frame.live.sample.value).tracking.Valid) :
    StateM (Machines R) R := do
  let filtered ← focus Machines.dc (fun s dc => {s with dc}) (blockDC ⟨frame.live.sample.value⟩)
  let signal := frame.live.voice filtered
  if frame.live.useLadder then
    focus Machines.ladder (fun s ladder => {s with ladder}) (ladder ⟨frame.encoders, signal⟩ valid)
  else
    focus Machines.svf (fun s svf => {s with svf}) (svf ⟨frame.encoders, signal⟩ valid)

structure Startup (R : Type) where
  dcFrequency : R
  ladder : VoiceShape.LadderControls R
  svf : VoiceShape.SVFControls R

def initializeMachines [SquareRoot R] (input : Startup R) (valid : input.ladder.Valid ∧ input.svf.Valid) :
    StateM (Machines R) PUnit := do
  let alpha := DelayMath.exp2 ((-(minValue 0.499 input.dcFrequency * 6.283185307179586)) * 1.4426950408889634)
  focus Machines.dc (fun s dc => {s with dc}) (set (⟨⟨alpha, 0, 0⟩⟩ : DCState R))
  focus Machines.ladder (fun s ladder => {s with ladder}) (initializeLadder input.ladder valid.1)
  focus Machines.svf (fun s svf => {s with svf}) (initializeSVF input.svf valid.2)

end SmartGridOne.Shape
