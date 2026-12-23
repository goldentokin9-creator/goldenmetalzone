#include "CabSim.h"
using Coef = juce::dsp::IIR::Coefficients<float>;

void CabSim::prepare (double sampleRate, int blockSize)
{
    fs = sampleRate;
    juce::dsp::ProcessSpec s { fs, (juce::uint32) blockSize, 1 };
    conv.prepare (s);
    roomRv.prepare (s);
    for (auto* f : { &hp, &lp, &notch, &resF, &airF }) { f->prepare (s); f->reset(); }
}

bool CabSim::loadIR (const juce::File& file)
{
    if (! file.existsAsFile()) return false;
    conv.loadImpulseResponse (file, juce::dsp::Convolution::Stereo::no,
                              juce::dsp::Convolution::Trim::yes, 0);
    useIR = true;
    return true;
}

void CabSim::process (juce::AudioBuffer<float>& buffer)
{
    const int n = buffer.getNumSamples();
    float* d = buffer.getWritePointer (0);

    if (useIR)
    {
        juce::dsp::AudioBlock<float> blk (buffer);
        auto mono = blk.getSingleChannelBlock (0);
        juce::dsp::ProcessContextReplacing<float> ctx (mono);
        conv.process (ctx);
    }
    else
    {
        static const float hpF[10] = { 75, 85, 70, 90, 80, 100, 65, 95, 75, 110 };
        static const float lpF[10] = { 5200, 4800, 5600, 4400, 6000, 5000, 4600, 5400, 4200, 5800 };
        static const float nF [10] = { 2800, 3200, 2400, 3600, 3000, 2600, 3400, 2200, 3800, 2900 };
        int s = juce::jlimit (0, 9, speaker.load());
        hp.coefficients    = Coef::makeHighPass   (fs, hpF[s]);
        lp.coefficients    = Coef::makeLowPass    (fs, lpF[s]);
        notch.coefficients = Coef::makePeakFilter (fs, nF[s], 1.2f, 0.6f);
        for (int i = 0; i < n; ++i)
            d[i] = notch.processSample (lp.processSample (hp.processSample (d[i])));
    }

    resF.coefficients = Coef::makePeakFilter (fs, 110.0f, 1.0f,
        juce::Decibels::decibelsToGain ((resonance.load() - 0.5f) * 14.0f));
    airF.coefficients = Coef::makeHighShelf  (fs, 7000.0f, 0.7f,
        juce::Decibels::decibelsToGain ((air.load() - 0.5f) * 14.0f));
    for (int i = 0; i < n; ++i)
        d[i] = airF.processSample (resF.processSample (d[i]));

    juce::dsp::Reverb::Parameters p;
    p.roomSize = 0.3f; p.damping = 0.6f;
    p.wetLevel = room.load() * 0.25f; p.dryLevel = 1.0f;
    roomRv.setParameters (p);
    juce::dsp::AudioBlock<float> blk2 (buffer);
    auto mono2 = blk2.getSingleChannelBlock (0);
    juce::dsp::ProcessContextReplacing<float> ctx2 (mono2);
    roomRv.process (ctx2);
}
