import DSP.SmartGridOne.PartialMachine

namespace DSP.Tests.PartialMachineKernels

open DSP.SpectralModel

structure Input (A : Type) where
  kernel : SmartGridOne.BorrowedInput HannTable
  binLogs : SmartGridOne.BorrowedInput ResidualBinLogTable
  controls : A

def analysis (input : Input ModelInput) : StateM (Model Float partialStorage) PUnit :=
  analyzePartial input.kernel.value input.binLogs.value input.controls

def tracking (input : TrackingInput) : StateM (Model Float partialStorage) PUnit :=
  trackModel input

def synthesis1 {R : Type} [GatherScalars 4 R Float32] [OfNat R 0] [Add R] [Mul R] [Neg R] [OfScientific R]
    (input : Input SynthesisInput) : StateM (PartialMachine R 4096) PUnit :=
  renderOwned input.kernel.value input.binLogs.value input.controls

def synthesis4 {R : Type} [GatherScalars 4 R Float32] [OfNat R 0] [Add R] [Mul R] [Neg R] [OfScientific R]
    (input : Input SynthesisInput) : StateM (PartialMachine R 16384) PUnit :=
  renderOwned input.kernel.value input.binLogs.value input.controls


end DSP.Tests.PartialMachineKernels
