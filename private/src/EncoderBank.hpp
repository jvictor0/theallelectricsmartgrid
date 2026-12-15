#pragma once

#include "Encoder.hpp"
#include "ExponentialEncoderDelta.hpp"
#include "BitSet.hpp"
#include "MessageIn.hpp"
#include "EncoderUIState.hpp"
#include "FixedAllocator.hpp"
#include "QuadUtils.hpp"
#include "SampleTimer.hpp"
#include "SmartGridOneModulators.hpp"
#include <cstdint>
#include <limits>

namespace SmartGrid
{

// Align the hot host-frame state for Apple silicon's 128-byte cache lines.
// Compact slot lists keep the pool footprint and cell stride small.
//
struct alignas(128) BankedEncoderCell : public StateEncoderCell
{
    static constexpr size_t x_encoderPoolSize = 512;
    static SegmentedAllocator<BankedEncoderCell, x_encoderPoolSize> s_allocator;

    using Ptr = PoolPtr<BankedEncoderCell, x_encoderPoolSize>;

    template <typename... Args>
    static Ptr Make(Args&&... args)
    {
        return MakePooled(s_allocator, std::forward<Args>(args)...);
    }

    struct SharedEncoderState
    {
        size_t m_modeIx;
        size_t m_numVoices;

        SharedEncoderState()
            : m_modeIx(static_cast<size_t>(SmartGridOne::EncoderBankMode::NumModes))
            , m_numVoices(0)
        {
        }
    };

    using EncoderType = ::SmartGrid::EncoderType;

    static constexpr size_t x_numModulators = 15;
    static constexpr size_t x_numGestureParams = 16;
    static constexpr size_t x_spreadModulator = static_cast<size_t>(VoiceModulator::Spread);
    static_assert(x_spreadModulator == static_cast<size_t>(QuadModulator::Spread));
    static_assert(x_numModulators - 1 <= std::numeric_limits<int8_t>::max());
    static_assert(x_numGestureParams - 1 <= std::numeric_limits<int8_t>::max());

    // Group snapshots are gathered by ModulatorManager on host frames.
    //
    struct ModulatorValues
    {
        ModulatorValues()
            : m_value{}
            , m_hostValue{}
            , m_valuePrev{}
            , m_amplitude{}
            , m_modulatorConnected{}
            , m_modulatorColor{}
            , m_modulatorShortName{}
            , m_blendChanged(false)
        {
            for (size_t i = 0; i < x_numModulators; ++i)
            {
                m_amplitude[i] = QuadFloat(1.0f, 1.0f, 1.0f, 1.0f);
                m_amplitudePrev[i] = QuadFloat(1.0f, 1.0f, 1.0f, 1.0f);
                m_modulatorColor[i] = Color::Off;
                m_modulatorConnected[i] = false;
            }
        }

        void ComputeChanged()
        {
            DetectChanges();
            SaveEvaluatedSources();
        }

        void DetectChanges()
        {
            m_changedModulators.Clear();
            for (size_t i = 0; i < x_numModulators; ++i)
            {
                if (m_hostValue[i] != m_valuePrev[i] ||
                    m_amplitude[i] != m_amplitudePrev[i])
                {
                    m_changedModulators.Set(i, true);
                }
            }
        }

        void SaveEvaluatedSources()
        {
            for (size_t i = 0; i < x_numModulators; ++i)
            {
                m_valuePrev[i] = m_hostValue[i];
                m_amplitudePrev[i] = m_amplitude[i];
            }
        }

        void SetModulatorSkin(size_t index, Color color, const char* shortName)
        {
            m_modulatorColor[index] = color;
            m_modulatorShortName[index] = shortName;
            m_modulatorConnected[index] = true;
        }
        
        size_t m_groupIx = static_cast<size_t>(-1);
        QuadFloat m_value[x_numModulators];
        QuadFloat m_hostValue[x_numModulators];
        QuadFloat m_valuePrev[x_numModulators];
        QuadFloat m_amplitude[x_numModulators];
        QuadFloat m_amplitudePrev[x_numModulators];
        bool m_modulatorConnected[x_numModulators];
        Color m_modulatorColor[x_numModulators];
        const char* m_modulatorShortName[x_numModulators];

        BitSet16 m_changedModulators;

        // Set for one Compute pass when only the scene blend moved: every cell re-reads
        // its scene value and recomputes, with no change to the topology.
        //
        bool m_blendChanged;
    };

    struct GestureValues
    {
        float m_gestureWeights[x_numGestureParams]{};
        float m_gestureWeightsPrev[x_numGestureParams]{};
        BitSet16 m_selectedGestures;
        BitSet16 m_selectedGesturesPrev;
        BitSet16 m_changedGestures;

        void ComputeChanged()
        {
            m_changedGestures.Clear();
            for (size_t i = 0; i < x_numGestureParams; ++i)
            {
                if (m_gestureWeights[i] != m_gestureWeightsPrev[i])
                {
                    m_changedGestures.Set(i, true);
                    m_gestureWeightsPrev[i] = m_gestureWeights[i];
                }
            }

            if (m_selectedGestures != m_selectedGesturesPrev)
            {
                for (size_t i = 0; i < x_numGestureParams; ++i)
                {
                    if (m_selectedGestures.Get(i) != m_selectedGesturesPrev.Get(i))
                    {
                        m_changedGestures.Set(i, true);
                    }
                }

                m_selectedGesturesPrev = m_selectedGestures;
            }
        }
    };

    virtual ~BankedEncoderCell()
    {
    }
    
    struct Modulators
    {
        Ptr m_modulators[x_numModulators];
        Ptr m_gestures[x_numGestureParams];
        // Slot indexes also retain the -1 sentinel for unused entries.
        //
        int8_t m_activeModulators[x_numModulators];
        size_t m_numActiveModulators;

        // Indices of the non-null m_gestures, kept in ascending order so gesture sums
        // accumulate in the same order as a full scan.
        //
        int8_t m_activeGestures[x_numGestureParams];
        size_t m_numActiveGestures;
        BankedEncoderCell* m_owner;

        Modulators(BankedEncoderCell* owner)
            : m_modulators{}
            , m_gestures{}
            , m_activeModulators{}
            , m_numActiveModulators(0)
            , m_activeGestures{}
            , m_numActiveGestures(0)
            , m_owner(owner)
        {
            for (size_t i = 0; i < x_numModulators; ++i)
            {
                m_modulators[i] = nullptr;
                m_activeModulators[i] = -1;
            }

            for (size_t i = 0; i < x_numGestureParams; ++i)
            {
                m_activeGestures[i] = -1;
            }

            m_numActiveModulators = 0;
        }

        BankedEncoderCell* GetOrAddModulator(BankedEncoderCell* parent, SmartGridOneContext* context, size_t index)
        {
            auto& slot = m_modulators[index];
            if (!slot)
            {
                slot = Make(context, parent, index, EncoderType::ModulatorAmount);
                m_activeModulators[m_numActiveModulators++] = index;
            }

            return slot.get();
        }

        void FillModulators(BankedEncoderCell* parent, SmartGridOneContext* context)
        {
            for (size_t i = 0; i < x_numModulators; ++i)
            {
                GetOrAddModulator(parent, context, i);
            }
        }

        void AddGesture(BankedEncoderCell* parent, size_t gestureIx)
        {
            if (!m_gestures[gestureIx].get())
            {
                m_gestures[gestureIx] = Make(parent->m_context, parent, gestureIx, BankedEncoderCell::EncoderType::GestureParam);
                size_t pos = m_numActiveGestures;
                while (pos > 0 && static_cast<size_t>(m_activeGestures[pos - 1]) > gestureIx)
                {
                    m_activeGestures[pos] = m_activeGestures[pos - 1];
                    --pos;
                }

                m_activeGestures[pos] = static_cast<int>(gestureIx);
                ++m_numActiveGestures;
            }
        }

        void ClearAll()
        {
            for (size_t i = 0; i < x_numModulators; ++i)
            {
                m_modulators[i] = nullptr;
                m_activeModulators[i] = -1;
            }

            for (size_t i = 0; i < x_numGestureParams; ++i)
            {
                m_gestures[i] = nullptr;
                m_activeGestures[i] = -1;
            }

            m_numActiveModulators = 0;
            m_numActiveGestures = 0;
        }

        BankedEncoderCell* GetModulator(size_t i)
        {
            return m_modulators[m_activeModulators[i]].get();
        }

        BankedEncoderCell* GetGesture(size_t i)
        {
            return m_gestures[m_activeGestures[i]].get();
        }

        size_t GetGestureIndex(size_t i)
        {
            return static_cast<size_t>(m_activeGestures[i]);
        }
            
        void GarbageCollect()
        {
            for (int i = m_numActiveModulators - 1; i >= 0; --i)
            {
                GetModulator(i)->GarbageCollectModulators();
                if (GetModulator(i)->CanBeGarbageCollected())
                {
                    m_modulators[m_activeModulators[i]] = nullptr;
                    m_activeModulators[i] = m_activeModulators[m_numActiveModulators - 1];
                    m_activeModulators[m_numActiveModulators - 1] = -1;
                    --m_numActiveModulators;
                }
            }

            size_t kept = 0;
            for (size_t i = 0; i < m_numActiveGestures; ++i)
            {
                int gestureIx = m_activeGestures[i];
                if (m_gestures[gestureIx]->CanBeGarbageCollected())
                {
                    m_gestures[gestureIx] = nullptr;
                }
                else
                {
                    m_activeGestures[kept] = gestureIx;
                    ++kept;
                }
            }

            for (size_t i = kept; i < m_numActiveGestures; ++i)
            {
                m_activeGestures[i] = -1;
            }

            m_numActiveGestures = kept;
        }

        void ComputePostGestureValues(GestureValues* gestureValues, bool advanceState)
        {
            double gestureWeightSum = 0;
            double gestureValue = 0;

            for (size_t i = 0; i < m_numActiveGestures; ++i)
            {
                BankedEncoderCell* cell = GetGesture(i);
                cell->Compute(advanceState);
                cell->SetEffectiveModulatorWeight(gestureValues->m_gestureWeights[GetGestureIndex(i)]);
                double w = cell->m_effectiveModulatorWeight;
                gestureWeightSum += w;
                float bankedValue = m_owner->m_bankedValue;
                gestureValue += w * static_cast<double>(bankedValue * (1 - w) + static_cast<double>(cell->m_bankedValue) * w);
            }

            m_owner->m_postGestureValue = gestureWeightSum > 0 ? static_cast<float>(gestureValue / gestureWeightSum) : m_owner->m_bankedValue;
            m_owner->m_gestureWeightSum = static_cast<float>(gestureWeightSum);
        }

        void Compute(ModulatorValues* modulatorValues, bool advanceState)
        {
            QuadFloat modValue;
            QuadFloat modWeight;
            QuadFloat modOffset;
            
            for (size_t i = 0; i < m_numActiveModulators; ++i)
            {
                if (GetModulator(i)->m_modulatorsAffecting.IsZero())
                {
                    // Children can retire at different times while editing.
                    // Their order is compacted again when the tree settles.
                    //
                    continue;
                }

                BankedEncoderCell* cell = GetModulator(i);
                cell->Compute(advanceState);
                QuadFloat depth = ModulationDepthFromValue(cell->GetQuadValue());
                depth *= modulatorValues->m_amplitude[m_activeModulators[i]];
                modValue += depth * modulatorValues->m_hostValue[m_activeModulators[i]];
                modWeight += depth.Abs();
                modOffset += QuadFloat::Max(QuadFloat(), -depth);
            }

            QuadFloat one = QuadFloat::Splat(1.0f);
            QuadFloat denominator = QuadFloat::Max(one, modWeight);
            QuadFloat baseWeight = QuadFloat::Max(QuadFloat(), one - modWeight);
            QuadFloat baseValue = QuadFloat::Splat(m_owner->m_postGestureValue) * baseWeight;
            m_owner->SetOutput(baseValue + (modValue + modOffset) / denominator, SampleTimer::GetHostFrameIndex());
            m_owner->m_minValue = baseValue;
            m_owner->m_maxValue = baseValue + QuadFloat::Min(one, modWeight);

            if (m_owner->m_depth == 0)
            {
                m_owner->m_brightness = std::clamp(1 - modWeight[0], 0.0f, 1.0f);
            }
        }

        void SetAllStates()
        {
            for (size_t i = 0; i < m_numActiveModulators; ++i)
            {
                GetModulator(i)->SetStateRecursive();
            }

            for (size_t i = 0; i < m_numActiveGestures; ++i)
            {
                GetGesture(i)->SetStateRecursive();
            }
        }
    };
    
    BankedEncoderCell()
        : StateEncoderCell()
        , m_outputHostSample(0)
        , m_output{}
        , m_outputPrev{}
        , m_maxValue{}
        , m_minValue{}
        , m_gestureWeightSum(1)
        , m_brightness(1)
        , m_connected(false)
        , m_parent(nullptr)
        , m_sharedEncoderState(nullptr)
        , m_modulatorValues(nullptr)
        , m_gestureValues(nullptr)
        , m_name(nullptr)
        , m_shortName(nullptr)
        , m_modulators(this)
        , m_depth(0)
        , m_index(0)
        , m_bankedValue(0)
        , m_postGestureValue(0)
        , m_defaultValue(0)
        , m_effectiveModulatorWeight(0)
        , m_type(EncoderType::BaseParam)
        , m_isActive{}
        , m_switchValues(0)
    {
        for (size_t i = 0; i < SceneManager::x_numScenes; ++i)
        {
            m_isActive[i] = false;
        }

        m_modulatorsAffecting.Clear();
        m_gesturesAffecting.Clear();
    }

    BankedEncoderCell(
        SmartGridOneContext* context, BankedEncoderCell* parent, int index, EncoderType modulatorType)
        : StateEncoderCell(context)
        , m_outputHostSample(0)
        , m_output{}
        , m_outputPrev{}
        , m_maxValue{}
        , m_minValue{}
        , m_gestureWeightSum(1)
        , m_sharedEncoderState(parent ? parent->m_sharedEncoderState : nullptr)
        , m_modulatorValues(parent ? parent->m_modulatorValues : nullptr)
        , m_gestureValues(parent ? parent->m_gestureValues : nullptr)
        , m_shortName(nullptr)
        , m_modulators(this)
        , m_bankedValue(0)
        , m_postGestureValue(0)
        , m_defaultValue(0)
        , m_effectiveModulatorWeight(0)
        , m_isActive{}
        , m_switchValues(0)
    {
        int depth = parent ? parent->m_depth + 1 : 0;
        m_parent = parent;
        m_type = modulatorType;
        m_bipolar = m_type == EncoderType::ModulatorAmount ||
            (m_type == EncoderType::GestureParam && parent->m_bipolar);
        m_defaultValue = GetNeutralNormalizedValue();

        for (size_t i = 0; i < SceneManager::x_numScenes; ++i)
        {
            m_isActive[i] = false;
        }

        if (depth > 0)
        {
            if (m_type == EncoderType::ModulatorAmount)
            {
                m_color = m_modulatorValues->m_modulatorColor[index];
                m_shortName = m_modulatorValues->m_modulatorShortName[index];
                m_connected = m_modulatorValues->m_modulatorConnected[index];
            }
            else
            {
                m_color = GetGestureColor(depth, index);
                m_connected = true;
            }
        }
        else
        {
            m_connected = false;
        }
        
        m_brightness = 1;
        m_depth = depth;
        m_index = index;
        m_modulatorsAffecting.Clear();
        m_gesturesAffecting.Clear();
        m_samplesForceUpdate = TickDistributor::x_maxSamplesToDistribute;
        for (size_t scene = 0; scene < SceneManager::x_numScenes; ++scene)
        {
            m_values[scene] = m_defaultValue;
            m_targets[scene] = m_defaultValue;
        }

        m_bankedValue = m_defaultValue;
        SetStatePtr(&m_bankedValue);
        m_postGestureValue = m_defaultValue;
        m_output = QuadFloat::Splat(m_defaultValue);
        m_outputPrev = m_output;
        m_minValue = QuadFloat::Splat(m_defaultValue);
        m_maxValue = QuadFloat::Splat(m_defaultValue);
    }

    static Color GetGestureColor(int depth, int index)
    {
        std::ignore = index;
        return Color::FromTwister((124 + 67 * depth) / 2);
    }

    void SetForceUpdateRecursive()
    {
        m_samplesForceUpdate = TickDistributor::x_maxSamplesToDistribute;
        if (m_parent)
        {
            m_parent->SetForceUpdateRecursive();
        }
    }

    // The audio evaluator keeps child values in compact records. Materialize
    // the editable tree only when entering the legacy ramp path or editing it.
    // This never advances a ramp and leaves the root output history intact.
    //
    void SynchronizePreparedState()
    {
        BankedEncoderCell* root = this;
        while (root->m_parent)
        {
            root = root->m_parent;
        }

        if (!root->m_preparedValues)
        {
            return;
        }

        ModulatorValues* sources = root->m_modulatorValues;
        GestureValues* gestures = root->m_gestureValues;
        bool blendChanged = sources->m_blendChanged;
        auto& scene = root->m_context->m_sceneManager;

        // Edits can precede processing of a new scene or input value. Restore
        // the last evaluated state before applying that edit, just as Compute
        // would have left it. All of this runs on the audio thread.
        //
        std::swap(scene.m_scene1, root->m_preparedScene1);
        std::swap(scene.m_scene2, root->m_preparedScene2);
        std::swap(scene.m_blendFactor, root->m_preparedBlend);
        std::swap(sources->m_hostValue, sources->m_valuePrev);
        std::swap(sources->m_amplitude, sources->m_amplitudePrev);
        std::swap(gestures->m_gestureWeights, gestures->m_gestureWeightsPrev);
        sources->m_blendChanged = true;
        root->SetState();
        root->m_modulators.ComputePostGestureValues(gestures, false);
        for (size_t i = 0; i < root->m_modulators.m_numActiveModulators; ++i)
        {
            root->GetModulator(i)->Compute(false);
        }

        sources->m_blendChanged = blendChanged;
        std::swap(gestures->m_gestureWeights, gestures->m_gestureWeightsPrev);
        std::swap(sources->m_amplitude, sources->m_amplitudePrev);
        std::swap(sources->m_hostValue, sources->m_valuePrev);
        std::swap(scene.m_blendFactor, root->m_preparedBlend);
        std::swap(scene.m_scene2, root->m_preparedScene2);
        std::swap(scene.m_scene1, root->m_preparedScene1);
        root->m_preparedValues = false;
    }

    virtual void Increment(float delta) override
    {
        const auto& scene = m_context->m_sceneManager;
        if (!scene.m_spread || m_type == EncoderType::GestureParam)
        {
            Increment(delta, false);
            return;
        }

        if (delta == 0 || !m_modulatorValues->m_modulatorConnected[x_spreadModulator])
        {
            return;
        }

        SynchronizePreparedState();
        if (scene.m_shift)
        {
            bool edited = false;
            RecursivelySpreadModulators(delta, edited);
            if (!edited)
            {
                return;
            }
        }
        else
        {
            IncrementSpread(delta);
        }

        SetModulatorsAffectingRecursive();
    }

    void Increment(float delta, bool towardsZero)
    {
        SynchronizePreparedState();
        if (m_type != EncoderType::GestureParam &&
            !towardsZero &&
            m_context->m_sceneManager.m_shift)
        {
            RecursivelyIncrementModulatorsTowardsZero(delta);
            Compute(false);
            return;
        }

        IncrementValue(delta, towardsZero);
        SetModulatorsAffectingRecursive();
        SetForceUpdateRecursive();
    }

    void IncrementValue(float delta, bool towardsZero)
    {
        Compute(false);
        if (m_type != EncoderType::GestureParam && !GetSelectedGestures().IsZero())
        {
            // Add all selected gestures
            //
            for (size_t i = 0; i < x_numGestureParams; ++i)
            {
                if (GetSelectedGestures().Get(i))
                {
                    m_modulators.AddGesture(this, i);
                    BankedEncoderCell* gestureCell = m_modulators.m_gestures[i].get();
                    if (!gestureCell->IsActiveBothScenes())
                    {
                        gestureCell->SetActive(true);
                    }
                }
            }

            // Include newly activated gestures before distributing this edit.
            //
            m_modulators.ComputePostGestureValues(m_gestureValues, false);
        }

        float mainWeight = 0;
        float gestureWeightSum = m_gestureWeightSum;
        if (gestureWeightSum > 0)
        {
            for (size_t i = 0; i < m_modulators.m_numActiveGestures; ++i)
            {
                BankedEncoderCell* gestureCell = m_modulators.GetGesture(i);
                float weight = gestureCell->m_effectiveModulatorWeight;
                gestureCell->IncrementInternal(delta * weight * weight / gestureWeightSum, towardsZero);
                gestureCell->m_samplesForceUpdate = TickDistributor::x_maxSamplesToDistribute;
                mainWeight += weight * (1 - weight);
            }

            IncrementInternal(delta * mainWeight / gestureWeightSum, towardsZero);
            m_samplesForceUpdate = TickDistributor::x_maxSamplesToDistribute;
        }
        else
        {
            IncrementInternal(delta, towardsZero);
        }
    }

    void IncrementSpread(float delta)
    {
        auto* spread = m_modulators.GetOrAddModulator(this, m_context, x_spreadModulator);
        spread->IncrementValue(delta, false);
        spread->SetForceUpdateRecursive();
    }

    bool RecursivelySpreadModulators(float delta, bool& edited)
    {
        bool used = false;
        for (size_t i = 0; i < m_modulators.m_numActiveModulators; ++i)
        {
            const size_t slot = m_modulators.m_activeModulators[i];
            auto* child = m_modulators.m_modulators[slot].get();

            // Determine whether the subtree was used before adding a Spread slot.
            //
            if (!child->RecursivelySpreadModulators(delta, edited))
            {
                continue;
            }

            used = true;
            if (slot != x_spreadModulator)
            {
                child->IncrementSpread(delta);
                edited = true;
            }
        }

        if (used || !AllNeutral())
        {
            return true;
        }

        for (size_t i = 0; i < m_modulators.m_numActiveGestures; ++i)
        {
            if (!m_modulators.GetGesture(i)->CanBeGarbageCollected())
            {
                return true;
            }
        }

        return false;
    }

    void RecursivelyIncrementModulatorsTowardsZero(float delta)
    {
        for (size_t i = 0; i < x_numModulators; ++i)
        {
            if (m_modulators.m_modulators[i])
            {
                m_modulators.m_modulators[i]->Increment(delta, true);
                m_modulators.m_modulators[i]->RecursivelyIncrementModulatorsTowardsZero(delta);
            }
        }

        SetModulatorsAffectingRecursive();
        SetForceUpdateRecursive();
    }

    void SetEffectiveModulatorWeight(float weight)
    {
        float w1 = m_isActive[m_context->m_sceneManager.m_scene1] ? weight : 0;
        float w2 = m_isActive[m_context->m_sceneManager.m_scene2] ? weight : 0;
        m_effectiveModulatorWeight = w1 * (1 - m_context->m_sceneManager.m_blendFactor) + w2 * m_context->m_sceneManager.m_blendFactor;
    }

    void SetDefaultValue()
    {
        m_defaultValue = GetSceneTargetNormalizedValue();
    }

    void RevertToDefault(bool allScenes)
    {
        ZeroModulators(allScenes);
        SetValue(m_defaultValue, allScenes);
        SetForceUpdateRecursive();
        SetModulatorsAffectingRecursive();
    }

    Color GetSquareColor()
    {
        if (!GetSelectedGestures().IsZero() && m_type != EncoderType::GestureParam)
        {
            // Use the first selected gesture's color
            //
            for (size_t i = 0; i < x_numGestureParams; ++i)
            {
                if (GetSelectedGestures().Get(i))
                {
                    if (m_modulators.m_gestures[i] && m_modulators.m_gestures[i]->IsActive())
                    {
                        return m_modulators.m_gestures[i]->GetSquareColor();
                    }
                    break;
                }
            }

            return m_color;
        }
        else
        {
            return m_color;
        }
    }

    float GetBrightness()
    {
        if (m_type == EncoderType::ModulatorAmount)
        {
            return std::clamp(m_modulatorValues->m_value[m_index][0], 0.0f, 1.0f);
        }

        if (m_context->m_sceneManager.m_blinker.m_blink &&
            m_type == EncoderType::BaseParam &&
            GetSelectedGestures().IsZero())
        {
            return (1 - m_gestureWeightSum) * m_brightness;
        }
        else
        {
            return m_brightness;
        }
    }

    virtual uint8_t GetAnimationValue() override
    {
        return BrightnessToAnimationValue(GetBrightness());
    }

    virtual float GetNormalizedValue() override
    {
        return m_output[0];
    }

    BankedEncoderCell* GetModulator(size_t i)
    {
        return m_modulators.GetModulator(i);
    }

    using StateEncoderCell::GetValue;

    void SetOutput(const QuadFloat& output, size_t hostSample)
    {
        if (m_outputHostSample != hostSample)
        {
            m_outputPrev = m_output;
            m_outputHostSample = hostSample;
        }

        m_output = output;
    }

    // Weight of the previous host frame's output at a sub-sample. Reaches
    // zero on the frame's last sample, so outputs lag by up to one host frame.
    //
    static float GetPreviousOutputWeight(size_t subSampleIndex, size_t oversample)
    {
        return static_cast<float>(oversample - 1 - subSampleIndex) / static_cast<float>(oversample);
    }

    // DSP-facing read, interpolated from the previous host frame's output to
    // the latest one across the current host frame.
    //
    float GetValue(size_t channel) const
    {
        return GetInterpolatedValue(
            channel,
            SampleTimer::GetHostFrameIndex(),
            GetPreviousOutputWeight(SampleTimer::GetHostFramePosition(), SampleTimer::x_oversample));
    }

    float GetInterpolatedValue(size_t channel, size_t hostSample, float previousOutputWeight) const
    {
        float output = m_output[channel];
        if (m_outputHostSample == hostSample)
        {
            output += (m_outputPrev[channel] - output) * previousOutputWeight;
        }

        return ToValue(output);
    }

    QuadFloat GetInterpolatedValue(size_t hostSample, float previousOutputWeight) const
    {
        QuadFloat output = m_output;
        if (m_outputHostSample == hostSample)
        {
            output += (m_outputPrev - output) * previousOutputWeight;
        }

        return m_bipolar ? output * 2.0f - 1.0f : output;
    }

    float GetLatestValue(size_t channel) const
    {
        return ToValue(m_output[channel]);
    }

    QuadFloat GetQuadValue() const
    {
        return m_bipolar ? m_output * 2.0f - QuadFloat::Splat(1.0f) : m_output;
    }

    static constexpr float x_log2Nine = 3.16992500144231236f;

    // Signed depth curve (9^|v| - 1) / 8 with v clamped to [-1, 1].
    //
    static QuadFloat ModulationDepthFromValue(const QuadFloat& value)
    {
        QuadFloat one = QuadFloat::Splat(1.0f);
        QuadFloat bipolar = QuadFloat::Min(one, QuadFloat::Max(-one, value));
        QuadFloat magnitude = ((bipolar.Abs() * x_log2Nine).Exp2() - one) / 8.0f;
        return magnitude.CopySign(bipolar);
    }

    static float ModulationDepthFromValue(float value)
    {
        return ModulationDepthFromValue(QuadFloat::Splat(value))[0];
    }

    void CopyToScene(size_t scene)
    {
        StateEncoderCell::CopyToScene(scene);
        SetActive(IsActive(), scene);
        SetForceUpdateRecursive();

        for (size_t i = 0; i < m_modulators.m_numActiveModulators; ++i)
        {
            GetModulator(i)->CopyToScene(scene);
        }

        for (size_t i = 0; i < m_modulators.m_numActiveGestures; ++i)
        {
            m_modulators.GetGesture(i)->CopyToScene(scene);
        }
    }

    void HandleShiftPress()
    {
        if (GetSelectedGestures().IsZero())
        {
            RevertToDefault(false);
            return;
        }
        else
        {
            for (size_t i = 0; i < x_numGestureParams; ++i)
            {
                if (GetSelectedGestures().Get(i))
                {
                    BankedEncoderCell* gestureCell = m_modulators.m_gestures[i].get();
                    if (gestureCell)
                    {
                        gestureCell->DeactivateGestureCurrentScene();
                    }
                }
            }
        }

        SetModulatorsAffectingRecursive();

        // The reset cleared this cell's modulation/gesture configuration, so its
        // affecting bitmask just went (partly) empty. Compute is change-driven and
        // an empty bitmask can never re-trigger it, so force one corrective
        // recompute — otherwise m_output stays frozen at the pre-reset value.
        // Mirrors RevertToDefault's SetForceUpdateRecursive + SetModulatorsAffecting.
        //
        SetForceUpdateRecursive();
    }

    void ZeroModulators(bool allScenes)
    {
        SetForceUpdateRecursive();
        for (size_t i = 0; i < m_modulators.m_numActiveModulators; ++i)
        {
            GetModulator(i)->SetValue(GetModulator(i)->GetNeutralNormalizedValue(), allScenes);
            GetModulator(i)->ZeroModulators(allScenes);
        }

        for (size_t i = 0; i < m_modulators.m_numActiveGestures; ++i)
        {
            BankedEncoderCell* gestureCell = m_modulators.GetGesture(i);
            gestureCell->SetValue(gestureCell->GetNeutralNormalizedValue(), allScenes);
            DeactivateGesture(m_modulators.GetGestureIndex(i), allScenes);
        }

        GarbageCollectModulators();
    }

    void DeactivateGesture(size_t gestureIx, bool allScenes)
    {
        if (!m_modulators.m_gestures[gestureIx])
        {
            return;
        }

        for (size_t s = 0; s < SceneManager::x_numScenes; ++s)
        {
            if (!allScenes && !m_context->m_sceneManager.IsSceneActive(s))
            {
                continue;
            }

            m_modulators.m_gestures[gestureIx]->SetActive(false, s);
        }
    }

    bool CanBeGarbageCollected()
    {
        if (m_type == EncoderType::GestureParam)
        {
            for (size_t i = 0; i < SceneManager::x_numScenes; ++i)
            {
                if (m_isActive[i])
                {
                    return false;
                }
            }

            return true;
        }
        else
        {
            return m_modulators.m_numActiveGestures == 0 && m_modulators.m_numActiveModulators == 0 && AllNeutral();
        }
    }

    void Compute(bool advanceState)
    {
        if (advanceState && m_samplesForceUpdate > 0)
        {
            MoveValuesTowardsTargets();
            if (m_samplesForceUpdate == TickDistributor::x_maxSamplesToDistribute)
            {
                SetModulatorsAffecting();
            }
        }

        ModulatorValues* modulatorValues = m_modulatorValues;
        bool blendChanged = modulatorValues->m_blendChanged;
        if (blendChanged)
        {
            SetState();
        }

        if (!m_connected)
        {
            if (m_depth == 0)
            {
                m_brightness = 0;
            }

        }
        else if (blendChanged ||
                 m_samplesForceUpdate ||
                 !m_modulatorsAffecting.Intersect(modulatorValues->m_changedModulators).IsZero() ||
                 !m_gesturesAffecting.Intersect(m_gestureValues->m_changedGestures).IsZero())
        {
            if (blendChanged ||
                m_samplesForceUpdate ||
                !m_gesturesAffecting.Intersect(m_gestureValues->m_changedGestures).IsZero())
            {
                m_modulators.ComputePostGestureValues(m_gestureValues, advanceState);
            }

            m_modulators.Compute(modulatorValues, advanceState);
        }

        if (advanceState && m_samplesForceUpdate > 0)
        {
            --m_samplesForceUpdate;
            bool settled = m_tickDistributor.IsDone();
            for (size_t i = 0; i < m_modulators.m_numActiveModulators && settled; ++i)
            {
                auto* child = m_modulators.GetModulator(i);
                settled = child->m_modulatorsAffecting.IsZero() || child->m_samplesForceUpdate == 0;
            }

            for (size_t i = 0; i < m_modulators.m_numActiveGestures && settled; ++i)
            {
                settled = m_modulators.GetGesture(i)->m_samplesForceUpdate == 0;
            }

            if (settled)
            {
                m_samplesForceUpdate = 0;
            }

            if (m_samplesForceUpdate == 0)
            {
                SetModulatorsAffecting();
            }
        }
    }

    JSON ToJSON(JsonArena& a)
    {
        JSON rootJ = a.Object();
        rootJ.SetNew("values", StateEncoderCell::ToJSON(a));
        if (m_modulators.m_numActiveModulators > 0)
        {
            JSON modulatorsJ = a.Array();
            for (size_t i = 0; i < x_numModulators; ++i)
            {
                if (m_modulators.m_modulators[i].get())
                {
                    modulatorsJ.AppendNew(m_modulators.m_modulators[i]->ToJSON(a));
                }
                else
                {
                    modulatorsJ.AppendNew(JSON::Null());
                }
            }

            rootJ.SetNew("modulators", modulatorsJ);
        }

        JSON gesturesJ = a.Array();
        bool hasGestures = false;
        for (size_t i = 0; i < x_numGestureParams; ++i)
        {
            if (m_modulators.m_gestures[i])
            {
                hasGestures = true;
                gesturesJ.AppendNew(m_modulators.m_gestures[i]->ToJSON(a));
            }
            else
            {
                gesturesJ.AppendNew(JSON::Null());
            }
        }

        if (hasGestures)
        {
            rootJ.SetNew("gestures", gesturesJ);
        }

        if (m_type == EncoderType::GestureParam)
        {
            JSON activeJ = a.Array();
            for (size_t i = 0; i < SceneManager::x_numScenes; ++i)
            {
                activeJ.AppendNew(a.Boolean(m_isActive[i]));
            }

            rootJ.SetNew("active", activeJ);
        }

        return rootJ;
    }

    void FromJSON(JSON rootJ)
    {
        if (m_depth == 0)
        {
            SynchronizePreparedState();
        }

        JSON valuesJ = rootJ.Get("values");
        if (!valuesJ.IsNull())
        {
            StateEncoderCell::FromJSON(valuesJ);
        }

        // Keep current values and ramp state for matching paths. Rebuild the
        // active indices from the loaded slots, including newly created paths.
        //
        JSON modulatorsJ = rootJ.Get("modulators");
        m_modulators.m_numActiveModulators = 0;
        for (size_t i = 0; i < x_numModulators; ++i)
        {
            m_modulators.m_activeModulators[i] = -1;
        }

        for (size_t i = 0; i < x_numModulators; ++i)
        {
            JSON modulatorJ = modulatorsJ.GetAt(i);
            auto& modulator = m_modulators.m_modulators[i];
            if (modulatorJ.IsNull())
            {
                modulator = nullptr;
            }
            else
            {
                if (!modulator.get())
                {
                    modulator = Make(m_context, this, i, BankedEncoderCell::EncoderType::ModulatorAmount);
                }

                modulator->FromJSON(modulatorJ);
                m_modulators.m_activeModulators[m_modulators.m_numActiveModulators++] = i;
            }
        }

        JSON gesturesJ = rootJ.Get("gestures");
        m_modulators.m_numActiveGestures = 0;
        for (size_t i = 0; i < x_numGestureParams; ++i)
        {
            m_modulators.m_activeGestures[i] = -1;
        }

        for (size_t i = 0; i < x_numGestureParams; ++i)
        {
            JSON gestureJ = gesturesJ.GetAt(i);
            auto& gesture = m_modulators.m_gestures[i];
            if (gestureJ.IsNull())
            {
                gesture = nullptr;
            }
            else
            {
                if (!gesture.get())
                {
                    gesture = Make(m_context, this, i, BankedEncoderCell::EncoderType::GestureParam);
                }

                gesture->FromJSON(gestureJ);
                m_modulators.m_activeGestures[m_modulators.m_numActiveGestures++] = i;
            }
        }

        JSON activeJ = rootJ.Get("active");
        if (!activeJ.IsNull())
        {
            for (size_t i = 0; i < SceneManager::x_numScenes; ++i)
            {
                m_isActive[i] = activeJ.GetAt(i).BooleanValue();
            }
        }

        GarbageCollectModulators();
        if (m_depth == 0)
        {
            SetModulatorsAffecting();
        }

        m_samplesForceUpdate = TickDistributor::x_maxSamplesToDistribute;
    }

    void FillModulators(SmartGridOneContext* context)
    {
        m_modulators.FillModulators(this, context);
        SetForceUpdateRecursive();
    }

    void GarbageCollectModulators()
    {
        m_modulators.GarbageCollect();
    }

    void SetStateRecursive()
    {
        if (!m_parent)
        {
            SynchronizePreparedState();
        }

        SetState();
        m_modulators.SetAllStates();
        bool settled = m_tickDistributor.IsDone();
        for (size_t i = 0; i < m_modulators.m_numActiveModulators && settled; ++i)
        {
            settled = m_modulators.GetModulator(i)->m_samplesForceUpdate == 1;
        }

        for (size_t i = 0; i < m_modulators.m_numActiveGestures && settled; ++i)
        {
            settled = m_modulators.GetGesture(i)->m_samplesForceUpdate == 1;
        }

        // A settled tree needs one fresh evaluation after a scene change.
        // Trees with moving values retain the complete ramp update window.
        //
        m_samplesForceUpdate = settled ? 1 : TickDistributor::x_maxSamplesToDistribute;
        if (settled)
        {
            SetModulatorsAffecting();
        }
    }

    bool IsActive()
    {
        if (m_type != EncoderType::GestureParam)
        {
            return true;
        }
        else
        {
            return (m_context->m_sceneManager.Scene2Active() && m_isActive[m_context->m_sceneManager.m_scene2])
                || (m_context->m_sceneManager.Scene1Active() && m_isActive[m_context->m_sceneManager.m_scene1]);
        }
    }

    bool IsActiveBothScenes()
    {
        return (!m_context->m_sceneManager.Scene2Active() || m_isActive[m_context->m_sceneManager.m_scene2])
            && (!m_context->m_sceneManager.Scene1Active() || m_isActive[m_context->m_sceneManager.m_scene1]);
    }

    void ToggleActive()
    {
        if (m_context->m_sceneManager.Scene2Active())
        {
            m_isActive[m_context->m_sceneManager.m_scene2] = !m_isActive[m_context->m_sceneManager.m_scene2];
        }
        
        if (m_context->m_sceneManager.Scene1Active())
        {
            m_isActive[m_context->m_sceneManager.m_scene1] = !m_isActive[m_context->m_sceneManager.m_scene1];
        }
    }

    void SetActive(bool active, int scene)
    {
        m_isActive[scene] = active;
        if (m_type == EncoderType::GestureParam)
        {
            m_context->m_paramEventLogger.RecordEncoderActivate(this, scene);
        }
    }

    void SetActive(bool active)
    {
        if (m_context->m_sceneManager.Scene2Active())
        {
            if (active && !m_isActive[m_context->m_sceneManager.m_scene2])
            {
                CaptureCurrentValue(m_parent->m_values[m_context->m_sceneManager.m_scene2],
                    m_context->m_sceneManager.m_scene2);
                SetAndRecordValue(m_parent->m_targets[m_context->m_sceneManager.m_scene2],
                    m_context->m_sceneManager.m_scene2);
                SetState();
            }

            SetActive(active, m_context->m_sceneManager.m_scene2);
        }
        
        if (m_context->m_sceneManager.Scene1Active())
        {
            if (active && !m_isActive[m_context->m_sceneManager.m_scene1])
            {
                CaptureCurrentValue(m_parent->m_values[m_context->m_sceneManager.m_scene1],
                    m_context->m_sceneManager.m_scene1);
                SetAndRecordValue(m_parent->m_targets[m_context->m_sceneManager.m_scene1],
                    m_context->m_sceneManager.m_scene1);
                SetState();
            }

            SetActive(active, m_context->m_sceneManager.m_scene1);
        }
    }

    void DeactivateGestureCurrentScene()
    {
        if (m_context->m_sceneManager.Scene2Active())
        {
            SetActive(false, m_context->m_sceneManager.m_scene2);
        }
        
        if (m_context->m_sceneManager.Scene1Active())
        {
            SetActive(false, m_context->m_sceneManager.m_scene1);
        }
    }

    // Recursively deactivates the specified gesture for the current scene(s)
    //
    void ClearGesture(int gesture)
    {
        if (m_modulators.m_gestures[gesture])
        {
            BankedEncoderCell* gestureCell = m_modulators.m_gestures[gesture].get();
            if (m_context->m_sceneManager.Scene2Active())
            {
                gestureCell->SetActive(false, m_context->m_sceneManager.m_scene2);
            }

            if (m_context->m_sceneManager.Scene1Active())
            {
                gestureCell->SetActive(false, m_context->m_sceneManager.m_scene1);
            }
        }

        for (size_t i = 0; i < m_modulators.m_numActiveModulators; ++i)
        {
            GetModulator(i)->ClearGesture(gesture);
        }
    }

    void SetModulatorsAffecting()
    {
        if (m_depth == 0)
        {
            ++m_evaluationRevision;
        }

        m_modulatorsAffecting.Clear();

        for (size_t i = 0; i < m_modulators.m_numActiveModulators; ++i)
        {
            GetModulator(i)->SetModulatorsAffecting();
            m_modulatorsAffecting = GetModulator(i)->m_modulatorsAffecting.Union(m_modulatorsAffecting);
        }

        if (m_depth > 0)
        {
            if (!m_modulatorsAffecting.IsZero() || !IsNeutralCurrentScene())
            {
                m_modulatorsAffecting.Set(m_index, true);
            }
        }

        int lastAffectedModulator = m_modulators.m_numActiveModulators - 1;
        for (int i = m_modulators.m_numActiveModulators - 1; i >= 0; --i)
        {
            if (GetModulator(i)->m_modulatorsAffecting.IsZero())
            {
                std::swap(m_modulators.m_activeModulators[i], m_modulators.m_activeModulators[lastAffectedModulator]);
                --lastAffectedModulator;
            }
        }

        m_gesturesAffecting.Clear();
        for (size_t i = 0; i < m_modulators.m_numActiveGestures; ++i)
        {
            if (m_modulators.GetGesture(i)->IsActive())
            {
                m_gesturesAffecting.Set(m_modulators.GetGestureIndex(i), true);
                if (m_type == EncoderType::ModulatorAmount)
                {
                    m_modulatorsAffecting.Set(m_index, true);
                }
            }
        }

        for (size_t i = 0; i < m_modulators.m_numActiveModulators; ++i)
        {
            m_gesturesAffecting = m_gesturesAffecting.Union(GetModulator(i)->m_gesturesAffecting);
        }
    }

    void PrintStateRecursive(int indent)
    {
        std::string indentString(indent, ' ');
        if (m_depth == 0)
        {
            INFO("--------------------------------");
        }

        INFO("%sEncoder %d banked value: %f modulators affecting 0x%04x, gestures affecting 0x%04x",
            indentString.c_str(), m_index, m_bankedValue,
            m_modulatorsAffecting.m_bits, m_gesturesAffecting.m_bits);

        for (int i = 0; i < m_modulators.m_numActiveModulators; ++i)
        {
            GetModulator(i)->PrintStateRecursive(indent + 2);
        }

        if (m_depth == 0)
        {
            INFO("--------------------------------");
        }
    }

    void SetModulatorsAffectingRecursive();

    SharedEncoderState* GetSharedEncoderState()
    {
        return m_sharedEncoderState;
    }

    BitSet16 GetSelectedGestures()
    {
        return m_gestureValues->m_selectedGestures;
    }
        
    // Keep the state touched by each prepared host frame together, before the
    // editable modulation tree and UI metadata.
    //
    size_t m_evaluationRevision = 0;
    size_t m_outputHostSample;
    QuadFloat m_output;
    QuadFloat m_outputPrev;
    QuadFloat m_maxValue;
    QuadFloat m_minValue;
    float m_preparedBlend = 0;
    float m_gestureWeightSum;
    float m_brightness;
    BitSet16 m_modulatorsAffecting;
    BitSet16 m_gesturesAffecting;
    bool m_preparedValues = false;
    bool m_connected;

    BankedEncoderCell* m_parent;
    size_t m_preparedScene1 = 0;
    size_t m_preparedScene2 = 1;
    SharedEncoderState* m_sharedEncoderState;
    ModulatorValues* m_modulatorValues;
    GestureValues* m_gestureValues;
    Color m_color;
    const char* m_name;
    const char* m_shortName;
    Modulators m_modulators;
    int m_depth;
    int m_index;
    float m_bankedValue;
    float m_postGestureValue;
    float m_defaultValue;
    float m_effectiveModulatorWeight;
    BankedEncoderCell::EncoderType m_type;
    bool m_isActive[SceneManager::x_numScenes];
    int m_switchValues;
};

inline SegmentedAllocator<BankedEncoderCell, BankedEncoderCell::x_encoderPoolSize> BankedEncoderCell::s_allocator;

using EncoderPtr = PoolPtr<BankedEncoderCell, BankedEncoderCell::x_encoderPoolSize>;

template <typename... Args>
EncoderPtr MakeEncoder(Args&&... args)
{
    return MakePooled(BankedEncoderCell::s_allocator, std::forward<Args>(args)...);
}

struct EncoderBankInternal : public EncoderGrid
{
    SmartGridOneContext* m_context;
    BankedEncoderCell* m_baseCell[4][4];
    BankedEncoderCell* m_selected;
    size_t m_visibleRevision = 0;

    void SetVisible(int x, int y, EncoderCell* cell)
    {
        EncoderGrid::SetVisible(x, y, cell);
        ++m_visibleRevision;
    }

    EncoderBankInternal()
        : m_context(nullptr)
        , m_selected(nullptr)
    {
    }

    void Init(SmartGridOneContext* context)
    {
        m_context = context;

        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                m_baseCell[i][j] = nullptr;
                SetVisible(i, j, nullptr);
            }
        }
    }

    void PlaceEncoder(int x, int y, BankedEncoderCell* encoder)
    {
        m_baseCell[x][y] = encoder;
        if (!m_selected)
        {
            SetVisible(x, y, encoder);
        }
    }

    void SetAsDefault()
    {
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                if (m_baseCell[i][j])
                {
                    m_baseCell[i][j]->SetDefaultValue();
                }
            }
        }
    }

    void RevertToDefault(bool allScenes)
    {
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                if (m_baseCell[i][j])
                {
                    m_baseCell[i][j]->RevertToDefault(allScenes);
                }
            }
        }
    }

    BankedEncoderCell* GetBase(int i, int j)
    {
        return m_baseCell[i][j];
    }

    void CopyToScene(int scene)
    {
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                if (m_baseCell[i][j])
                {
                    m_baseCell[i][j]->CopyToScene(scene);
                }
            }
        }
    }

    void SetAllModulatorsAffecting()
    {
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                BankedEncoderCell* cell = GetBase(i, j);
                if (cell)
                {
                    cell->SetModulatorsAffecting();
                }
            }
        }
    }

    BitSet16 GetGesturesAffecting()
    {
        BitSet16 gestures;
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                BankedEncoderCell* cell = GetBase(i, j);
                if (cell)
                {
                    gestures = gestures.Union(cell->m_gesturesAffecting);
                }
            }
        }

        return gestures;
    }

    void ClearGesture(int gesture)
    {
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                BankedEncoderCell* cell = GetBase(i, j);
                if (cell)
                {
                    cell->ClearGesture(gesture);
                    // Deactivating the gesture empties part of the cell's affecting
                    // bitmask; Compute is change-driven and can't re-trigger off an
                    // empty mask, so force a corrective recompute or the encoder
                    // stays frozen at its pre-clear gestured value. (Unlike the
                    // scene-change caller of SetAllModulatorsAffecting, the gesture
                    // delete has no bulk refresh to set force-update for us.)
                    //
                    cell->SetForceUpdateRecursive();
                }
            }
        }

        SetAllModulatorsAffecting();
    }

    void HandleChangedSceneManager()
    {
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                BankedEncoderCell* cell = GetBase(i, j);
                if (cell)
                {
                    cell->SetStateRecursive();
                }
            }
        }
    }

    void HandleChangedSceneManagerScene()
    {
        SetAllModulatorsAffecting();
    }

    std::pair<int, int> ModulatorIndexToXY(int index)
    {
        return std::make_pair(index % 4, index / 4);
    }

    void MakeSelection(int x, int y, BankedEncoderCell* cell)
    {
        if (!cell)
        {
            return;
        }

        cell->FillModulators(m_context);
        m_selected = cell;
        SetVisible(3, 3, m_selected);
        for (size_t i = 0; i < BankedEncoderCell::x_numModulators; ++i)
        {
            auto xy = ModulatorIndexToXY(i);
            SetVisible(xy.first, xy.second, m_selected->m_modulators.m_modulators[i].get());
        }

        m_selected->SetModulatorsAffecting();
    }

    void Deselect()
    {
        if (m_selected)
        {
            m_selected->GarbageCollectModulators();
            for (int i = 0; i < 4; ++i)
            {
                for (int j = 0; j < 4; ++j)
                {
                    BankedEncoderCell* cell = m_baseCell[i][j];
                    SetVisible(i, j, cell);
                    if (cell)
                    {
                        cell->SetModulatorsAffecting();
                    }
                }
            }

            m_selected = nullptr;
        }
    }

    virtual void HandlePress(int x, int y) override
    {
        BankedEncoderCell* cell = static_cast<BankedEncoderCell*>(GetVisible(x, y));
        if (!cell || !cell->m_sharedEncoderState)
        {
            return;
        }

        if (m_context->m_sceneManager.m_shift)
        {
            cell->HandleShiftPress();
            if (m_selected == cell)
            {
                MakeSelection(x, y, cell);
            }
        }
        else if (m_selected && x == 3 && y == 3)
        {
            Deselect();
        }
        else
        {
            MakeSelection(x, y, cell);
        }
    }

    void ToJSON(JsonArena& a, JSON& rootJ)
    {
        for (size_t i = 0; i < 4; ++i)
        {
            for (size_t j = 0; j < 4; ++j)
            {
                BankedEncoderCell* cell = GetBase(i, j);
                if (cell && cell->m_name)
                {
                    JSON paramJ = cell->ToJSON(a);
                    rootJ.SetNew(cell->m_name, paramJ);
                }
            }
        }
    }

    void FromJSON(JSON rootJ)
    {
        // Leave modulator-selection mode before loading. While selected, the
        // visible grid points at the selected cell's modulator sub-cells; a load
        // rebuilds those modulators, leaving the visible pointers dangling (a
        // later encoder message would deref a stale/unwired cell). Deselecting
        // first restores the visible grid to the base cells.
        //
        Deselect();

        for (size_t i = 0; i < 4; ++i)
        {
            for (size_t j = 0; j < 4; ++j)
            {
                BankedEncoderCell* cell = GetBase(i, j);
                if (cell && cell->m_name)
                {
                    JSON paramJ = rootJ.Get(cell->m_name);
                    if (!paramJ.IsNull())
                    {
                        cell->FromJSON(paramJ);
                    }
                }
            }
        }
    }

    float GetValue(size_t i, size_t j, size_t channel)
    {
        BankedEncoderCell* cell = GetBase(i, j);
        if (cell)
        {
            return cell->GetValue(channel);
        }

        return 0.0f;
    }

    virtual void Apply(MessageIn msg) override
    {
        if (msg.m_mode == MessageIn::Mode::EncoderIncDec)
        {
            BankedEncoderCell* cell = static_cast<BankedEncoderCell*>(GetVisible(msg.m_x, msg.m_y));
            if (cell && cell->m_sharedEncoderState)
            {
                cell->HandleIncDec(msg.m_timestamp, msg.m_amount, m_context->m_sceneManager.m_fineTune);
            }
        }
        else if (msg.m_mode == MessageIn::Mode::EncoderExponentialDelta)
        {
            if (msg.m_amount < 0 || msg.m_amount > 127 || msg.m_amount == 64)
            {
                return;
            }

            BankedEncoderCell* cell = static_cast<BankedEncoderCell*>(GetVisible(msg.m_x, msg.m_y));
            if (cell && cell->m_sharedEncoderState)
            {
                const auto delta = static_cast<float>(ExponentialEncoderDelta::Decode(static_cast<uint8_t>(msg.m_amount)));
                cell->Increment(EncoderCell::ScaleTurnDelta(delta, m_context->m_sceneManager.m_fineTune));
            }
        }
        else if (msg.m_mode == MessageIn::Mode::EncoderSet)
        {
            // Deterministic absolute set of the BASE banked value for the
            // current scene blend. Unlike EncoderIncDec, this does NOT
            // depend on msg.m_timestamp (no acceleration) and does not simulate
            // gestures. If the cell has active gesture weighting, the final
            // output may differ from the base value. Mirrors RevertToDefault's
            // bookkeeping (SetForceUpdateRecursive + SetModulatorsAffectingRecursive) so
            // UI state and downstream compute stay coherent.
            //
            BankedEncoderCell* cell = static_cast<BankedEncoderCell*>(GetVisible(msg.m_x, msg.m_y));
            if (cell && cell->m_sharedEncoderState)
            {
                cell->SetToValue(msg.SetValueFloat());
                cell->SetForceUpdateRecursive();
                cell->SetModulatorsAffectingRecursive();
            }
        }
        else if (msg.m_mode == MessageIn::Mode::EncoderPush)
        {
            HandlePress(msg.m_x, msg.m_y);
        }
    }

    void PopulateUIState(EncoderBankUIState* uiState)
    {
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                BankedEncoderCell* cell = static_cast<BankedEncoderCell*>(GetVisible(i, j));

                auto& encoderState = uiState->m_states[i][j];
                encoderState.m_weightsRevision.fetch_add(1);
                for (size_t voice = 0; voice < EncoderUIState::x_maxVoices; ++voice)
                {
                    uiState->SetSpread(i, j, voice, 0.0f);
                }

                float weights[EncoderUIState::x_maxVoices][EncoderUIState::x_numModulators]{};
                auto* shared = cell ? cell->GetSharedEncoderState() : nullptr;
                size_t numVoices = shared ? shared->m_numVoices : 0;
                encoderState.m_modulatorGroup.store(cell && cell->m_modulatorValues
                    ? cell->m_modulatorValues->m_groupIx : static_cast<size_t>(-1));
                uiState->SetMode(i, j, shared ? static_cast<SmartGridOne::EncoderBankMode>(shared->m_modeIx)
                    : SmartGridOne::EncoderBankMode::NumModes);
                uiState->SetNumVoices(i, j, static_cast<int>(numVoices));
                if (cell && cell->m_connected)
                {
                    cell->SynchronizePreparedState();

                    // Publish current direct depths, including scene/gesture and
                    // depth modulation. Scope samples already include source amplitude.
                    //
                    for (size_t route = 0; route < cell->m_modulators.m_numActiveModulators; ++route)
                    {
                        auto* amount = cell->GetModulator(route);
                        if (!amount->m_modulatorsAffecting.IsZero())
                        {
                            for (size_t voice = 0; voice < numVoices; ++voice)
                            {
                                weights[voice][amount->m_index] =
                                    BankedEncoderCell::ModulationDepthFromValue(amount->GetLatestValue(voice));
                            }
                        }
                    }

                    uiState->SetConnected(i, j, true);
                    uiState->SetEncoderType(i, j, cell->m_type);
                    uiState->SetIndex(i, j, cell->m_index);
                    uiState->SetBipolar(i, j, cell->m_bipolar);
                    uiState->SetColor(i, j, cell->GetSquareColor());
                    uiState->SetBrightness(i, j, cell->GetBrightness());
                    bool neutralDepth = cell->m_type == BankedEncoderCell::EncoderType::ModulatorAmount &&
                        cell->m_modulatorsAffecting.IsZero();
                    for (size_t k = 0; k < numVoices; ++k)
                    {
                        float value = neutralDepth ? cell->GetNeutralNormalizedValue() : cell->m_output[k];
                        uiState->SetValue(i, j, k, value);
                        uiState->SetMinValue(i, j, k, neutralDepth ? value : cell->m_minValue[k]);
                        uiState->SetMaxValue(i, j, k, neutralDepth ? value : cell->m_maxValue[k]);
                    }

                    uiState->SetModulatorsAffecting(i, j, cell->m_modulatorsAffecting);
                    uiState->SetGesturesAffecting(i, j, cell->m_gesturesAffecting);
                    uiState->SetSwitchValues(i, j, cell->m_switchValues);
                }
                else
                {
                    uiState->SetConnected(i, j, false);
                    uiState->SetEncoderType(i, j, BankedEncoderCell::EncoderType::BaseParam);
                    uiState->SetIndex(i, j, -1);
                    uiState->SetBipolar(i, j, false);
                    uiState->SetBrightness(i, j, 0);
                    for (size_t k = 0; k < EncoderUIState::x_maxVoices; ++k)
                    {
                        uiState->SetValue(i, j, k, 0);
                        uiState->SetMinValue(i, j, k, 0);
                        uiState->SetMaxValue(i, j, k, 0);
                    }

                    uiState->SetModulatorsAffecting(i, j, BitSet16());
                    uiState->SetGesturesAffecting(i, j, BitSet16());
                    uiState->SetSwitchValues(i, j, 0);
                }

                uiState->SetShortName(i, j, cell ? cell->m_shortName : nullptr);
                for (size_t voice = 0; voice < EncoderUIState::x_maxVoices; ++voice)
                {
                    for (size_t modulator = 0; modulator < EncoderUIState::x_numModulators; ++modulator)
                    {
                        encoderState.m_modulatorWeights[voice][modulator].store(weights[voice][modulator]);
                    }
                }

                encoderState.m_weightsRevision.fetch_add(1);
            }
        }
    }
};

inline void BankedEncoderCell::SetModulatorsAffectingRecursive()
{
    BankedEncoderCell* cell = this;
    while (cell->m_parent)
    {
        cell = cell->m_parent;
    }

    cell->SetModulatorsAffecting();
}

}

inline ParamEvent ParamEvent::MkEncoderSet(SmartGrid::StateEncoderCell* stateEncoderCell, int scene, size_t sample)
{
    SmartGrid::BankedEncoderCell* cell = static_cast<SmartGrid::BankedEncoderCell*>(stateEncoderCell);
    if (cell->m_depth > x_maxEncoderPath)
    {
        return ParamEvent{};
    }

    ParamEvent event{};
    event.m_type = ParamEvent::Type::EncoderSet;
    event.m_sample = sample;
    event.m_isGesture = cell->m_type == SmartGrid::BankedEncoderCell::EncoderType::GestureParam;
    event.m_scene = scene;
    event.m_valueLen = sizeof(float);
    const float value = cell->ToValue(cell->m_targets[scene]);
    std::memcpy(event.m_value, &value, sizeof(float));

    while (cell->m_depth > 0)
    {
        event.m_encoderPath[cell->m_depth - 1] = static_cast<int>(cell->m_index)
            | (cell->m_type == SmartGrid::BankedEncoderCell::EncoderType::GestureParam ? 0x80 : 0);
        cell = cell->m_parent;
    }

    event.m_name = cell->m_name;
    return event;
}

inline ParamEvent ParamEvent::MkEncoderActivate(SmartGrid::BankedEncoderCell* cell, int scene, size_t sample)
{
    if (cell->m_depth > x_maxEncoderPath)
    {
        return ParamEvent{};
    }

    assert(cell->m_type == SmartGrid::BankedEncoderCell::EncoderType::GestureParam);
    ParamEvent event{};
    event.m_type = ParamEvent::Type::EncoderActivate;
    event.m_sample = sample;
    event.m_scene = scene;
    event.m_valueLen = sizeof(bool);
    std::memcpy(event.m_value, &cell->m_isActive[scene], sizeof(bool));
    event.m_gesture = cell->m_index;

    while (cell->m_depth > 0)
    {
        event.m_encoderPath[cell->m_depth - 1] = static_cast<int>(cell->m_index)
            | (cell->m_type == SmartGrid::BankedEncoderCell::EncoderType::GestureParam ? 0x80 : 0);
        cell = cell->m_parent;
    }

    event.m_name = cell->m_name;
    return event;
}
