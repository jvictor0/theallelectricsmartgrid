import DSP
import DSP.AHD.HistoryProofs
import DSP.SmartGridOne.Delay
import DSP.SmartGridOne.DualVCO
import DSP.SmartGridOne.PartialMachine
import DSP.SmartGridOne.PhysicalModeling
import DSP.SmartGridOne.Shape
import DSP.SmartGridOne.Thru
import DSP.SourceMixer
import DSP.SmartGridOne.DeepVocoder
import DSP.SmartGridOne.Mastering
import DSP.SmartGridOne.ClockControlProofs
import DSP.SmartGridOne.TuningArithmeticProofs
import PhaseTime.InverseAtomicWriterLaws
import Nonagon.AHDHistoryPlaybackProofs
import Nonagon.AHDSteadyRewind
import Nonagon.AHDRewindHistory
import Nonagon.AHDAnalogRewind
import Nonagon.HistoryCapacity
import Nonagon.Runtime
import Lean.Util.CollectAxioms

/-! Check the public correctness results and all transitive dependencies of
every DSP and Nonagon declaration. Admissions and added axioms are rejected. -/

set_option allowUnsafeReducibility true in
attribute [local reducible] DSP.Widening.Wide DSP.LaneOps.Scalar

example : SmartGridOne.Envelope.FixedProfiles ℝ := inferInstance
example (n : Nat) : SmartGridOne.Envelope.FixedProfiles (Fin n → ℝ) := inferInstance
example : SmartGridOne.ParameterCurve.IntervalLaws ℝ := inferInstance
example (n : Nat) : SmartGridOne.ParameterCurve.IntervalLaws (Fin n → ℝ) := inferInstance
example : SmartGridOne.ParameterCurve.TuningArithmetic ℝ := inferInstance
example (n : Nat) : SmartGridOne.ParameterCurve.TuningArithmetic (Fin n → ℝ) := inferInstance

/-- The shipping control paths elaborate at exact precision, including their processor handoffs. -/
noncomputable example : SmartGridOne.Envelope.Knobs (Fin 3 → ℝ) →
    StateM (SmartGridOne.Envelope.State (Fin 3 → ℝ)) (SmartGridOne.Envelope.Spec (Fin 3 → ℝ)) :=
  SmartGridOne.Envelope.tune

noncomputable example (toSample : ℝ → Float32) (f : SmartGridOne.Envelope.Frame ℝ SmartGridOne.Envelope.Signal) :
    StateM (SmartGridOne.Envelope.ModuleState ℝ SmartGridOne.Envelope.Core) SmartGridOne.Envelope.MonoOutput :=
  SmartGridOne.Envelope.runMono toSample f

noncomputable example : SmartGridOne.Encoders (Fin 3 → ℝ) → SmartGridOne.Trio →
    StateM (SmartGridOne.DualVCO.Mapping (Fin 3 → ℝ)) (SmartGridOne.DualVCO.Targets (Fin 3 → ℝ)) :=
  SmartGridOne.DualVCO.prepare

noncomputable example (e : SmartGridOne.Encoders (Fin 4 → ℝ)) (input : SmartGridOne.PartialMachine.Live (Fin 4 → ℝ)) :
    StateM (SmartGridOne.PartialMachine.ModuleState (Fin 4 → ℝ) 1 PUnit)
      (SmartGridOne.PartialMachine.Tuning (Fin 4 → ℝ)) :=
  SmartGridOne.Module.makeSpec e input trivial

noncomputable example (f : SmartGridOne.Pan.Frame (Fin 3 → ℝ)) : StateM (SmartGridOne.Pan.State (Fin 3 → ℝ)) PUnit :=
  SmartGridOne.Pan.process f

noncomputable example : SmartGridOne.Mastering.DualFrame ℝ →
    StateM (SmartGridOne.Mastering.DualState ℝ) (SmartGridOne.Mastering.BusOutputs ℝ) :=
  SmartGridOne.Mastering.processDual

noncomputable example : DSP.SpectralModel.DeepVocoder.ThresholdInput ℝ → ℝ :=
  DSP.SpectralModel.DeepVocoder.threshold Real.rpow

noncomputable example : ℝ → ℝ := DSP.SpectralModel.DeepVocoder.slewAlpha (R := ℝ) Real.exp

noncomputable example : SmartGridOne.Encoders ℝ →
    StateM (SmartGridOne.DeepVocoder.TrackingModule ℝ) (SmartGridOne.DeepVocoder.TrackingSpec ℝ) := SmartGridOne.DeepVocoder.prepareTracking

noncomputable example : SmartGridOne.DeepVocoder.VoiceFrame ℝ →
    StateM (SmartGridOne.DeepVocoder.VoiceModule ℝ) (SmartGridOne.DeepVocoder.VoiceSpec ℝ) := SmartGridOne.DeepVocoder.prepareVoice

noncomputable example (toR : Float32 → ℝ) : SmartGridOne.DeepVocoder.NoteFrame ℝ →
    StateM (SmartGridOne.DeepVocoder.Owner 1 PUnit ℝ) Bool :=
  SmartGridOne.DeepVocoder.runPitch toR (DSP.SpectralModel.DeepVocoder.threshold Real.rpow)

noncomputable example [DSP.FourierStorage.Transform Float32 4096 4096] (toFFT : ℝ → Float32)
    (frame : SmartGridOne.DeepVocoder.CaptureFrame ℝ) : StateM (SmartGridOne.DeepVocoder.Owner 1 PUnit ℝ) PUnit :=
  SmartGridOne.DeepVocoder.runCapture (fun sample => pure sample)
    (SmartGridOne.DeepVocoder.renderHop (fun hops => toFFT (DSP.SpectralModel.DeepVocoder.slewAlpha Real.exp hops))) frame

noncomputable example : SmartGridOne.DeepVocoder.VoiceSlot ℝ → DSP.SpectralModel.DeepVocoder.Controls ℝ :=
  SmartGridOne.DeepVocoder.slotControls

noncomputable example : SmartGridOne.Reverb.Knobs (Fin 4 → ℝ) →
    StateM (SmartGridOne.Reverb.State (Fin 4 → ℝ)) (SmartGridOne.Reverb.Targets (Fin 4 → ℝ)) :=
  SmartGridOne.Reverb.prepare

noncomputable example : DSP.SourceMixer.BankFrame ℝ →
    StateM (DSP.SourceMixer.BankState ℝ) (DSP.SourceMixer.Four (DSP.SourceMixer.StripOutput ℝ)) :=
  DSP.SourceMixer.runBank

section
open scoped DSP.AdaptiveWaveTable.RealPlayback

-- The FFT, random tables and phase-history APIs publish machine observations.
-- Each mixed-precision instantiation states its conversions explicitly.
example (n : Nat) (toR : Float32 → ℝ) : DSP.GatherScalars n (Fin n → ℝ) Float32 :=
  ⟨fun read lane => toR (read lane)⟩
example (n : Nat) (toNative : ℝ → Float32) : DSP.ReadLane n (Fin n → ℝ) Float32 :=
  ⟨fun x lane => toNative (x lane)⟩

variable [DSP.ReadLane 4 (Fin 4 → ℝ) Float32] [DSP.GatherScalars 4 (Fin 4 → ℝ) Float32]
  [DSP.ReadLane 3 (Fin 3 → ℝ) Float32] [DSP.GatherScalars 3 (Fin 3 → ℝ) Float32]
  [DSP.GatherScalars 3 (Fin 3 → ℝ) Float]
  [DSP.FourierStorage.Transform Float32 4096 4096]
  [DSP.FourierStorage.Transform (Fin 4 → ℝ) 4096 4096]
  [DSP.FourierStorage.Transform (DSP.Resynthesis.FrameRuntime.Lanes Float32) 4096 4096]

open scoped DSP.WhiteNoise

noncomputable example : SmartGridOne.Thru.Input ℝ → ℝ := SmartGridOne.Thru.sampleWith

noncomputable example (f : SmartGridOne.Shape.Input (Fin 3 → ℝ))
    (h : SmartGridOne.Shape.Tracking.Valid ⟨f.live.baseFreq, f.live.trackingPivot, f.live.hostNyquist⟩) :
    StateM (SmartGridOne.Shape.Ladder (Fin 3 → ℝ)) (Fin 3 → ℝ) := SmartGridOne.Shape.ladder f h

noncomputable example (f : SmartGridOne.Shape.Input (Fin 3 → ℝ))
    (h : SmartGridOne.Shape.Tracking.Valid ⟨f.live.baseFreq, f.live.trackingPivot, f.live.hostNyquist⟩) :
    StateM (SmartGridOne.Shape.SVF (Fin 3 → ℝ)) (Fin 3 → ℝ) := SmartGridOne.Shape.svf f h

noncomputable example (f : SmartGridOne.PhysicalModeling.Frame (Fin 3 → ℝ) SmartGridOne.Envelope.TrioSignal)
    (h : SmartGridOne.PhysicalModeling.valid f.live) :
    StateM (SmartGridOne.PhysicalModeling.ModuleState (Fin 3 → ℝ) SmartGridOne.Envelope.TrioVoices)
      (SmartGridOne.PhysicalModeling.SourceOutput (Fin 3 → ℝ) (Fin 3 → ℝ)) :=
  SmartGridOne.PhysicalModeling.source f h

noncomputable example {n : Nat} (f : SmartGridOne.PolyXFader.Frame (DSP.Packed n ℝ)) (h : f.live.processor.clock.value.Caps) :
    StateM (SmartGridOne.PolyXFader.State (DSP.Packed n ℝ)) (SmartGridOne.PolyXFader.Output (DSP.Packed n ℝ)) :=
  SmartGridOne.PolyXFader.process f h

noncomputable example (input : SmartGridOne.TrackPitch.Input ℝ) (h : SmartGridOne.TrackPitch.ValidMinimum input.live.minCutoff) :
    StateM (SmartGridOne.TrackPitch.State ℝ) ℝ := SmartGridOne.TrackPitch.process input h

noncomputable example (f : SmartGridOne.Envelope.Frame (Fin 3 → ℝ) SmartGridOne.Envelope.TrioSignal) :
    StateM (SmartGridOne.Envelope.ModuleState (Fin 3 → ℝ) SmartGridOne.Envelope.TrioVoices)
      (SmartGridOne.Envelope.TrioOutput (Fin 3 → ℝ)) := SmartGridOne.Envelope.processTrio f

noncomputable example (f : SmartGridOne.PartialMachine.Frame (Fin 4 → ℝ)) :
    StateM (SmartGridOne.PartialMachine.ModuleState (Fin 4 → ℝ) 1 PUnit) (SmartGridOne.PartialMachine.Output (Fin 4 → ℝ)) :=
  SmartGridOne.PartialMachine.run1 f

noncomputable example (i : SmartGridOne.Reverb.Init) :
    StateM (SmartGridOne.Reverb.ModuleState (Fin 4 → ℝ)) PUnit := SmartGridOne.Reverb.init i

noncomputable example (f : SmartGridOne.Reverb.Frame (Fin 4 → ℝ)) :
    StateM (SmartGridOne.Reverb.ModuleState (Fin 4 → ℝ)) (Fin 4 → ℝ) := SmartGridOne.Reverb.process f

noncomputable example (f : SmartGridOne.DualVCO.Frame (Fin 3 → ℝ)) :
    StateM (SmartGridOne.DualVCO.State (Fin 3 → ℝ)) (DSP.DualWaveShapingVCO.Output (Fin 3 → ℝ)) :=
  SmartGridOne.DualVCO.process f

noncomputable example [DSP.GrainManager.TapeFloatLaws] [SmartGridOne.Delay.UnitReader (Fin 4 → ℝ)]
    (f : SmartGridOne.Delay.Frame (Fin 4 → ℝ) 4096) (s : SmartGridOne.Delay.State (Fin 4 → ℝ) 1 4096 1024)
    :
    SmartGridOne.Delay.Output (Fin 4 → ℝ) × SmartGridOne.Delay.State (Fin 4 → ℝ) 1 4096 1024 :=
  SmartGridOne.Delay.run1 f s

noncomputable example (e : SmartGridOne.Encoders (Fin 4 → ℝ)) (live : SmartGridOne.Delay.Live (Fin 4 → ℝ) 4096)
    (scales : DSP.QuadDelay.MappingScales (Fin 4 → ℝ)) (logBase : Fin 4 → ℝ)
    (hm : SmartGridOne.ParameterCurve.Positive scales.dampingMinimum) :
    StateM {s : DSP.QuadDelay.RotationFilter // DSP.QuadDelay.FilterCertified s} (SmartGridOne.Delay.Spec (Fin 4 → ℝ)) :=
  SmartGridOne.Delay.prepare e live scales logBase hm

noncomputable example (input : SmartGridOne.Sub.Frame (Fin 3 → ℝ)) :
    StateM (SmartGridOne.Sub.ModuleState (Fin 3 → ℝ)) (SmartGridOne.Sub.Output (Fin 3 → ℝ)) :=
  SmartGridOne.Sub.process input (by decide)

end

noncomputable example : SmartGridOne.Nonagon.EncoderCache ℝ → SmartGridOne.TheoryOfTime.Minimum ℝ →
    StateM (SmartGridOne.TheoryOfTime.TempoParam ℝ) (SmartGridOne.Nonagon.Spec ℝ) :=
  SmartGridOne.Nonagon.prepareSpec

noncomputable example (encoders : SmartGridOne.Nonagon.EncoderCache ℝ) (input : SmartGridOne.Nonagon.Live ℝ) :
    StateM (SmartGridOne.Nonagon.State ℝ) (SmartGridOne.Nonagon.Spec ℝ) :=
  SmartGridOne.Module.makeSpec encoders input trivial

example (toTime : ℝ → Float) : SmartGridOne.Nonagon.ToClock ℝ := ⟨toTime⟩

noncomputable example [SmartGridOne.Nonagon.ToClock ℝ] (frame : SmartGridOne.Nonagon.Frame ℝ) (state : SmartGridOne.Nonagon.State ℝ)
    (bounds : SmartGridOne.Module.runValid frame.encoders frame.live trivial state) :
    SmartGridOne.Nonagon.Output × SmartGridOne.Nonagon.State ℝ :=
  SmartGridOne.Nonagon.processWith frame state bounds

noncomputable example : SmartGridOne.Nonagon.Spec ℝ → PhaseTime.TheoryOfTimeRuntime.Controls ℝ :=
  SmartGridOne.Nonagon.Spec.clockTargets

noncomputable example : PhaseTime.TheoryOfTimeRuntime.ModulatorSettings ℝ → ℝ →
    PhaseTime.TheoryOfTimeRuntime.ModulatorMemory ℝ → PhaseTime.TheoryOfTimeRuntime.ModulatorMemory ℝ :=
  PhaseTime.TheoryOfTimeRuntime.controlState

noncomputable example (settings : SmartGridOne.Nonagon.RequestedSettings ℝ)
    (knobs : Nonagon.Voice → SmartGridOne.Nonagon.ArpKnobs ℝ) : Nonagon.NonagonSettings ℝ :=
  settings.accept knobs

open Lean in
run_cmd do
  let env ← getEnv
  let required := #[
    ``SmartGridOne.Nonagon.controlState_bounds,
    ``SmartGridOne.Nonagon.initialMemory_bounds,
    ``DSP.WhiteNoise.uniformValue_bounds,
    ``DSP.WhiteNoise.generate_bounds,
    ``DSP.TapeHead.project_phase_bounds,
    ``SmartGridOne.TrackPitch.validMinimum_real,
    ``SmartGridOne.Pan.radiusRange_real,
    ``SmartGridOne.Sub.driveRange_real,
    ``SmartGridOne.Sub.shapeValid_real,
    ``SmartGridOne.Envelope.fixedRanges_real,
    ``DSP.QuadDelay.mapKnobsWithScales_rotation,
    ``DSP.QuadDelay.mapKnobsWithScales_speed,
    ``DSP.TapeHead.process_addressable,
    ``DSP.GrainManager.resolve_retained,
    ``PhaseTime.InverseRuntime.readAtomicFloor_committed,
    ``PhaseTime.InverseRuntime.AtomicWriter.At.closedRevision,
    ``SmartGridOne.Delay.processSample_current,
    ``SmartGridOne.Delay.run4_current_sample,
    ``SmartGridOne.Delay.run1_current_sample,
    ``DSP.Resynthesis.FrameRuntime.renderExactOwned_sample,
    ``DSP.Resynthesis.FrameRuntime.renderExactOwned_windowed,
    ``DSP.Resynthesis.FrameRuntime.renderExactOwned_refines,
    ``DSP.Resynthesis.FrameRuntime.renderOwnedWith_spec,
    ``DSP.Resynthesis.FrameRuntime.ownedAnalysis_uses_window,
    ``DSP.Resynthesis.FrameRuntime.renderOwnedWith_runs_frame,
    ``DSP.PolyXFader.fractional_bounds,
    ``DSP.PolyXFader.preparedRamp_bounds,
    ``DSP.PolyXFader.boundedRamps_of_nonnegative,
    ``DSP.PolyXFader.shapePrepared_periodic,
    ``DSP.PolyXFader.holdAndBlend_dry,
    ``DSP.PolyXFader.gridTopologyRatio_le,
    ``DSP.PolyXFader.nominalWaveLimit_eq,
    ``DSP.PolyXFader.mappedMult_of_normalized,
    ``DSP.PolyXFader.waveMultiplier_rate_le,
    ``DSP.PolyXFader.waveMultiplier_nominalRate_le,
    ``DSP.PolyXFader.minimumWaveMultLimit_le,
    ``DSP.PolyXFader.waveMultiplier_eq_of_below_minimum,
    ``DSP.PolyXFader.waveMultiplier_eq_of_mapped,
    ``DSP.AHD.completionRetainsOvershoot,
    ``DSP.AHD.reverseDecayValue,
    ``DSP.AHD.advanceOne_interior,
    ``DSP.AHD.advanceOne_position,
    ``DSP.AHD.advancePhase_interior,
    ``DSP.AHD.SegmentError.Grid.render_eq_progress,
    ``DSP.AHD.SegmentError.Grid.render_error_lipschitz,
    ``DSP.AHD.SegmentError.Grid.render_error_sobolev,
    ``DSP.AHD.SegmentError.Grid.render_error_modulus,
    ``DSP.AHD.SegmentError.hasModulus_lipschitz,
    ``DSP.AHD.SegmentError.hasModulus_sobolev,
    ``DSP.AHD.CrossingError.sample_cell_progress,
    ``DSP.AHD.CrossingError.sampled_clock_error,
    ``DSP.AHD.CrossingError.attack_end_error,
    ``DSP.AHD.CrossingError.hold_end_error,
    ``DSP.AHD.CrossingError.decay_end_error,
    ``DSP.AHD.CrossingError.stage_crossing_level_error,
    ``DSP.AHD.CrossingError.render_follows,
    ``DSP.AHD.CrossingError.samplePosition_trigger,
    ``DSP.AHD.CrossingError.render_level_error,
    ``DSP.AHD.CrossingError.PhaseRates.sampled_error,
    ``DSP.AHD.CrossingError.PhaseRates.sampled_error_from_trigger,
    ``DSP.AHD.integrated_phase,
    ``DSP.AHD.integral_phaseRate_eq_integral_timeRate,
    ``DSP.AHD.advanceOne_eq_integral_rate,
    ``DSP.AHD.advancePhase_eq_levelAtPhase,
    ``DSP.AHD.advancePhase_eq_integral_velocity,
    ``DSP.AHD.Analog.representsPhase_trigger,
    ``DSP.AHD.Analog.RepresentsPhase.advance,
    ``DSP.AHD.Analog.integratedStep_rewinds,
    ``DSP.AHD.Analog.integratedTrace_levels,
    ``DSP.AHD.Analog.Feedback.phaseControls_attack_deriv,
    ``DSP.AHD.Analog.Feedback.phaseControls_decay_deriv,
    ``DSP.AHD.Analog.Feedback.integratedTrace_levels,
    ``DSP.AHD.Analog.Controls.recoverTrigger_integratedPhase,
    ``DSP.AHD.Analog.Controls.phaseOfProgress_integratedPhase,
    ``DSP.AHD.Analog.Feedback.phaseLaw_level,
    ``DSP.AHD.Analog.restoreObservation_represents,
    ``DSP.AHD.ReversalError.repeated_drift,
    ``DSP.AHD.ReversalError.affine_repeated_drift,
    ``DSP.AHD.ReversalError.affine_reversal_near_full_scale,
    ``DSP.LissajousLFO.cycle_bounds,
    ``DSP.LissajousLFO.evaluate_bounds,
    ``DSP.LissajousLFO.advance_phase_bounds,
    ``DSP.AHD.Playback.History.cutCount_spec,
    ``DSP.AHD.Playback.History.trim_cut,
    ``DSP.AHD.Playback.History.append_keeps_live,
    ``DSP.AHD.Playback.History.fullAppend_keeps_suffix,
    ``DSP.AHD.Playback.History.Represents.trim,
    ``DSP.AHD.Playback.History.Represents.defer_trim,
    ``DSP.AHD.Playback.History.Represents.append,
    ``DSP.AHD.Playback.History.Represents.replaceNewest,
    ``DSP.AHD.Playback.crossHistory_backward_refines,
    ``DSP.AHD.Playback.crossHistory_fresh_refines,
    ``DSP.AHD.Playback.crossHistory_noBoundary,
    ``DSP.AHD.Playback.turnaround_cutoff_filter,
    ``DSP.AHD.Playback.turnaround_reads_cut,
    ``DSP.AHD.Playback.reverseCrossing_reads_cut,
    ``DSP.AHD.Playback.travel_ordinary,
    ``DSP.AHD.Playback.restore_level,
    ``DSP.AHD.Playback.restore_attack,
    ``DSP.AHD.Playback.restore_decay,
    ``DSP.AHD.Playback.restore_hold,
    ``DSP.AHD.Playback.restore_idle,
    ``Nonagon.AHDHistory.backward_crossing_level,
    ``Nonagon.AHDHistory.process_eq_processEvents,
    ``Nonagon.AHDHistory.process_ordinary,
    ``Nonagon.AHDHistory.forward_untriggered_core,
    ``Nonagon.AHDHistory.process_forward_trigger,
    ``Nonagon.AHDHistory.process_matched_reverse,
    ``Nonagon.AHDHistory.process_forward_records,
    ``Nonagon.AHDHistory.process_reverse_from_tape,
    ``Nonagon.AHDHistory.rewind_replays_levels,
    ``Nonagon.AHDHistory.rewind_from_start,
    ``Nonagon.AHDHistory.ring_rewinds_covered_levels,
    ``Nonagon.AHDHistory.Analog.ring_rewinds_phase_modulated,
    ``Nonagon.AHDHistory.Analog.ring_rewinds_self_modulated,
    ``Nonagon.AHDHistory.ringCapacity_retains_window,
    ``Nonagon.ClockTopology.gridPhase_supported,
    ``Nonagon.ClockTopology.twoCycleHistory_room,
    ``Nonagon.ClockTopology.phaseRewindBound,
    ``Nonagon.process_crossing_routing,
    ``Nonagon.processSample_turnaround,
    ``Nonagon.updateConfig_matches_evaluate,
    ``Nonagon.init_harmonicCacheCorrect,
    ``Nonagon.process_harmonicCacheCorrect,
    ``Nonagon.NonagonState.harmonicCache_logCorrect,
    ``Nonagon.rankedSection_hasRank,
    ``Nonagon.NonagonState.percentile_hasRank,
    ``Nonagon.nearerSection_equalDistance,
    ``Nonagon.closestOffset_midpoints,
    ``Nonagon.chooseSection_logCorrect,
    ``Nonagon.init_heldNote_logCorrect,
    ``Nonagon.process_heldNote_logCorrect,
    ``Nonagon.VoiceNote.voltsPerOctave_logCorrect,
    ``Nonagon.ClockTopology.period_fits,
    ``Nonagon.Pitch.same_iff_orderKey,
    ``DSP.VectorPhaseShaper.elbow_eq_quartic,
    ``DSP.VectorPhaseShaper.quarticElbow_eq_hinge,
    ``DSP.VectorPhaseShaper.roundedHinge_contDiff,
    ``DSP.VectorPhaseShaper.warpWithWidth_eq_realWarp,
    ``DSP.VectorPhaseShaper.warp_contDiffOn,
    ``DSP.VectorPhaseShaper.warp_hasDerivAt_height,
    ``DSP.VectorPhaseShaper.readPhase_bounds,
    ``DSP.VectorPhaseShaper.readPhase_sampleIndex_bound,
    ``DSP.VectorPhaseShaper.harmonicBudget_floor_compares,
    ``DSP.VectorPhaseShaper.effectiveDuty_bounds,
    ``DSP.VectorPhaseShaper.fixedOscillator_period_at_frequency,
    ``DSP.VectorPhaseShaper.fixedSpectrum,
    ``DSP.AdaptiveWaveTable.RealPlayback.readNormalized_eq_interpolate,
    ``DSP.VectorPhaseShaper.effectiveDuty_mem,
    ``DSP.VectorPhaseShaper.step_sample,
    ``DSP.DualWaveShapingVCO.step_feedback,
    ``DSP.Wavefolder.replaceFundamental_projection,
    ``DSP.Wavefolder.correctedSample_fundamental,
    ``DSP.Wavefolder.normalized_lookup_positions,
    ``DSP.Wavefolder.normalized_lookup_bounds,
    ``DSP.SubOscillator.wrap_frequency_pos,
    ``DSP.SubOscillator.slewAlpha_mem,
    ``DSP.SubOscillator.slewEnvelope_mem,
    ``DSP.SubOscillator.process_shapes_before_envelope,
    ``DSP.DualWaveShapingVCO.harmonicRatio_positive,
    ``DSP.DualWaveShapingVCO.harmonicExponent_bounds,
    ``DSP.DualWaveShapingVCO.step_harmonicExponents_bounds,
    ``DSP.DualWaveShapingVCO.harmonicLimit_stopped,
    ``DSP.DualWaveShapingVCO.harmonicLimit_geometric,
    ``DSP.BitRateReducer.stepExponent_bounds,
    ``DSP.BitRateReducer.process_bypass,
    ``DSP.VectorPhaseShaper.runtime_sample,
    ``DSP.VectorPhaseShaper.runtime_fixedSample,
    ``DSP.VectorPhaseShaper.runtime_fixedSpectrum,
    ``DSP.VectorPhaseShaper.runtime_modulatedSpectrum,
    ``DSP.VectorPhaseShaper.runtime_phaseMod_sideband,
    ``DSP.VectorPhaseShaper.analogClock_hasDerivAt,
    ``DSP.VectorPhaseShaper.runtime_sample_on_analogClock,
    ``DSP.VectorPhaseShaper.sampledTone_eq_alias,
    ``DSP.VectorPhaseShaper.coherentBin_eq_aliases,
    ``DSP.VectorPhaseShaper.analog_fixed_coherentSpectrum,
    ``DSP.VectorPhaseShaper.runtime_coherentSpectrum,
    ``DSP.VectorPhaseShaper.digitalOscillator_eq_sampledAnalog,
    ``DSP.VectorPhaseShaper.digitalOscillator_windowSpectrum,
    ``DSP.VectorPhaseShaper.digital_fixed_coherentSpectrum,
    ``DSP.VectorPhaseShaper.runtime_sub_digitalOscillator,
    ``DSP.Resynthesis.PVDR.analyze_order_nodup,
    ``DSP.Resynthesis.PVDR.analyze_roots,
    ``DSP.Resynthesis.PVDR.analyze_root_precedes_bin,
    ``DSP.Resynthesis.PVDR.analyze_order_perm_finRange,
    ``DSP.Resynthesis.principalArgument_bounds,
    ``DSP.Resynthesis.instantaneousFrequency_bounds,
    ``DSP.Resynthesis.fixupPhases_root,
    ``DSP.Resynthesis.fixupPhases_follower,
    ``DSP.Resynthesis.analyze_fixup_follower,
    ``DSP.Resynthesis.ifft_sample_eq_sum,
    ``DSP.Resynthesis.ifft_sample_eq_dc,
    ``DSP.Resynthesis.fft_hannSinusoid,
    ``DSP.Resynthesis.ifft_hannSinusoidSpectrum,
    ``DSP.Resynthesis.analysisInput_hannSinusoid,
    ``DSP.Resynthesis.PVDR.analyze_hann_tone,
    ``DSP.Resynthesis.PVDR.Storage.analyze_run,
    ``DSP.Resynthesis.SpectrumStorage.fixup_phases_eq,
    ``DSP.Resynthesis.SpectrumStorage.accumulateDry_run,
    ``DSP.Resynthesis.SpectrumStorage.accumulateShifted_run,
    ``DSP.Resynthesis.SpectrumStorage.synthesize_one_lane_eq,
    ``DSP.Resynthesis.FrameStorage.analyzeFrame_run,
    ``DSP.Resynthesis.FrameStorage.trackLane_run_exact,
    ``DSP.Resynthesis.FrameStorage.trackLane_heap_empty,
    ``DSP.Resynthesis.FrameStorage.trackLanes_heap_empty,
    ``DSP.Resynthesis.FrameStorage.trackLane_storage_safe,
    ``DSP.Resynthesis.PVDR.resultIndices_put,
    ``DSP.Resynthesis.PVDR.resultIndices_computed,
    ``DSP.Resynthesis.HeapOrder.ordered_insert,
    ``DSP.Resynthesis.HeapOrder.ordered_popMax,
    ``DSP.Resynthesis.HeapOrder.max_ge_of_ordered,
    ``DSP.Resynthesis.FrameStorage.exactGraph_bounds_and_roots,
    ``DSP.Resynthesis.FrameStorage.applyWindow_run,
    ``DSP.Resynthesis.FrameStorage.processOne_refines,
    ``DSP.Resynthesis.FrameStorage.processOne_fresh_refines,
    ``DSP.PriorityQueueStorage.push_active,
    ``DSP.PriorityQueueStorage.pop_active,
    ``DSP.Resynthesis.FrameRuntime.push_matches,
    ``DSP.Resynthesis.FrameRuntime.pop_matches,
    ``DSP.Resynthesis.FrameRuntime.GraphMatches.put,
    ``DSP.Resynthesis.FrameRuntime.packedAnalysis_projects,
    ``DSP.Resynthesis.FrameRuntime.applyWindow_run,
    ``DSP.Resynthesis.FrameRuntime.packedSynthesis_related,
    ``DSP.Resynthesis.FrameRuntime.packedOutput_projects,
    ``DSP.Resynthesis.FrameRuntime.TraversalMatches.analyzeWith_empty,
    ``DSP.Resynthesis.FrameRuntime.packedProcess_exact_refines,
    ``DSP.Resynthesis.FrameRuntime.exactSynthesis_zeroGain,
    ``DSP.Resynthesis.FrameRuntime.runExact_process_mono,
    ``DSP.Resynthesis.processSpectrum_run,
    ``DSP.Resynthesis.process_mono_run,
    ``DSP.Resynthesis.synthesizeSpectrum_unity_hann,
    ``DSP.Resynthesis.synthesizeSpectrum_shifted_hann,
    ``DSP.Resynthesis.hannToneStep_sinusoid,
    ``DSP.Resynthesis.steadyOverlapAdd_hannSinusoid,
    ``DSP.Resynthesis.steadyVocoder_sinusoid,
    ``DSP.Resynthesis.steadyVocoder_graphQueue_sinusoid,
    ``DSP.Survey.measure_certificateRegionalFailure_le_sum,
    ``DSP.Survey.Certificate.accepts_iff,
    ``DSP.SmoothRandomLFO.contDiff_join,
    ``DSP.SmoothRandomLFO.reverb_frame_bounds,
    ``DSP.SmoothRandomLFO.shortSpan_probability_le,
    ``DSP.SmoothRandomLFO.abs_spline_velocity_le,
    ``DSP.WanderingRandomLFO.uniformClockDraw_map,
    ``DSP.WanderingRandomLFO.everySampleLaw_eq_iidSplineSample,
    ``DSP.WanderingRandomLFO.stationaryAmplitudeLaw_eq,
    ``DSP.WanderingRandomLFO.everySample_tendsto,
    ``DSP.WanderingRandomLFO.gridFrame_error_le,
    ``DSP.WanderingRandomLFO.reverbFrame_error_le,
    ``DSP.WanderingRandomLFO.stationaryCharacteristic_eq_sinc,
    ``DSP.GangedRandomLFO.evaluate_unit,
    ``DSP.GangedRandomLFO.interpolateFrame_unit,
    ``DSP.GangedRandomLFO.frameEndSample_bound,
    ``DSP.GangedRandomLFO.startupCoordinates_exact,
    ``DSP.GangedRandomLFO.setInitialPosition_spec,
    ``DSP.GangedRandomLFO.install_invariant,
    ``DSP.GangedRandomLFO.install_position,
    ``DSP.GangedRandomLFO.renewFrame_step,
    ``DSP.GangedRandomLFO.tick_exhausted,
    ``DSP.GangedRandomLFO.tick_sample_unit,
    ``DSP.GangedRandomLFO.tick_preserves,
    ``DSP.GangedRandomLFO.installed_sample_unit,
    ``DSP.GangedRandomLFO.renewed_sample_unit,
    ``DSP.GangedRandomLFO.measureRound_playback,
    ``DSP.GangedRandomLFO.prepareRound_playback,
    ``DSP.GangedRandomLFO.playback_start,
    ``DSP.GangedRandomLFO.playback_process,
    ``DSP.GangedRandomLFO.playback_from_start,
    ``DSP.ExpectedAllPass.expectedResponse_eq_frozen,
    ``DSP.ExpectedAllPass.expectedResponse_eq_tsum,
    ``DSP.ExpectedAllPass.expectedResponse_truncation_le,
    ``DSP.ExpectedAllPass.norm_expectedResponse_add_gain_le,
    ``DSP.ExpectedAllPass.expectedResponse_tendsto_neg_gain,
    ``DSP.ExpectedAllPass.expectedResponse_dc,
    ``DSP.ExpectedAllPass.expected_frozen_power_eq_one,
    ``DSP.WanderingSchroederAllPassGeneric.cubicOffset_stencil_of_spline,
    ``DSP.WanderingSchroederAllPassGeneric.idealTapPitchCents_le,
    ``DSP.WanderingSchroederAllPassGeneric.frozenAllPass_motion_le,
    ``DSP.ModulatedMode.powerRatio_le_iff,
    ``DSP.ModulatedMode.amplitude_le_geometric,
    ``DSP.ModulatedMode.amplitude_aligned,
    ``DSP.ModulatedMode.freeAmplitude_norm,
    ``DSP.ModulatedMode.frozenAllPass_mode_power,
    ``DSP.ModulatedMode.norm_frozenAllPass_pair_sub_le,
    ``DSP.squiggleBoyReverbIntroWanderFits,
    ``DSP.squiggleBoyReverbLoopWanderFits,
    ``DSP.SquiggleBoyQuadReverb.saturate_hasDerivAt_zero,
    ``DSP.SquiggleBoyQuadReverb.saturate_compensatedFeedback_hasDerivAt_zero,
    ``DSP.SquiggleBoyQuadReverb.cubicDepth_fits_iff,
    ``DSP.SquiggleBoyQuadReverb.smoothVelocity_mem_Icc,
    ``DSP.SquiggleBoyQuadReverb.idealTapPitchCents_le_nine,
    ``DSP.SquiggleBoyQuadReverb.Frozen.processor_frozen,
    ``DSP.SquiggleBoyQuadReverb.Frozen.update_hasStrictFDerivAt,
    ``DSP.SquiggleBoyQuadReverb.Frozen.transfer_mode,
    ``DSP.SquiggleBoyQuadReverb.Frozen.hasSmallSignalResponse,
    ``DSP.SquiggleBoyQuadReverb.Frozen.hasSmallSignalResponse_withWander,
    ``DSP.SquiggleBoyQuadReverb.Frozen.transfer_hasSum,
    ``DSP.SquiggleBoyQuadReverb.Frozen.integrable_transfer_of_contraction,
    ``DSP.SquiggleBoyQuadReverb.Frozen.expectedTransfer_eq_tsum,
    ``DSP.SquiggleBoyQuadReverb.Frozen.expectedTransfer_truncation_le,
    ``DSP.SquiggleBoyQuadReverb.Frozen.expectedWanderTransfer_eq_tsum,
    ``DSP.SquiggleBoyQuadReverb.Frozen.measurable_wanderLoopReturn,
    ``DSP.SquiggleBoyQuadReverb.Frozen.measurable_wanderDirectTransfer,
    ``DSP.SquiggleBoyQuadReverb.Frozen.normSq_cubicStencilResponse,
    ``DSP.SquiggleBoyQuadReverb.Frozen.norm_mixMatrix,
    ``DSP.SquiggleBoyQuadReverb.Frozen.wanderingTaps_consecutive,
    ``DSP.SquiggleBoyQuadReverb.Frozen.prepared_main_consecutive,
    ``DSP.SquiggleBoyQuadReverb.Frozen.prepared_tune,
    ``DSP.SquiggleBoyQuadReverb.Frozen.histories_tune,
    ``DSP.SquiggleBoyQuadReverb.Frozen.prepared_blockDenominators,
    ``DSP.SquiggleBoyQuadReverb.Frozen.prepared_returnDen_isUnit,
    ``DSP.SquiggleBoyQuadReverb.Frozen.hasSmallSignalResponse_of_installed,
    ``DSP.SquiggleBoyQuadReverb.Frozen.homogeneousMode_eq_zero,
    ``DSP.SquiggleBoyQuadReverb.Frozen.norm_prepared_loopReturn_le,
    ``DSP.SquiggleBoyQuadReverb.Frozen.hasSmallSignalResponse_of_uniformGain,
    ``DSP.SquiggleBoyQuadReverb.Frozen.hasSmallSignalResponse_after_tune,
    ``DSP.SquiggleBoyQuadReverb.Frozen.expectedWanderTransfer_eq_tsum_of_consecutive,
    ``DSP.SquiggleBoyQuadReverb.Frozen.expectedWanderTransfer_truncation_le_of_consecutive,
    ``DSP.SquiggleBoyQuadReverb.Frozen.expectedWanderTransfer_eq_mul,
    ``DSP.OnePoleTPTLowPass.Runtime.simulation,
    ``DSP.OnePoleTPTLowPass.Runtime.tune_save,
    ``DSP.OnePoleTPTLowPass.Runtime.magnitudeSquared_eq_ideal,
    ``DSP.OnePoleTPTHighPass.Runtime.simulation,
    ``DSP.OnePoleTPTHighPass.Runtime.tune_save,
    ``DSP.OnePoleTPTHighPass.Runtime.magnitudeSquared_eq_ideal,
    ``DSP.ButterworthDownsampler.run2_eq,
    ``DSP.ButterworthDownsampler.run4_eq,
    ``DSP.ButterworthDownsampler.run8_eq,
    ``DSP.ButterworthDownsampler.reset2_eq,
    ``DSP.ButterworthDownsampler.reset4_eq,
    ``DSP.ButterworthDownsampler.reset8_eq,
    ``DSP.ButterworthDownsampler.prepareSection_eq_trigonometric,
    ``DSP.ButterworthDownsampler.realizes2,
    ``DSP.ButterworthDownsampler.realizes4,
    ``DSP.ButterworthDownsampler.realizes8,
    ``DSP.ButterworthDownsampler.section_response,
    ``DSP.ButterworthDownsampler.power2,
    ``DSP.ButterworthDownsampler.power4,
    ``DSP.ButterworthDownsampler.power8,
    ``DSP.ButterworthDownsampler.power_at_cutoff,
    ``DSP.ButterworthDownsampler.power_at_dc,
    ``DSP.ButterworthDownsampler.power_at_nyquist,
    ``DSP.TPTBaseWidth.Runtime.simulation,
    ``DSP.TPTBaseWidth.Runtime.tune_save,
    ``DSP.MorphingTPTSVF.Runtime.simulation,
    ``DSP.MorphingTPTSVF.Runtime.tune_save,
    ``DSP.MorphingTPTSVF.Runtime.tuneCertified_save,
    ``DSP.TPTLadder.Runtime.simulation,
    ``DSP.TPTLadder.Runtime.tune_save,
    ``DSP.TPTSVF4Pole.Runtime.simulationHighPass,
    ``DSP.TPTSVF4Pole.Runtime.simulationLowPass,
    ``DSP.TPTSVF4Pole.Runtime.simulationBandPass,
    ``DSP.NaiveReuppingLadder.Runtime.simulation,
    ``DSP.NaiveReuppingLadder.Runtime.tune_save,
    ``DSP.NaiveReuppingLadder.Runtime.snapshot_tune,
    ``DSP.NaiveReuppingLadder.Runtime.reset_save,
    ``DSP.NaiveReuppingLadder.Bounds.bounded_export,
    ``DSP.NaiveReuppingLadder.Bounds.bounded_retuned_export,
    ``DSP.NaiveReuppingLadder.Bounds.criticalFeedback_margin,
    ``DSP.NaiveReuppingLadder.Bounds.detector_radicand_pos,
    ``DSP.TPTSVF.Runtime.tune_save,
    ``DSP.TPTSVF.Runtime.Snapshot.weighted_eq_ideal,
    ``DSP.TPTSVF4Pole.Runtime.tune_save,
    ``DSP.TPTSVF4Pole.Runtime.tuneCertified_save,
    ``DSP.LinkwitzRileySplitter.prepare_valid,
    ``DSP.LinkwitzRileySplitter.PreparedSection.read_preservesPreparation,
    ``DSP.LinkwitzRileySplitter.PreparedSection.splat_preservesPreparation,
    ``DSP.LinkwitzRileySplitter.PreparedSection.broadcast_preservesPreparation,
    ``DSP.MultibandSaturator.Runtime.prepareSharedCutoffs_valid,
    ``DSP.TPTSVF.Runtime.processHighPass_eq,
    ``DSP.TPTSVF.Runtime.processLowPass_eq,
    ``DSP.TPTSVF.Runtime.processBandPass_eq,
    ``DSP.TPTSVF.Runtime.processNotch_eq,
    ``DSP.TPTSVF.Runtime.processAllPass_eq,
    ``DSP.Processor.compact_simulation,
    ``DSP.Processor.Simulation.mapOutput,
    ``DSP.TPTSVF.Runtime.simulationHighPass,
    ``DSP.TPTSVF.Runtime.simulationLowPass,
    ``DSP.TPTSVF.Runtime.simulationBandPass,
    ``DSP.TPTSVF.Runtime.simulationNotch,
    ``DSP.TPTSVF.Runtime.simulationAllPass,
    ``DSP.TPTSVF.Runtime.simulation,
    ``DSP.LinkwitzRileySplitter.Runtime.simulation,
    ``DSP.LinkwitzRileySplitter.Runtime.computeCoefficients_save,
    ``DSP.LinkwitzRileySplitter.Runtime.install_save,
    ``DSP.LinkwitzRileySplitter.Runtime.splitWeight_eq_ideal,
    ``DSP.LinkwitzRileySplitter.Runtime.normalizeWeights_bounded_rounding,
    ``DSP.LinkwitzRileySplitter.Runtime.PreparedWeight.evaluate_dc,
    ``DSP.LinkwitzRileySplitter.Runtime.reset_save,
    ``DSP.MultibandSaturator.Runtime.output_stream,
    ``DSP.MultibandSaturator.Runtime.prepare_save,
    ``DSP.MultibandSaturator.Runtime.prepareCertified_save,
    ``DSP.MultibandSaturator.Runtime.install_save,
    ``DSP.MultibandSaturator.Runtime.reset_save,
    ``DSP.MultibandSaturator.step4Band_independent,
    ``DSP.MultibandSaturator.step4Band_mono,
    ``DSP.MultibandSaturator.install4Band_prepare,
    ``DSP.MultibandSaturator.prepared_smallSignal,
    ``DSP.MultibandSaturator.prepared_monoSmallSignal,
    ``DSP.MultibandSaturator.prepared_magnitudeSquared,
    ``DSP.MultibandSaturator.Snapshot.magnitudeSquared_eq_normSq,
    ``DSP.MultibandSaturator.Snapshot.equal_gain_flat,
    ``DSP.MultibandSaturator.Snapshot.monoTransfer_common,
    ``DSP.MultibandSaturator.Snapshot.monoTransfer_zeroMean,
    ``DSP.MultibandSaturator.output_eq,
    ``DSP.MultibandSaturator.monoBass_output_eq,
    ``DSP.LinkwitzRileySplitter.install_prepare,
    ``DSP.LinkwitzRileySplitter.prepare_snapshot,
    ``DSP.LinkwitzRileySplitter.bandTransfer_factor,
    ``DSP.LinkwitzRileySplitter.bandWeight_nonneg,
    ``DSP.LinkwitzRileySplitter.sum_bandWeight,
    ``DSP.LinkwitzRileySplitter.computeCoefficients_settles_band,
    ``DSP.TPTSVF.spectrum_lt_one,
    ``DSP.TPTSVF.settles_readout,
    ``DSP.LocalDynamics.linear_tracks_perturbed,
    ``DSP.SaturatingSum.hasFDerivAt_zero,
    ``DSP.ResponseMeasurement.smallSignal_of_static_observation,
    ``DSP.DelayBuffer.address_mod,
    ``DSP.DelayBuffer.advance_mod,
    ``DSP.DelayBuffer.modulo_intermediates_bounded,
    ``DSP.DelayBuffer.ofDelay_samples,
    ``DSP.DelayBuffer.history_push,
    ``DSP.DelayBuffer.history_trajectory,
    ``DSP.DelayBuffer.read_trajectory,
    ``DSP.DelayBuffer.read_map,
    ``DSP.DelayBuffer.push_map,
    ``DSP.DelayBuffer.readChannels_projection,
    ``DSP.DelayBuffer.read_series,
    ``DSP.DelayBuffer.history_mode,
    ``DSP.DelayBuffer.weighted_energy,
    ``DSP.DelayBuffer.lossless_energy,
    ``DSP.SchroederAllPass.trajectory_series,
    ``DSP.SchroederAllPass.realizes,
    ``DSP.SchroederAllPass.mode_transfer,
    ``DSP.SchroederAllPass.response_unit,
    ``DSP.SchroederAllPass.step_energy,
    ``DSP.SchroederAllPass.step_energy_normalized,
    ``DSP.SchroederAllPass.trajectory_energy,
    ``DSP.SchroederAllPassFilterGeneric.realizes,
    ``DSP.SchroederAllPassFilterGeneric.response_unit,
    ``DSP.SchroederAllPassCascade.realizes,
    ``DSP.SchroederAllPassCascade.response_unit,
    ``DSP.ParallelSchroederAllPassCascades.realizes,
    ``DSP.ParallelMix.energy_eq,
    ``DSP.ParallelMix.unit_energy_eq,
    ``DSP.ParallelMix.unit_energy_error_le,
    ``DSP.ParallelMix.unit_energy_of_orthogonal,
    ``DSP.ParallelMix.two_branch_energy,
    ``DSP.squiggleBoyQuadReverbIntroAPFs_realizes,
    ``DSP.squiggleBoyQuadReverbIntroAPFs_response_unit,
    ``DSP.squiggleBoyReverbMix_energy,
    ``DSP.squiggleBoyReverbMix_not_involution,
    ``DSP.TunedDecayComb.step_buffer,
    ``DSP.TunedDecayComb.read_trajectory,
    ``DSP.TunedDecayComb.read_series,
    ``DSP.TunedDecayComb.branch_mode,
    ``DSP.TunedDecayComb.settled_mode,
    ``DSP.TunedDecayComb.mixed_mode,
    ``DSP.TunedDecayComb.radial_return,
    ``DSP.TunedDecayComb.step_return_energy,
    ``DSP.TunedDecayComb.realizes_settled,
    ``DSP.TunedDecayComb.realizes_mixed,
    ``DSP.TunedDecayComb.trajectory_superposition,
    ``DSP.TunedDecayComb.pole_radius_bound,
    ``DSP.TunedDecayComb.mixed_denominator_ne_zero,
    ``DSP.TunedDecayComb.LogicalSpec.prepare_properties,
    ``DSP.TunedDecayComb.LogicalSpec.samples_fraction_bounds,
    ``DSP.TunedDecayComb.LogicalSpec.radius_t60,
    ``DSP.TunedDecayComb.LogicalSpec.pole_t60,
    ``DSP.TunedDecayComb.LogicalSpec.pole_samples_after_t60,
    ``DSP.TunedDecayComb.prepared_lowpass_phase,
    ``DSP.TunedDecayComb.prepared_lowpass_unity,
    ``DSP.TunedDecayComb.prepared_lowpass_cutoff_half_power,
    ``DSP.TunedDecayComb.prepared_allpass_phase,
    ``DSP.TunedDecayComb.prepared_fundamental_loop,
    ``DSP.TunedDecayComb.prepared_fundamental_pole,
    ``DSP.TunedDecayComb.prepared_fundamental_uncancelled,
    ``DSP.TunedDecayComb.prepared_dry_response,
    ``DSP.TunedDecayComb.settledResponse_fraction,
    ``DSP.TunedDecayComb.Controller.request_latest,
    ``DSP.TunedDecayComb.Controller.request_preserves_audio,
    ``DSP.TunedDecayComb.Controller.begin_copy,
    ``DSP.TunedDecayComb.Controller.tick_buffer,
    ``DSP.TunedDecayComb.Controller.tick_promotes,
    ``DSP.TunedDecayComb.Controller.tick_valid,
    ``DSP.TunedDecayComb.Controller.tick_superposition,
    ``DSP.TunedDecayComb.Controller.transition_finishes,
    ``DSP.TunedDecayComb.Controller.reset_rest,
    ``DSP.TunedDecayComb.Controller.snapshot_request,
    ``DSP.TunedDecayComb.Snapshot.realizes,
    ``DSP.TunedDecayComb.Snapshot.complexResponse_eq,
    ``DSP.TunedDecayComb.Snapshot.magnitudeSquared_eq_normSq,
    ``DSP.TunedDecayComb.Snapshot.frequency_response,
    ``DSP.TunedDecayComb.Channels.project_step,
    ``DSP.TunedDecayComb.Channels.project_states,
    ``DSP.TunedDecayComb.Channels.realizes,
    ``DSP.SchroederAllPass.Channels.project_step,
    ``DSP.SchroederAllPass.Channels.project_states,
    ``DSP.SchroederAllPass.Channels.realizes,
    ``DSP.DelayKernels.Runtime.Comb.simulation,
    ``DSP.DelayKernels.Runtime.Comb.run_eq,
    ``DSP.DelayKernels.Runtime.AllPass.simulation,
    ``DSP.DelayKernels.Runtime.AllPass.run_eq,
    ``DSP.DelayKernels.Runtime.prepare_eq,
    ``DSP.DelayKernels.prepare_refines,
    ``DSP.DelayKernels.combStep_refines,
    ``DSP.DelayKernels.allPassStep_refines,
    ``DSP.DelayKernels.response_refines,
    ``DSP.NormalizedAllPass.mode_equation,
    ``DSP.LocalDynamics.uniform_linearization,
    ``DSP.LocalDynamics.uniform_observation,
    ``DSP.LocalDynamics.pullback_converges,
    ``DSP.LocalDynamics.observation_tracks_pullback,
    ``DSP.ResponseMeasurement.circle_average_exists,
    ``DSP.ResponseMeasurement.circle_coherent_exists,
    ``DSP.ResponseMeasurement.smallSignal_of_uniform_linearization,
    ``DSP.SchurDecay.exists_contracting_power,
    ``DSP.ReuppingLadder.prepareTuning_properties,
    ``DSP.ReuppingLadder.critical_bounds,
    ``DSP.QuarticStability.re_neg,
    ``DSP.NormalizedTanh.apply_real,
    ``DSP.NormalizedTanh.apply_zero,
    ``DSP.NormalizedTanh.apply_one,
    ``DSP.ResponseMeasurement.average_mode_bound,
    ``DSP.ResponseMeasurement.average_mode_tendsto_zero,
    ``DSP.ResponseMeasurement.coherent_sinusoid_tendsto,
    ``DSP.ResponseMeasurement.coherent_of_sinusoid_tracking,
    ``DSP.NormalizedTanh.hasDerivAt_zero,
    ``DSP.NormalizedAllPass.step_eq_discrete,
    ``DSP.NormalizedAllPass.run_eq,
    ``DSP.NormalizedAllPass.discrete_transfer,
    ``DSP.NormalizedAllPass.digital_modes,
    ``DSP.NormalizedAllPass.run_seriesEquation,
    ``DSP.NormalizedAllPass.complex_transfer,
    ``DSP.NormalizedAllPass.response_unit,
    ``DSP.NormalizedAllPass.frequency_response_unit,
    ``DSP.NormalizedAllPass.sqrt_normalized,
    ``DSP.NormalizedAllPass.step_energy,
    ``DSP.NormalizedAllPass.step_energy_lossless,
    ``DSP.NormalizedAllPass.step_energy_le,
    ``DSP.NormalizedAllPass.trajectory_energy,
    ``DSP.TPTSVF.realizes_allPass,
    ``DSP.TPTSVF.realizes_allPass_snapshot,
    ``DSP.TPTSVF.realizes_allPass_channels,
    ``DSP.TPTSVF.Snapshot.allPassMagnitudeSquared_eq_normSq,
    ``DSP.TPTSVF.allPassMagnitudeSquared_channels_prepared,
    ``DSP.LinkwitzRileySplitter.Topology.balanced_bands,
    ``DSP.LinkwitzRileySplitter.highSplitTransfer_eq_highPassSquared,
    ``DSP.LinkwitzRileySplitter.sum_bandTransfer,
    ``DSP.LinkwitzRileySplitter.Snapshot.bandResponse_delay,
    ``DSP.LinkwitzRileySplitter.Snapshot.reconstruction_flat,
    ``DSP.LinkwitzRileySplitter.realizes_band,
    ``DSP.LinkwitzRileySplitter.realizes_reconstruction,
    ``DSP.LinkwitzRileySplitter.computeCoefficients_realizes_band,
    ``DSP.LinkwitzRileySplitter.makeSnapshot_reconstruction_flat,
    ``DSP.LinkwitzRileySplitter.computeCoefficients_preserves_history,
    ``DSP.LinkwitzRileySplitter.computeCoefficients_idempotent,
    ``DSP.LinkwitzRileySplitter.natural,
    ``DSP.LinkwitzRileySplitter.realizes_band_channels,
    ``DSP.LinkwitzRileySplitter.computeCoefficients_channel,
    ``DSP.LinkwitzRileySplitter.makeSnapshot_channel,
    ``DSP.TPTSVF.prepareCoefficients_state,
    ``DSP.TPTSVF.prepareCoefficients_snapshot,
    ``DSP.TPTSVF.prepareCoefficients_channel,
    ``DSP.TPTSVF.prepareCoefficients_fromSnapshot,
    ``DSP.TPTSVF.prepareFromSnapshot_snapshot,
    ``DSP.TPTSVF.prepareFromSnapshot_preserves_history,
    ``DSP.TPTSVF.prepareFromSnapshot_idempotent,
    ``DSP.TPTSVF.prepareFromSnapshot_channel,
    ``DSP.TPTSVF.prepareFromSnapshot_tuned,
    ``DSP.MorphingTPTSVF.prepareCoefficients_snapshot,
    ``DSP.OnePoleZOHLowPass.computeCoefficients_preserves_history,
    ``DSP.OnePoleZOHLowPass.computeCoefficients_idempotent,
    ``DSP.OnePoleZOHLowPass.computeCoefficients_channel,
    ``DSP.OnePoleZOHLowPass.computeCoefficients_stable,
    ``DSP.OnePoleTPTLowPass.computeCoefficients_preserves_history,
    ``DSP.OnePoleTPTLowPass.computeCoefficients_idempotent,
    ``DSP.OnePoleTPTLowPass.computeCoefficients_channel,
    ``DSP.OnePoleTPTLowPass.computeCoefficients_stable,
    ``DSP.OnePoleTPTHighPass.computeCoefficients_preserves_history,
    ``DSP.OnePoleTPTHighPass.computeCoefficients_idempotent,
    ``DSP.OnePoleTPTHighPass.computeCoefficients_channel,
    ``DSP.OnePoleTPTHighPass.computeCoefficients_stable,
    ``DSP.TPTBaseWidth.computeCoefficients_preserves_history,
    ``DSP.TPTBaseWidth.computeCoefficients_idempotent,
    ``DSP.TPTBaseWidth.computeCoefficients_channel,
    ``DSP.TPTBaseWidth.computeCoefficients_stable,
    ``DSP.TPTSVF.computeCoefficients_preserves_history,
    ``DSP.TPTSVF.computeCoefficients_idempotent,
    ``DSP.TPTSVF.computeCoefficients_channel,
    ``DSP.TPTSVF.computeCoefficients_stable,
    ``DSP.MorphingTPTSVF.computeCoefficients_preserves_history,
    ``DSP.MorphingTPTSVF.computeCoefficients_idempotent,
    ``DSP.MorphingTPTSVF.computeCoefficients_channel,
    ``DSP.MorphingTPTSVF.computeCoefficients_stable,
    ``DSP.TPTSVF4Pole.computeCoefficients_preserves_history,
    ``DSP.TPTSVF4Pole.computeCoefficients_idempotent,
    ``DSP.TPTSVF4Pole.computeCoefficients_channel,
    ``DSP.TPTSVF4Pole.computeCoefficients_stable,
    ``DSP.TPTLadder.computeCoefficients_preserves_history,
    ``DSP.TPTLadder.computeCoefficients_idempotent,
    ``DSP.TPTLadder.computeCoefficients_channel,
    ``DSP.TPTLadder.computeCoefficients_stable,
    ``DSP.OnePoleTPTLowPass.cutoff_half_power,
    ``DSP.OnePoleTPTHighPass.cutoff_half_power,
    ``DSP.TPTSVF.cutoff_gains,
    ``DSP.TPTBaseWidth.cutoff_edges,
    ``DSP.MorphingTPTSVF.cutoff_gain,
    ``DSP.TPTSVF4Pole.equal_cutoff_gains,
    ``DSP.TPTLadder.cutoff_gain,
    ``DSP.Tuning.ladder_peak_exists,
    ``DSP.Tuning.ladder_peak,
    ``DSP.Tuning.ladder_peak_unique,
    ``DSP.Tuning.svf_low_peak,
    ``DSP.Tuning.svf_band_peak,
    ``DSP.Tuning.svf_high_peak,
    ``DSP.TPTSVF.digital_normalized,
    ``DSP.TPTLadder.digital_normalized,
    ``DSP.TPTLadder.computeCoefficients_ready,
    ``DSP.Response.halfAngle_coordinates,
    ``DSP.Response.cascade,
    ``DSP.Response.mix,
    ``DSP.Response.frequency_eq_delay,
    ``DSP.OnePoleTPTLowPass.Snapshot.magnitudeSquared_eq_normSq,
    ``DSP.OnePoleTPTLowPass.magnitudeSquared_channels_prepared,
    ``DSP.OnePoleTPTLowPass.realizes_snapshot,
    ``DSP.OnePoleTPTHighPass.Snapshot.magnitudeSquared_eq_normSq,
    ``DSP.OnePoleTPTHighPass.magnitudeSquared_channels_prepared,
    ``DSP.OnePoleTPTHighPass.realizes_snapshot,
    ``DSP.TPTBaseWidth.Snapshot.magnitudeSquared_eq_normSq,
    ``DSP.TPTBaseWidth.magnitudeSquared_channels_prepared,
    ``DSP.TPTBaseWidth.realizes_snapshot,
    ``DSP.TPTSVF.Snapshot.lowPassMagnitudeSquared_eq_normSq,
    ``DSP.TPTSVF.lowPassMagnitudeSquared_channels_prepared,
    ``DSP.TPTSVF.realizes_lowPass_snapshot,
    ``DSP.TPTSVF.Snapshot.bandPassMagnitudeSquared_eq_normSq,
    ``DSP.TPTSVF.bandPassMagnitudeSquared_channels_prepared,
    ``DSP.TPTSVF.realizes_bandPass_snapshot,
    ``DSP.TPTSVF.Snapshot.highPassMagnitudeSquared_eq_normSq,
    ``DSP.TPTSVF.highPassMagnitudeSquared_channels_prepared,
    ``DSP.TPTSVF.realizes_highPass_snapshot,
    ``DSP.TPTSVF.Snapshot.notchMagnitudeSquared_eq_normSq,
    ``DSP.TPTSVF.notchMagnitudeSquared_channels_prepared,
    ``DSP.TPTSVF.realizes_notch_snapshot,
    ``DSP.MorphingTPTSVF.Snapshot.magnitudeSquared_eq_normSq,
    ``DSP.MorphingTPTSVF.magnitudeSquared_channels_prepared,
    ``DSP.MorphingTPTSVF.realizes_snapshot,
    ``DSP.TPTSVF4Pole.Snapshot.lowPassMagnitudeSquared_eq_normSq,
    ``DSP.TPTSVF4Pole.lowPassMagnitudeSquared_channels_prepared,
    ``DSP.TPTSVF4Pole.realizes_lowPass_snapshot,
    ``DSP.TPTSVF4Pole.Snapshot.bandPassMagnitudeSquared_eq_normSq,
    ``DSP.TPTSVF4Pole.bandPassMagnitudeSquared_channels_prepared,
    ``DSP.TPTSVF4Pole.realizes_bandPass_snapshot,
    ``DSP.TPTSVF4Pole.Snapshot.highPassMagnitudeSquared_eq_normSq,
    ``DSP.TPTSVF4Pole.highPassMagnitudeSquared_channels_prepared,
    ``DSP.TPTSVF4Pole.realizes_highPass_snapshot,
    ``DSP.TPTLadder.Snapshot.magnitudeSquared_eq_normSq,
    ``DSP.TPTLadder.magnitudeSquared_channels_prepared,
    ``DSP.TPTLadder.realizes_snapshot,
    ``DSP.fma_eq,
    ``DSP.ResponseFrequency.map_broadcast,
    ``DSP.ResponseFrequency.ofCyclesPerSample_represents,
    ``DSP.ResponseFrequency.ofCyclesPerSample_delay,
    ``DSP.ResponseFrequency.ofCyclesPerSample_halfAngle,
    ``DSP.StateSpace.dot_eq_dotProduct,
    ``DSP.exactAtSamples_iff,
    ``DSP.DigitalFilter.runState_succ,
    ``DSP.OnePoleZOHLowPass.process_alpha,
    ``DSP.OnePoleZOHLowPass.process_y,
    ``DSP.OnePoleZOHLowPass.step_alpha,
    ``DSP.OnePoleZOHLowPass.step_y,
    ``DSP.OnePoleZOHLowPass.step_matches_interval,
    ``DSP.OnePoleZOHLowPass.states_digitalRun,
    ``DSP.OnePoleZOHLowPass.realizes,
    ``DSP.OnePoleZOHLowPass.transfer_series,
    ``DSP.OnePoleZOHLowPass.denominator_normSq,
    ``DSP.OnePoleZOHLowPass.magnitude_denominator_pos,
    ``DSP.OnePoleZOHLowPass.Snapshot.magnitudeSquared_eq_normSq,
    ``DSP.OnePoleZOHLowPass.Snapshot.magnitudeSquared_eq_normSq_of_prepared,
    ``DSP.OnePoleZOHLowPass.Snapshot.magnitude_eq_norm,
    ``DSP.OnePoleZOHLowPass.magnitudeSquared_channel,
    ``DSP.OnePoleZOHLowPass.magnitudeSquared_channels,
    ``DSP.OnePoleZOHLowPass.magnitudeSquared_channels_prepared,
    ``DSP.OnePoleZOHLowPass.natural,
    ``DSP.OnePoleZOHLowPass.states_channel,
    ``DSP.OnePoleZOHLowPass.realizes_channels,
    ``DSP.OnePoleZOHLowPass.step_matches_interval_channels,
    ``DSP.OnePoleZOHLowPass.analog_matches_digital_channels,
    ``DSP.OnePoleZOHLowPass.coefficient_bounds,
    ``DSP.OnePoleZOHLowPass.onePole_implements_interval,
    ``DSP.OnePoleZOHLowPass.onePole_step_at,
    ``DSP.OnePoleZOHLowPass.analog_matches_digital,
    ``DSP.OnePoleZOHLowPass.implements,
    ``DSP.OnePoleTPTLowPass.exported_real_step,
    ``DSP.OnePoleTPTLowPass.run_eq,
    ``DSP.OnePoleTPTLowPass.trapezoidal,
    ``DSP.OnePoleTPTLowPass.discrete_transfer,
    ``DSP.OnePoleTPTLowPass.prototype_transfer,
    ``DSP.OnePoleTPTLowPass.bilinear_transfer,
    ``DSP.OnePoleTPTLowPass.bilinear_modes,
    ``DSP.OnePoleTPTLowPass.iir_equivalent,
    ``DSP.OnePoleTPTLowPass.realizes,
    ``DSP.Step.states_map,
    ``DSP.Step.states_invariant,
    ``DSP.Bilinear.bil_ne_zero,
    ``DSP.Bilinear.sigma_mul,
    ``DSP.Bilinear.integrator,
    ``DSP.Bilinear.Realizes.project,
    ``DSP.Bilinear.driven,
    ``DSP.Bilinear.Realizes.cascade,
    ``DSP.Bilinear.Realizes.add,
    ``DSP.Bilinear.Realizes.sub,
    ``DSP.Bilinear.Realizes.mul,
    ``DSP.Bilinear.Realizes.complement,
    ``DSP.Bilinear.Realizes.congr_of_invariant,
    ``DSP.OnePoleTPTHighPass.realizes,
    ``DSP.TPTBaseWidth.realizes,
    ``DSP.TPTSVF.streams,
    ``DSP.TPTSVF.realizes_lowPass,
    ``DSP.TPTSVF.realizes_bandPass,
    ``DSP.TPTSVF.realizes_highPass,
    ``DSP.TPTSVF.realizes_notch,
    ``DSP.MorphingTPTSVF.realizes,
    ``DSP.MorphingTPTSVF.realizes_blend,
    ``DSP.MorphingTPTSVF.blendWeights_power,
    ``DSP.MorphingTPTSVF.numerator_endpoints,
    ``DSP.TPTSVF4Pole.realizes_highPass,
    ``DSP.TPTSVF4Pole.realizes_lowPass,
    ``DSP.TPTSVF4Pole.realizes_bandPass,
    ``DSP.TPTLadder.loop_solved,
    ``DSP.TPTLadder.realizes,
    ``DSP.TPTLadder.realizes_equal,
    ``DSP.Channels.realizes,
    ``DSP.OnePoleTPTLowPass.realizes_channels,
    ``DSP.OnePoleTPTHighPass.realizes_channels,
    ``DSP.TPTBaseWidth.realizes_channels,
    ``DSP.TPTSVF.realizes_lowPass_channels,
    ``DSP.TPTSVF.realizes_bandPass_channels,
    ``DSP.TPTSVF.realizes_highPass_channels,
    ``DSP.TPTSVF.realizes_notch_channels,
    ``DSP.MorphingTPTSVF.realizes_channels,
    ``DSP.MorphingTPTSVF.realizes_blend_channels,
    ``DSP.TPTSVF4Pole.realizes_highPass_channels,
    ``DSP.TPTSVF4Pole.realizes_lowPass_channels,
    ``DSP.TPTSVF4Pole.realizes_bandPass_channels,
    ``SmartGridOne.PartialMachine.makeSpec_on_capture,
    ``SmartGridOne.PartialMachine.run1_plays_capture,
    ``SmartGridOne.PartialMachine.run4_plays_capture,
    ``SmartGridOne.PartialMachine.capture_ready,
    ``SmartGridOne.PartialMachine.hop1_updates_stream,
    ``SmartGridOne.PartialMachine.hop4_updates_stream,
    ``DSP.TPTLadder.realizes_channels,
    ``DSP.TPTLadder.realizes_equal_channels,
    ``DSP.Processor.runState_unique,
    ``DSP.Processor.run_simulation,
    ``DSP.Processor.run_simulationBetween,
    ``DSP.Analysis.Fourier.norm_windowSpectrum_sub_le,
    ``DSP.Analysis.Fourier.windowSpectrum_run_simulationBetween,
    ``DSP.StateSpace.snapshot_values,
    ``DSP.StateSpace.digitalRealization_unique,
    ``DSP.LinearFlow.held_interval,
    ``DSP.StateSpace.heldRealization_unique,
    ``DSP.StateSpace.zoh_sampledState,
    ``DSP.StateSpace.analog_hasTransfer,
    ``DSP.StateSpace.digital_hasTransfer,
    ``DSP.StateSpace.transfer_eq_rationalEvaluation,
    ``DSP.RationalCoefficients.stateSolution_iff_jet,
    ``DSP.RationalCoefficients.jet_to_stateSolution,
    ``DSP.RationalCoefficients.ode_hasTransfer,
    ``DSP.IIR.iir_run_iff_recurrence,
    ``DSP.IIR.realize_series,
    ``DSP.StateSpace.run_seriesEquation,
    ``DSP.StateSpace.toIIR_correct,
    ``DSP.StateSpace.zoh_iir_sampledOutput,
    ``DSP.StateSpace.zoh_iir_endpointOutput,
    ``DSP.OnePoleZOHLowPass.analog_transfer,
    ``DSP.OnePoleZOHLowPass.lowpass_iir_equivalent,
    ``DSP.OnePoleZOHLowPass.exported_real_step,
    ``DSP.OnePoleZOHLowPass.exported_zoh_step,
    ``DSP.OnePoleZOHLowPass.analog_iir_endpoint]
  for name in required do
    unless (env.find? name).any (fun c => c matches .thmInfo _) do
      throwError "missing DSP theorem: {name}"
  let allowed := #[``propext, ``Classical.choice, ``Quot.sound]
  let mut theorems := 0
  for (name, info) in env.constants.toList do
    if name.toString.startsWith "DSP." || name.toString.startsWith "Nonagon." || name.toString.startsWith "SmartGridOne." then
      if info matches .thmInfo _ then theorems := theorems + 1
      if info matches .axiomInfo _ then throwError "DSP or Nonagon model introduces an axiom: {name}"
      for dependency in (← collectAxioms name) do
        unless allowed.contains dependency do
          throwError "unapproved axiom {dependency} in {name}"
  logInfo m!"DSP and Nonagon proof audit: {theorems} theorems; only standard Lean axioms."
