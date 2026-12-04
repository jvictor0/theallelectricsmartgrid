import DSP.Processor.Run

namespace DSP.Processor

variable {S T I O : Type}

def Simulation (p : Processor S I O) (q : Processor T I O) (rel : S → T → Prop) : Prop :=
  ∀ s t, rel s t → ∀ x, rel (p s x).1 (q t x).1 ∧ (p s x).2 = (q t x).2

/-- A comparison across representations can use different input, output, and
state types. It supplies the relations appropriate to the arithmetic model. -/
def SimulationBetween {J P : Type} (p : Processor S I O) (q : Processor T J P)
    (states : S → T → Prop) (inputs : I → J → Prop) (outputs : O → P → Prop) : Prop :=
  ∀ s t, states s t → ∀ x y, inputs x y →
    states (p s x).1 (q t y).1 ∧ outputs (p s x).2 (q t y).2

theorem run_simulationBetween {J P : Type} {p : Processor S I O} {q : Processor T J P}
    {states : S → T → Prop} {inputs : I → J → Prop} {outputs : O → P → Prop}
    (h : SimulationBetween p q states inputs outputs) (u : Nat → I) (v : Nat → J)
    (hinput : ∀ n, inputs (u n) (v n)) (s : S) (t : T) (hinit : states s t) (n : Nat) :
    outputs (run p u s n) (run q v t n) := by
  have stateAt : ∀ k, states (runState p u s k) (runState q v t k) := by
    intro k
    induction k with
    | zero => exact hinit
    | succ k ih => exact (h _ _ ih _ _ (hinput k)).1
  exact (h _ _ (stateAt n) _ _ (hinput n)).2

theorem runState_simulation (p : Processor S I O) (q : Processor T I O)
    (rel : S → T → Prop) (h : Simulation p q rel) (u : Nat → I)
    (s : S) (t : T) (hinit : rel s t) (n : Nat) :
    rel (runState p u s n) (runState q u t n) := by
  induction n with
  | zero => exact hinit
  | succ n ih => exact (h _ _ ih (u n)).1

theorem run_simulation (p : Processor S I O) (q : Processor T I O)
    (rel : S → T → Prop) (h : Simulation p q rel) (u : Nat → I)
    (s : S) (t : T) (hinit : rel s t) : run p u s = run q u t := by
  funext n
  exact (h _ _ (runState_simulation p q rel h u s t hinit n) (u n)).2

end DSP.Processor
