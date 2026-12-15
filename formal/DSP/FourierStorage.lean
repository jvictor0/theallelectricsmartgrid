import DSP.Resynthesis.Fourier
import DSP.Channels.Gather

namespace DSP.FourierStorage

structure Samples (R : Type) (n : Nat) where
  table : Vector R n

/-- The half spectrum contains DC and omits the source Nyquist bin. -/
structure Spectrum (R : Type) (n : Nat) where
  real : Vector R (n / 2)
  imag : Vector R (n / 2)

class Transform (R : Type) (n m : Nat) where
  forward : Samples R n → Spectrum R n
  inverse : Spectrum R n → Samples R m

/-- Typed views of the caller's sample and spectral buffers. Native grids are
powers of two with `2 ≤ n ≤ m`. -/
structure View (R : Type) (n m : Nat) where
  input : Samples R n
  analysis : Spectrum R n
  synthesis : Spectrum R n
  output : Samples R m

def fft {R : Type} {n m : Nat} [Transform R n m] : StateM (View R n m) PUnit :=
  modify fun view => { view with analysis := Transform.forward (m := m) view.input }

def ifft {R : Type} {n m : Nat} [Transform R n m] : StateM (View R n m) PUnit :=
  modify fun view => { view with output := Transform.inverse view.synthesis }

structure OwnedSamples (R : Type) (n : Nat) where
  samples : Samples R n

structure OwnedSpectrum (R : Type) (n : Nat) where
  spectrum : Spectrum R n

/-- The native transform scratch is overwritten before use. It has no observed value. -/
structure OwnedWorkspace (_R : Type) (_n : Nat) where
  token : PUnit

/-- A dedicated synthesis workspace retains the native SIMD alignment of the
partial machine's inverse transform. Its scratch has the same erased model. -/
structure InverseWorkspace (R : Type) (n : Nat) extends OwnedWorkspace R n

structure Forward (R : Type) (n : Nat) where
  input : OwnedSamples R n
  analysis : OwnedSpectrum R n
  workspace : OwnedWorkspace R n

structure Inverse (R : Type) (n m : Nat) where
  synthesis : OwnedSpectrum R n
  output : OwnedSamples R m
  workspace : InverseWorkspace R m

def forward {R : Type} {n : Nat} [Transform R n n] : StateM (Forward R n) PUnit :=
  modify fun state => {state with analysis := ⟨Transform.forward (m := n) state.input.samples⟩}

def inverse {R : Type} {n m : Nat} [Transform R n m] : StateM (Inverse R n m) PUnit :=
  modify fun state => {state with output := ⟨Transform.inverse state.synthesis.spectrum⟩}

def OwnedSamples.at {R : Type} {n : Nat} (state : OwnedSamples R n) (index : Fin n) : R :=
  state.samples.table.get index

def OwnedSamples.put {R : Type} {n : Nat} (index : Fin n) (value : R) :
    StateM (OwnedSamples R n) PUnit :=
  modify fun state => ⟨⟨state.samples.table.set index value⟩⟩

def OwnedSpectrum.realAt {R : Type} {n : Nat} (state : OwnedSpectrum R n) (bin : Fin (n / 2)) : R :=
  state.spectrum.real.get bin

def OwnedSpectrum.imagAt {R : Type} {n : Nat} (state : OwnedSpectrum R n) (bin : Fin (n / 2)) : R :=
  state.spectrum.imag.get bin

def OwnedSpectrum.putReal {R : Type} {n : Nat} (bin : Fin (n / 2)) (value : R) :
    StateM (OwnedSpectrum R n) PUnit :=
  modify fun state => ⟨{state.spectrum with real := state.spectrum.real.set bin value}⟩

def OwnedSpectrum.putImag {R : Type} {n : Nat} (bin : Fin (n / 2)) (value : R) :
    StateM (OwnedSpectrum R n) PUnit :=
  modify fun state => ⟨{state.spectrum with imag := state.spectrum.imag.set bin value}⟩

structure Shared (R : Type) (n m : Nat) where
  previous : OwnedSamples R n
  current : OwnedSamples R n
  analysis : OwnedSpectrum R n
  synthesis : OwnedSpectrum R n
  output : OwnedSamples R m
  workspace : OwnedWorkspace R m

/-- The two analysis windows use the same DFT and workspace, in sequence. -/
def forwardPrevious {R : Type} {n m : Nat} [Transform R n m] : StateM (Shared R n m) PUnit :=
  modify fun state => {state with analysis := ⟨Transform.forward (m := m) state.previous.samples⟩}

def forwardCurrent {R : Type} {n m : Nat} [Transform R n m] : StateM (Shared R n m) PUnit :=
  modify fun state => {state with analysis := ⟨Transform.forward (m := m) state.current.samples⟩}

def inverseShared {R : Type} {n m : Nat} [Transform R n m] : StateM (Shared R n m) PUnit :=
  modify fun state => {state with output := ⟨Transform.inverse state.synthesis.spectrum⟩}

def OwnedSamples.readLane {R : Type} {n lanes : Nat} (index : Fin n) (lane : Fin lanes) :
    StateM (OwnedSamples (Vector R lanes) n) R := do
  pure (((← get).samples.table.get index).get lane)

/-- The packed consumer has the same binary32 lanes as the stored row. -/
def OwnedSamples.readPackedRow {R : Type} {n lanes : Nat} [GatherScalars lanes R Float32]
    (index : Fin n) : StateM (OwnedSamples (Vector Float32 lanes) n) R := do
  let row := (← get).samples.table.get index
  pure (GatherScalars.gather (lanes := lanes) row.get)

def OwnedSamples.writeLane {R : Type} {n lanes : Nat} (index : Fin n) (lane : Fin lanes) (value : R) :
    StateM (OwnedSamples (Vector R lanes) n) PUnit :=
  modify fun state => ⟨⟨state.samples.table.set index ((state.samples.table.get index).set lane value)⟩⟩

def OwnedSamples.writeRow {R : Type} {n lanes : Nat} (index : Fin n) (row : Vector R lanes) :
    StateM (OwnedSamples (Vector R lanes) n) PUnit :=
  modify fun state => ⟨⟨state.samples.table.set index row⟩⟩

def OwnedSpectrum.readReal {R : Type} {n lanes : Nat} (bin : Fin (n / 2)) (lane : Fin lanes) :
    StateM (OwnedSpectrum (Vector R lanes) n) R := do
  pure (((← get).spectrum.real.get bin).get lane)

def OwnedSpectrum.readImag {R : Type} {n lanes : Nat} (bin : Fin (n / 2)) (lane : Fin lanes) :
    StateM (OwnedSpectrum (Vector R lanes) n) R := do
  pure (((← get).spectrum.imag.get bin).get lane)

def OwnedSpectrum.writeReal {R : Type} {n lanes : Nat} (bin : Fin (n / 2)) (lane : Fin lanes) (value : R) :
    StateM (OwnedSpectrum (Vector R lanes) n) PUnit :=
  modify fun state => ⟨{state.spectrum with
    real := state.spectrum.real.set bin ((state.spectrum.real.get bin).set lane value)}⟩

def OwnedSpectrum.writeImag {R : Type} {n lanes : Nat} (bin : Fin (n / 2)) (lane : Fin lanes) (value : R) :
    StateM (OwnedSpectrum (Vector R lanes) n) PUnit :=
  modify fun state => ⟨{state.spectrum with
    imag := state.spectrum.imag.set bin ((state.spectrum.imag.get bin).set lane value)}⟩

def OwnedSpectrum.clearBin {R : Type} {n lanes : Nat} [OfNat R 0] (bin : Fin (n / 2)) :
    StateM (OwnedSpectrum (Vector R lanes) n) PUnit :=
  let zero := Vector.ofFn (fun _ : Fin lanes => (0 : R))
  modify fun state => ⟨⟨state.spectrum.real.set bin zero, state.spectrum.imag.set bin zero⟩⟩

/-- Interpret the transform by applying the exact finite Fourier sums to each lane. -/
@[implicit_reducible] noncomputable def exact {n m lanes : Nat} [NeZero n] [NeZero m] :
    Transform (Fin lanes → ℝ) n m where
  forward input :=
    let spectra lane := Resynthesis.fft (n := n)
      ⟨fun t => input.table.get ⟨t.val, ZMod.val_lt t⟩ lane⟩
    ⟨Vector.ofFn (fun k lane => ((spectra lane).coeff k).real),
      Vector.ofFn (fun k lane => ((spectra lane).coeff k).imag)⟩
  inverse spectrum :=
    let buffers lane := Resynthesis.ifft (n := n) (m := m)
      ⟨fun k => ⟨spectrum.real.get k lane, spectrum.imag.get k lane⟩⟩
    ⟨Vector.ofFn fun t lane => (buffers lane).sample (t.val : ZMod m)⟩

end DSP.FourierStorage
