import Nonagon.AHDHistoryModel
import Veil

set_option veil.smt.trust false
set_option veil.solver "grind"
set_option autoImplicit true

noncomputable section

open DSP.AHD.Playback Nonagon.AHDHistory

local instance : Inhabited SteadyTiming :=
  ⟨⟨⟨1, 0, 1, 1⟩, 1, zero_lt_one, zero_lt_one⟩⟩

local instance : Inhabited Nonagon.AHDHistory.State := ⟨Nonagon.AHDHistory.initial⟩

attribute [grind .] Nonagon.AHDHistory.initial_history_bounded
  Nonagon.AHDHistory.forward_history_bounded Nonagon.AHDHistory.backward_history_bounded
  Nonagon.AHDHistory.turnaround_history_bounded
  Nonagon.AHDHistory.release_history_bounded Nonagon.AHDHistory.clear_history_bounded

/-! The steady timing trace consumes the clock's cell events. Boundary
snapshots are recorded before the forward trigger. A matched reverse
crossing uses its recorded prior stage. -/
veil module NonagonAHDHistoryRuntime

param timing : SteadyTiming
type phase_delta
immutable function magnitude : phase_delta → ℝ

individual state : Nonagon.AHDHistory.State

#gen_state

after_init {
  state := Nonagon.AHDHistory.initial
}

transition forward_tick (delta : phase_delta) {
  ∃ positive : 0 ≤ magnitude delta,
    state' = Nonagon.AHDHistory.forward timing (.travel ⟨magnitude delta, positive⟩) state
}

transition backward_tick (delta : phase_delta) {
  ∃ positive : 0 ≤ magnitude delta,
    state' = Nonagon.AHDHistory.backward timing (.travel ⟨magnitude delta, positive⟩) state
}

transition forward_voice_cell_crossing (triggered : Bool) {
  state' = Nonagon.AHDHistory.forward timing (.crossing triggered) state
}

transition backward_voice_cell_crossing (triggered : Bool) {
  state' = Nonagon.AHDHistory.backward timing (.crossing triggered) state
}

transition forward_turnaround (phase : phase_delta) {
  state' = Nonagon.AHDHistory.turnaround (magnitude phase) state
}

transition release_sample (delta : phase_delta) {
  0 ≤ magnitude delta ∧
  state' = Nonagon.AHDHistory.releaseSample timing (magnitude delta) state
}

transition clear_history {
  state' = { state with history := [] }
}

invariant [history_fits] state.historyFits

#gen_spec
#check_invariants

end NonagonAHDHistoryRuntime
