#pragma once
#include <juce_dsp/juce_dsp.h>
#include <vector>
#include <cmath>

struct Gate
{
    float threshold = 0.02f, amount = 1.0f, env = 0.0f, gainSm = 1.0f;
    float process (float x)
    {
        float a = std::abs (x);
        env = a > env ? a : env * 0.9995f;
        float target = env > threshold ? 1.0f : 1.0f - amount;
        gainSm += (target - gainSm) * 0.01f;
        return x * gainSm;
    }
};

struct Drive
{
    float drive = 1.0f, level = 1.0f, tone = 0.5f, lp = 0.0f;
    float process (float x)
    {
        float y = std::tanh (x * (1.0f + drive * 20.0f));
        float c = 0.05f + tone * 0.9f;
        lp += (y - lp) * c;
        return lp * level;
    }
};

struct Octane
{
    float drive = 0.5f, mix = 0.5f, filter = 0.5f, lp = 0.0f;
    float process (float x)
    {
        float oct = std::abs (x) * 2.0f - 0.2f;
        float y = std::tanh ((x + oct * mix) * (1.0f + drive * 25.0f));
        float c = 0.05f + filter * 0.9f;
        lp += (y - lp) * c;
        return lp * 0.7f;
    }
};

struct XPlode
{
    float shift = 0.0f, mix = 1.0f;
    std::vector<float> buf = std::vector<float> (8192, 0.0f);
    int w = 0; float r = 0.0f;
    float process (float x)
    {
        buf[(size_t) w] = x;
        float ratio = std::pow (2.0f, shift / 12.0f);
        r += ratio;
        float wr = (float) w + 1.0f;
        if (std::abs (r - wr) > 2048.0f) r = wr - 1024.0f;
        while (r >= 8192.0f) r -= 8192.0f;
        while (r < 0.0f)     r += 8192.0f;
        int i0 = ((int) r) & 8191, i1 = (i0 + 1) & 8191;
        float f = r - std::floor (r);
        float y = buf[(size_t) i0] * (1.0f - f) + buf[(size_t) i1] * f;
        w = (w + 1) & 8191;
        return x * (1.0f - mix) + y * mix;
    }
};

struct Chorus
{
    float rate = 0.5f, depth = 0.5f, mix = 0.5f, phase = 0.0f, fs = 48000.0f;
    std::vector<float> buf = std::vector<float> (4096, 0.0f);
    int w = 0;
    float process (float x)
    {
        buf[(size_t) w] = x;
        phase += (0.1f + rate * 5.0f) / fs;
        if (phase > 1.0f) phase -= 1.0f;
        float d = 200.0f + std::sin (phase * 6.2831853f) * depth * 150.0f;
        float rp = (float) w - d; if (rp < 0) rp += 4096.0f;
        int i0 = ((int) rp) & 4095, i1 = (i0 + 1) & 4095; float f = rp - std::floor (rp);
        float y = buf[(size_t) i0] * (1.0f - f) + buf[(size_t) i1] * f;
        w = (w + 1) & 4095;
        return x * (1.0f - mix * 0.5f) + y * mix * 0.5f;
    }
};

struct Delay
{
    float timeMs = 350.0f, feedback = 0.35f, mix = 0.25f, fs = 48000.0f;
    std::vector<float> buf = std::vector<float> (192000 * 2, 0.0f);
    int w = 0;
    float process (float x)
    {
        int n = (int) buf.size();
        int d = juce::jlimit (1, n - 1, (int) (timeMs * 0.001f * fs));
        float y = buf[(size_t) ((w - d + n) % n)];
        buf[(size_t) w] = x + y * feedback;
        w = (w + 1) % n;
        return x + y * mix;
    }
};

struct Reverb
{
    juce::dsp::Reverb rv;
    juce::dsp::Reverb::Parameters p;
    void prepare (double fs, int block)
    {
        juce::dsp::ProcessSpec s { fs, (juce::uint32) block, 1 };
        rv.prepare (s);
    }
    void set (float size, float damp, float mix)
    {
        p.roomSize = size; p.damping = damp;
        p.wetLevel = mix * 0.4f; p.dryLevel = 1.0f - mix * 0.3f;
        rv.setParameters (p);
    }
    void process (juce::AudioBuffer<float>& b)
    {
        juce::dsp::AudioBlock<float> blk (b);
        juce::dsp::ProcessContextReplacing<float> ctx (blk);
        rv.process (ctx);
    }
};
