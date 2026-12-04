import DSP.Filters.Runtime
import DSP.HasSnapshot

/-! Response kernels for the installed coefficients. Keep the ideal `g`-based
formulas for the tuning specifications and proofs. -/
namespace DSP

namespace OnePoleZOHLowPass

instance {R : Type} : HasSnapshot (OnePoleZOHLowPass R) (Snapshot R) :=
  ⟨makeSnapshot⟩

def snapshot {R : Type} (s : OnePoleZOHLowPass R) : Snapshot R := HasSnapshot.snapshot s
def snapshotFloat := snapshot (R := Float)

section Coefficients
variable {R : Type} [OfNat R 0] [OfNat R 1] [OfScientific R] [IfLess R] [LaneOps R]
  [Sub R] [ExpDecay R]

instance : SetsCoefficients (OnePoleZOHLowPass R) (CutoffSpec R) :=
  ⟨fun spec => modify (computeCoefficients ⟨spec.val.value⟩)⟩

def tuneCertified (spec : CertifiedSpec (LogicalSpec R) (fun spec => TuningRange.cutoff ⟨spec.cutoff⟩))
    (state : OnePoleZOHLowPass R) : OnePoleZOHLowPass R :=
  Processor.install (⟨⟨spec.val.cutoff⟩, spec.property⟩ : CutoffSpec R) state

def tuneCertifiedFloat := tuneCertified (R := Float)
end Coefficients

instance {R : Type} [OfNat R 0] [OfNat R 1] [Sub R] [Mul R] [FMA R] :
    StatefulProcessor (OnePoleZOHLowPass R) (Sample R) (Sample R) :=
  ⟨Processor.action fun state input => let next := step state input; (next, ⟨next.y⟩)⟩

end OnePoleZOHLowPass

namespace OnePoleTPTLowPass.Runtime

structure Snapshot (R : Type) where
  G : R

instance {R : Type} : HasSnapshot (State R) (Snapshot R) :=
  ⟨fun s => ⟨s.G⟩⟩

def snapshot {R : Type} (s : State R) : Snapshot R := HasSnapshot.snapshot s
def snapshotFloat := snapshot (R := Float)

def Snapshot.magnitudeSquared {R : Type} [OfNat R 0] [OfNat R 1]
    [Sub R] [Mul R] [Div R] [FMA R] [IfLess R] (s : Snapshot R) (f : ResponseFrequency R) : R :=
  let a := s.G * f.cosHalf
  let b := (1 - s.G) * f.sinHalf
  Response.ratio (a * a) (Response.normSquared a b)

def Snapshot.magnitudeSquaredFloat := Snapshot.magnitudeSquared (R := Float)

end OnePoleTPTLowPass.Runtime

namespace OnePoleTPTHighPass.Runtime

abbrev Snapshot := OnePoleTPTLowPass.Runtime.Snapshot

instance {R : Type} : HasSnapshot (State R) (Snapshot R) :=
  ⟨fun s => HasSnapshot.snapshot s.lowPass⟩

def snapshot {R : Type} (s : State R) : Snapshot R := HasSnapshot.snapshot s
def snapshotFloat := snapshot (R := Float)

def highPassMagnitudeSquared {R : Type} [OfNat R 0] [OfNat R 1]
    [Sub R] [Mul R] [Div R] [FMA R] [IfLess R] (s : Snapshot R) (f : ResponseFrequency R) : R :=
  let a := s.G * f.cosHalf
  let b := (1 - s.G) * f.sinHalf
  Response.ratio (b * b) (Response.normSquared a b)

def highPassMagnitudeSquaredFloat := highPassMagnitudeSquared (R := Float)

end OnePoleTPTHighPass.Runtime

namespace TPTBaseWidth.Runtime

structure Snapshot (R : Type) where
  highPass : OnePoleTPTHighPass.Runtime.Snapshot R
  lowPass : OnePoleTPTLowPass.Runtime.Snapshot R

instance {R : Type} : HasSnapshot (State R) (Snapshot R) :=
  ⟨fun s => ⟨HasSnapshot.snapshot s.highPass, HasSnapshot.snapshot s.lowPass⟩⟩

def snapshot {R : Type} (s : State R) : Snapshot R := HasSnapshot.snapshot s
def snapshotFloat := snapshot (R := Float)

structure PreparedResponse (R : Type) where
  highG : R
  highComplement : R
  lowG : R
  lowComplement : R

def Snapshot.prepareResponse {R : Type} [OfNat R 1] [Sub R] (s : Snapshot R) : PreparedResponse R :=
  ⟨s.highPass.G, 1 - s.highPass.G, s.lowPass.G, 1 - s.lowPass.G⟩

def PreparedResponse.magnitudeSquared {R : Type} [OfNat R 0] [OfNat R 1]
    [Mul R] [Div R] [FMA R] [IfLess R] (s : PreparedResponse R) (f : ResponseFrequency R) : R :=
  let ha := s.highG * f.cosHalf
  let hb := s.highComplement * f.sinHalf
  let la := s.lowG * f.cosHalf
  let lb := s.lowComplement * f.sinHalf
  Response.ratio (hb * hb) (Response.normSquared ha hb) *
    Response.ratio (la * la) (Response.normSquared la lb)

def Snapshot.magnitudeSquared {R : Type} [OfNat R 0] [OfNat R 1]
    [Sub R] [Mul R] [Div R] [FMA R] [IfLess R] (s : Snapshot R) (f : ResponseFrequency R) : R :=
  s.prepareResponse.magnitudeSquared f

def Snapshot.magnitudeSquaredFloat := Snapshot.magnitudeSquared (R := Float)

end TPTBaseWidth.Runtime

namespace TPTSVF.Runtime

structure Snapshot (R : Type) where
  k : R
  a1 : R
  a2 : R
  a3 : R

instance {R : Type} : HasSnapshot (State R) (Snapshot R) :=
  ⟨fun s => ⟨s.k, s.a1, s.a2, s.a3⟩⟩

def snapshot {R : Type} (s : State R) : Snapshot R := HasSnapshot.snapshot s
def snapshotFloat := snapshot (R := Float)

section Response

variable {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [Neg R]
  [Mul R] [Div R] [FMA R] [IfLess R]

structure PreparedResponse (R : Type) where
  dc : R
  nyquist : R
  middle : R
  imaginary : R

/-- Solve the two installed integrator recurrences in half-angle coordinates.
The residual `a1*a3 - a2*a2` retains the effect of rounded coefficients. -/
def Snapshot.prepareResponse (s : Snapshot R) (low band high : R) : PreparedResponse R :=
  let a2Squared := s.a2 * s.a2
  let residual := FMA.fma s.a1 s.a3 (-a2Squared)
  let dc := FMA.fma (1 - s.a1) s.a3 a2Squared
  let nyquist := FMA.fma s.a1 (1 - s.a3) a2Squared
  let middle := ((1 - s.a1) * (1 - s.a3) + s.a1 * s.a3) - (a2Squared + a2Squared)
  ⟨dc, nyquist, middle, low * residual + band * s.a2 + high * (middle - s.k * s.a2 - residual)⟩

def PreparedResponse.evaluate (s : PreparedResponse R) (realPart : R → R → R)
    (f : ResponseFrequency R) : R :=
  let lo := s.dc * (f.cosHalf * f.cosHalf)
  let hi := s.nyquist * (f.sinHalf * f.sinHalf)
  let cross := f.sinHalf * f.cosHalf
  Response.ratio (Response.normSquared (realPart lo hi) (s.imaginary * cross))
    (Response.normSquared (lo - hi) (s.middle * cross))

def Snapshot.prepareLowPass (s : Snapshot R) : PreparedResponse R := s.prepareResponse 1 0 0
def Snapshot.prepareBandPass (s : Snapshot R) : PreparedResponse R := s.prepareResponse 0 1 0
def Snapshot.prepareHighPass (s : Snapshot R) : PreparedResponse R := s.prepareResponse 0 0 1
def Snapshot.prepareNotch (s : Snapshot R) : PreparedResponse R := s.prepareResponse 1 0 1
def Snapshot.prepareAllPass (s : Snapshot R) : PreparedResponse R := s.prepareResponse 1 (-s.k) 1

def PreparedResponse.lowPass (s : PreparedResponse R) (f : ResponseFrequency R) : R :=
  s.evaluate (fun lo _ => lo) f

def PreparedResponse.bandPass (s : PreparedResponse R) (f : ResponseFrequency R) : R :=
  s.evaluate (fun _ _ => 0) f

def PreparedResponse.highPass (s : PreparedResponse R) (f : ResponseFrequency R) : R :=
  s.evaluate (fun _ hi => -hi) f

def PreparedResponse.notchOrAllPass (s : PreparedResponse R) (f : ResponseFrequency R) : R :=
  s.evaluate (fun lo hi => lo - hi) f

def Snapshot.weightedMagnitudeSquared (s : Snapshot R) (low band high : R)
    (f : ResponseFrequency R) : R :=
  (s.prepareResponse low band high).evaluate (fun lo hi => low * lo - high * hi) f

def Snapshot.lowPassMagnitudeSquared (s : Snapshot R) (f : ResponseFrequency R) : R :=
  s.prepareLowPass.lowPass f

def Snapshot.bandPassMagnitudeSquared (s : Snapshot R) (f : ResponseFrequency R) : R :=
  s.prepareBandPass.bandPass f

def Snapshot.highPassMagnitudeSquared (s : Snapshot R) (f : ResponseFrequency R) : R :=
  s.prepareHighPass.highPass f

def Snapshot.notchMagnitudeSquared (s : Snapshot R) (f : ResponseFrequency R) : R :=
  s.prepareNotch.notchOrAllPass f

def Snapshot.allPassMagnitudeSquared (s : Snapshot R) (f : ResponseFrequency R) : R :=
  s.prepareAllPass.notchOrAllPass f

end Response

def Snapshot.lowPassMagnitudeSquaredFloat := Snapshot.lowPassMagnitudeSquared (R := Float)
def Snapshot.bandPassMagnitudeSquaredFloat := Snapshot.bandPassMagnitudeSquared (R := Float)
def Snapshot.highPassMagnitudeSquaredFloat := Snapshot.highPassMagnitudeSquared (R := Float)
def Snapshot.notchMagnitudeSquaredFloat := Snapshot.notchMagnitudeSquared (R := Float)
def Snapshot.allPassMagnitudeSquaredFloat := Snapshot.allPassMagnitudeSquared (R := Float)

end TPTSVF.Runtime

namespace MorphingTPTSVF.Runtime

structure Snapshot (R : Type) where
  svf : TPTSVF.Runtime.Snapshot R
  low : R
  band : R
  high : R

instance {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 2] [Div R] [IfLess R] :
    HasSnapshot (State R) (Snapshot R) :=
  ⟨fun s =>
    let half := 1 / 2
    ⟨HasSnapshot.snapshot s.svf, IfLess.ifLess half s.blend 0 s.cosine,
      IfLess.ifLess half s.blend s.cosine s.sine, IfLess.ifLess half s.blend s.sine 0⟩⟩

def snapshot {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 2] [Div R] [IfLess R]
    (s : State R) : Snapshot R := HasSnapshot.snapshot s

def snapshotFloat := snapshot (R := Float)

structure PreparedResponse (R : Type) where
  svf : TPTSVF.Runtime.PreparedResponse R
  low : R
  high : R

def Snapshot.prepareResponse {R : Type} [OfNat R 1] [Add R] [Sub R] [Neg R] [Mul R] [FMA R]
    (s : Snapshot R) : PreparedResponse R :=
  ⟨s.svf.prepareResponse s.low s.band s.high, s.low, s.high⟩

def PreparedResponse.magnitudeSquared {R : Type} [OfNat R 0] [OfNat R 1] [Sub R]
    [Mul R] [Div R] [FMA R] [IfLess R] (s : PreparedResponse R) (f : ResponseFrequency R) : R :=
  s.svf.evaluate (fun lo hi => s.low * lo - s.high * hi) f

def Snapshot.magnitudeSquared {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [Neg R]
    [Mul R] [Div R] [FMA R] [IfLess R] (s : Snapshot R) (f : ResponseFrequency R) : R :=
  s.prepareResponse.magnitudeSquared f

def Snapshot.magnitudeSquaredFloat := Snapshot.magnitudeSquared (R := Float)

end MorphingTPTSVF.Runtime

namespace TPTSVF4Pole.Runtime

structure Snapshot (R : Type) where
  stage1 : TPTSVF.Runtime.Snapshot R
  stage2 : TPTSVF.Runtime.Snapshot R

instance {R : Type} : HasSnapshot (State R) (Snapshot R) :=
  ⟨fun s => ⟨HasSnapshot.snapshot s.stage1, HasSnapshot.snapshot s.stage2⟩⟩

def snapshot {R : Type} (s : State R) : Snapshot R := HasSnapshot.snapshot s
def snapshotFloat := snapshot (R := Float)

section Response

variable {R : Type} [OfNat R 0] [OfNat R 1] [Add R] [Sub R] [Neg R]
  [Mul R] [Div R] [FMA R] [IfLess R]

structure PreparedResponse (R : Type) where
  stage1 : TPTSVF.Runtime.PreparedResponse R
  stage2 : TPTSVF.Runtime.PreparedResponse R

def Snapshot.prepareLowPass (s : Snapshot R) : PreparedResponse R :=
  ⟨s.stage1.prepareLowPass, s.stage2.prepareLowPass⟩

def Snapshot.prepareBandPass (s : Snapshot R) : PreparedResponse R :=
  ⟨s.stage1.prepareBandPass, s.stage2.prepareBandPass⟩

def Snapshot.prepareHighPass (s : Snapshot R) : PreparedResponse R :=
  ⟨s.stage1.prepareHighPass, s.stage2.prepareHighPass⟩

def PreparedResponse.lowPass (s : PreparedResponse R) (f : ResponseFrequency R) : R :=
  s.stage1.lowPass f * s.stage2.lowPass f

def PreparedResponse.bandPass (s : PreparedResponse R) (f : ResponseFrequency R) : R :=
  s.stage1.bandPass f * s.stage2.bandPass f

def PreparedResponse.highPass (s : PreparedResponse R) (f : ResponseFrequency R) : R :=
  s.stage1.highPass f * s.stage2.highPass f

def Snapshot.lowPassMagnitudeSquared (s : Snapshot R) (f : ResponseFrequency R) : R :=
  s.prepareLowPass.lowPass f

def Snapshot.bandPassMagnitudeSquared (s : Snapshot R) (f : ResponseFrequency R) : R :=
  s.prepareBandPass.bandPass f

def Snapshot.highPassMagnitudeSquared (s : Snapshot R) (f : ResponseFrequency R) : R :=
  s.prepareHighPass.highPass f

end Response

def Snapshot.lowPassMagnitudeSquaredFloat := Snapshot.lowPassMagnitudeSquared (R := Float)
def Snapshot.bandPassMagnitudeSquaredFloat := Snapshot.bandPassMagnitudeSquared (R := Float)
def Snapshot.highPassMagnitudeSquaredFloat := Snapshot.highPassMagnitudeSquared (R := Float)

end TPTSVF4Pole.Runtime

namespace TPTLadder.Runtime

structure Snapshot (R : Type) where
  G1 : R
  G2 : R
  G3 : R
  G4 : R
  k : R

instance {R : Type} : HasSnapshot (State R) (Snapshot R) :=
  ⟨fun s =>
    ⟨(OnePoleTPTLowPass.Runtime.snapshot s.stage1).G, (OnePoleTPTLowPass.Runtime.snapshot s.stage2).G,
      (OnePoleTPTLowPass.Runtime.snapshot s.stage3).G, (OnePoleTPTLowPass.Runtime.snapshot s.stage4).G, s.k⟩⟩

def snapshot {R : Type} (s : State R) : Snapshot R := HasSnapshot.snapshot s
def snapshotFloat := snapshot (R := Float)

def Snapshot.magnitudeSquared {R : Type} [OfNat R 0] [OfNat R 1]
    [Sub R] [Neg R] [Mul R] [Div R] [FMA R] [IfLess R]
    (s : Snapshot R) (f : ResponseFrequency R) : R :=
  let a := s.G1 * f.cosHalf
  let b := s.G2 * f.cosHalf
  let c := s.G3 * f.cosHalf
  let d := s.G4 * f.cosHalf
  let u := (1 - s.G1) * f.sinHalf
  let v := (1 - s.G2) * f.sinHalf
  let w := (1 - s.G3) * f.sinHalf
  let t := (1 - s.G4) * f.sinHalf
  let r12 := FMA.fma a b (-(u * v))
  let i12 := FMA.fma a v (u * b)
  let r123 := FMA.fma r12 c (-(i12 * w))
  let i123 := FMA.fma r12 w (i12 * c)
  let n := a * b * c * d
  let real := FMA.fma s.k n (FMA.fma r123 d (-(i123 * t)))
  let imag := FMA.fma r123 t (i123 * d)
  Response.ratio (n * n) (Response.normSquared real imag)

def Snapshot.magnitudeSquaredFloat := Snapshot.magnitudeSquared (R := Float)

end TPTLadder.Runtime

end DSP
