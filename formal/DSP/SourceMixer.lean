import DSP.Channels.Gather
import DSP.Filters.StateResponse
import DSP.SmartGridOne.TuningArithmetic

namespace DSP.SourceMixer

open SmartGridOne SmartGridOne.ParameterCurve

structure Snapshot (R : Type) where
  highPass : TPTSVF.Runtime.Snapshot R
  lowPass : TPTSVF.Runtime.Snapshot R

private def gatherSections {R S : Type} [GatherScalars 4 R S]
    (read : Fin 4 → TPTSVF.Runtime.Snapshot S) : TPTSVF.Runtime.Snapshot R :=
  ⟨GatherScalars.gather (fun i => (read i).k),
    GatherScalars.gather (fun i => (read i).a1),
    GatherScalars.gather (fun i => (read i).a2),
    GatherScalars.gather (fun i => (read i).a3)⟩

variable {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [ParameterOrder R]
  [UnitPhaseBounds R] [IfLess R] [LaneOps R] [Mul R] [Div R] [Sub R] [DelayMath R]

variable (R) in
structure StripState where
  highPass : TPTSVF.Runtime.State R
  lowPass : TPTSVF.Runtime.State R
  highQ : ExpCache (0.5 : R) 3.4594316186372973
  lowQ : ExpCache (0.5 : R) 3.4594316186372973
  gain : ExpParam.Fixed R 0 1

variable (R) in
structure StripSpec where
  highCutoff : CutoffSpec R
  lowCutoff : CutoffSpec R

variable (R) in
structure StripInput where
  sample : R
  gain : R
  hpCutoff : CertifiedSpec R Positive
  lpFactor : CertifiedSpec R Positive

structure StripOutput (R : Type) where
  preFilter : R
  postFilter : R

section Strip

variable [OfNat R 2] [Add R] [Neg R] [FMA R] [Trig R] [IntervalLaws R]
  [BinaryLog R] [TuningArithmetic R]

def stripSpec (hpCutoff lpFactor : CertifiedSpec R Positive) : StripSpec R :=
  ⟨⟨⟨minValue 0.499 hpCutoff.val⟩, TuningArithmetic.minCutoff hpCutoff.property⟩,
    ⟨⟨minValue 0.499 (hpCutoff.val * lpFactor.val)⟩,
      TuningArithmetic.minCutoff (TuningArithmetic.mulPos hpCutoff.property lpFactor.property)⟩⟩

def setStripCoefficients (spec : StripSpec R) : StateM (StripState R) PUnit := do
  let zero : KnobValue R := ⟨0, IntervalLaws.zero⟩
  let high ← focus StripState.highQ (fun s highQ => {s with highQ}) (updateExp 0.5 3.4594316186372973 zero)
  focus StripState.highPass (fun s highPass => {s with highPass})
    (modify (TPTSVF.Runtime.tune ⟨spec.highCutoff.val.value, high.val⟩))
  let low ← focus StripState.lowQ (fun s lowQ => {s with lowQ}) (updateExp 0.5 3.4594316186372973 zero)
  focus StripState.lowPass (fun s lowPass => {s with lowPass})
    (modify (TPTSVF.Runtime.tune ⟨spec.lowCutoff.val.value, low.val⟩))

instance : SetsCoefficients (StripState R) (StripSpec R) := ⟨setStripCoefficients⟩

def processStrip (sample gain : R) : StateM (StripState R) (StripOutput R) := do
  let preFilter := sample * gain
  let low : TPTSVF.Runtime.LowPassOutput R ←
    focus StripState.lowPass (fun s lowPass => {s with lowPass})
      (StatefulProcessor.process (Sample.mk preFilter))
  let high : TPTSVF.Runtime.HighPassOutput R ←
    focus StripState.highPass (fun s highPass => {s with highPass})
      (StatefulProcessor.process (Sample.mk low.lowPass))
  pure ⟨preFilter, high.highPass⟩

instance : StatefulProcessor (StripState R) R (StripOutput R) := ⟨fun sample => do
  let gain ← readState fun state : StripState R => state.gain.mapped.val
  processStrip sample gain⟩

structure PreparedSample (R : Type) where
  sample : R
  gain : R

instance : StatefulProcessor (StripState R) (PreparedSample R) (StripOutput R) :=
  ⟨fun input => processStrip input.sample input.gain⟩

structure EncoderStripSample (R : Type) where
  sample : R
  channel : Fin 4

variable (R) in
structure EncoderStripState where
  strip : StripState R
  minimum : CertifiedSpec R Positive
  highPass : ExpCache minimum.val 9.965784284662087
  lowPass : ExpCache (1 : R) 9.965784284662087

instance : SmartGridOne.Module PUnit (EncoderStripState R) (StripInput R)
    (StripState R) (StripSpec R) (PreparedSample R) (StripOutput R) where
  Valid _ _ := True
  getProc := EncoderStripState.strip
  putProc s strip := {s with strip}
  procInput input := ⟨input.sample, input.gain⟩
  makeSpec _ input _ := pure (stripSpec input.hpCutoff input.lpFactor)

def strip (input : StripInput R) : StateM (EncoderStripState R) (StripOutput R) :=
  fun state => SmartGridOne.runModule PUnit.unit input trivial state

variable (R) in
structure StripInit where
  minCutoff : CertifiedSpec R Positive

def initStrip (input : StripInit R) : StateM (EncoderStripState R) PUnit := do
  modify fun state =>
    {state with minimum := input.minCutoff, highPass := initialExp _ _, lowPass := initialExp _ _}
  focus EncoderStripState.strip (fun s strip => {s with strip}) do
    modify fun state =>
      {state with
        gain := initialUnit
        highQ := initialExp _ _
        lowQ := initialExp _ _
        highPass := TPTSVF.Runtime.tune ⟨0.1, 0.5⟩ state.highPass
        lowPass := TPTSVF.Runtime.tune ⟨0.1, 0.5⟩ state.lowPass}

/-- The high-pass minimum is fixed by the engine rate at startup. -/
private def updateHigh (knob : KnobValue R) : StateM (EncoderStripState R) (CertifiedSpec R Positive) :=
  focusIndexed EncoderStripState.minimum EncoderStripState.highPass (fun s highPass => {s with highPass})
    fun minimum => do
      let hp ← updateExp minimum.val 9.965784284662087 knob
      pure ⟨hp.val, expRange_positive minimum.property hp⟩


instance : SmartGridOne.Module (SmartGridOne.Encoders R) (EncoderStripState R) (EncoderStripSample R)
    (StripState R) (StripSpec R) R (StripOutput R) where
  Valid _ _ := True
  getProc := EncoderStripState.strip
  putProc := fun s strip => {s with strip}
  procInput := EncoderStripSample.sample
  makeSpec enc input _ := do
    let knob (family : Fin 4 → EncoderId) (normalized : ∀ i, ¬ (family i).isBipolar := by decide) :=
      enc.getIndexed family input.channel normalized
    let hp ← updateHigh (knob .sourceHP)
    let lp ← focus EncoderStripState.lowPass (fun s lowPass => {s with lowPass})
      (updateExp 1 9.965784284662087 (knob .sourceLP))
    focus EncoderStripState.strip (fun s strip => {s with strip}) do
      focus StripState.gain (fun s gain => {s with gain}) do
        let _ ← updateZeroedUnit (OfScientific.ofScientific 8 false 0 : R) (TuningArithmetic.aboveOne 8 (by decide)) (knob .sourceGain)
        pure ⟨⟩
    pure (stripSpec hp ⟨lp.val, expRange_positive TuningArithmetic.onePos lp⟩)

end Strip

variable (R) in
structure StripOwner where
  state : EncoderStripState R

section Capture
variable {P S : Type} [GatherScalars 4 P S] [OfNat S 0] [OfNat S 1] [OfScientific S] [ParameterOrder S]
  [UnitPhaseBounds S] [IfLess S] [LaneOps S] [Mul S] [Div S] [Sub S] [DelayMath S]

variable (S) in
structure State where
  sources : Fin 4 → StripOwner S

def capture (_ : PUnit.{1}) : StateM (State S) (Snapshot P) := do
  let state ← get
  let read := fun i => (state.sources i).state.strip
  pure ⟨gatherSections (fun i => HasSnapshot.snapshot (read i).highPass),
    gatherSections (fun i => HasSnapshot.snapshot (read i).lowPass)⟩

end Capture

section Bank

variable [OfNat R 2] [Add R] [Neg R] [FMA R] [Trig R] [IntervalLaws R]
  [BinaryLog R] [TuningArithmetic R]

structure Four (A : Type) where
  first : A
  second : A
  third : A
  fourth : A

structure BankInput (R : Type) where
  samples : Vector R 4

structure BankFrame (R : Type) [UnitPhaseBounds R] where
  encoders : Encoders R
  live : BankInput R

variable (R) in
structure BankState where
  processor : State R

private def atSource {A : Type} (i : Fin 4) (action : StateM (EncoderStripState R) A) :
    StateM (State R) A :=
  focus State.sources (fun s sources => {s with sources}) <|
    focusFunctionElement i <| focus StripOwner.state (fun s state => {s with state}) action

def initBank (input : StripInit R) : StateM (BankState R) PUnit :=
  focus BankState.processor (fun s processor => {s with processor}) <|
    Fin.foldlM 4 (fun (_ : PUnit) i => atSource i (initStrip input)) PUnit.unit

private def tuneSource (i : Fin 4) (spec : StripSpec R) : StateM (State R) PUnit :=
  atSource i <| focus EncoderStripState.strip (fun s strip => {s with strip})
    (SetsCoefficients.setCoefficients spec)

instance : SetsCoefficients (State R) (Four (StripSpec R)) where
  setCoefficients specs := do
    tuneSource 0 specs.first
    tuneSource 1 specs.second
    tuneSource 2 specs.third
    tuneSource 3 specs.fourth

private def renderSource (i : Fin 4) (sample : R) : StateM (State R) (StripOutput R) :=
  atSource i <| focus EncoderStripState.strip (fun s strip => {s with strip})
    (StatefulProcessor.process sample)

instance : StatefulProcessor (State R) (BankInput R) (Four (StripOutput R)) where
  process input := do
    let a ← renderSource 0 (input.samples.get 0)
    let b ← renderSource 1 (input.samples.get 1)
    let c ← renderSource 2 (input.samples.get 2)
    let d ← renderSource 3 (input.samples.get 3)
    pure ⟨a, b, c, d⟩

instance : Module (Encoders R) (BankState R) (BankInput R) (State R) (Four (StripSpec R))
    (BankInput R) (Four (StripOutput R)) where
  Valid _ _ := True
  getProc := BankState.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec enc input _ := focus BankState.processor (fun s processor => {s with processor}) do
    let prepare (i : Fin 4) := atSource i
      (Module.makeSpec enc (EncoderStripSample.mk (input.samples.get i) i) trivial)
    let a ← prepare 0
    let b ← prepare 1
    let c ← prepare 2
    let d ← prepare 3
    pure ⟨a, b, c, d⟩

/-- All four strips read the same encoder frame before their filters advance. -/
def runBank (frame : BankFrame R) : StateM (BankState R) (Four (StripOutput R)) :=
  fun state => runModule frame.encoders frame.live trivial state

end Bank

structure VocoderFeed (S : Type) where
  enabled : Bool
  signal : S

structure VocoderInput (S : Type) where
  channels : SmartGridOne.BorrowedInput (Fin 4 → S)
  sends : SmartGridOne.BorrowedInput (Vector Bool 4)

variable {S : Type} [OfNat S 0] [OfScientific S] [Mul S] [Add S]

private def mixVocoderFeed (input : VocoderInput S) : VocoderFeed S :=
  let send := input.sends.value.get
  let enabled := send 0 || send 1 || send 2 || send 3
  let signal := Fin.foldl 4 (fun prior channel =>
    if send channel then prior + 0.5 * input.channels.value channel else prior) 0
  ⟨enabled, signal⟩

structure VocoderFeedState where
  processor : PUnit

instance : StatefulProcessor PUnit (VocoderInput S) (VocoderFeed S) :=
  ⟨fun input => pure (mixVocoderFeed input)⟩

instance : SmartGridOne.Module PUnit VocoderFeedState (VocoderInput S) PUnit PUnit (VocoderInput S) (VocoderFeed S) where
  Valid _ _ := True
  getProc := VocoderFeedState.processor
  putProc s processor := {s with processor}
  procInput := id
  makeSpec _ _ _ := pure ⟨⟩

def vocoderFeed (input : VocoderInput S) : VocoderFeed S :=
  (SmartGridOne.runModule (S := VocoderFeedState) (PUnit.unit : PUnit) input trivial ⟨PUnit.unit⟩).1

def vocoderFeed32 (input : VocoderInput Float32) : VocoderFeed Float32 := vocoderFeed input

end DSP.SourceMixer
