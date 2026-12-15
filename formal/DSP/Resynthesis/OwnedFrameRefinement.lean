import DSP.Resynthesis.OwnedFrameAnalysis
import DSP.Resynthesis.OwnedFrameModel
import DSP.Resynthesis.OwnedFrameSynthesis
import DSP.Resynthesis.OwnedFrameTracking

namespace DSP.Resynthesis.FrameRuntime

open SpectrumStorage (Lane)

/-- Under exact arithmetic, a captured grain produced by the owned renderer
agrees with the four-lane spectral model. Existing visit prefixes must denote
the supplied input graphs. The conclusion preserves the graph relation and
gives each windowed sample at the selected output resolution. -/
theorem renderExactOwned_refines {samples : Nat} [NeZero samples]
    (draw : StateM Nat ℝ) (input : CaptureInput ℝ) (state : ExactOwnedFrame samples)
    (graphs : Lane → PVDRGraph ℝ 4096) (cosine : Vector ℝ samples)
    (agreement : ∀ lane,
      GraphMatches (spectralView input.controls (captureView input state).2).graph lane (graphs lane))
    (captured : (captureView input state).1 = true) :
    RenderExactMatches draw input state graphs cosine :=
  renderExactOwned_refines_of draw input state graphs cosine
    (ownedAnalysis_projects draw input.controls) (ownedTracking_projects draw input.controls)
    (ownedSynthesis_projects draw input.controls) agreement captured

end DSP.Resynthesis.FrameRuntime
