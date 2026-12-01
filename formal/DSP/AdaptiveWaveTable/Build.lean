import DSP.AdaptiveWaveTable
import DSP.FourierStorage
import DSP.IfLess
import DSP.Nonlinear
import DSP.StateFocus
import DSP.Widening

namespace DSP.AdaptiveWaveTable

abbrev Bin := Fin 512

private def harmonicBin (i : Fin 510) : Bin :=
  Codegen.Index.addFin i.val 2 512 (by have h := i.isLt; omega)

private def bandWidth (cutoff : ComponentCount) : Fin 511 :=
  if small : cutoff.val < 3 then 0
  else if h : cutoff.val < 512 then
    ⟨Codegen.Index.subNat cutoff.val 1 (by omega), by
      simp [Codegen.Index.subNat]
      omega⟩
  else 510

structure HarmonicSums (W : Type) where
  ww : W
  aa : W
  wa : W
  wx : W
  ax : W
  sign : W

section Build

variable {R : Type} [Widening R]
  [LaneOps (WideType R)] [OfNat (WideType R) 0] [OfNat (WideType R) 1]
  [Add (WideType R)] [Sub (WideType R)] [Mul (WideType R)]
  [Div (WideType R)] [Neg (WideType R)]
  [OfNat R 0] [OfScientific R]

/-- Project the supplied harmonics off the two weighted derivative constraints
at this band's own cutoff. The alternating sign distinguishes the two endpoints. -/
private def correction (harmonics : Vector R 512) (count : Fin 511) :
    WideType R × WideType R :=
  if count.val < 2 then (0, 0) else
    let sums := Fin.foldl count.val (fun (s : HarmonicSums (WideType R)) i =>
      let bin := harmonicBin ⟨i.val, by have := i.isLt; have := count.isLt; omega⟩
      let w := LaneOps.splatNat bin.val
      let a := s.sign * w
      let x := Widening.widen (harmonics.get bin)
      ⟨s.ww + w * w, s.aa + a * a, s.wa + w * a,
        s.wx + w * x, s.ax + a * x, -s.sign⟩) ⟨0, 0, 0, 0, 0, 1⟩
    let det := sums.ww * sums.aa - sums.wa * sums.wa
    ((sums.aa * sums.wx - sums.wa * sums.ax) / det,
      (sums.ww * sums.ax - sums.wa * sums.wx) / det)

private def writeReal (bin : Bin) (value : R) : StateM (FourierStorage.View R 1024 1024) PUnit :=
  modify fun ports =>
    let real := ports.synthesis.real.set bin.val value bin.isLt
    let imag := ports.synthesis.imag.set bin.val 0 bin.isLt
    { ports with synthesis := ⟨real, imag⟩ }

def prepareBand (harmonics : Vector R 512) (cutoff : ComponentCount) :
    StateM (FourierStorage.View R 1024 1024) PUnit := do
  let count := bandWidth cutoff
  let (c1, c2) := correction harmonics count
  writeReal 0 0
  writeReal 1 0.5
  let _ ← Fin.foldlM 510 (fun (sign : WideType R) i => do
    let bin := harmonicBin i
    let value :=
      if i.val < count.val then
        let w := LaneOps.splatNat bin.val
        let a := sign * w
        let corr := c1 * w + c2 * a
        Widening.narrow (Widening.widen (harmonics.get bin) - corr)
      else 0
    writeReal bin value
    pure (-sign)) 1
  pure ⟨⟩

end Build

def normalizeBand {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 1024] [OfScientific R]
    [Add R] [Mul R] [Div R] [SquareRoot R] [IfLess R] :
    StateM (FourierStorage.View R 1024 1024) PUnit := do
  let samples := (← get).output.table
  let sum := Fin.foldl 1024 (fun acc i =>
    let sample := samples.get i
    acc + sample * sample) (0 : R)
  let rms := SquareRoot.sqrt (sum / 1024)
  let divisor := IfLess.ifLess rms 0.00000001 1 (rms * 1.4142135623730951)
  let keep := IfLess.ifLess rms 0.00000001 0 1
  Fin.foldlM 1024 (fun _ i => modify fun ports =>
    let table := ports.output.table.set i.val (ports.output.table.get i / divisor * keep) i.isLt
    { ports with output := ⟨table⟩ }) ⟨⟩

structure BuildState (R : Type) where
  next : Fin 26
  ports : FourierStorage.View R 1024 1024

structure BuildInput (R : Type) where
  harmonics : Vector R 512
  limits : Vector ComponentCount 25

/-- Prepare one band directly in the next destination of the caller's bank. -/
def buildNext {R : Type} [Widening R]
    [LaneOps (WideType R)] [OfNat (WideType R) 0] [OfNat (WideType R) 1]
    [Add (WideType R)] [Sub (WideType R)] [Mul (WideType R)] [Div (WideType R)] [Neg (WideType R)]
    [OfNat R 0] [OfNat R 1] [OfNat R 1024] [OfScientific R]
    [Add R] [Mul R] [Div R] [SquareRoot R] [IfLess R] [FourierStorage.Transform R 1024 1024]
    (input : BuildInput R) : StateM (BuildState R) PUnit := do
  let next := (← get).next
  if h : next.val < 25 then
    let cutoff := input.limits.get ⟨next.val, h⟩
    focus BuildState.ports (fun state ports => { state with ports }) do
      prepareBand input.harmonics cutoff
      FourierStorage.ifft
      normalizeBand
    let following := Codegen.Index.addFin next.val 1 26 (by omega)
    modify fun state => { state with next := following }

end DSP.AdaptiveWaveTable
