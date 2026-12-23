#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include "Theme.h"
#include "AmpProcessor.h"
#include "ToneSearch.h"
#include "Recorder.h"

class MainComponent : public juce::AudioAppComponent,
                      private juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay (int samplesPerBlock, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo&) override;
    void releaseResources() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override { repaint(); }
    void showAudioSettings();
    void addKnob (juce::Slider& s, juce::Label& l, const juce::String& name,
                  juce::Colour accent, double lo, double hi, double init,
                  std::function<void (float)> onChange);
    void applyTone (const TonePreset&);
    void runToneSearch();
    void applyQuality (int presetIndex);
    void applyRate (double rate);
    void toggleRecording();

    AmpProcessor amp;
    Theme::Knob goldKnobs, redKnobs, greenKnobs, blueKnobs;

    // amp head
    juce::ToggleButton channelBtn { "LEAD" }, superCutBtn { "SUPER CUT" };
    juce::Slider gain, bass, middle, treble, presence, push, master;
    juce::Label gainL, bassL, middleL, trebleL, presenceL, pushL, masterL;

    // cab
    juce::TextButton speakerBtns[10];
    juce::TextButton irBtn { "IR" };
    juce::Slider resonance, air, room;
    juce::Label resonanceL, airL, roomL;

    // pedals: 0 XPlode, 1 Octane, 2 Drive, 3 Boost, 4 Killgate,
    // 5 Shape EQ, 6 Mastering EQ, 7 Multi-Mod, 8 Delay, 9 Reverb
    juce::ToggleButton pedalOn[10];
    juce::Slider pedalKnob[10][4];
    juce::Label pedalKnobL[10][4];

    // tone search
    juce::TextEditor toneBox;
    juce::TextButton toneBtn { "MATCH TONE" };
    juce::Label toneStatus;

    // quality and recording
    juce::ComboBox qualityBox, rateBox, depthBox;
    juce::TextButton recBtn { "REC" };
    Recorder recorder;
    double currentRate = 48000.0;

    juce::TextButton settingsBtn { "AUDIO" };
    float meterLevel = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
