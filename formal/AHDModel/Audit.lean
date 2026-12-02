import AHDModel.FeedbackRewind
import DSP.AHD.SegmentError
import Lean.Util.CollectAxioms

/-! Independent AHD models, checked separately from the generated DSP. -/

open Lean in
run_cmd do
  let env ← getEnv
  let required := #[
    ``DSP.AHD.Analog.clockOfRate_sub,
    ``DSP.AHD.Analog.forward_trigger_level,
    ``DSP.AHD.Analog.rewind_replays_phase_modulated,
    ``DSP.AHD.Analog.Feedback.self_modulation_exists,
    ``DSP.AHD.Analog.Feedback.attack_signed_travel,
    ``DSP.AHD.Analog.Feedback.decay_signed_travel,
    ``DSP.AHD.Analog.FeedbackRewind.rewind_replays_self_modulated,
    ``DSP.AHD.SegmentError.segment_lipschitz,
    ``DSP.AHD.SegmentError.segment_sobolev,
    ``DSP.AHD.SegmentError.segment_modulus,
    ``DSP.AHD.SegmentError.segment_holder,
    ``DSP.AHD.SegmentError.start_offset,
  ]
  for name in required do
    unless (env.find? name).any (fun c => c matches .thmInfo _) do
      throwError "missing AHD model theorem: {name}"
  let allowed := #[``propext, ``Classical.choice, ``Quot.sound]
  let mut theorems := 0
  for (name, info) in env.constants.toList do
    if name.toString.startsWith "DSP.AHD." then
      if info matches .thmInfo _ then theorems := theorems + 1
      if info matches .axiomInfo _ then throwError "AHD model introduces an axiom: {name}"
      for dependency in (← collectAxioms name) do
        unless allowed.contains dependency do
          throwError "unapproved axiom {dependency} in {name}"
  logInfo m!"Standalone AHD model audit: {theorems} theorems; only standard Lean axioms."
