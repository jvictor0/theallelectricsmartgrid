import DSP.Codegen.Scratch
import DSP.Codegen.Index
import DSP.ComplexValue
import DSP.DelayMath
import DSP.FourierStorage
import DSP.SpectralModel.Sort
import DSP.StateFocus

namespace DSP.SpectralModel

open Codegen.Index

abbrev Bin := Fin 2048

structure AnalysisPeak where
  frequency : Float32
  magnitude : Float32
  phase : Float32
  deriving Inhabited

structure HannTable where
  real : Vector Float32 4097
  imag : Vector Float32 4097

structure ExtractionInput where
  threshold : Float32

abbrev AnalysisView := FourierStorage.View Float32 4096 4096
abbrev AnalysisStorage := FourierStorage.Forward Float32 4096

structure Extraction (Analysis : Type := AnalysisView) (Window : Type := HannTable) where
  transform : Analysis
  hann : Window
  peaks : SortBuffer AnalysisPeak 1023
  count : Fin 1024

def log32 (x : Float32) : Float32 := (Float.log x.toFloat).toFloat32
def log232 (x : Float32) : Float32 := (Float.log2 x.toFloat).toFloat32

def normSquared {R : Type} [Add R] [Mul R] (value : ComplexValue R) : R :=
  value.real * value.real + value.imag * value.imag

def magnitude (value : ComplexValue Float32) : Float32 := Float32.sqrt (normSquared value)

def polar (radius phase : Float32) : ComplexValue Float32 :=
  ⟨radius * Trig.cos2pi phase, radius * Trig.sin2pi phase⟩

def coefficient (spectrum : FourierStorage.Spectrum Float32 4096) (bin : Bin) : ComplexValue Float32 :=
  ⟨spectrum.real.get bin, spectrum.imag.get bin⟩

structure AnalysisBins (S : Type) where
  real : S → Bin → Float32
  imag : S → Bin → Float32
  putReal : Bin → Float32 → StateM S PUnit
  putImag : Bin → Float32 → StateM S PUnit

def viewBins : AnalysisBins AnalysisView where
  real state bin := state.analysis.real.get bin
  imag state bin := state.analysis.imag.get bin
  putReal bin value := modify fun state =>
    {state with analysis.real := state.analysis.real.set bin value}
  putImag bin value := modify fun state =>
    {state with analysis.imag := state.analysis.imag.set bin value}

def ownedBins : AnalysisBins AnalysisStorage where
  real state bin := state.analysis.realAt bin
  imag state bin := state.analysis.imagAt bin
  putReal bin value := DSP.focus FourierStorage.Forward.analysis (fun s analysis => {s with analysis})
    (FourierStorage.OwnedSpectrum.putReal bin value)
  putImag bin value := DSP.focus FourierStorage.Forward.analysis (fun s analysis => {s with analysis})
    (FourierStorage.OwnedSpectrum.putImag bin value)

def AnalysisBins.coefficient {S : Type} (bins : AnalysisBins S) (state : S) (bin : Bin) :
    ComplexValue Float32 := ⟨bins.real state bin, bins.imag state bin⟩

def hannKernel (table : HannTable) (offset : Float32) : ComplexValue Float32 :=
  let position := (offset + 8) * 4096 / 17
  let lower := position.toFloat.toInt64.toInt
  if position ≤ 0 then ⟨table.real.get 0, table.imag.get 0⟩
  else if h : 0 ≤ lower then
    let index := toNat lower h
    if room : index < 4096 then
      let i : Fin 4097 := ⟨index, by omega⟩
      let j := addFin index 1 4097 (by omega)
      let fraction := position - Float32.ofNat index
      ⟨table.real.get i * (1 - fraction) + table.real.get j * fraction,
       table.imag.get i * (1 - fraction) + table.imag.get j * fraction⟩
    else ⟨table.real.get 4096, table.imag.get 4096⟩
  else ⟨table.real.get 0, table.imag.get 0⟩

def centerBin (exactBin : Float32) : Int := (Float32.floor exactBin).toFloat.toInt64.toInt

def tapBin (center : Int) (tap : Fin 17) : Option Bin :=
  have bound := tap.isLt
  if valid : -8 ≤ center ∧ center ≤ 2055 then
    let displacement := ofNat tap.val (by change Fits (tap.val : Int); unfold Fits; omega)
    let shifted := add center displacement (by change Fits (center + (tap.val : Int)); unfold Fits; omega)
    let k := sub shifted 8 (by change Fits (center + (tap.val : Int) - 8); unfold Fits; omega)
    if lo : 0 < k then
      if hi : k < 2048 then some ⟨toNat k (by omega), by unfold toNat; omega⟩ else none
    else none
  else none

private def project {S W : Type} (bins : AnalysisBins S) (hann : Extraction S W → HannTable) (exactBin : Float32) :
    StateM (Extraction S W) (ComplexValue Float32 × Float32) := do
  let center := centerBin exactBin
  Fin.foldlM 17 (fun (acc : ComplexValue Float32 × Float32) tap => do
    match tapBin center tap with
    | none => pure acc
    | some bin =>
      let fitted ← DSP.readState fun state => hannKernel (hann state) (exactBin - Float32.ofNat bin.val)
      let measured ← DSP.readState fun state => bins.coefficient state.transform bin
      let term := ComplexValue.mul ⟨fitted.real, -fitted.imag⟩ measured
      pure (ComplexValue.add acc.1 term, acc.2 + normSquared fitted)) (⟨0, 0⟩, 0)

private def subtractFit {S W : Type} (bins : AnalysisBins S) (hann : Extraction S W → HannTable)
    (exactBin : Float32) (peak : AnalysisPeak) : StateM (Extraction S W) PUnit := do
  let center := centerBin exactBin
  let cancellation := polar (2 * peak.magnitude) (peak.phase + 0.5)
  Fin.foldlM 17 (fun _ tap => do
    match tapBin center tap with
    | none => pure ()
    | some bin =>
      let kernel ← DSP.readState fun state => hannKernel (hann state) (exactBin - Float32.ofNat bin.val)
      let correction := ComplexValue.mul cancellation kernel
      DSP.focus Extraction.transform (fun state transform => {state with transform}) do
        let real ← DSP.readState fun state => bins.real state bin + correction.real
        bins.putReal bin real
        let imag ← DSP.readState fun state => bins.imag state bin + correction.imag
        bins.putImag bin imag) PUnit.unit

def peakOffset (low middle high : Float32) : Float32 :=
  let alpha := log32 (max low 1e-20)
  let beta := log32 (max middle 1e-20)
  let gamma := log32 (max high 1e-20)
  let denominator := alpha - 2 * beta + gamma
  let distance := if denominator < 0 then -denominator else denominator
  if 1e-10 < distance then 0.5 * (alpha - gamma) / denominator else 0

/-- Scan the original magnitudes from high to low. The projection and
    cancellation observe the complex spectrum left by the preceding fit. -/
def extractWith {S W : Type} (bins : AnalysisBins S) (hann : Extraction S W → HannTable) (input : ExtractionInput) :
    StateM (Extraction S W) PUnit := do
  modify fun state => { state with count := 0 }
  let originals ← DSP.readState fun state =>
    Codegen.Scratch.ofFn 2048 2048 (by decide) (fun bin => magnitude (bins.coefficient state.transform bin))
  Fin.foldlM 2045 (fun _ i => do
    have bound := i.isLt
    let index := subNat 2046 i.val (by omega)
    have lo : 1 < index := by unfold index subNat; omega
    have hi : index < 2047 := by unfold index subNat; omega
    let bin : Bin := ⟨index, by omega⟩
    let previous : Bin := ⟨subNat index 1 (by omega), by unfold subNat; omega⟩
    let next := addFin index 1 2048 (by omega)
    let low := originals.get previous previous.isLt
    let middle := originals.get bin bin.isLt
    let high := originals.get next next.isLt
    if low < middle && high ≤ middle && input.threshold ≤ middle then
      let exactBin := Float32.ofNat index + peakOffset low middle high
      let (projection, energy) ← project bins hann exactBin
      if 0 < energy then
        let fit : ComplexValue Float32 := ⟨projection.real / energy, projection.imag / energy⟩
        let peak : AnalysisPeak := ⟨exactBin / 4096, 0.5 * magnitude fit,
          DelayMath.phaseTurns fit.imag fit.real⟩
        subtractFit bins hann exactBin peak
        let count ← DSP.readState Extraction.count
        if room : count.val < 1023 then
          modify fun state => { state with peaks := ⟨state.peaks.entries.set count.val peak room⟩ }
          modify fun state => { state with count := addFin count.val 1 1024 (by omega) }) PUnit.unit

def extract (input : ExtractionInput) : StateM Extraction PUnit :=
  extractWith viewBins Extraction.hann input

end DSP.SpectralModel
