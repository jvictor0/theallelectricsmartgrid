import DSP.Resynthesis.Grain
import DSP.Random

open DSP DSP.Resynthesis

private def tau : Float := 6.2831853071795864769

private def math : GrainMath Float32 Float where
  widen := Float32.toFloat
  natSample := Float32.ofNat
  natPhase := Float.ofNat
  intPhase i := if i < 0 then -Float.ofNat i.natAbs else Float.ofNat i.natAbs
  phaseFloor := Float.floor
  phaseRound x :=
    let rounded := Int.ofNat x.abs.round.toUInt64.toNat
    if x < 0 then -rounded else rounded
  sqrt := Float32.sqrt
  magnitude z := (z.real * z.real + z.imag * z.imag).sqrt
  phase z := ((z.imag.atan2 z.real).toFloat / tau).toFloat32
  polar gain phase :=
    let angle := (phase - phase.floor) * tau
    ⟨gain * angle.cos.toFloat32, gain * angle.sin.toFloat32⟩
  thresholds peak := ((peak.toFloat * 0.000251188643150958).toFloat32,
    (peak.toFloat * 0.001).toFloat32)
  slewCoefficient cutoff := (1 - (-(tau * min 0.499 cutoff.toFloat)).exp).toFloat32
  hann {_} buffer := buffer

private def draw := Random.phaseIncrement ⟨⟩

private def readSpectra (stream : IO.FS.Stream) (width grain lane : Nat) :
    IO (DFT Float32 4096 × DFT Float32 4096) := do
  let line ← stream.getLine
  let fields := line.trimAscii.toString.splitOn " "
  unless fields.take 4 == ["input", toString width, toString grain, toString lane] do
    throw (IO.userError s!"missing FFT fixture for width {width}, grain {grain}, lane {lane}")
  let values ← (fields.drop 4).mapM fun field => do
    let some bits := field.toNat? | throw (IO.userError "invalid FFT coefficient")
    return Float32.ofBits (UInt32.ofNat bits)
  let samples := values.toArray
  unless samples.size = 8192 do
    throw (IO.userError "unexpected FFT fixture size")
  let spectrum (offset : Nat) : DFT Float32 4096 := ⟨fun bin =>
    ⟨samples[offset + 2 * bin.val]!, samples[offset + 2 * bin.val + 1]!⟩⟩
  return (spectrum 0, spectrum 4096)

private def renderSample (dft : DFT Float32 4096) (rate sample : Nat) : Float32 :=
  let angle := tau * Float.ofNat sample / Float.ofNat (4096 * rate)
  let value := Fin.foldl 2048 (fun sum bin =>
    let coefficient := dft.coeff bin
    let phase := angle * Float.ofNat bin.val
    if bin.val = 0 then sum + coefficient.real.toFloat
    else sum + 2 * (coefficient.real.toFloat * phase.cos - coefficient.imag.toFloat * phase.sin)) 0
  value.toFloat32

private def controls (grain lane : Nat) : Controls Float32 :=
  ⟨if lane % 3 = 0 then ⟨1, 1⟩ else if lane % 3 = 1 then ⟨3, 2⟩ else ⟨1, 2⟩,
    if grain = 2 then 0 else if grain = 3 then 1 else 0.75,
    if grain = 2 then 0 else 0.5, 1.0625, if lane % 2 = 0 then 0.5 else 0.0625⟩

private def run (stream : IO.FS.Stream) (rate : Nat) : IO Unit := do
  let mut states : Vector (ChannelState Float32 Float 4096) 4 := Vector.ofFn fun _ => .clear
  let mut rngs : Vector Random.Stream 4 := Vector.ofFn fun lane => ⟨UInt64.ofNat lane.val⟩
  for grain in [1:9] do
    let mut rows := #[]
    for lane in List.finRange 4 do
      let (previous, current) ← readSpectra stream rate grain lane.val
      if grain = 7 || (grain = 6 && lane.val % 2 = 1) then
        states := states.set lane .clear
      if grain = 7 then continue
      let queue := PVDR.binaryQueue (n := 4096) (fun (a b : Float32) => decide (a < b))
      let cursor := rngs[lane]
      let ((st, out), next) := (processSpectrum math queue draw states[lane] (controls grain lane.val)
        previous current).run cursor
      states := states.set lane st
      rngs := rngs.set lane next
      let center : ActiveBin 4096 := ⟨32 + 8 * lane.val - 1, by
        have h := lane.isLt
        omega⟩
      let gate := match st.gates.get center with
        | .low => 0
        | .triggered => 1
        | .high => 2
      let mut row := s!"{gate} {(st.magnitude.get center).toBits}"
      for osc in List.finRange 3 do
        row := row ++ s!" {((st.phase osc).get center).toBits}"
      for bin in List.finRange 128 do
        let z := out.coeff ⟨bin.val, by have h := bin.isLt; omega⟩
        row := row ++ s!" {z.real.toBits} {z.imag.toBits}"
      for i in [:16] do
        row := row ++ s!" {(renderSample out rate (i * 256 * rate)).toBits}"
      rows := rows.push (lane.val, next.seed.toNat, row)
    for (lane, seed, row) in rows do
      IO.println s!"{rate} {grain} {lane} {seed} {row}"

def main : IO Unit := do
  let stream ← IO.getStdin
  run stream 1
  run stream 4
