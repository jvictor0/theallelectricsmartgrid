import Init

namespace DSP

/-- One call consumes an input and returns the next state and current output. -/
abbrev Processor (State Input Output : Type) := State → Input → State × Output

/-- A sample or event step using the processor's current configuration. -/
class StatefulProcessor (State Input Output : Type) where
  process : Input → StateM State Output

/-- Submit this sample's tuning specification. Implementations can install it
immediately, reuse cached coefficients, or latch it for a scheduled transition. -/
class SetsCoefficients (State Spec : Type) where
  setCoefficients : Spec → StateM State PUnit

namespace Processor

def action {State Input Output : Type} (step : Processor State Input Output)
    (input : Input) : StateM State Output :=
  modifyGet fun state =>
    let (next, output) := step state input
    (output, next)

def transition {State Input Output : Type} (step : Input → StateM State Output) :
    Processor State Input Output := fun state input =>
  let (output, next) := (step input).run state
  (next, output)

/-- Adapt coefficient-only state actions to the sampled-filter exporter. -/
def install {State Spec : Type} [SetsCoefficients State Spec] (spec : Spec) (state : State) : State :=
  ((SetsCoefficients.setCoefficients spec).run state).2

/-- The shared sample entry point for live-tunable processors. Use the same
action on a child through `DSP.focus` when its controls become available. -/
def tuned {State Spec Input Output : Type} [SetsCoefficients State Spec]
    [StatefulProcessor State Input Output] (spec : Spec) (input : Input) : StateM State Output := do
  SetsCoefficients.setCoefficients spec
  StatefulProcessor.process input

end Processor

end DSP
