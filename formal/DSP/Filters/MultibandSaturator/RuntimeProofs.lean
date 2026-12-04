import DSP.Filters.MultibandSaturator.Runtime
import DSP.Filters.LinkwitzRileySplitter.RuntimeProofs

namespace DSP.MultibandSaturator.Runtime
variable {R : Type} [OfNat R 0]

theorem install_save [OfNat R 1] [Add R] [Mul R] [Div R] [FMA R]
    (c : CertifiedSpec (PreparedSpec 4 R) preparedValid) (s : MultibandSaturator.State 4 R) :
    install4Band c (save s) = save (MultibandSaturator.installPrepared c.val s) := by
  change save (MultibandSaturator.installPrepared c.val (restore (save s))) = _
  simp only [MultibandSaturator.installPrepared, save, restore,
    LinkwitzRileySplitter.Runtime.save, LinkwitzRileySplitter.Runtime.restore,
    LinkwitzRileySplitter.installPrepared, LinkwitzRileySplitter.Runtime.installTree_save]

theorem reset_save (s : MultibandSaturator.State 4 R) :
    reset4Band (save s) = save (MultibandSaturator.reset s) := by
  simp only [reset4Band, MultibandSaturator.reset, save, restore,
    LinkwitzRileySplitter.Runtime.save, LinkwitzRileySplitter.Runtime.restore,
    LinkwitzRileySplitter.reset, LinkwitzRileySplitter.Runtime.resetTree_save]

theorem prepare_save [OfNat R 1] [OfNat R 8] [Add R] [Mul R] [Div R] [FMA R] [Trig R]
    (spec : LogicalSpec 4 R) (s : MultibandSaturator.State 4 R) :
    tune4Band spec (save s) = save (MultibandSaturator.computeCoefficients spec s) := by
  exact install_save ⟨prepare spec, LinkwitzRileySplitter.prepare_valid spec.splitter⟩ s

theorem prepareCertified_save [OfNat R 1] [OfNat R 8] [OfScientific R] [IfLess R] [LaneOps R]
    [Add R] [Mul R] [Div R] [FMA R] [Trig R]
    (spec : CertifiedSpec (LogicalSpec 4 R) validSpec) (s : MultibandSaturator.State 4 R) :
    tuneCertified4Band spec (save s) = save (MultibandSaturator.computeCoefficients spec.val s) :=
  prepare_save spec.val s

end DSP.MultibandSaturator.Runtime
