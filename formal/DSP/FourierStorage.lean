import DSP.Resynthesis.Fourier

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
