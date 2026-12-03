import PhaseTime.InverseCodegenTests
import PhaseTime.ClockRuntime
import PhaseTime.TopologyRuntime
import PhaseTime.TheoryOfTimeRuntime

set_option dsp.codegen.requireDirectTabulation true

#generate_cpp_state PhaseTime.InverseRuntime.readAtomicFloat static_capacity with_contract scalar_inputs
  as TimeWarpInverseRead to "build/lean/generated/TimeWarpInverseRead.hpp"
#generate_cpp_record PhaseTime.InverseRuntime.WriterState as TimeWarpWriterState to "build/lean/generated/TimeWarpWriterState.hpp"
#generate_cpp_state PhaseTime.InverseRuntime.writeFloat static_capacity with_contract scalar_inputs
  as TimeWarpInverseWrite to "build/lean/generated/TimeWarpInverseWrite.hpp"
#generate_cpp_state PhaseTime.InverseRuntime.clearAtomicCell static_capacity scalar_inputs
  as TimeWarpInverseClear to "build/lean/generated/TimeWarpInverseClear.hpp"
#generate_cpp_state PhaseTime.InverseRuntime.initializeAtomic static_capacity
  as TimeWarpInverseInitialize to "build/lean/generated/TimeWarpInverseInitialize.hpp"

/-- error: C++ codegen: state action is already exported or its C++ name is in use -/
#guard_msgs in
#generate_cpp_state PhaseTime.InverseRuntime.initializeAtomic static_capacity
  as DuplicateInitialization to "build/lean/codegen-test/fixtures/DuplicateInitialization.hpp"

/-- error: C++ codegen: state action is already exported or its C++ name is in use -/
#guard_msgs in
#generate_cpp_state PhaseTime.InverseRuntime.Tests.writeOwned owning with_contract
  as TimeWarpInverseInitialize to "build/lean/codegen-test/fixtures/TimeWarpInverseInitialize.hpp"

#generate_cpp_state PhaseTime.ClockRuntime.advance as PhaseClockStep to "build/lean/generated/PhaseClockStep.hpp"
#generate_cpp_view PhaseTime.ClockRuntime.transportPhase as PhaseClockTransportPhase to "build/lean/generated/PhaseClockTransportPhase.hpp"
#generate_cpp_state PhaseTime.ClockRuntime.setTick owning with_contract
  as TheoryOfTimeTickPosition to "build/lean/generated/TheoryOfTimeTickPosition.hpp"
#generate_cpp_state PhaseTime.ClockRuntime.record owning with_contract
  as TheoryOfTimeHistory to "build/lean/generated/TheoryOfTimeHistory.hpp"
#generate_cpp_view PhaseTime.TopologyRuntime.rhythmPosition as TheoryOfTimeRhythmPosition to "build/lean/generated/TheoryOfTimeRhythmPosition.hpp"
#generate_cpp_view PhaseTime.TopologyRuntime.resetCount as TheoryOfTimeResetCount to "build/lean/generated/TheoryOfTimeResetCount.hpp"
#generate_cpp_view PhaseTime.TopologyRuntime.rhythmSlotIndex as TheoryOfTimeRhythmSlot to "build/lean/generated/TheoryOfTimeRhythmSlot.hpp"

#generate_cpp_state PhaseTime.TheoryOfTimeRuntime.stepBase owning
  as TheoryOfTimeBaseStep to "build/lean/generated/TheoryOfTimeBaseStep.hpp"
#generate_cpp_state PhaseTime.TheoryOfTimeRuntime.initBase
  as TheoryOfTimeInitBase to "build/lean/generated/TheoryOfTimeInitBase.hpp"
#generate_cpp_state PhaseTime.TheoryOfTimeRuntime.initModulator
  as TheoryOfTimeInitModulator to "build/lean/generated/TheoryOfTimeInitModulator.hpp"
#generate_cpp_state PhaseTime.TheoryOfTimeRuntime.initCore
  as TheoryOfTimeInitCore to "build/lean/generated/TheoryOfTimeInitCore.hpp"
#generate_cpp_state PhaseTime.TheoryOfTimeRuntime.setSettings
  as TheoryOfTimeSetSettings to "build/lean/generated/TheoryOfTimeSetSettings.hpp"
#generate_cpp_view PhaseTime.TheoryOfTimeRuntime.scopeAxis
  as TheoryOfTimeScopeAxis to "build/lean/generated/TheoryOfTimeScopeAxis.hpp"
#generate_cpp_view PhaseTime.TheoryOfTimeRuntime.scopeDisplacement
  as TheoryOfTimeScopeDisplacement to "build/lean/generated/TheoryOfTimeScopeDisplacement.hpp"
#generate_cpp_state PhaseTime.TheoryOfTimeRuntime.stepMidi owning
  as Phasor2TickStep to "build/lean/generated/Phasor2TickStep.hpp"
#generate_cpp_state PhaseTime.TheoryOfTimeRuntime.processMono owning with_contract
  as TheoryOfTimeMonoLFO to "build/lean/generated/TheoryOfTimeMonoLFO.hpp"
#generate_cpp_state PhaseTime.TheoryOfTimeRuntime.stepCore owning with_contract
  as TheoryOfTimeCoreStep to "build/lean/generated/TheoryOfTimeCoreStep.hpp"
#generate_cpp_state PhaseTime.TheoryOfTimeRuntime.step owning with_contract
  as TheoryOfTimeStep to "build/lean/generated/TheoryOfTimeStep.hpp"

#generate_cpp_state PhaseTime.InverseRuntime.Tests.writeOwned owning with_contract
  as OwnedInverseWrites to "build/lean/codegen-test/fixtures/OwnedInverseWrites.hpp"

open Lean Elab Command in
run_cmd liftTermElabM do
  for (source, expected) in #[(
      ``PhaseTime.InverseRuntime.Tests.wrongSetter, "focus setter must replace only the selected field"),
      (``PhaseTime.InverseRuntime.Tests.staleParent, "old storage snapshot")] do
    let mut rejected := false
    try
      let _ ← DSP.Codegen.generateEffect source "InvalidOwnedInverseWrites"
        (ownRecord := true) (entryContract := true)
    catch error =>
      unless (← error.toMessageData.toString).contains expected do throw error
      rejected := true
    unless rejected do throwError "C++ codegen accepted an invalid focusWith in {source}"
