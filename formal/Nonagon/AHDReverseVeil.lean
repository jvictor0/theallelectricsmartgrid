import Nonagon.AHDReverseState
import Veil

set_option veil.smt.trust false
set_option veil.solver "grind"
set_option autoImplicit true

open Nonagon.AHDReverse

local instance : Inhabited Timing := ⟨⟨1, 1, 0, 1, 1,
  by decide, by decide, by decide, by decide, by decide⟩⟩

local instance : Inhabited Nonagon.AHDReverse.State := ⟨initial⟩

attribute [grind .] initial_inCell forwardTick_inCell backwardTick_inCell forwardCell_inCell
  backwardCell_inCell release_inCell State.level_bounds forwardCell_level backwardCell_level
  release_level_le

/-! One voice of the AHD. The oracle answers whether a forward trigger would be
routed at the given voice tick under the current fixed configuration. Phase
travel stops at a boundary before the crossing action enters its adjacent cell.
The phase and cell in this model describe the protocol's position on the grid. -/
veil module NonagonAHDReverseRuntime

param timing : Timing
param hasForwardTrigger : VoiceTick → Bool
type phase_delta
immutable function magnitude : phase_delta → Rat

individual state : Nonagon.AHDReverse.State

#gen_state

after_init {
  state := initial
}

action forward_tick (step : phase_delta) {
  require state.canTickForward timing (magnitude step)
  state := forwardTick timing state (magnitude step)
}

action backward_tick (step : phase_delta) {
  require state.canTickBackward timing (magnitude step)
  state := backwardTick timing state (magnitude step)
}

action forward_voice_cell_crossing {
  require state.phase = timing.cellPhase (state.cell + 1)
  let oldLevel := state.level timing
  state := forwardCell timing hasForwardTrigger state
  assert state.level timing = oldLevel
}

action backward_voice_cell_crossing {
  require state.phase = timing.cellPhase state.cell
  let oldLevel := state.level timing
  state := backwardCell timing hasForwardTrigger state
  assert state.level timing = oldLevel
}

action release (step : phase_delta) {
  require 0 ≤ magnitude step
  let oldLevel := state.level timing
  state := Nonagon.AHDReverse.release timing state (magnitude step)
  assert state.level timing ≤ oldLevel
}

invariant [phase_in_voice_cell] state.inCell timing
invariant [envelope_in_range] 0 ≤ state.level timing ∧ state.level timing ≤ 1

#gen_spec
#check_invariants
#gen_theorems

end NonagonAHDReverseRuntime
