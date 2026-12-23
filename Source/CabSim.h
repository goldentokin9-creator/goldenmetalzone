#pragma once
#include <juce_dsp/juce_dsp.h>
#include <atomic>

class CabSim
{
public:
    void prepare (double sampleRate, int blockSize);
    void process (juce::AudioBuffer<float>& buffer);
    bool loadIR (const juce::File& file);

    std::atomic<int>   speaker { 0 };
    std::atomic<bool>  useIR   { false };
    std::atomic<float> resonance { 0.5f }, air { 0.5f }, room { 0.2f };

private:
    double fs = 48000.0;
    juce::dsp::Convolution conv;
    juce::dsp::IIR::Filter<float> hp, lp, notch, resF, airF;
    juce::dsp::Reverb roomRv;
};
