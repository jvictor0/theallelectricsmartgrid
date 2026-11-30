#pragma once

#include <JuceHeader.h>
#include "NonagonWrapper.hpp"
#include "VoiceMachineEnums.hpp"

struct VoiceConfigComponent : public juce::Component
{
    NonagonWrapper* m_nonagon;

    explicit VoiceConfigComponent(NonagonWrapper* nonagon)
        : m_nonagon(nonagon)
    {
    }

    void paint(juce::Graphics& g) override
    {
        using Row = SquiggleBoyConfigGrid::Row;
        const auto selected = m_nonagon->GetVoiceConfigRow();
        auto* ui = m_nonagon->GetSquiggleBoyUIState();
        const size_t track = std::min(ui->m_activeTrack.load(), SquiggleBoy::x_numTracks - 1);
        const auto source = ui->m_voiceSourceUIState[track * SquiggleBoy::x_voicesPerTrack].m_sourceMachine.load();
        const auto filter = ui->m_voiceFilterUIState[track].m_filterMachine.load();
        const juce::String labels[] = {"Source machine", "Filter machine", "Input config", "Deep vocoder"};
        const juce::String values[] = {VoiceMachine::ToString(source), VoiceMachine::ToString(filter), "Position / mute", "Input sends"};

        auto bounds = getLocalBounds();
        g.fillAll(juce::Colours::black);
        const int count = static_cast<int>(Row::Count);
        const int rowHeight = bounds.getHeight() / count;
        const int padding = std::max(2, bounds.getWidth() / 32);
        g.setFont(juce::FontOptions(std::min(19.0f, rowHeight * 0.55f)));
        for (int i = 0; i < count; ++i)
        {
            auto row = bounds.removeFromTop(i + 1 == count ? bounds.getHeight() : rowHeight);
            if (i == static_cast<int>(selected))
            {
                g.setColour(juce::Colour(0xff223b45));
                g.fillRect(row);
            }

            g.setColour(juce::Colours::white);
            auto label = row.removeFromLeft(row.getWidth() * 47 / 100);
            g.drawFittedText(labels[i], label.reduced(padding, 0), juce::Justification::centredLeft, 2);
            g.drawFittedText(values[i], row.reduced(padding, 0), juce::Justification::centredLeft, 2);
        }
    }
};
