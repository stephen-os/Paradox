#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "Paradox.h"

//==============================================================================
class MainComponent : public juce::Component
{
public:
    MainComponent()
    {
        setSize(800, 600);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff1e1e1e));

        g.setColour(juce::Colours::white);
        g.setFont(24.0f);
        g.drawText("Paradox", getLocalBounds(), juce::Justification::centred);
    }

    void resized() override
    {
    }
};

//==============================================================================
class MainWindow : public juce::DocumentWindow
{
public:
    MainWindow(const juce::String& name)
        : DocumentWindow(name,
                         juce::Desktop::getInstance().getDefaultLookAndFeel()
                             .findColour(juce::ResizableWindow::backgroundColourId),
                         DocumentWindow::allButtons)
    {
        setUsingNativeTitleBar(true);
        setContentOwned(new MainComponent(), true);
        setResizable(true, true);
        centreWithSize(getWidth(), getHeight());
        setVisible(true);
    }

    void closeButtonPressed() override
    {
        juce::JUCEApplication::getInstance()->systemRequestedQuit();
    }

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainWindow)
};

//==============================================================================
class ParadoxStandaloneApp : public juce::JUCEApplication
{
public:
    ParadoxStandaloneApp() {}

    const juce::String getApplicationName() override { return "Paradox"; }
    const juce::String getApplicationVersion() override { return "1.0.0"; }
    bool moreThanOneInstanceAllowed() override { return true; }

    void initialise(const juce::String& commandLine) override
    {
        juce::ignoreUnused(commandLine);

        PX_LOGGER_INIT();
        PX_ENGINE_INFO("Paradox starting...");

        m_MainWindow = std::make_unique<MainWindow>(getApplicationName());

        PX_ENGINE_INFO("Paradox initialized");
    }

    void shutdown() override
    {
        PX_ENGINE_INFO("Paradox shutting down...");
        m_MainWindow = nullptr;
        PX_LOGGER_SHUTDOWN();
    }

    void systemRequestedQuit() override
    {
        quit();
    }

    void anotherInstanceStarted(const juce::String& commandLine) override
    {
        juce::ignoreUnused(commandLine);
    }

private:
    std::unique_ptr<MainWindow> m_MainWindow;
};

//==============================================================================
START_JUCE_APPLICATION(ParadoxStandaloneApp)
