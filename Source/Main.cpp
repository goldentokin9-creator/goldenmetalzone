#include <juce_gui_basics/juce_gui_basics.h>
#include "MainComponent.h"

class GoldenMetalZoneApp : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override    { return "Golden Metal Zone"; }
    const juce::String getApplicationVersion() override { return "1.0.0"; }
    void initialise (const juce::String&) override      { win.reset (new MainWindow (getApplicationName())); }
    void shutdown() override                            { win = nullptr; }

    class MainWindow : public juce::DocumentWindow
    {
    public:
        MainWindow (juce::String name)
            : DocumentWindow (name, Theme::bg, DocumentWindow::allButtons)
        {
            setUsingNativeTitleBar (true);
            setContentOwned (new MainComponent(), true);
            setResizable (true, true);
            centreWithSize (getWidth(), getHeight());
            setVisible (true);
        }
        void closeButtonPressed() override { juce::JUCEApplication::getInstance()->systemRequestedQuit(); }
    };

private:
    std::unique_ptr<MainWindow> win;
};

START_JUCE_APPLICATION (GoldenMetalZoneApp)
