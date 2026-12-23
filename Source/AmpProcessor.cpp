#include "AmpProcessor.h"

using Coef = juce::dsp::IIR::Coefficients<float>;

void AmpProcessor::prepare (double sampleRate, int blockSize)
{
    fs = sampleRate;
    juce::dsp::ProcessSpec spec { fs, (juce::uint32) blockSize, 1 };
    for (auto* f : { &bassF, &midF, &trebF, &presF, &cutF, &preHP }) { f->prepare (spec); f->reset(); }
    for (auto& f : shapeF)  { f.prepare (spec); f.reset(); }
    for (auto& f : masterF) { f.prepare (spec); f.reset(); }
    delay.fs = (float) fs;
    multiMod.fs = (float) fs;
    reverb.prepare (fs, blockSize);
    cab.prepare (fs, blockSize);
    preHP.coefficients = Coef::makeHighPass (fs, 80.0f);
}

void AmpProcessor::process (juce::AudioBuffer<float>& buffer)
{
    const int n = buffer.getNumSamples();
    float* d = buffer.getWritePointer (0);

    auto db = [] (float v) { return juce::Decibels::decibelsToGain ((v - 0.5f) * 24.0f); };
    bassF.coefficients = Coef::makeLowShelf   (fs, 120.0f,  0.7f, db (bass));
    midF.coefficients  = Coef::makePeakFilter (fs, 700.0f,  0.8f, db (middle));
    trebF.coefficients = Coef::makeHighShelf  (fs, 3500.0f, 0.7f, db (treble));
    presF.coefficients = Coef::makePeakFilter (fs, 5500.0f, 0.9f, db (presence));
    cutF.coefficients  = Coef::makeLowPass    (fs, superCut ? 4500.0f : 16000.0f);

    // pedal knobs
    gate.threshold = 0.002f + pk[4][0] * 0.05f;  gate.amount = pk[4][1];
    boost.drive = 0.0f; boost.level = 0.5f + pk[3][1] * 2.5f; boost.tone = pk[3][0];
    drive.drive = pk[2][0]; drive.level = pk[2][1] * 1.5f; drive.tone = pk[2][2];
    octane.drive = pk[1][0]; octane.mix = pk[1][1]; octane.filter = pk[1][2];
    xplode.shift = (pk[0][0] - 0.5f) * 24.0f; xplode.mix = pk[0][1];
    multiMod.rate = pk[7][0]; multiMod.depth = pk[7][1]; multiMod.mix = pk[7][2];
    delay.timeMs = 40.0f + pk[8][0] * 900.0f; delay.feedback = pk[8][1] * 0.85f; delay.mix = pk[8][2];
    reverb.set (pk[9][0], pk[9][1], pk[9][3]);

    // Shape EQ: eight peaking bands, four knobs, each steering two bands
    {
        static const float shapeHz[8] = { 80, 160, 320, 640, 1250, 2500, 5000, 10000 };
        for (int b = 0; b < 8; ++b)
        {
            float k = pk[5][b / 2];
            float g = juce::Decibels::decibelsToGain ((k - 0.5f) * 24.0f);
            shapeF[b].coefficients = Coef::makePeakFilter (fs, shapeHz[b], 1.1f, g);
        }
    }
    // Mastering EQ: low shelf, two mids, high shelf
    {
        auto g = [] (float k) { return juce::Decibels::decibelsToGain ((k - 0.5f) * 18.0f); };
        masterF[0].coefficients = Coef::makeLowShelf   (fs, 100.0f,  0.7f, g (pk[6][0]));
        masterF[1].coefficients = Coef::makePeakFilter (fs, 450.0f,  0.8f, g (pk[6][1]));
        masterF[2].coefficients = Coef::makePeakFilter (fs, 2500.0f, 0.8f, g (pk[6][2]));
        masterF[3].coefficients = Coef::makeHighShelf  (fs, 8000.0f, 0.7f, g (pk[6][3]));
    }

    float ampGain = 1.0f + gain * 60.0f * (lead ? 2.0f : 1.0f);
    float pushAmt = push * 4.0f;
    float m = master * 1.2f;

    for (int i = 0; i < n; ++i)
    {
        float x = preHP.processSample (d[i]);

        if (pedalOn[4]) x = gate.process (x);
        if (pedalOn[0]) x = xplode.process (x);
        if (pedalOn[1]) x = octane.process (x);
        if (pedalOn[2]) x = drive.process (x);
        if (pedalOn[3]) x = boost.process (x) * 2.0f;

        x = std::tanh (x * ampGain * 0.15f);
        x = std::tanh (x * (3.0f + pushAmt) + 0.05f);
        lpState += (x - lpState) * 0.6f;
        x = lpState;

        x = bassF.processSample (x);
        x = midF.processSample (x);
        x = trebF.processSample (x);
        x = presF.processSample (x);
        x = cutF.processSample (x);
        d[i] = x * 0.5f;
    }

    cab.process (buffer);

    for (int i = 0; i < n; ++i)
    {
        float x = d[i];
        if (pedalOn[5]) for (int b = 0; b < 8; ++b) x = shapeF[b].processSample (x);
        if (pedalOn[6]) for (int b = 0; b < 4; ++b) x = masterF[b].processSample (x);
        if (pedalOn[7]) x = multiMod.process (x);
        if (pedalOn[8]) x = delay.process (x);
        d[i] = x * m;
    }
    if (pedalOn[9])
    {
        juce::dsp::AudioBlock<float> blk (buffer);
        auto mono = blk.getSingleChannelBlock (0);
        juce::dsp::ProcessContextReplacing<float> ctx (mono);
        reverb.rv.process (ctx);
    }

    float peak = 0.0f;
    for (int i = 0; i < n; ++i)
    {
        d[i] = juce::jlimit (-0.98f, 0.98f, d[i]);
        peak = juce::jmax (peak, std::abs (d[i]));
    }
    level = peak;

    for (int ch = 1; ch < buffer.getNumChannels(); ++ch)
        buffer.copyFrom (ch, 0, buffer, 0, 0, n);
}
