import Init

namespace DSP.Random

/-- Draw a SplitMix64 word and return the next stream state. -/
def splitMix64 (seed : UInt64) : UInt64 × UInt64 :=
  let seed := seed + 0x9e3779b97f4a7c15
  let bits := (seed ^^^ (seed >>> 30)) * 0xbf58476d1ce4e5b9
  let bits := (bits ^^^ (bits >>> 27)) * 0x94d049bb133111eb
  (bits ^^^ (bits >>> 31), seed)

/-- Use the high 24 bits for a uniform Float32 draw in `[0, 1)`. -/
def unit32 (seed : UInt64) : Float32 × UInt64 :=
  let (bits, next) := splitMix64 seed
  ((bits >>> 40).toFloat.toFloat32 * (1 / 16777216), next)

structure Stream where
  seed : UInt64

def drawPhase (seed : UInt64) : Float32 × UInt64 :=
  let (phase, next) := unit32 seed
  (phase - 0.5, next)

/-- Uniform phase increment in `[-0.5, 0.5)`, in turns. -/
def phaseIncrement (_ : PUnit.{1}) : StateM Stream Float32 :=
  modifyGet fun state =>
    let (phase, seed) := drawPhase state.seed
    (phase, { seed })

end DSP.Random
