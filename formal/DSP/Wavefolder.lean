import DSP.Nonlinear
import DSP.TuningSpec
import DSP.Widening

namespace DSP.Wavefolder

structure Landmarks (R : Type) where
  tanh : R
  tanhFold : R
  tanhTanhSineFold : R
  tanhSineSineFold : R
  tanhMinusSineCube : R
  sineFold : R
  sine : R

structure DCBlocker (R : Type) where
  alpha : R
  output : R
  prevInput : R

structure State (R : Type) where
  dcBlocker : DCBlocker R

structure DCInput (R : Type) where
  samplePeriod : R

structure Input (R : Type) where
  sample : R
  gain : R
  drive : R
  shape : R

structure SegmentPosition (R : Type) where
  first : R
  fraction : R

variable {R : Type} [OfNat R 1] [Mul R] [Sub R]

def landmarks (t s : R) : Landmarks R :=
  let tt := t * t
  let ss := s * s
  let fold := 1 - ss
  ⟨t, t * (1 - tt), t - tt * s, t * fold, t - ss * s, s * fold, s⟩

def tableSine [OfScientific R] [Trig R] (radians : R) : R :=
  Trig.sin2pi (radians * 0.15915494309189533577)

def dcAlpha [OfScientific R] [ExpDecay R] (samplePeriod : TuningQuantity .seconds R) : R :=
  ExpDecay.expNegTwoPi (samplePeriod.value * 5.0)

def setDCAlpha [OfScientific R] [ExpDecay R] (input : DCInput R) : StateM (State R) PUnit :=
  modify fun state => {state with dcBlocker := { state.dcBlocker with alpha := dcAlpha ⟨input.samplePeriod⟩ }}

def segmentPosition [LaneOps R] [IfLess R] (position last : R) : SegmentPosition R :=
  let whole := LaneOps.floor position
  let first := minValue whole last
  ⟨first, position - first⟩

def shapeMix [OfNat R 5] [OfNat R 6] [LaneOps R] [IfLess R] (shape : R) : SegmentPosition R :=
  segmentPosition (shape * 6) 5

def blend [Add R] (fraction left right : R) : R :=
  left + fraction * (right - left)

def morph [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5]
    [Add R] [IfLess R] (mix : SegmentPosition R) (m : Landmarks R) : R :=
  let i := mix.first
  let left := IfLess.ifLess i 3
    (IfLess.ifLess i 2 (IfLess.ifLess i 1 m.tanh m.tanhFold) m.tanhTanhSineFold)
    (IfLess.ifLess i 5 (IfLess.ifLess i 4 m.tanhSineSineFold m.tanhMinusSineCube) m.sineFold)
  let right := IfLess.ifLess i 3
    (IfLess.ifLess i 2 (IfLess.ifLess i 1 m.tanhFold m.tanhTanhSineFold) m.tanhSineSineFold)
    (IfLess.ifLess i 5 (IfLess.ifLess i 4 m.tanhMinusSineCube m.sineFold) m.sine)
  blend mix.fraction left right

def replaceFundamental [Add R] (sine shaped fundamental : R) : R :=
  sine + (shaped - fundamental * sine)

def rawSample [Tanh R] [IfLess R] [Add R]
    [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5]
    (sine : R → R) (mix : SegmentPosition R) (sample gain : R) : R :=
  let driven := sample * gain
  let t := Tanh.tanh driven
  let s := sine driven
  morph mix (landmarks t s)

def correctedSample [Tanh R] [IfLess R] [Add R]
    [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5]
    (sine : R → R) (mix : SegmentPosition R) (sample gain fundamental : R) : R :=
  let shaped := rawSample sine mix sample gain
  replaceFundamental sample shaped fundamental

def processWith [Tanh R] [IfLess R] [Add R]
    [OfNat R 2] [OfNat R 3] [OfNat R 4] [OfNat R 5]
    (sine : R → R) (mix : SegmentPosition R) (sample gain fundamental : R) : StateM (State R) R := do
  let corrected := correctedSample sine mix sample gain fundamental
  let dc := (← get).dcBlocker
  let output := dc.alpha * (dc.output + corrected - dc.prevInput)
  modify fun s => {s with dcBlocker := { dc with output, prevInput := corrected }}
  pure output

end DSP.Wavefolder
