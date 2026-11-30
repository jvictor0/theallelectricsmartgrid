#include "MainComponent.h"
#include "AsyncLogger.hpp"

//==============================================================================
MainComponent::MainComponent()
    : m_configPage(nullptr)
    , m_filePage(nullptr)
    , m_wrldBuildrGrid(nullptr)
    , m_configButton("Config")
    , m_backButton("Back")
    , m_fileButton("File")
    , m_showingConfig(false)
    , m_showingFile(false)
{
    juce::File logsDir = FileManager::GetLogsDirectory();
    AsyncLogQueue::s_instance.ConfigureLogDirectory(logsDir.getFullPathName().toUTF8().getAddress());
    setSize (1000, 700);
    
    // Set up config button
    m_configButton.setButtonText("Config");
    m_configButton.setSize(50, 50);
    m_configButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkgrey);
    m_configButton.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    m_configButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    m_configButton.setColour(juce::TextButton::buttonOnColourId, juce::Colours::lightgrey);
    m_configButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkgrey);
    m_configButton.onClick = [this]() { OnConfigButtonClicked(); };
    addAndMakeVisible(m_configButton);
    
    // Set up back button
    m_backButton.setSize(80, 30);
    m_backButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkgrey);
    m_backButton.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    m_backButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    m_backButton.onClick = [this]() { OnBackButtonClicked(); };
    addAndMakeVisible(m_backButton);
    m_backButton.setVisible(false);
    
    // Set up file button
    m_fileButton.setSize(50, 50);
    m_fileButton.setColour(juce::TextButton::buttonColourId, juce::Colours::darkgrey);
    m_fileButton.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    m_fileButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    m_fileButton.setColour(juce::TextButton::buttonOnColourId, juce::Colours::lightgrey);
    m_fileButton.onClick = [this]() { OnFileButtonClicked(); };
    addAndMakeVisible(m_fileButton);
    
    // Set up CPU label
    m_cpuLabel.setSize(50, 50);
    m_cpuLabel.setText("0%", juce::dontSendNotification);
    m_cpuLabel.setJustificationType(juce::Justification::centred);
    m_cpuLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    m_cpuLabel.setColour(juce::Label::backgroundColourId, juce::Colours::darkgrey);
    addAndMakeVisible(m_cpuLabel);

    // Set up world builder grid
    m_wrldBuildrGrid = std::make_unique<WrldBuildrComponent>(&m_nonagon);
    addAndMakeVisible(m_wrldBuildrGrid.get());
    m_wrldBuildrVisualizerPage = std::make_unique<WrldBuildrVisualizerPage>(&m_nonagon);
    addChildComponent(m_wrldBuildrVisualizerPage.get());
    
    // Ensure config page starts closed
    m_showingConfig = false;

    m_fileManager.SetDefaultRecordingDirectory();
    LoadConfig();
    m_nonagon.m_midiSender.m_inputTrimWriter.store(&SetAudioInputTrim, std::memory_order_release);
    for (auto* type : m_deviceManager.getAvailableDeviceTypes())
    {
        type->addListener(this);
    }

    OpenAudioDevice();

    // Keep UI housekeeping at 60 Hz; painting has its own 30 FPS deadline.
    //
    startTimer(1000 / 60);


    // Force initial layout calculation after everything is set up
    resized();
    
    // Ensure the component is properly sized and laid out
    setSize(1000, 700);
    resized();
    
    // Trigger a repaint to ensure everything is drawn correctly
    repaint();
}

MainComponent::~MainComponent()
{
    stopTimer();
    for (auto* type : m_deviceManager.getAvailableDeviceTypes())
    {
        type->removeListener(this);
    }

    m_syncPage.reset();
    CloseAudioDevice();
    m_nonagon.ClearLEDs();
}

//==============================================================================
void MainComponent::paint (juce::Graphics& g)
{
    m_nonagon.GetSquiggleBoyUIState()->AcceptScopeSamples();

    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    if (!m_showingConfig)
    {
        g.setFont (juce::FontOptions (24.0f));
        g.setColour (juce::Colours::white);
        g.drawText ("SmartGrid One", getLocalBounds().removeFromTop(100), juce::Justification::centred, true);
        
        g.setFont (juce::FontOptions (16.0f));
        g.drawText ("Click the gear icon to configure launchpads", getLocalBounds().removeFromTop(150), juce::Justification::centred, true);
    }
}

void MainComponent::resized()
{
    auto bounds = getLocalBounds();
    bool showingHome = !m_showingConfig && !m_showingFile;
    bool showingVisualizer = showingHome && m_nonagon.m_wrldBldr.IsOpen();
    if (m_wrldBuildrVisualizerPage)
    {
        m_wrldBuildrVisualizerPage->setVisible(showingVisualizer);
    }

    if (m_wrldBuildrGrid)
    {
        m_wrldBuildrGrid->setVisible(showingHome && !showingVisualizer);
    }

    // The connected page places its status controls in the top strip.
    //
    auto rightPanel = showingVisualizer ? juce::Rectangle<int>() : bounds.removeFromRight(50);
    
    // Config button in top right
    m_configButton.setBounds(rightPanel.removeFromTop(50));
    
    // File button directly below config button, same size
    m_fileButton.setBounds(rightPanel.removeFromTop(50));
    
    // CPU label below file button, same size
    m_cpuLabel.setBounds(rightPanel.removeFromTop(50));
    
    // Back button in top left (only visible when showing config or file)
    if (m_showingConfig || m_showingFile)
    {
        m_backButton.setBounds(bounds.removeFromLeft(100).removeFromTop(50));
    }
    
    // Show appropriate page
    if (m_configPage && m_showingConfig)
    {
        m_configPage->setBounds(bounds);
    }
    else if (m_syncPage)
    {
        m_syncPage->setBounds(bounds);
    }
    else if (m_filePage && m_showingFile)
    {
        m_filePage->setBounds(bounds);
    }
    else if (m_wrldBuildrVisualizerPage && showingVisualizer)
    {
        m_wrldBuildrVisualizerPage->setBounds(bounds);
        m_wrldBuildrVisualizerPage->LayoutStatusButtons(m_fileButton, m_configButton);
    }
    else if (m_wrldBuildrGrid && !m_showingConfig && !m_showingFile)
    {
        // Let the world builder grid handle its own sizing and positioning
        //
        m_wrldBuildrGrid->setBounds(bounds);
    }
    
    // Show patch chooser as overlay if visible
    //
    if (m_patchChooser && m_patchChooser->isVisible())
    {
        // Center it on screen
        //
        auto chooserBounds = bounds.reduced(bounds.getWidth() / 4, bounds.getHeight() / 4);
        m_patchChooser->setBounds(chooserBounds);
    }
    
    // Show version chooser as overlay if visible
    //
    if (m_versionChooser && m_versionChooser->isVisible())
    {
        // Center it on screen
        //
        auto chooserBounds = bounds.reduced(bounds.getWidth() / 4, bounds.getHeight() / 4);
        m_versionChooser->setBounds(chooserBounds);
    }
}

//==============================================================================
void MainComponent::OnConfigButtonClicked()
{
    if (!m_configPage)
    {
        m_configPage = std::make_unique<ConfigPage>(&m_nonagon, &m_configuration, &m_deviceManager,
            [this]() -> juce::String
            {
#if JUCE_IOS
                if (auto* device = dynamic_cast<juce::iOSAudioIODevice*>(m_deviceManager.getCurrentAudioDevice()))
                {
                    return device->ResetAudio();
                }
#endif

                return "No iOS audio device available to reset.";
            });
        addAndMakeVisible(m_configPage.get());
    }
    
    m_showingConfig = true;
    m_showingFile = false;
    m_configButton.setVisible(false);
    m_fileButton.setVisible(false);
    m_backButton.setVisible(true);
    
    if (m_configPage)
    {
        m_configPage->setVisible(true);
    }
    
    if (m_filePage)
    {
        m_filePage->setVisible(false);
    }
    
    if (m_wrldBuildrGrid)
    {
        m_wrldBuildrGrid->setVisible(false);
    }
    
    resized();
    repaint();
}

void MainComponent::OnBackButtonClicked()
{
    if (m_syncPage)
    {
        m_syncPage.reset();
        m_filePage->setVisible(true);
        resized();
        repaint();
        return;
    }

    bool shouldRestartAudio = false;

    if (m_configPage)
    {
        shouldRestartAudio = m_configPage->AudioDeviceConfigurationChanged();

        if (shouldRestartAudio)
        {
            m_configPage->ApplyAudioConfiguration();
        }
    }

    m_showingConfig = false;
    m_showingFile = false;
    m_configButton.setVisible(true);
    m_fileButton.setVisible(true);
    m_backButton.setVisible(false);
    
    if (m_configPage)
    {
        removeChildComponent(m_configPage.get());
        m_configPage.reset();
    }
    
    if (m_filePage)
    {
        removeChildComponent(m_filePage.get());
        m_filePage.reset();
    }
    
    if (m_wrldBuildrGrid)
    {
        m_wrldBuildrGrid->setVisible(true);
    }
    
    resized();
    repaint();

    if (shouldRestartAudio)
    {
        RestartAudioDeviceForConfiguration();
    }

    SaveConfig();
}

void MainComponent::OpenAudioDevice()
{
    juce::AudioDeviceManager::AudioDeviceSetup setup;
    setup.sampleRate = static_cast<double>(SampleTimer::x_hostSampleRate);
    setup.bufferSize = x_requiredBlockFrames;
    setup.inputDeviceName = m_configuration.m_audioInputDeviceName;
    setup.outputDeviceName = m_configuration.m_audioOutputDeviceName;
    setup.useDefaultInputChannels = true;
    setup.useDefaultOutputChannels = true;

    const auto error = m_deviceManager.initialise(
        static_cast<int>(SourceMixer::x_numPhysicalInputChannels), 7, nullptr, false, {}, &setup);
    if (error.isNotEmpty())
    {
        INFO("Audio initialization failed: %s", error.toRawUTF8());
        return;
    }

    auto* device = m_deviceManager.getCurrentAudioDevice();
    if (device == nullptr || !AudioCallbackDiagnostics::CanRender(device->getCurrentSampleRate())
        || device->getCurrentBufferSizeSamples() != x_requiredBlockFrames)
    {
        INFO("Audio initialization rejected: actual_rate=%.0f actual_frames=%d required_rate=%zu required_frames=%d",
            device != nullptr ? device->getCurrentSampleRate() : 0.0,
            device != nullptr ? device->getCurrentBufferSizeSamples() : 0,
            SampleTimer::x_hostSampleRate, x_requiredBlockFrames);
        m_deviceManager.closeAudioDevice();
        return;
    }

    INFO("Audio setup requested_rate=%.0f requested_frames=%d actual_rate=%.0f actual_frames=%d inputs=%d outputs=%d",
        setup.sampleRate, setup.bufferSize, device->getCurrentSampleRate(),
        device->getCurrentBufferSizeSamples(),
        device->getActiveInputChannels().countNumberOfSetBits(),
        device->getActiveOutputChannels().countNumberOfSetBits());

    m_deviceManager.addAudioCallback(&m_audioSourcePlayer);
    RefreshInputTrimTarget();
    m_audioSourcePlayer.setSource(this);
}

void MainComponent::CloseAudioDevice()
{
    m_nonagon.m_midiSender.SetInputTrimTarget(0);
    m_audioSourcePlayer.setSource(nullptr);
    m_deviceManager.removeAudioCallback(&m_audioSourcePlayer);
    m_deviceManager.closeAudioDevice();
}

void MainComponent::audioDeviceListChanged()
{
    m_inputTrimRouteChanged.store(true, std::memory_order_release);
}

void MainComponent::RefreshInputTrimTarget()
{
    auto* device = m_deviceManager.getCurrentAudioDevice();
    const uint64_t target = device == nullptr ? 0 : FindAudioInputTrimTarget(
        m_deviceManager.getAudioDeviceSetup().inputDeviceName, device->getInputChannelNames().size());
    m_nonagon.m_midiSender.SetInputTrimTarget(target);
}

void MainComponent::RestartAudioDeviceForConfiguration()
{
    CloseAudioDevice();
    OpenAudioDevice();
}

void MainComponent::OnFileButtonClicked()
{
    if (!m_filePage)
    {
        m_filePage = std::make_unique<FilePage>(
            [this]() { ShowPatchChooser(false); },
            [this]() { ShowVersionChooser(); },
            [this]()
            { 
                // Save - if no patch name, show chooser, otherwise just save
                //
                if (m_fileManager.GetCurrentPatchName().isEmpty())
                {
                    ShowPatchChooser(true);
                }
                else
                {
                    RequestSave();
                }
            },
            [this]() { ShowPatchChooser(true); },
            [this]() { ShowNewPatchChooser(); },
            [this]() { OnSyncButtonClicked(); }
        );

        addAndMakeVisible(m_filePage.get());
    }
    
    m_showingFile = true;
    m_showingConfig = false;
    m_configButton.setVisible(false);
    m_fileButton.setVisible(false);
    m_backButton.setVisible(true);
    
    if (m_filePage)
    {
        m_filePage->setVisible(true);
    }
    
    if (m_configPage)
    {
        m_configPage->setVisible(false);
    }
    
    if (m_wrldBuildrGrid)
    {
        m_wrldBuildrGrid->setVisible(false);
    }
    
    resized();
    repaint();
}

void MainComponent::OnFileBackButtonClicked()
{
    OnBackButtonClicked();
}

void MainComponent::ShowPatchChooser(bool isSaveMode)
{
    // Always recreate the chooser to ensure fresh state and correct mode
    //
    m_patchChooser.reset();
    
    m_patchChooser = std::make_unique<PatchChooser>(
        [this, isSaveMode](juce::String patchName)
        {
            if (isSaveMode)
            {
                // Set patch name and trigger save
                //
                m_fileManager.SetCurrentPatchName(patchName);
                RequestSave();
                SaveConfig();
            }
            else
            {
                m_fileManager.LoadPatch(patchName);
                SaveConfig();
            }
            
            // Destroy the chooser completely
            //
            m_patchChooser.reset();
            
            // Go back to main screen
            //
            OnBackButtonClicked();
        },
        [this]()
        {
            // Cancel - destroy the chooser completely
            //
            m_patchChooser.reset();
            resized();
            repaint();
        },
        isSaveMode
    );
    
    addAndMakeVisible(m_patchChooser.get());
    resized();
    repaint();
}

void MainComponent::ShowNewPatchChooser()
{
    // Always recreate the chooser to ensure fresh state
    //
    m_patchChooser.reset();
    
    m_patchChooser = std::make_unique<PatchChooser>(
        [this](juce::String patchName)
        {
            // Create the new patch directory and set it as current
            //
            if (m_fileManager.CreateNewPatch(patchName))
            {
                // Revert everything to defaults
                //
                RequestNew();
                SaveConfig();
            }
            
            // Destroy the chooser completely
            //
            m_patchChooser.reset();
            
            // Go back to main screen
            //
            OnBackButtonClicked();
        },
        [this]()
        {
            // Cancel - destroy the chooser completely
            //
            m_patchChooser.reset();
            resized();
            repaint();
        },
        true  // Save mode to allow entering new name
    );
    
    addAndMakeVisible(m_patchChooser.get());
    resized();
    repaint();
}

void MainComponent::ShowVersionChooser()
{
    // Only show if we have a current patch
    //
    if (m_fileManager.GetCurrentPatchName().isEmpty())
    {
        return;
    }

    // Always recreate the chooser to ensure fresh state
    //
    m_versionChooser.reset();
    
    m_versionChooser = std::make_unique<VersionChooser>(
        m_fileManager.GetCurrentPatchName(),
        [this](juce::String versionFilePath)
        {
            m_fileManager.LoadPatchVersion(versionFilePath);
            
            // Destroy the chooser completely
            //
            m_versionChooser.reset();
            
            // Go back to main screen
            //
            OnBackButtonClicked();
        },
        [this]()
        {
            // Cancel - destroy the chooser completely
            //
            m_versionChooser.reset();
            resized();
            repaint();
        }
    );
    
    addAndMakeVisible(m_versionChooser.get());
    resized();
    repaint();
}

//==============================================================================
void MainComponent::timerCallback()
{
    const auto nowMs = juce::Time::getMillisecondCounter();
    if (nowMs - m_lastMidiConnectionCheckMs >= x_midiReconnectIntervalMs)
    {
        m_lastMidiConnectionCheckMs = nowMs;
        m_nonagon.CheckMidiConnections();
    }

    if (m_inputTrimRouteChanged.exchange(false, std::memory_order_acq_rel))
    {
        RefreshInputTrimTarget();
    }

    if (m_appObserver.Report(m_deviceManager, m_nonagon.m_midiSender))
    {
        m_nonagon.LogRecordingDiagnostics();
    }

    HandleStateInterchange();
    bool showingVisualizer = !m_showingConfig && !m_showingFile && m_nonagon.m_wrldBldr.IsOpen();
    if (m_wrldBuildrVisualizerPage->isVisible() != showingVisualizer)
    {
        resized();
    }

    m_cpuUsageBuffer.Write(m_deviceManager.getCpuUsage() * 100.0);

    const double repaintNowMs = juce::Time::getMillisecondCounterHiRes();
    if (repaintNowMs >= m_nextRepaintMs)
    {
        // Preserve the frame cadence across timer jitter, but skip missed frames.
        //
        m_nextRepaintMs += x_repaintIntervalMs;
        if (m_nextRepaintMs <= repaintNowMs)
        {
            m_nextRepaintMs = repaintNowMs + x_repaintIntervalMs;
        }

        const float cpuUsage = m_cpuUsageBuffer.Max();
        if (showingVisualizer)
        {
            m_wrldBuildrVisualizerPage->UpdateStatusDisplays(cpuUsage);
        }
        else
        {
            m_cpuLabel.setText(juce::String(cpuUsage, 1) + "%", juce::dontSendNotification);
        }

        repaint();
    }

    AsyncLogQueue::s_instance.DoLog();
}

void MainComponent::OnSyncButtonClicked()
{
    if (m_syncPage)
    {
        return;
    }

    m_filePage->setVisible(false);
    m_syncPage = std::make_unique<SyncPage>(FileManager::GetSmartGridOneDirectory());
    addAndMakeVisible(m_syncPage.get());
    resized();
    m_syncPage->Open();
}
