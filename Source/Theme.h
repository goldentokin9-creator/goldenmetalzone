#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace Theme
{
    const juce::Colour bg        { 0xff0a0a0c };
    const juce::Colour panel     { 0xff16161a };
    const juce::Colour gold      { 0xffffc933 };
    const juce::Colour red       { 0xffff2a3a };
    const juce::Colour neonGreen { 0xff39ff6a };
    const juce::Colour neonBlue  { 0xff22d8ff };
    const juce::Colour text      { 0xffe8e0c8 };

    struct Knob : public juce::LookAndFeel_V4
    {
        juce::Colour accent { gold };

        void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h,
                               float pos, float startA, float endA,
                               juce::Slider&) override
        {
            auto r = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (4.0f);
            auto c = r.getCentre();
            float rad = juce::jmin (r.getWidth(), r.getHeight()) * 0.5f;
            float a = startA + pos * (endA - startA);

            g.setColour (juce::Colours::black);
            g.fillEllipse (r);
            g.setColour (accent.withAlpha (0.25f));
            g.drawEllipse (r, 2.0f);

            juce::Path arc;
            arc.addCentredArc (c.x, c.y, rad, rad, 0.0f, startA, a, true);
            g.setColour (accent);
            g.strokePath (arc, juce::PathStrokeType (3.0f));

            juce::Path tick;
            tick.addRectangle (-1.5f, -rad + 4.0f, 3.0f, rad * 0.4f);
            g.setColour (Theme::text);
            g.fillPath (tick, juce::AffineTransform::rotation (a).translated (c.x, c.y));
        }
    };
}
