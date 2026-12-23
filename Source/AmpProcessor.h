#pragma once
#include <juce_dsp/juce_dsp.h>
#include <atomic>
#include "Effects.h"
#include "CabSim.h"

class AmpProcessor
{
public:
    AmpProcessor()
    {
        for (int i = 0; i < 10; ++i)
        {
            pedalOn[i] = false;
            for (int k = 0; k < 4; ++k) pk[i][k] = 0.5f;
        }
    }

    void prepare (double sampleRate, int blockSize);
    void process (juce::AudioBuffer<float>& buffer);

    std::atomic<float> gain { 0.5f }, bass { 0.5f }, middle { 0.5f }, treble { 0.5f },
                       presence { 0.5f }, push { 0.3f }, master { 0.5f };
    std::atomic<bool>  lead { false }, superCut { false };

    std::atomic<bool>  pedalOn[10];
    std::atomic<float> pk[10][4];

    CabSim cab;
    std::atomic<float> level { 0.0f };

private:
    double fs = 48000.0;
    Gate gate; Drive drive, boost; Octane octane; XPlode xplode;
    Chorus multiMod; Delay delay; Reverb reverb;
    juce::dsp::IIR::Filter<float> bassF, midF, trebF, presF, cutF, preHP;
    juce::dsp::IIR::Filter<float> shapeF[8], masterF[4];
    float lpState = 0.0f;
};
