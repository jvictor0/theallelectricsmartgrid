import DSP.Channels.Gather
import DSP.Codegen.Index
import DSP.DelayBuffer.Quad
import DSP.FMA
import DSP.IfLess
import DSP.StateFocus
import DSP.Widening

namespace DSP.AdaptiveWaveTable

abbrev Level := Fin 25
abbrev ComponentCount := Fin 513
abbrev Sample := Fin 1024

/-- An address below 25 selects a band. Address 25 denotes an absent band. -/
abbrev BandAddress := Fin 26

private def BandAddress.absent : BandAddress := 25

private def BandAddress.ofLevel (level : Level) : BandAddress :=
  ⟨level.val, by have h := level.isLt; omega⟩

structure Bands where
  components : Vector ComponentCount 25
  lookup : Vector Level 513

structure Frequencies (R : Type) where
  frequency : R
  limit : R

structure Budget (R : Type) where
  components : R

/-- Compute the clipped harmonic budget in packed arithmetic. -/
def prepareBudget {R : Type} [OfNat R 0] [OfNat R 1] [OfNat R 512] [Div R] [IfLess R]
    (input : Frequencies R) : Budget R :=
  let positive := IfLess.ifLess 0 input.frequency input.frequency 1
  let ratio := input.limit / positive
  let capped := IfLess.ifLess 512 ratio 512 ratio
  let components := IfLess.ifLess 0 input.frequency capped 512
  ⟨IfLess.ifLess 0 components components 0⟩

private def advance (level : Level) (room : level.val < 24) : Level :=
  Codegen.Index.addFin level.val 1 25 (by omega)

private structure BandPair where
  lower : BandAddress
  upper : BandAddress
  lowCount : ComponentCount
  highCount : ComponentCount
  mask : Fin 2

/-- Choose the two levels using the integral cutoffs and whole harmonic budget. -/
private def selectBands (bands : Bands) (budget : ComponentCount) : BandPair :=
  let first := bands.lookup.get budget
  let lower := if h : first.val < 24 then
      let next := advance first h
      if (bands.components.get next).val ≤ budget.val then next else first
    else first
  let lowerAddress := BandAddress.ofLevel lower
  let lowerOnly : BandPair := ⟨lowerAddress, BandAddress.absent, 0, 1, 0⟩
  if h : lower.val < 24 then
    let upper := advance lower h
    let low := bands.components.get lower
    let high := bands.components.get upper
    if low.val ≤ budget.val then
      if budget.val < high.val then
        ⟨lowerAddress, BandAddress.ofLevel upper, low, high, 1⟩
      else lowerOnly
    else lowerOnly
  else lowerOnly

structure BandBlendInput (R : Type) where
  budget : R
  lowCount : R
  span : R
  mask : R

structure BandBlend (R : Type) where
  weight : R

def prepareBandBlend {R : Type} [Sub R] [Div R] [Mul R] (input : BandBlendInput R) : BandBlend R :=
  ⟨(input.budget - input.lowCount) / input.span * input.mask⟩

structure EvalSite (R : Type) (lanes : Nat) where
  lower : PackedIndex lanes 26
  upper : PackedIndex lanes 26
  wayThrough : R

structure Lookup (R : Type) (lanes : Nat) where
  index : PackedIndex lanes 1024
  fraction : R

structure Table (R : Type) where
  table : Vector R 1024

/-- The native bank keeps a permanent zero table at the absent band address. -/
structure Bank (R : Type) [OfNat R 0] where
  levels : { tables : BandAddress → Table R //
    ∀ sample : Sample, (tables BandAddress.absent).table.get sample = 0 }

structure MorphBanks (R : Type) (lanes : Nat) [OfNat R 0] where
  left : Fin lanes → Bank R
  right : Fin lanes → Bank R

/-- An installed address into the producer's shared bank pool. The absent
address reads the shared silent bank. The executable layout holds one pointer. -/
structure BankSlot (R : Type) [OfNat R 0] where
  installed : Option (Bank R)

structure OwnedBanks (R : Type) [OfNat R 0] where
  left : BankSlot R
  right : BankSlot R

def BankSlot.selected {R : Type} [OfNat R 0] (slot : BankSlot R) : Bank R :=
  slot.installed.getD ⟨⟨fun _ => ⟨Vector.ofFn fun _ => 0⟩, by
    intro sample
    exact Vector.getElem_ofFn sample.isLt⟩⟩

structure MorphInput (R : Type) (lanes : Nat) where
  lookup : Lookup R lanes
  site : EvalSite R lanes
  blend : R

private def wrapSample (value : Nat) : Sample :=
  ⟨Codegen.Index.modNat value 1024 (by decide), Nat.mod_lt value (by decide)⟩

def nextSample (index : Sample) : Sample :=
  wrapSample (Codegen.Index.addFin index.val 1 1025 (by have h := index.isLt; omega)).val

theorem nextSample_val (index : Sample) : (nextSample index).val = (index.val + 1) % 1024 := rfl

private abbrev AdjacentSamples (R : Type) := R × R
private abbrev BandSamples (R : Type) := AdjacentSamples R × AdjacentSamples R

private def laneSample {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    (table : Table R) (index : Sample) (lane : Fin lanes) : ScalarType R :=
  ReadLane.read (table.table.get index) lane

/-- Gather one sample per channel from packed level and sample addresses. -/
def gatherSamples {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    [OfNat R 0] [GatherScalars lanes R (ScalarType R)] (banks : Fin lanes → Bank R)
    (levels : PackedIndex lanes 25) (samples : PackedIndex lanes 1024) : R :=
  GatherScalars.gather fun lane =>
    laneSample ((banks lane).levels.val (BandAddress.ofLevel (levels.lane lane))) (samples.lane lane) lane

private def readBand {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    [OfNat R 0] (bank : Bank R)
    (address : BandAddress) (index next : Sample) (lane : Fin lanes) : AdjacentSamples (ScalarType R) :=
  let table := bank.levels.val address
  (laneSample table index lane, laneSample table next lane)

private def interpolateBank {R : Type} [Sub R] [FMA R]
    (fraction wayThrough : R) (samples : BandSamples R) : R :=
  let lower := FMA.fma fraction (samples.1.2 - samples.1.1) samples.1.1
  let upper := FMA.fma fraction (samples.2.2 - samples.2.1) samples.2.1
  FMA.fma wayThrough (upper - lower) lower

private def sampleBank {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    [OfNat R 0] [Sub R] [FMA R] [GatherScalars lanes R (ScalarType R)]
    (bank : Fin lanes → Bank R) (lookup : Lookup R lanes) (site : EvalSite R lanes) : R :=
  let samples : BandSamples R := GatherScalars.gather fun lane =>
    let index := lookup.index.lane lane
    let next := nextSample index
    let table := bank lane
    (readBand table (site.lower.lane lane) index next lane,
     readBand table (site.upper.lane lane) index next lane)
  interpolateBank lookup.fraction site.wayThrough samples

private def morphBanks {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    [OfNat R 0] [Sub R] [FMA R] [GatherScalars lanes R (ScalarType R)]
    (input : MorphInput R lanes) (left right : Fin lanes → Bank R) : R :=
  let first := sampleBank left input.lookup input.site
  let second := sampleBank right input.lookup input.site
  FMA.fma input.blend (second - first) first

/-- Interpolate each bank before gathering the other bank's taps. This keeps
only one bank's tap vectors live at a time. -/
def morph {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    [OfNat R 0] [Sub R] [FMA R] [GatherScalars lanes R (ScalarType R)]
    (input : MorphInput R lanes) : StateM (MorphBanks R lanes) R := do
  let banks ← get
  pure (morphBanks input banks.left banks.right)

private def morphOwned {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    [OfNat R 0] [Sub R] [FMA R] [GatherScalars lanes R (ScalarType R)]
    (input : MorphInput R lanes) : StateM (OwnedBanks R) R :=
  DSP.readState fun banks =>
    let left := banks.left.selected
    let right := banks.right.selected
    morphBanks input (fun _ => left) (fun _ => right)

structure Playback (R : Type) where
  phase : R
  frequency : R
  limit : R
  blend : R

structure ReadInput (R : Type) where
  bands : Bands
  playback : Playback R

/-- Choose addresses in packed form. Truncated nonnegative budgets preserve
comparisons with integral cutoffs; the original budget supplies the blend. -/
def prepareSite {R : Type} {lanes : Nat} [DelayBuffer.SampleAges lanes R] [IndexValues lanes R]
    [OfNat R 0] [OfNat R 1] [OfNat R 512] [OfNat R 513] [Sub R] [Mul R] [Div R] [IfLess R]
    (bands : Bands) (input : Frequencies R) : EvalSite R lanes :=
  let budget := (prepareBudget input).components
  -- 513 marks a fundamental outside the harmonic limit.
  let counts := DelayBuffer.SampleAges.toAges (lanes := lanes)
    (IfLess.ifLess input.limit input.frequency 513 budget)
  let operands : PackedIndex lanes 26 × PackedIndex lanes 26 × PackedIndex lanes 513 ×
      PackedIndex lanes 513 × PackedIndex lanes 2 := GatherScalars.gather fun lane =>
    let count := (counts.lane lane).val
    if fits : count < 513 then
      let band := selectBands bands ⟨count, fits⟩
      (band.lower, band.upper, band.lowCount, band.highCount, band.mask)
    else (BandAddress.absent, BandAddress.absent, 0, 1, 0)
  let (lower, upper, lowCount, highCount, mask) := operands
  let low := IndexValues.values lowCount
  let high := IndexValues.values highCount
  let weight := (prepareBandBlend ⟨budget, low, high - low, IndexValues.values mask⟩).weight
  ⟨lower, upper, weight⟩

private def readWith {R : Type} {lanes : Nat} {BankState : Type} [LaneOps R]
    [DelayBuffer.SampleAges lanes R] [IndexValues lanes R]
    [OfNat R 0] [OfNat R 1] [OfNat R 512] [OfNat R 513] [OfNat R 1024]
    [Sub R] [Mul R] [Div R] [IfLess R] (mix : MorphInput R lanes → StateM BankState R)
    (normalized : Bool) (input : ReadInput R) : StateM BankState R := do
  let playback := input.playback
  let position := playback.phase * 1024
  let floor := LaneOps.floor position
  let fraction := position - floor
  -- Reduce a signed floor to the table cycle before converting it to unsigned.
  let offset := if normalized then floor else floor - LaneOps.floor (floor / 1024) * 1024
  let whole := DelayBuffer.SampleAges.toAges (lanes := lanes) offset
  let indices : PackedIndex lanes 1024 := GatherScalars.gather
    (fun lane => wrapSample (whole.lane lane).val)
  let site := prepareSite input.bands ⟨playback.frequency, playback.limit⟩
  mix ⟨⟨indices, fraction⟩, site, playback.blend⟩

/-- Playback for a phase in [0, 1), as produced by the phase shaper. -/
def readNormalized {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    [DelayBuffer.SampleAges lanes R] [IndexValues lanes R]
    [GatherScalars lanes R (ScalarType R)] [OfNat (ScalarType R) 0]
    [OfNat R 0] [OfNat R 1] [OfNat R 512] [OfNat R 513] [OfNat R 1024]
    [Sub R] [Mul R] [Div R] [IfLess R] [FMA R] (input : ReadInput R) :
    StateM (MorphBanks R lanes) R := readWith (morph (lanes := lanes)) true input

def readOwned {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    [DelayBuffer.SampleAges lanes R] [IndexValues lanes R]
    [GatherScalars lanes R (ScalarType R)] [OfNat (ScalarType R) 0]
    [OfNat R 0] [OfNat R 1] [OfNat R 512] [OfNat R 513] [OfNat R 1024]
    [Sub R] [Mul R] [Div R] [IfLess R] [FMA R] (input : ReadInput R) :
    StateM (OwnedBanks R) R := readWith (morphOwned (lanes := lanes)) true input

/-- Playback for signed turns whose scaled sample position is finite. -/
def read {R : Type} {lanes : Nat} [LaneOps R] [ReadLane lanes R (ScalarType R)]
    [DelayBuffer.SampleAges lanes R] [IndexValues lanes R]
    [GatherScalars lanes R (ScalarType R)] [OfNat (ScalarType R) 0]
    [OfNat R 0] [OfNat R 1] [OfNat R 512] [OfNat R 513] [OfNat R 1024]
    [Sub R] [Mul R] [Div R] [IfLess R] [FMA R] (input : ReadInput R) :
    StateM (MorphBanks R lanes) R := readWith (morph (lanes := lanes)) false input

end DSP.AdaptiveWaveTable
