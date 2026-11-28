import Nonagon.Melody

namespace Nonagon

structure Playhead (R : Type) where
  tick : GlobalTick
  fraction : R

/-- The phase is absolute modulated time, in global cycles. -/
def playheadAt {R : Type} [Ring R] [LinearOrder R] [FloorRing R]
    (time : TimeConfig) (phase : R) : Playhead R :=
  let position := phase * ((time.period globalLoop).val : R)
  let tick := Int.floor position
  ⟨tick, position - (tick : R)⟩

def maxViewTicks : Nat := 256

/-- `none` means the repeat exceeds the view budget or has no finite repeat under the view policy. -/
abbrev ViewPeriod := Option {ticks : Nat // 0 < ticks ∧ ticks ≤ maxViewTicks}

private def withinBudget (ticks : Nat) : ViewPeriod :=
  if h : 0 < ticks ∧ ticks ≤ maxViewTicks then some ⟨ticks, h⟩ else none

private def singleTick : ViewPeriod := some ⟨1, by decide⟩

private def cappedLcm (first second : ViewPeriod) : ViewPeriod := do
  let first ← first
  let second ← second
  withinBudget (Nat.lcm first.val second.val)

def loopPeriod (time : TimeConfig) (loop : Loop) : ViewPeriod := Id.run do
  let period := time.period loop
  let rhythm := time.rhythm loop
  let resetCount := (resetCycleCount period (rhythm.reset.map time.period)).val
  let size := rhythm.gates.length
  let cycles := if resetCount == 0 then size else resetCount
  let gate := fun slot : Nat => rhythm.gates.gateAt slot (by decide)
  if (List.range (min cycles size)).all (fun slot => gate slot == gate 0) then
    return singleTick
  for candidate in [1:min cycles (maxViewTicks / period.val) + 1] do
    if cycles % candidate == 0 then
      -- The stored and candidate rhythms repeat together after their joint period.
      let checks := min cycles (Nat.lcm size candidate)
      let repeats := (List.range (checks - candidate)).all fun i =>
        let slot := i + candidate
        gate slot == gate (slot % candidate)
      if repeats then
        return withinBudget (period.val * candidate)
  return none

def arpPeriod {R : Type} [Zero R] [BEq R] (time : TimeConfig) (arp : ArpConfig R)
    (voices : Array Voice) : ViewPeriod :=
  let zeroPages := voices.all (fun voice => (arp.settings voice).pageInterval == 0)
  voices.foldl (fun result voice =>
    match clockSelect arp voice with
    | none => result
    | some clock =>
      let clockPeriod := time.period clock
      let resetPeriod := (resetSelect arp voice).map time.period
      let resetCount := (resetCycleCount clockPeriod resetPeriod).val
      let length := (arp.settings voice).rhythm.length
      let period :=
        if resetCount > 0 && (!zeroPages || resetCount % length != 0) then
          resetPeriod.bind (fun p => withinBudget p.val)
        else if zeroPages then withinBudget (clockPeriod.val * length)
        else none
      cappedLcm result period) singleTick

def viewPeriod {R : Type} [Zero R] [BEq R] (config : NonagonConfig R) (lens : Lens)
    (voices : Array Voice) : ViewPeriod := Id.run do
  let reads := (List.finRange 6).filterMap fun loop =>
    if lens.getLsb loop then some (loop, loopPeriod config.time loop) else none
  let combine := fun periods : List (Loop × ViewPeriod) =>
    periods.foldl (fun result entry => cappedLcm result entry.2) singleTick
  let mut periods := reads
  let mut readPeriod := combine periods
  if let some full := cappedLcm readPeriod (arpPeriod config.time config.arp voices) then
    return some full
  -- Drop the arp first, then reduce gate rhythms to clock periods in loop order.
  for (loop, period) in reads do
    if readPeriod.isSome then
      break
    if period != singleTick then
      periods := periods.map fun entry =>
        if entry.1 == loop then (loop, withinBudget (config.time.period loop).val) else entry
      readPeriod := combine periods
  return readPeriod

structure TickWindow where
  start : GlobalTick
  length : Nat
  deriving DecidableEq, Repr

def TickWindow.endExclusive (window : TickWindow) : GlobalTick :=
  window.start + (window.length : Int)

def windowAt (tick : GlobalTick) (period : ViewPeriod) : TickWindow :=
  match period with
  | some p => ⟨tick - tick % (p.val : Int), p.val⟩
  | none => ⟨tick - (maxViewTicks / 2 : Nat), maxViewTicks⟩

def sampleWindow {R : Type} (melody : Melody R) (window : TickWindow) : Array (VoicePoint R) :=
  Array.ofFn (fun i : Fin window.length => melody (window.start + (i.val : Int)))

/-- Identify the occurrence of the held motive, including rests crossing a reset. -/
def motiveAt {R : Type} (config : NonagonConfig R) (voice : Voice)
    (tick : ClockTick arpHistory) (clock : ClockPoint) : Int × Int :=
  if (clockSelect config.arp voice).isNone then (0, 0)
  else
    let settings := config.arp.settings voice
    let held := forwardCoordinates settings clock
    let occurrence := match resetSelect config.arp voice with
      | some reset =>
        if clock.reset.val > 0 then
          let period := config.time.period reset
          let cycle := DSP.Codegen.Index.floorDiv tick.val period.toInt period.toInt_pos
          let current := coordinates settings clock.position.val
          if held.motivePosition > current.motivePosition ||
              (held.motivePosition == current.motivePosition && held.rhythmSlot.val > current.rhythmSlot.val)
          then DSP.Codegen.Index.sub cycle 1 (by
            have bounds := ClockTick.divided_fits period.toInt_pos tick
            change ClockTick.Fits arpHistory cycle at bounds
            have lower := bounds.1
            have upper := bounds.2
            unfold arpHistory at lower
            unfold DSP.Codegen.Index.Fits
            omega)
          else cycle
        else 0
      | none => 0
    (occurrence, held.motivePosition)

end Nonagon
