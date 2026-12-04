import DSP.Codegen.Cpp
import DSP.Filters.SquiggleBoyQuadReverb.Runtime
import DSP.Resynthesis.Runtime
import DSP.Resynthesis.PVDRStorage
import DSP.Resynthesis.SpectrumStorage
import DSP.Resynthesis.FrameRuntime
import DSP.SpectralModel.Streaming
import DSP.SpectralModel.DeepVocoder
import DSP.OverlapAdd
import DSP.Filters.DelayKernels.Runtime
import DSP.Filters.TunedDecayComb.Runtime
import DSP.PhysicalModeling
import DSP.SourceMixer
import DSP.VoiceShape
import DSP.Filters.SchroederAllPass.Storage
import DSP.Filters.OnePoleZOHLowPass
import DSP.Filters.OnePoleZOHLowPass.Response
import DSP.Filters.OnePoleTPTLowPass
import DSP.Filters.OnePoleTPTHighPass
import DSP.Filters.ButterworthDownsampler
import DSP.Filters.TPTBaseWidth
import DSP.Filters.TPTSVF
import DSP.Filters.MorphingTPTSVF
import DSP.Filters.TPTSVF4Pole
import DSP.Filters.TPTLadder
import DSP.Filters.Coupled
import DSP.Filters.Responses
import DSP.Filters.LinkwitzRileySplitter
import DSP.Filters.Capture
import DSP.Filters.NaiveReuppingLadder.Runtime
import DSP.Filters.MultibandSaturator.Runtime
import DSP.Filters.Runtime
import DSP.Filters.StateResponse
import DSP.LissajousLFO
import DSP.SmoothRandomLFO
import DSP.WanderingRandomLFO
import DSP.GangedRandomLFO
import DSP.AHD
import DSP.SampleRateReducer
import DSP.WhiteNoise
import DSP.TapeHead
import DSP.GrainManager
import DSP.QuadDelay
import DSP.PolyXFader
import DSP.AdaptiveWaveTable.Build
import DSP.VectorPhaseShaper.Processor
import DSP.DualWaveShapingVCO
import DSP.SubOscillator
import DSP.AHD.Playback
import Nonagon.Runtime

set_option dsp.codegen.requireDirectTabulation true

#generate_cpp_state_generic DSP.AdaptiveWaveTable.read as MorphingWaveTableRead to "build/lean/generated/MorphingWaveTableRead.hpp"
#generate_cpp_state_generic DSP.AdaptiveWaveTable.buildNext as AdaptiveWaveTableBuildLevel to "build/lean/generated/AdaptiveWaveTableBuildLevel.hpp"
#generate_cpp_state_generic DSP.VectorPhaseShaper.step as VectorPhaseShaperStep to "build/lean/generated/VectorPhaseShaperStep.hpp"
#generate_cpp_state_generic DSP.BitRateReducer.setAmountCertified owning with_contract as BitRateReducerSetAmount to "build/lean/generated/BitRateReducerSetAmount.hpp"
#generate_cpp_state_generic DSP.BitRateReducer.process as BitRateReducerProcess to "build/lean/generated/BitRateReducerProcess.hpp"

#generate_cpp_preparation_generic DSP.VectorPhaseShaper.warp as VectorPhaseWarp
  to "build/lean/generated/VectorPhaseWarp.hpp"
#generate_cpp_preparation_generic DSP.VectorPhaseShaper.readPhase as VectorPhaseReadPhase
  to "build/lean/generated/VectorPhaseReadPhase.hpp"
#generate_cpp_preparation_generic DSP.VectorPhaseShaper.prepareDutyScale as VectorPhaseDutyScale
  to "build/lean/generated/VectorPhaseDutyScale.hpp"
#generate_cpp_state_generic DSP.VectorPhaseShaper.setControls as VectorPhaseControls
  to "build/lean/generated/VectorPhaseControls.hpp"
#generate_cpp_state_generic DSP.VectorPhaseShaper.advance as VectorPhaseClock
  to "build/lean/generated/VectorPhaseClock.hpp"

#generate_cpp_state_generic DSP.SubOscillator.oscillate as SubOscillatorClock
  to "build/lean/generated/SubOscillatorClock.hpp"
#generate_cpp_state_generic DSP.SubOscillator.process owning with_contract as SubOscillatorVoice
  to "build/lean/generated/SubOscillatorVoice.hpp"
#generate_cpp_state DSP.Wavefolder.prepareFundamentals owning as WavefolderFundamentals
  to "build/lean/generated/WavefolderFundamentals.hpp"
#generate_cpp_state_generic DSP.Wavefolder.processTable owning with_contract as WavefolderProcess
  to "build/lean/generated/WavefolderProcess.hpp"
#generate_cpp_state_generic DSP.Wavefolder.setDCAlpha owning as WavefolderDCAlpha
  to "build/lean/generated/WavefolderDCAlpha.hpp"

#generate_cpp_record DSP.AHD.Memory as AHDMemory to "build/lean/generated/AHDMemory.hpp"
#generate_cpp_state DSP.AHD.processFloat as AHDProcess to "build/lean/generated/AHDProcess.hpp"

#generate_cpp_state_generic DSP.SampleRateReducer.processConfigured owning
  as SampleRateReducerCoreGeneric to "build/lean/generated/SampleRateReducerCoreGeneric.hpp"
#generate_cpp_state_generic DSP.VoiceShape.ladder owning with_contract as VoiceShapeLadder to "build/lean/generated/VoiceShapeLadder.hpp"
#generate_cpp_state_generic DSP.VoiceShape.svf owning with_contract as VoiceShapeSVF to "build/lean/generated/VoiceShapeSVF.hpp"
#generate_cpp_state_generic DSP.VoiceShape.tuneLadder owning with_contract as VoiceShapeLadderTuning to "build/lean/generated/VoiceShapeLadderTuning.hpp"
#generate_cpp_state_generic DSP.VoiceShape.tuneSVF owning with_contract as VoiceShapeSVFTuning to "build/lean/generated/VoiceShapeSVFTuning.hpp"
#generate_cpp_state_generic DSP.VoiceShape.ladderSnapshot owning as VoiceShapeLadderSnapshot to "build/lean/generated/VoiceShapeLadderSnapshot.hpp"
#generate_cpp_state_generic DSP.VoiceShape.svfSnapshot owning as VoiceShapeSVFSnapshot to "build/lean/generated/VoiceShapeSVFSnapshot.hpp"
#generate_cpp_state_generic DSP.SourceMixer.capture as SourceMixerSnapshot to "build/lean/generated/SourceMixerSnapshot.hpp"

#generate_cpp_state_generic DSP.WhiteNoise.generate owning
  as WhiteNoiseGenerate to "build/lean/generated/WhiteNoiseGenerate.hpp"
#generate_cpp_state_generic DSP.WhiteNoise.reseed
  as WhiteNoiseInitialize to "build/lean/generated/WhiteNoiseInitialize.hpp"
#generate_cpp_state_generic DSP.WhiteNoise.next
  as WhiteNoiseNext to "build/lean/generated/WhiteNoiseNext.hpp"
#generate_cpp_state_generic DSP.WhiteNoise.uniform
  as WhiteNoiseUniform to "build/lean/generated/WhiteNoiseUniform.hpp"

#generate_cpp_bounded DSP.TapeHead.run as ReadTapeHead to "build/lean/generated/ReadTapeHead.hpp"

#generate_cpp_function DSP.PolyXFader.shapeRamp as PolyXFaderMorph method Evaluate to "build/lean/generated/PolyXFaderMorph.hpp"
#generate_cpp_function DSP.PolyXFader.shapeSingle with_contract as PolyXFaderWaveform method Evaluate to "build/lean/generated/PolyXFaderWaveform.hpp"
#generate_cpp_state_generic DSP.PolyXFader.process owning with_contract as PolyXFaderCore to "build/lean/generated/PolyXFaderCore.hpp"

#generate_cpp_function_generic DSP.LissajousLFO.evaluate as LissajousFigureGeneric method Evaluate returning_record
  to "build/lean/generated/LissajousFigureGeneric.hpp"
#generate_cpp_state_generic DSP.LissajousLFO.pan owning as VoicePan to "build/lean/generated/VoicePan.hpp"
#generate_cpp_state_generic DSP.LissajousLFO.capturePan as VoicePanSnapshot to "build/lean/generated/VoicePanSnapshot.hpp"
#generate_cpp_state DSP.LissajousLFO.advance64 as LissajousClock to "build/lean/generated/LissajousClock.hpp"

set_option maxHeartbeats 1000000 in
#generate_cpp_view_callable Nonagon.Runtime.selectPitch as SelectNonagonPitch to "build/lean/generated/SelectNonagonPitch.hpp"
set_option maxHeartbeats 5000000 in
#generate_cpp_state Nonagon.Runtime.process as NonagonProcess to "build/lean/generated/NonagonProcess.hpp"
#generate_cpp_view Nonagon.Runtime.init as NonagonInit to "build/lean/generated/NonagonInit.hpp"
#generate_cpp_state DSP.AHD.Playback.travelFloat as AHDHistoryTravel to "build/lean/generated/AHDHistoryTravel.hpp"
set_option maxHeartbeats 5000000 in
#generate_cpp_state DSP.AHD.Playback.processEventsFloat outlined as AHDHistoryEvents to "build/lean/generated/AHDHistoryEvents.hpp"
set_option maxHeartbeats 5000000 in
#generate_cpp_state DSP.AHD.Playback.processFloat borrow_input owning as AHDHistoryPlayback to "build/lean/generated/AHDHistoryPlayback.hpp"
#generate_cpp_view_callable Nonagon.Runtime.readNote as NonagonNote to "build/lean/generated/NonagonNote.hpp"
set_option maxHeartbeats 5000000 in
#generate_cpp_view_callable Nonagon.Runtime.readIndicators as NonagonIndicators to "build/lean/generated/NonagonIndicators.hpp"
set_option maxHeartbeats 5000000 in
#generate_cpp_view Nonagon.Runtime.window as NonagonMelodyWindow to "build/lean/generated/NonagonMelodyWindow.hpp"
set_option maxHeartbeats 5000000 in
#generate_cpp_view_callable Nonagon.Runtime.voiceAt as NonagonVoicePoint to "build/lean/generated/NonagonVoicePoint.hpp"

#generate_cpp_state Nonagon.Runtime.rankedPitches borrow_input owning as NonagonRankedPitches to "build/lean/generated/NonagonRankedPitches.hpp"

#generate_cpp_preparation_generic DSP.SmoothRandomLFO.prepare as SmoothRandomLFOPrepareGeneric to "build/lean/generated/SmoothRandomLFOPrepareGeneric.hpp"
#generate_cpp_function_generic DSP.SmoothRandomLFO.evaluate as SmoothRandomLFOCubicGeneric method Evaluate to "build/lean/generated/SmoothRandomLFOCubicGeneric.hpp"

#generate_cpp_record DSP.WanderingRandomLFO.Stream as WanderingRandomLFOState to "build/lean/generated/WanderingRandomLFOState.hpp"
#generate_cpp_record DSP.WanderingRandomLFO.FramedStream as WanderingRandomLFOFramedState to "build/lean/generated/WanderingRandomLFOFramedState.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.initialize32 as WanderingRandomLFOInit32 to "build/lean/generated/WanderingRandomLFOInit32.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.initialize64 as WanderingRandomLFOInit64 to "build/lean/generated/WanderingRandomLFOInit64.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.refresh32 outlined as WanderingRandomLFORefresh32 to "build/lean/generated/WanderingRandomLFORefresh32.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.refresh64 outlined as WanderingRandomLFORefresh64 to "build/lean/generated/WanderingRandomLFORefresh64.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.wrap32 outlined as WanderingRandomLFOWrap32 to "build/lean/generated/WanderingRandomLFOWrap32.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.wrap64 outlined as WanderingRandomLFOWrap64 to "build/lean/generated/WanderingRandomLFOWrap64.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.process32 as WanderingRandomLFO32 to "build/lean/generated/WanderingRandomLFO32.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.process64 as WanderingRandomLFO64 to "build/lean/generated/WanderingRandomLFO64.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.wrapFramed32 outlined as WanderingRandomLFOWrapFramed32 to "build/lean/generated/WanderingRandomLFOWrapFramed32.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.wrapFramed64 outlined as WanderingRandomLFOWrapFramed64 to "build/lean/generated/WanderingRandomLFOWrapFramed64.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.renewFrame32 outlined as WanderingRandomLFORenewFrame32 to "build/lean/generated/WanderingRandomLFORenewFrame32.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.renewFrame64 outlined as WanderingRandomLFORenewFrame64 to "build/lean/generated/WanderingRandomLFORenewFrame64.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.initializeFramed32 as WanderingRandomLFOFramedInit32 to "build/lean/generated/WanderingRandomLFOFramedInit32.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.initializeFramed64 as WanderingRandomLFOFramedInit64 to "build/lean/generated/WanderingRandomLFOFramedInit64.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.processFramed32 as WanderingRandomLFOFramed32 to "build/lean/generated/WanderingRandomLFOFramed32.hpp"
#generate_cpp_state DSP.WanderingRandomLFO.processFramed64 as WanderingRandomLFOFramed64 to "build/lean/generated/WanderingRandomLFOFramed64.hpp"

#generate_cpp_state DSP.GangedRandomLFO.prepareRound owning as GangedRandomLFORound to "build/lean/generated/GangedRandomLFORound.hpp"
#generate_cpp_state DSP.GangedRandomLFO.measureRound as GangedRandomLFORoundBounds to "build/lean/generated/GangedRandomLFORoundBounds.hpp"
#generate_cpp_state_generic DSP.GangedRandomLFO.tick owning as GangedRandomLFOPlayback to "build/lean/generated/GangedRandomLFOPlayback.hpp"
#generate_cpp_state_generic DSP.GangedRandomLFO.install as GangedRandomLFOInstall to "build/lean/generated/GangedRandomLFOInstall.hpp"
#generate_cpp_state_generic DSP.GangedRandomLFO.process as GangedRandomLFOProcess to "build/lean/generated/GangedRandomLFOProcess.hpp"
#generate_cpp_state_generic DSP.DualWaveShapingVCO.process with_contract as DualWaveShapingVCOStep to "build/lean/generated/DualWaveShapingVCOStep.hpp"
#generate_cpp_view_callable DSP.GangedRandomLFO.forecastFloat as GangedRandomLFOForecast to "build/lean/generated/GangedRandomLFOForecast.hpp"
#generate_cpp_view_callable DSP.GangedRandomLFO.evaluateHistoryFloat as GangedRandomLFOHistorySample to "build/lean/generated/GangedRandomLFOHistorySample.hpp"

#generate_cpp_state_generic DSP.SquiggleBoyQuadReverb.Runtime.processFramed32 owning as SquiggleBoyQuadReverbFramed to "build/lean/generated/SquiggleBoyQuadReverbFramed.hpp"
#generate_cpp_state_generic DSP.SquiggleBoyQuadReverb.Runtime.processFramed64 owning as SquiggleBoyQuadReverbFramed64 to "build/lean/generated/SquiggleBoyQuadReverbFramed64.hpp"
#generate_cpp_state_generic DSP.SquiggleBoyQuadReverb.Runtime.processSample32 owning as SquiggleBoyQuadReverbEverySample to "build/lean/generated/SquiggleBoyQuadReverbEverySample.hpp"
#generate_cpp_state_generic DSP.SquiggleBoyQuadReverb.Runtime.processSample64 owning as SquiggleBoyQuadReverbEverySample64 to "build/lean/generated/SquiggleBoyQuadReverbEverySample64.hpp"
#generate_cpp_state_generic DSP.SquiggleBoyQuadReverb.Runtime.initializeFramed32 as SquiggleBoyQuadReverbInitFramed to "build/lean/generated/SquiggleBoyQuadReverbInitFramed.hpp"
#generate_cpp_state_generic DSP.SquiggleBoyQuadReverb.Runtime.initializeFramed64 as SquiggleBoyQuadReverbInitFramed64 to "build/lean/generated/SquiggleBoyQuadReverbInitFramed64.hpp"
#generate_cpp_state_generic DSP.SquiggleBoyQuadReverb.Runtime.initializeSample32 as SquiggleBoyQuadReverbInitEverySample to "build/lean/generated/SquiggleBoyQuadReverbInitEverySample.hpp"
#generate_cpp_state_generic DSP.SquiggleBoyQuadReverb.Runtime.initializeSample64 as SquiggleBoyQuadReverbInitEverySample64 to "build/lean/generated/SquiggleBoyQuadReverbInitEverySample64.hpp"
#generate_cpp_state_generic DSP.SquiggleBoyQuadReverb.Runtime.tuneFramedCertified with_contract as SquiggleBoyQuadReverbTuning to "build/lean/generated/SquiggleBoyQuadReverbTuning.hpp"
#generate_cpp_state_generic DSP.SquiggleBoyQuadReverb.Runtime.snapshotFramed owning
  as QuadReverbDampingSnapshot to "build/lean/generated/QuadReverbDampingSnapshot.hpp"
set_option maxHeartbeats 12000000 in
#generate_cpp_state DSP.Resynthesis.FrameRuntime.run32 borrow_input as ResynthesisFrame32 to "build/lean/generated/ResynthesisFrame32.hpp"
set_option maxHeartbeats 12000000 in
#generate_cpp_state DSP.Resynthesis.FrameRuntime.run64 borrow_input as ResynthesisFrame64 to "build/lean/generated/ResynthesisFrame64.hpp"
#generate_cpp_state DSP.Resynthesis.FrameRuntime.renderCaptured borrow_input as ResynthesisCapturedGrain to "build/lean/generated/ResynthesisCapturedGrain.hpp"
#generate_cpp_state_generic DSP.GrainManager.play4 as GrainPlayback4 to "build/lean/generated/GrainPlayback4.hpp"
#generate_cpp_state_generic DSP.GrainManager.play1 as GrainPlayback1 to "build/lean/generated/GrainPlayback1.hpp"
#generate_cpp_state_generic DSP.GrainManager.playPhase4 as GrainPhasePlayback4 to "build/lean/generated/GrainPhasePlayback4.hpp"
#generate_cpp_state_generic DSP.GrainManager.playPhase1 as GrainPhasePlayback1 to "build/lean/generated/GrainPhasePlayback1.hpp"
#generate_cpp_view DSP.GrainManager.plan as GrainPlan to "build/lean/generated/GrainPlan.hpp"
#generate_cpp_state_generic DSP.GrainManager.captureLive with_contract as LiveGrainCapture to "build/lean/generated/LiveGrainCapture.hpp"
#generate_cpp_state_generic DSP.GrainManager.write as LiveGrainWrite to "build/lean/generated/LiveGrainWrite.hpp"
#generate_cpp_view DSP.GrainManager.oldest as LiveGrainOldest to "build/lean/generated/LiveGrainOldest.hpp"
#generate_cpp_state_generic DSP.QuadDelay.step4 with_contract as QuadDelayStep4 to "build/lean/generated/QuadDelayStep4.hpp"
#generate_cpp_state_generic DSP.QuadDelay.step1 with_contract as QuadDelayStep1 to "build/lean/generated/QuadDelayStep1.hpp"
#generate_cpp_state_generic DSP.QuadDelay.dampingSnapshot owning
  as QuadDelayDampingSnapshot to "build/lean/generated/QuadDelayDampingSnapshot.hpp"
#generate_cpp_view DSP.QuadDelay.rotationSmoothing as QuadDelayRotationSmoothing to "build/lean/generated/QuadDelayRotationSmoothing.hpp"
#generate_cpp_state_generic DSP.QuadDelay.mapKnobs owning as QuadDelayControls to "build/lean/generated/QuadDelayControls.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.readPlain as OverlapAddRead to "build/lean/generated/OverlapAddRead.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.writePlain as OverlapAddWrite to "build/lean/generated/OverlapAddWrite.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.clearPlain as OverlapAddClear to "build/lean/generated/OverlapAddClear.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.readDelayed as OverlapAddReadPhase to "build/lean/generated/OverlapAddReadPhase.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.writeDelayed as OverlapAddWriteDelayed to "build/lean/generated/OverlapAddWriteDelayed.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.clearDelayed as OverlapAddClearDelayed to "build/lean/generated/OverlapAddClearDelayed.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.readPlainSmall as OverlapAddReadSmall to "build/lean/generated/OverlapAddReadSmall.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.writePlainSmall as OverlapAddWriteSmall to "build/lean/generated/OverlapAddWriteSmall.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.clearPlainSmall as OverlapAddClearSmall to "build/lean/generated/OverlapAddClearSmall.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.readDelayedSmall as OverlapAddReadPhaseSmall to "build/lean/generated/OverlapAddReadPhaseSmall.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.writeDelayedSmall as OverlapAddWriteDelayedSmall to "build/lean/generated/OverlapAddWriteDelayedSmall.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.clearDelayedSmall as OverlapAddClearDelayedSmall to "build/lean/generated/OverlapAddClearDelayedSmall.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.readPlainHost as OverlapAddReadHost to "build/lean/generated/OverlapAddReadHost.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.writePlainHost as OverlapAddWriteHost to "build/lean/generated/OverlapAddWriteHost.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.clearPlainHost as OverlapAddClearHost to "build/lean/generated/OverlapAddClearHost.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.readDelayedHost as OverlapAddReadPhaseHost to "build/lean/generated/OverlapAddReadPhaseHost.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.writeDelayedHost as OverlapAddWriteDelayedHost to "build/lean/generated/OverlapAddWriteDelayedHost.hpp"
#generate_cpp_state_generic DSP.OverlapAdd.clearDelayedHost as OverlapAddClearDelayedHost to "build/lean/generated/OverlapAddClearDelayedHost.hpp"
#generate_cpp_state DSP.SpectralModel.assign32 owning as SpectralMatcher32 to "build/lean/generated/SpectralMatcher32.hpp"
#generate_cpp_state DSP.SpectralModel.prepareBinLogs owning as SpectralBinLogs32 to "build/lean/generated/SpectralBinLogs32.hpp"
#generate_cpp_state DSP.SpectralModel.analyze owning as SpectralModel32 to "build/lean/generated/SpectralModel32.hpp"
#generate_cpp_state_generic DSP.SpectralModel.render32 as PartialMachineRender32 to "build/lean/generated/PartialMachineRender32.hpp"
#generate_cpp_view DSP.SpectralModel.willAnalyze4 as PartialMachineClock32 to "build/lean/generated/PartialMachineClock32.hpp"
#generate_cpp_view DSP.SpectralModel.willAnalyze1 as PartialMachineClockHost32 to "build/lean/generated/PartialMachineClockHost32.hpp"
#generate_cpp_state DSP.SpectralModel.capture4 as PartialMachineCapture32 to "build/lean/generated/PartialMachineCapture32.hpp"
#generate_cpp_state DSP.SpectralModel.capture1 as PartialMachineCaptureHost32 to "build/lean/generated/PartialMachineCaptureHost32.hpp"
#generate_cpp_state_generic DSP.SpectralModel.frame4 as PartialMachineFrame32 to "build/lean/generated/PartialMachineFrame32.hpp"
#generate_cpp_state_generic DSP.SpectralModel.frame1 as PartialMachineFrameHost32 to "build/lean/generated/PartialMachineFrameHost32.hpp"
#generate_cpp_view DSP.SpectralModel.geometry as PartialMachineGeometry32 to "build/lean/generated/PartialMachineGeometry32.hpp"
#generate_cpp_view DSP.SpectralModel.panView as PartialMachinePan32 to "build/lean/generated/PartialMachinePan32.hpp"
#generate_cpp_state DSP.SpectralModel.DeepVocoder.note owning as DeepVocoderNote32 to "build/lean/generated/DeepVocoderNote32.hpp"
#generate_cpp_view_callable DSP.SpectralModel.DeepVocoder.threshold32 as DeepVocoderThreshold32 to "build/lean/generated/DeepVocoderThreshold32.hpp"
#generate_cpp_state DSP.SpectralModel.DeepVocoder.track borrow_input owning as DeepVocoderTracking32 to "build/lean/generated/DeepVocoderTracking32.hpp"
#generate_cpp_state_generic DSP.SpectralModel.DeepVocoder.analyze4 as DeepVocoderFrame32 to "build/lean/generated/DeepVocoderFrame32.hpp"
#generate_cpp_state_generic DSP.SpectralModel.DeepVocoder.analyze1 as DeepVocoderFrameHost32 to "build/lean/generated/DeepVocoderFrameHost32.hpp"
#generate_cpp_state DSP.SpectralModel.track as SpectralTracking32 to "build/lean/generated/SpectralTracking32.hpp"
#generate_cpp_view DSP.Resynthesis.Runtime.oscillatorControl32 as GrainControl32 to "build/lean/generated/GrainControl32.hpp"
#generate_cpp_view DSP.Resynthesis.Runtime.unisonBase32 as UnisonBase32 to "build/lean/generated/UnisonBase32.hpp"
#generate_cpp_view DSP.Resynthesis.Runtime.unisonBase64 as UnisonBase64 to "build/lean/generated/UnisonBase64.hpp"
#generate_cpp_generic DSP.DelayKernels.Runtime.AllPass.process as SchroederAllPassCoreGeneric to "build/lean/generated/SchroederAllPassCoreGeneric.hpp"
#generate_cpp_generic DSP.DelayKernels.Runtime.Comb.process as TunedDecayCombCoreGeneric to "build/lean/generated/TunedDecayCombCoreGeneric.hpp"
#generate_cpp_preparation_generic DSP.DelayKernels.Runtime.prepareCoefficients as TunedDecayCombTuningGeneric to "build/lean/generated/TunedDecayCombTuningGeneric.hpp"
#generate_cpp_generic DSP.DelayKernels.response as TunedDecayCombResponseGeneric to "build/lean/generated/TunedDecayCombResponseGeneric.hpp"

#generate_cpp_state_generic DSP.TunedDecayComb.Runtime.startRetune outlined
  as TunedDecayCombStartRetune to "build/lean/generated/TunedDecayCombStartRetune.hpp"
#generate_cpp_state_generic DSP.TunedDecayComb.Runtime.acceptFirst outlined
  as TunedDecayCombAcceptFirst to "build/lean/generated/TunedDecayCombAcceptFirst.hpp"
#generate_cpp_state_generic DSP.TunedDecayComb.Runtime.processFrame outlined scalar_inputs
  as TunedDecayCombFrame to "build/lean/generated/TunedDecayCombFrame.hpp"
#generate_cpp_state_generic DSP.TunedDecayComb.Runtime.process owning
  as TunedDecayCombProcess to "build/lean/generated/TunedDecayCombProcess.hpp"
#generate_cpp_state_generic DSP.TunedDecayComb.Runtime.init
  as TunedDecayCombInitialize to "build/lean/generated/TunedDecayCombInitialize.hpp"
#generate_cpp_state_generic DSP.TunedDecayComb.Runtime.setParamsCertified with_contract scalar_inputs
  as TunedDecayCombSetParams to "build/lean/generated/TunedDecayCombSetParams.hpp"
#generate_cpp_state_generic DSP.TunedDecayComb.Runtime.reset
  as TunedDecayCombReset to "build/lean/generated/TunedDecayCombReset.hpp"
#generate_cpp_state_generic DSP.TunedDecayComb.Runtime.snapshot
  as TunedDecayCombSnapshot to "build/lean/generated/TunedDecayCombSnapshot.hpp"
#generate_cpp_state_generic DSP.TunedDecayComb.Runtime.resonance
  as TunedDecayCombResonance to "build/lean/generated/TunedDecayCombResonance.hpp"
#generate_cpp_state_generic DSP.PhysicalModeling.process owning with_contract
  as PhysicalModelingProcess to "build/lean/generated/PhysicalModelingProcess.hpp"
#generate_cpp_state_generic DSP.PhysicalModeling.init
  as PhysicalModelingInitialize to "build/lean/generated/PhysicalModelingInitialize.hpp"
#generate_cpp_state_generic DSP.PhysicalModeling.snapshot owning
  as PhysicalModelingSnapshot to "build/lean/generated/PhysicalModelingSnapshot.hpp"

#generate_cpp_generic DSP.ButterworthDownsampler.process2 resetWith DSP.ButterworthDownsampler.reset2
  as ButterworthDownsampler2Generic to "build/lean/generated/ButterworthDownsampler2Generic.hpp"
#generate_cpp_generic DSP.ButterworthDownsampler.process4 resetWith DSP.ButterworthDownsampler.reset4
  as ButterworthDownsampler4Generic to "build/lean/generated/ButterworthDownsampler4Generic.hpp"
#generate_cpp_generic DSP.ButterworthDownsampler.process8 resetWith DSP.ButterworthDownsampler.reset8
  as ButterworthDownsampler8Generic to "build/lean/generated/ButterworthDownsampler8Generic.hpp"
#generate_cpp_preparation DSP.ButterworthDownsampler.prepare2Float
  as ButterworthDownsampler2Prepare to "build/lean/generated/ButterworthDownsampler2Prepare.hpp"
#generate_cpp_preparation DSP.ButterworthDownsampler.prepare4Float
  as ButterworthDownsampler4Prepare to "build/lean/generated/ButterworthDownsampler4Prepare.hpp"
#generate_cpp_preparation DSP.ButterworthDownsampler.prepare8Float
  as ButterworthDownsampler8Prepare to "build/lean/generated/ButterworthDownsampler8Prepare.hpp"

#generate_cpp_sampled_processor_generic DSP.NaiveReuppingLadder.Runtime.process DSP.NaiveReuppingLadder.Runtime.tuneCertified
  snapshotWith DSP.NaiveReuppingLadder.Runtime.snapshot
  resetWith DSP.NaiveReuppingLadder.Runtime.reset
  as NaiveReuppingLadderCoreGeneric to "build/lean/generated/NaiveReuppingLadderCoreGeneric.hpp"

#generate_cpp_sampled_filter DSP.OnePoleZOHLowPass.stepFloat DSP.OnePoleZOHLowPass.tuneCertifiedFloat
  snapshotWith DSP.OnePoleZOHLowPass.snapshotFloat
  [DSP.OnePoleZOHLowPass.Snapshot.magnitudeSquaredFloat as MagnitudeSquared]
  as OnePoleZOHLowPass to "build/lean/generated/OnePoleZOHLowPass.hpp"

#generate_cpp_sampled_filter DSP.OnePoleTPTLowPass.Runtime.processFloat DSP.OnePoleTPTLowPass.Runtime.tuneCertifiedFloat
  snapshotWith DSP.OnePoleTPTLowPass.Runtime.snapshotFloat
  [DSP.OnePoleTPTLowPass.Runtime.Snapshot.magnitudeSquaredFloat as MagnitudeSquared]
  as OnePoleTPTLowPass to "build/lean/generated/OnePoleTPTLowPass.hpp"

#generate_cpp_sampled_filter DSP.OnePoleTPTHighPass.Runtime.processFloat DSP.OnePoleTPTHighPass.Runtime.tuneCertifiedFloat
  snapshotWith DSP.OnePoleTPTHighPass.Runtime.snapshotFloat
  [DSP.OnePoleTPTHighPass.Runtime.highPassMagnitudeSquaredFloat as MagnitudeSquared]
  as OnePoleTPTHighPass to "build/lean/generated/OnePoleTPTHighPass.hpp"

#generate_cpp_sampled_filter DSP.TPTBaseWidth.Runtime.processFloat DSP.TPTBaseWidth.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTBaseWidth.Runtime.snapshotFloat
  [DSP.TPTBaseWidth.Runtime.Snapshot.magnitudeSquaredFloat as MagnitudeSquared]
  as TPTBaseWidth to "build/lean/generated/TPTBaseWidth.hpp"

#generate_cpp_sampled_filter DSP.TPTSVF.Runtime.processFloat DSP.TPTSVF.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTSVF.Runtime.snapshotFloat
  prepared DSP.TPTSVF.Runtime.tunePreparedCertifiedFloat
  [DSP.TPTSVF.Runtime.Snapshot.lowPassMagnitudeSquaredFloat as LowPassMagnitudeSquared,
    DSP.TPTSVF.Runtime.Snapshot.bandPassMagnitudeSquaredFloat as BandPassMagnitudeSquared,
    DSP.TPTSVF.Runtime.Snapshot.highPassMagnitudeSquaredFloat as HighPassMagnitudeSquared,
    DSP.TPTSVF.Runtime.Snapshot.notchMagnitudeSquaredFloat as NotchMagnitudeSquared,
    DSP.TPTSVF.Runtime.Snapshot.allPassMagnitudeSquaredFloat as AllPassMagnitudeSquared]
  as TPTSVF to "build/lean/generated/TPTSVF.hpp"

#generate_cpp_sampled_filter DSP.MorphingTPTSVF.Runtime.processFloat DSP.MorphingTPTSVF.Runtime.tuneCertifiedFloat
  snapshotWith DSP.MorphingTPTSVF.Runtime.snapshotFloat
  [DSP.MorphingTPTSVF.Runtime.Snapshot.magnitudeSquaredFloat as MagnitudeSquared]
  as MorphingTPTSVF to "build/lean/generated/MorphingTPTSVF.hpp"

#generate_cpp_sampled_filter DSP.TPTSVF4Pole.Runtime.processHighPassFloat DSP.TPTSVF4Pole.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTSVF4Pole.Runtime.snapshotFloat
  [DSP.TPTSVF4Pole.Runtime.Snapshot.highPassMagnitudeSquaredFloat as MagnitudeSquared]
  as TPTSVF4PoleHighPass to "build/lean/generated/TPTSVF4PoleHighPass.hpp"

#generate_cpp_sampled_filter DSP.TPTSVF4Pole.Runtime.processLowPassFloat DSP.TPTSVF4Pole.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTSVF4Pole.Runtime.snapshotFloat
  [DSP.TPTSVF4Pole.Runtime.Snapshot.lowPassMagnitudeSquaredFloat as MagnitudeSquared]
  as TPTSVF4PoleLowPass to "build/lean/generated/TPTSVF4PoleLowPass.hpp"

#generate_cpp_sampled_filter DSP.TPTSVF4Pole.Runtime.processBandPassFloat DSP.TPTSVF4Pole.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTSVF4Pole.Runtime.snapshotFloat
  [DSP.TPTSVF4Pole.Runtime.Snapshot.bandPassMagnitudeSquaredFloat as MagnitudeSquared]
  as TPTSVF4PoleBandPass to "build/lean/generated/TPTSVF4PoleBandPass.hpp"

#generate_cpp_sampled_filter DSP.TPTLadder.Runtime.processFloat DSP.TPTLadder.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTLadder.Runtime.snapshotFloat
  [DSP.TPTLadder.Runtime.Snapshot.magnitudeSquaredFloat as MagnitudeSquared]
  as TPTLadder to "build/lean/generated/TPTLadder.hpp"

#generate_cpp DSP.Coupled.processorFloat as CoupledProcessor to "build/lean/generated/CoupledProcessor.hpp"

#generate_cpp_sampled_filter_generic DSP.OnePoleZOHLowPass.step DSP.OnePoleZOHLowPass.tuneCertified
  snapshotWith DSP.OnePoleZOHLowPass.snapshot
  [DSP.OnePoleZOHLowPass.Snapshot.magnitudeSquared as MagnitudeSquared]
  as OnePoleZOHLowPassGeneric to "build/lean/generated/OnePoleZOHLowPassGeneric.hpp"

#generate_cpp_sampled_filter_generic DSP.OnePoleTPTLowPass.Runtime.process DSP.OnePoleTPTLowPass.Runtime.tuneCertified
  snapshotWith DSP.OnePoleTPTLowPass.Runtime.snapshot
  [DSP.OnePoleTPTLowPass.Runtime.Snapshot.magnitudeSquared as MagnitudeSquared]
  as OnePoleTPTLowPassGeneric to "build/lean/generated/OnePoleTPTLowPassGeneric.hpp"

#generate_cpp_sampled_filter_generic DSP.OnePoleTPTHighPass.Runtime.process DSP.OnePoleTPTHighPass.Runtime.tuneCertified
  snapshotWith DSP.OnePoleTPTHighPass.Runtime.snapshot
  [DSP.OnePoleTPTHighPass.Runtime.highPassMagnitudeSquared as MagnitudeSquared]
  as OnePoleTPTHighPassGeneric to "build/lean/generated/OnePoleTPTHighPassGeneric.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTBaseWidth.Runtime.process DSP.TPTBaseWidth.Runtime.tuneCertified
  snapshotWith DSP.TPTBaseWidth.Runtime.snapshot
  prepareUIWith DSP.TPTBaseWidth.Runtime.Snapshot.prepareResponse evaluateWith DSP.TPTBaseWidth.Runtime.PreparedResponse.magnitudeSquared
  [DSP.TPTBaseWidth.Runtime.Snapshot.magnitudeSquared as MagnitudeSquared]
  as TPTBaseWidthGeneric to "build/lean/generated/TPTBaseWidthGeneric.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTSVF.Runtime.process DSP.TPTSVF.Runtime.tuneCertified
  snapshotWith DSP.TPTSVF.Runtime.snapshot
  prepared DSP.TPTSVF.Runtime.tunePreparedCertified
  [DSP.TPTSVF.Runtime.Snapshot.lowPassMagnitudeSquared as LowPassMagnitudeSquared,
    DSP.TPTSVF.Runtime.Snapshot.bandPassMagnitudeSquared as BandPassMagnitudeSquared,
    DSP.TPTSVF.Runtime.Snapshot.highPassMagnitudeSquared as HighPassMagnitudeSquared,
    DSP.TPTSVF.Runtime.Snapshot.notchMagnitudeSquared as NotchMagnitudeSquared,
    DSP.TPTSVF.Runtime.Snapshot.allPassMagnitudeSquared as AllPassMagnitudeSquared]
  as TPTSVFGeneric to "build/lean/generated/TPTSVFGeneric.hpp"

#generate_cpp_sampled_filter_generic DSP.MorphingTPTSVF.Runtime.process DSP.MorphingTPTSVF.Runtime.tuneCertified
  snapshotWith DSP.MorphingTPTSVF.Runtime.snapshot
  prepareUIWith DSP.MorphingTPTSVF.Runtime.Snapshot.prepareResponse evaluateWith DSP.MorphingTPTSVF.Runtime.PreparedResponse.magnitudeSquared
  [DSP.MorphingTPTSVF.Runtime.Snapshot.magnitudeSquared as MagnitudeSquared]
  as MorphingTPTSVFGeneric to "build/lean/generated/MorphingTPTSVFGeneric.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTSVF4Pole.Runtime.processHighPass DSP.TPTSVF4Pole.Runtime.tuneCertified
  snapshotWith DSP.TPTSVF4Pole.Runtime.snapshot
  prepareUIWith DSP.TPTSVF4Pole.Runtime.Snapshot.prepareHighPass evaluateWith DSP.TPTSVF4Pole.Runtime.PreparedResponse.highPass
  [DSP.TPTSVF4Pole.Runtime.Snapshot.highPassMagnitudeSquared as MagnitudeSquared]
  as TPTSVF4PoleHighPassGeneric to "build/lean/generated/TPTSVF4PoleHighPassGeneric.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTSVF4Pole.Runtime.processLowPass DSP.TPTSVF4Pole.Runtime.tuneCertified
  snapshotWith DSP.TPTSVF4Pole.Runtime.snapshot
  prepareUIWith DSP.TPTSVF4Pole.Runtime.Snapshot.prepareLowPass evaluateWith DSP.TPTSVF4Pole.Runtime.PreparedResponse.lowPass
  [DSP.TPTSVF4Pole.Runtime.Snapshot.lowPassMagnitudeSquared as MagnitudeSquared]
  as TPTSVF4PoleLowPassGeneric to "build/lean/generated/TPTSVF4PoleLowPassGeneric.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTSVF4Pole.Runtime.processBandPass DSP.TPTSVF4Pole.Runtime.tuneCertified
  snapshotWith DSP.TPTSVF4Pole.Runtime.snapshot
  prepareUIWith DSP.TPTSVF4Pole.Runtime.Snapshot.prepareBandPass evaluateWith DSP.TPTSVF4Pole.Runtime.PreparedResponse.bandPass
  [DSP.TPTSVF4Pole.Runtime.Snapshot.bandPassMagnitudeSquared as MagnitudeSquared]
  as TPTSVF4PoleBandPassGeneric to "build/lean/generated/TPTSVF4PoleBandPassGeneric.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTLadder.Runtime.process DSP.TPTLadder.Runtime.tuneCertified
  snapshotWith DSP.TPTLadder.Runtime.snapshot
  [DSP.TPTLadder.Runtime.Snapshot.magnitudeSquared as MagnitudeSquared]
  as TPTLadderGeneric to "build/lean/generated/TPTLadderGeneric.hpp"

#generate_cpp_generic DSP.Coupled.processor as CoupledProcessorGeneric to "build/lean/generated/CoupledProcessorGeneric.hpp"

#generate_cpp_tuned_snapshot_generic DSP.LinkwitzRileySplitter.Runtime.process4Band
  DSP.LinkwitzRileySplitter.Runtime.tuneCertified4Band DSP.LinkwitzRileySplitter.Runtime.snapshotCertified4Band
  as LinkwitzRileySplitter4BandGeneric to "build/lean/generated/LinkwitzRileySplitter4BandGeneric.hpp"

#generate_cpp_sampled_filter_generic DSP.MultibandSaturator.Runtime.process4Band DSP.MultibandSaturator.Runtime.tuneCertified4Band
  snapshotWith DSP.MultibandSaturator.Runtime.snapshot
  resetWith DSP.MultibandSaturator.Runtime.reset4Band
  preparedBank DSP.MultibandSaturator.Runtime.install4Band prepareWith DSP.LinkwitzRileySplitter.prepareSection
  prepareUIWith DSP.MultibandSaturator.Runtime.prepareResponse evaluateWith DSP.MultibandSaturator.Runtime.PreparedResponse.magnitudeSquared
  [DSP.MultibandSaturator.Runtime.magnitudeSquared as MagnitudeSquared]
  as MultibandSaturator4BandCoreGeneric to "build/lean/generated/MultibandSaturator4BandCoreGeneric.hpp"
#generate_cpp_state_generic DSP.MultibandSaturator.Runtime.captureShared with_contract
  as MultibandSaturatorSnapshot to "build/lean/generated/MultibandSaturatorSnapshot.hpp"
#generate_cpp_state_generic DSP.MultibandSaturator.Runtime.prepareSharedCutoffs owning
  as MultibandSaturatorCutoffs to "build/lean/generated/MultibandSaturatorCutoffs.hpp"
#generate_cpp_state_generic DSP.MultibandSaturator.Runtime.tuneShared with_contract
  as MultibandSaturatorTuning to "build/lean/generated/MultibandSaturatorTuning.hpp"
#generate_cpp_state_generic DSP.MultibandSaturator.Runtime.tunePacked with_contract scalar_inputs
  as MultibandSaturatorPackedTuning to "build/lean/generated/MultibandSaturatorPackedTuning.hpp"

#generate_cpp_sampled_filter DSP.TPTSVF.Runtime.processLowPassFloat DSP.TPTSVF.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTSVF.Runtime.snapshotFloat
  prepared DSP.TPTSVF.Runtime.tunePreparedCertifiedFloat
  [DSP.TPTSVF.Runtime.Snapshot.lowPassMagnitudeSquaredFloat as MagnitudeSquared]
  as TPTSVFLowPass to "build/lean/generated/TPTSVFLowPass.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTSVF.Runtime.processLowPass DSP.TPTSVF.Runtime.tuneCertified
  snapshotWith DSP.TPTSVF.Runtime.snapshot
  prepared DSP.TPTSVF.Runtime.tunePreparedCertified
  prepareUIWith DSP.TPTSVF.Runtime.Snapshot.prepareLowPass evaluateWith DSP.TPTSVF.Runtime.PreparedResponse.lowPass
  [DSP.TPTSVF.Runtime.Snapshot.lowPassMagnitudeSquared as MagnitudeSquared]
  as TPTSVFLowPassGeneric to "build/lean/generated/TPTSVFLowPassGeneric.hpp"

#generate_cpp_sampled_filter DSP.TPTSVF.Runtime.processHighPassFloat DSP.TPTSVF.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTSVF.Runtime.snapshotFloat
  prepared DSP.TPTSVF.Runtime.tunePreparedCertifiedFloat
  [DSP.TPTSVF.Runtime.Snapshot.highPassMagnitudeSquaredFloat as MagnitudeSquared]
  as TPTSVFHighPass to "build/lean/generated/TPTSVFHighPass.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTSVF.Runtime.processHighPass DSP.TPTSVF.Runtime.tuneCertified
  snapshotWith DSP.TPTSVF.Runtime.snapshot
  prepared DSP.TPTSVF.Runtime.tunePreparedCertified
  prepareUIWith DSP.TPTSVF.Runtime.Snapshot.prepareHighPass evaluateWith DSP.TPTSVF.Runtime.PreparedResponse.highPass
  [DSP.TPTSVF.Runtime.Snapshot.highPassMagnitudeSquared as MagnitudeSquared]
  as TPTSVFHighPassGeneric to "build/lean/generated/TPTSVFHighPassGeneric.hpp"

#generate_cpp_sampled_filter DSP.TPTSVF.Runtime.processBandPassFloat DSP.TPTSVF.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTSVF.Runtime.snapshotFloat
  prepared DSP.TPTSVF.Runtime.tunePreparedCertifiedFloat
  [DSP.TPTSVF.Runtime.Snapshot.bandPassMagnitudeSquaredFloat as MagnitudeSquared]
  as TPTSVFBandPass to "build/lean/generated/TPTSVFBandPass.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTSVF.Runtime.processBandPass DSP.TPTSVF.Runtime.tuneCertified
  snapshotWith DSP.TPTSVF.Runtime.snapshot
  prepared DSP.TPTSVF.Runtime.tunePreparedCertified
  prepareUIWith DSP.TPTSVF.Runtime.Snapshot.prepareBandPass evaluateWith DSP.TPTSVF.Runtime.PreparedResponse.bandPass
  [DSP.TPTSVF.Runtime.Snapshot.bandPassMagnitudeSquared as MagnitudeSquared]
  as TPTSVFBandPassGeneric to "build/lean/generated/TPTSVFBandPassGeneric.hpp"

#generate_cpp_sampled_filter DSP.TPTSVF.Runtime.processNotchFloat DSP.TPTSVF.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTSVF.Runtime.snapshotFloat
  prepared DSP.TPTSVF.Runtime.tunePreparedCertifiedFloat
  [DSP.TPTSVF.Runtime.Snapshot.notchMagnitudeSquaredFloat as MagnitudeSquared]
  as TPTSVFNotch to "build/lean/generated/TPTSVFNotch.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTSVF.Runtime.processNotch DSP.TPTSVF.Runtime.tuneCertified
  snapshotWith DSP.TPTSVF.Runtime.snapshot
  prepared DSP.TPTSVF.Runtime.tunePreparedCertified
  prepareUIWith DSP.TPTSVF.Runtime.Snapshot.prepareNotch evaluateWith DSP.TPTSVF.Runtime.PreparedResponse.notchOrAllPass
  [DSP.TPTSVF.Runtime.Snapshot.notchMagnitudeSquared as MagnitudeSquared]
  as TPTSVFNotchGeneric to "build/lean/generated/TPTSVFNotchGeneric.hpp"

#generate_cpp_sampled_filter DSP.TPTSVF.Runtime.processAllPassFloat DSP.TPTSVF.Runtime.tuneCertifiedFloat
  snapshotWith DSP.TPTSVF.Runtime.snapshotFloat
  prepared DSP.TPTSVF.Runtime.tunePreparedCertifiedFloat
  [DSP.TPTSVF.Runtime.Snapshot.allPassMagnitudeSquaredFloat as MagnitudeSquared]
  as TPTSVFAllPass to "build/lean/generated/TPTSVFAllPass.hpp"

#generate_cpp_sampled_filter_generic DSP.TPTSVF.Runtime.processAllPass DSP.TPTSVF.Runtime.tuneCertified
  snapshotWith DSP.TPTSVF.Runtime.snapshot
  prepared DSP.TPTSVF.Runtime.tunePreparedCertified
  prepareUIWith DSP.TPTSVF.Runtime.Snapshot.prepareAllPass evaluateWith DSP.TPTSVF.Runtime.PreparedResponse.notchOrAllPass
  [DSP.TPTSVF.Runtime.Snapshot.allPassMagnitudeSquared as MagnitudeSquared]
  as TPTSVFAllPassGeneric to "build/lean/generated/TPTSVFAllPassGeneric.hpp"
