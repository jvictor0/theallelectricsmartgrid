import DSP.Filters.LinkwitzRileySplitter
import DSP.Filters.Capture
import DSP.Channels.Arithmetic

/-! Prepare each cutoff once, then install its coefficients in every split and
phase-compensation section that uses it. Preparation is generic in arithmetic:
its lanes can represent independent cutoffs, separately from the audio lanes.
The existing TPTSVF tuner remains the only source of the section arithmetic. -/
namespace DSP.LinkwitzRileySplitter

variable {R : Type}

def zeroSection [OfNat R 0] : TPTSVF R :=
  ⟨0,0,0,0,0,0,0,0,0,0,0⟩

def resetSection [OfNat R 0] (s : TPTSVF R) : TPTSVF R :=
  {s with
    ic1 := 0, ic2 := 0, lowPass := 0, bandPass := 0, highPass := 0,
    notch := 0, allPass := 0}

def zeroPhase [OfNat R 0] : (t : Topology) → PhaseState R t
  | .leaf => ⟨0⟩
  | .branch low high => ⟨zeroSection, zeroPhase low, zeroPhase high⟩

def zeroTree [OfNat R 0] : (t : Topology) → TreeState R t
  | .leaf => ⟨0⟩
  | .branch low high =>
    ⟨zeroSection, zeroSection, zeroPhase high, zeroPhase low, zeroTree low, zeroTree high⟩

/-- An untuned state. Install coefficients before processing. -/
def zero [OfNat R 0] (numBands : Nat) : State numBands R :=
  ⟨zeroTree _, fun _ => 0⟩

def resetPhase [OfNat R 0] : (t : Topology) → PhaseState R t → PhaseState R t
  | .leaf, _ => ⟨0⟩
  | .branch low high, s => ⟨resetSection s.svf, resetPhase low s.low, resetPhase high s.high⟩

def resetTree [OfNat R 0] : (t : Topology) → TreeState R t → TreeState R t
  | .leaf, _ => ⟨0⟩
  | .branch low high, s =>
    ⟨resetSection s.first, resetSection s.second,
      resetPhase high s.lowPhase, resetPhase low s.highPhase,
      resetTree low s.low, resetTree high s.high⟩

/-- Clear histories and stored outputs, retaining all section coefficients. -/
def reset {n : Nat} [OfNat R 0] (s : State n R) : State n R :=
  ⟨resetTree _ s.tree, fun _ => 0⟩

structure PreparedSection (R : Type) where
  snapshot : TPTSVF.Snapshot R
  a1 : R
  a2 : R
  a3 : R

structure PreparedSpec (numBands : Nat) (R : Type) where
  tree : TreeData (PreparedSection R) (Topology.balanced numBands)

def PreparedSection.fromSnapshot [OfNat R 0] [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R]
    (snapshot : TPTSVF.Snapshot R) : PreparedSection R :=
  let (state, snapshot) := TPTSVF.prepareFromSnapshot snapshot zeroSection
  ⟨snapshot, state.a1, state.a2, state.a3⟩

def PreparedSection.map {S : Type} (prepared : PreparedSection R) (f : R → S) : PreparedSection S :=
  ⟨⟨f prepared.snapshot.g, f prepared.snapshot.k⟩, f prepared.a1, f prepared.a2, f prepared.a3⟩

section Validity
variable [OfNat R 0] [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R]

/-- The installed coefficients must come from the same preparation as the response snapshot. -/
def PreparedSection.Valid (prepared : PreparedSection R) : Prop :=
  prepared = fromSnapshot prepared.snapshot

theorem PreparedSection.fromSnapshot_valid (snapshot : TPTSVF.Snapshot R) :
    (fromSnapshot snapshot).Valid := rfl

def preparedTreeValid : (t : Topology) → TreeData (PreparedSection R) t → Prop
  | .leaf, _ => True
  | .branch low high, tree => tree.value.Valid ∧
      preparedTreeValid low tree.low ∧ preparedTreeValid high tree.high

def PreparedSpec.Valid {n : Nat} (spec : PreparedSpec n R) : Prop := preparedTreeValid _ spec.tree

/-- A lane conversion preserves preparation when it preserves the relation
between a section's coefficients and its snapshot. -/
def PreparedSection.PreservesPreparation {S : Type} [OfNat S 0] [OfNat S 1]
    [Add S] [Mul S] [Div S] [FMA S] (f : R → S) : Prop :=
  ∀ prepared : PreparedSection R, prepared.Valid → (prepared.map f).Valid

theorem PreparedSection.read_preservesPreparation {ι : Type} (i : ι) :
    PreservesPreparation (fun value : ι → R => value i) := by
  intro prepared valid
  exact congrArg (fun prepared => prepared.map (fun value => value i)) valid

theorem PreparedSection.splat_preservesPreparation {ι : Type} :
    PreservesPreparation (fun value : R => fun _ : ι => value) := by
  intro prepared valid
  exact congrArg (fun prepared => prepared.map (fun value => fun _ : ι => value)) valid

theorem PreparedSection.broadcast_preservesPreparation {ι : Type} (i : ι) :
    PreservesPreparation (fun value : ι → R => fun _ : ι => value i) := by
  intro prepared valid
  exact congrArg (fun prepared => prepared.map (fun value => fun _ : ι => value i)) valid

end Validity

/-- All fields are independent between arithmetic lanes. A caller may prepare
a packed bank of cutoffs and broadcast each result to its audio channels. -/
def prepareSection [OfNat R 0] [OfNat R 1] [OfNat R 8]
    [Add R] [Mul R] [Div R] [FMA R] [Trig R] (cutoff : R) : PreparedSection R :=
  let spec := sectionSpec cutoff
  PreparedSection.fromSnapshot ⟨Trig.tanPi spec.cutoff, 1 / spec.q⟩

def prepareTree [OfNat R 0] [OfNat R 1] [OfNat R 8]
    [Add R] [Mul R] [Div R] [FMA R] [Trig R] :
    (t : Topology) → TreeData R t → TreeData (PreparedSection R) t
  | .leaf, _ => ⟨⟩
  | .branch low high, s =>
    ⟨prepareSection s.value, prepareTree low s.low, prepareTree high s.high⟩

def prepare {n : Nat} [OfNat R 0] [OfNat R 1] [OfNat R 8]
    [Add R] [Mul R] [Div R] [FMA R] [Trig R] (spec : LogicalSpec n R) : PreparedSpec n R :=
  ⟨prepareTree _ spec.tree⟩

section PreparationProof
variable [OfNat R 0] [OfNat R 1] [OfNat R 8] [Add R] [Mul R] [Div R] [FMA R] [Trig R]

private theorem prepareTree_valid : (t : Topology) → (tree : TreeData R t) →
    preparedTreeValid t (prepareTree t tree)
  | .leaf, _ => trivial
  | .branch low high, tree =>
    ⟨rfl, prepareTree_valid low tree.low, prepareTree_valid high tree.high⟩

theorem prepare_valid {n : Nat} (spec : LogicalSpec n R) : (prepare spec).Valid :=
  prepareTree_valid _ spec.tree
end PreparationProof

def installSection (c : PreparedSection R) (s : TPTSVF R) : TPTSVF R :=
  {s with k := c.snapshot.k, a1 := c.a1, a2 := c.a2, a3 := c.a3}

def installPhase : (t : Topology) → TreeData (PreparedSection R) t → PhaseState R t → PhaseState R t
  | .leaf, _, s => s
  | .branch low high, c, s =>
    ⟨installSection c.value s.svf, installPhase low c.low s.low, installPhase high c.high s.high⟩

def installTree : (t : Topology) → TreeData (PreparedSection R) t → TreeState R t → TreeState R t
  | .leaf, _, s => s
  | .branch low high, c, s =>
    ⟨installSection c.value s.first, installSection c.value s.second,
      installPhase high c.high s.lowPhase, installPhase low c.low s.highPhase,
      installTree low c.low s.low, installTree high c.high s.high⟩

/-- Installation only copies coefficients. It performs no arithmetic or trig. -/
def installPrepared {n : Nat} (c : PreparedSpec n R) (s : State n R) : State n R :=
  {s with tree := installTree _ c.tree s.tree}

def preparedSnapshotTree :
    (t : Topology) → TreeData (PreparedSection R) t → TreeData (TPTSVF.Snapshot R) t
  | .leaf, _ => ⟨⟩
  | .branch low high, c =>
    ⟨c.value.snapshot, preparedSnapshotTree low c.low, preparedSnapshotTree high c.high⟩

def PreparedSpec.snapshot {n : Nat} (c : PreparedSpec n R) : Snapshot n R :=
  ⟨preparedSnapshotTree _ c.tree⟩

end DSP.LinkwitzRileySplitter
