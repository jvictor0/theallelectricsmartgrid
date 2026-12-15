import DSP.GrainManager
import DSP.Resynthesis.FrameRuntime

namespace DSP.Tests.DelayKernels

open Resynthesis

private def anchorIs (time offset oldest latest expected : Float) : Bool :=
  let start := GrainManager.resolve ⟨time, offset, 4096, oldest, latest⟩
  start.available && start.time == expected

#guard anchorIs 99900.25 500.5 0 100000 95904
#guard anchorIs 99499.25 500.5 0 100000 95903.75
#guard !(GrainManager.resolve ⟨100, 0, 4096, 5000, 15000⟩).available
#guard (List.range 4).all fun hop =>
  let advance := Float.ofNat hop * 1024
  anchorIs (99600 + 1.1 * advance) 0 0 (100000 + advance) (95504 + 1.1 * advance)

private def hysteresis : Bool := Id.run do
  let low : Float32 := 0.000251188643150958
  let trigger : Float32 := 0.001
  let levels : List (Float32 × GateState) := [(0, .low), (0.0005, .low), (trigger, .low),
    (Float32.ofBits (trigger.toBits + 1), .triggered), (0.5, .high), (0.0005, .high), (low, .high),
    (Float32.ofBits (low.toBits - 1), .low), (0.0005, .low), (0.002, .triggered), (0, .low)]
  let mut gate := GateState.low
  for (magnitude, expected) in levels do
    gate := PVDR.updateGate low trigger magnitude gate
    if gate != expected then return false
  return true

#guard hysteresis

/-- Twelve minutes of host-rate hops through the frequency and root-phase kernels
called by the owned frame. Only the observed FFT phase is rounded to binary32. -/
private def phaseDrift (hz : Float) (bin : ActiveBin 4096) : Float := Id.run do
  let initial : Float32 := 0.113
  let mut previous := initial
  let mut root := initial.toFloat
  for i in [1:33751] do
    let cycles := initial.toFloat + hz * Float.ofNat (i * 1024) / 48000
    let phase := (cycles - (cycles + 0.5).floor).toFloat32
    let frequency := FrameStorage.frequency Float32.toFloat Float32.ofNat Float.ofNat Float.floor bin phase previous
    root := leaderPhase false root phase.toFloat (frequency * 1024) 1
    previous := phase
  return (root - (initial.toFloat + hz * 720)).abs

#guard phaseDrift 750 63 < 1e-6 && phaseDrift 997 84 < 1e-6 &&
  phaseDrift 7901 673 < 1e-6 && phaseDrift 17003 1450 < 1e-6

end DSP.Tests.DelayKernels
