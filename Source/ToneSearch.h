#pragma once
#include <juce_core/juce_core.h>

struct TonePreset
{
    float amp[7];
    bool  lead;
    bool  superCut;
    int   speaker;
    float cab[3];
    bool  pedalOn[10];
    float pk[10][4];
};

namespace ToneSearch
{
    // Pedal order: 0 XPlode, 1 Octane, 2 Drive, 3 Boost, 4 Killgate,
    // 5 Shape EQ, 6 Master EQ, 7 Multi-Mod, 8 Delay, 9 Reverb

    inline TonePreset make (const float a[7], bool lead, bool cut, int spk, float res, float air, float room)
    {
        TonePreset p {};
        for (int i = 0; i < 7; ++i) p.amp[i] = a[i];
        p.lead = lead; p.superCut = cut; p.speaker = spk;
        p.cab[0] = res; p.cab[1] = air; p.cab[2] = room;
        return p;
    }

    inline TonePreset djent()
    {
        float a[7] = { 0.80f, 0.60f, 0.35f, 0.60f, 0.55f, 0.65f, 0.50f };
        auto p = make (a, true, false, 3, 0.60f, 0.40f, 0.10f);
        p.pedalOn[4] = true; p.pk[4][0] = 0.55f; p.pk[4][1] = 0.95f;
        p.pedalOn[3] = true; p.pk[3][0] = 0.40f; p.pk[3][1] = 0.55f;
        return p;
    }
    inline TonePreset thrash()
    {
        float a[7] = { 0.70f, 0.45f, 0.25f, 0.70f, 0.60f, 0.55f, 0.50f };
        auto p = make (a, true, false, 1, 0.50f, 0.55f, 0.10f);
        p.pedalOn[2] = true; p.pk[2][0] = 0.40f; p.pk[2][1] = 0.60f; p.pk[2][2] = 0.55f;
        p.pedalOn[4] = true; p.pk[4][0] = 0.40f; p.pk[4][1] = 0.80f;
        return p;
    }
    inline TonePreset classicMetal()
    {
        float a[7] = { 0.60f, 0.55f, 0.60f, 0.55f, 0.50f, 0.40f, 0.50f };
        auto p = make (a, true, false, 6, 0.55f, 0.45f, 0.25f);
        p.pedalOn[3] = true; p.pk[3][0] = 0.50f; p.pk[3][1] = 0.55f;
        p.pedalOn[9] = true; p.pk[9][0] = 0.30f; p.pk[9][1] = 0.50f; p.pk[9][3] = 0.15f;
        return p;
    }
    inline TonePreset ambientClean()
    {
        float a[7] = { 0.20f, 0.50f, 0.50f, 0.55f, 0.55f, 0.10f, 0.45f };
        auto p = make (a, false, false, 8, 0.40f, 0.65f, 0.40f);
        p.pedalOn[7] = true; p.pk[7][0] = 0.30f; p.pk[7][1] = 0.50f; p.pk[7][2] = 0.40f;
        p.pedalOn[8] = true; p.pk[8][0] = 0.40f; p.pk[8][1] = 0.50f; p.pk[8][2] = 0.35f;
        p.pedalOn[9] = true; p.pk[9][0] = 0.80f; p.pk[9][1] = 0.40f; p.pk[9][3] = 0.45f;
        return p;
    }
    inline TonePreset bluesCrunch()
    {
        float a[7] = { 0.35f, 0.55f, 0.60f, 0.50f, 0.45f, 0.15f, 0.50f };
        auto p = make (a, false, false, 2, 0.50f, 0.40f, 0.25f);
        p.pedalOn[2] = true; p.pk[2][0] = 0.30f; p.pk[2][1] = 0.50f; p.pk[2][2] = 0.50f;
        return p;
    }
    inline TonePreset deathcore()
    {
        float a[7] = { 0.78f, 0.75f, 0.30f, 0.55f, 0.50f, 0.70f, 0.50f };
        auto p = make (a, true, false, 4, 0.70f, 0.35f, 0.05f);
        p.pedalOn[4] = true; p.pk[4][0] = 0.60f; p.pk[4][1] = 0.98f;
        p.pedalOn[3] = true; p.pk[3][0] = 0.35f; p.pk[3][1] = 0.60f;
        p.pedalOn[6] = true; p.pk[6][0] = 0.70f; p.pk[6][1] = 0.40f; p.pk[6][2] = 0.55f; p.pk[6][3] = 0.50f;
        return p;
    }
    inline TonePreset slam()
    {
        float a[7] = { 0.85f, 0.85f, 0.25f, 0.40f, 0.40f, 0.75f, 0.50f };
        auto p = make (a, true, true, 5, 0.80f, 0.25f, 0.05f);
        p.pedalOn[4] = true; p.pk[4][0] = 0.65f; p.pk[4][1] = 1.00f;
        p.pedalOn[2] = true; p.pk[2][0] = 0.30f; p.pk[2][1] = 0.55f; p.pk[2][2] = 0.40f;
        return p;
    }
    inline TonePreset metalcore()
    {
        float a[7] = { 0.72f, 0.58f, 0.40f, 0.65f, 0.60f, 0.60f, 0.50f };
        auto p = make (a, true, false, 3, 0.55f, 0.50f, 0.12f);
        p.pedalOn[4] = true; p.pk[4][0] = 0.50f; p.pk[4][1] = 0.90f;
        p.pedalOn[3] = true; p.pk[3][0] = 0.50f; p.pk[3][1] = 0.55f;
        p.pedalOn[8] = true; p.pk[8][0] = 0.30f; p.pk[8][1] = 0.30f; p.pk[8][2] = 0.12f;
        return p;
    }
    inline TonePreset popPunk()
    {
        float a[7] = { 0.50f, 0.50f, 0.55f, 0.65f, 0.60f, 0.35f, 0.50f };
        auto p = make (a, false, false, 2, 0.45f, 0.55f, 0.10f);
        p.pedalOn[2] = true; p.pk[2][0] = 0.40f; p.pk[2][1] = 0.55f; p.pk[2][2] = 0.60f;
        p.pedalOn[7] = true; p.pk[7][0] = 0.25f; p.pk[7][1] = 0.25f; p.pk[7][2] = 0.15f;
        return p;
    }
    inline TonePreset skatePunk()
    {
        float a[7] = { 0.55f, 0.40f, 0.50f, 0.70f, 0.65f, 0.40f, 0.50f };
        auto p = make (a, false, false, 1, 0.35f, 0.60f, 0.08f);
        p.pedalOn[2] = true; p.pk[2][0] = 0.50f; p.pk[2][1] = 0.55f; p.pk[2][2] = 0.65f;
        return p;
    }
    inline TonePreset classicPunk()
    {
        float a[7] = { 0.55f, 0.45f, 0.65f, 0.55f, 0.50f, 0.30f, 0.50f };
        auto p = make (a, false, false, 0, 0.40f, 0.45f, 0.05f);
        p.pedalOn[2] = true; p.pk[2][0] = 0.45f; p.pk[2][1] = 0.60f; p.pk[2][2] = 0.50f;
        return p;
    }
    inline TonePreset emoRock()
    {
        float a[7] = { 0.45f, 0.50f, 0.55f, 0.60f, 0.55f, 0.30f, 0.50f };
        auto p = make (a, false, false, 8, 0.45f, 0.55f, 0.20f);
        p.pedalOn[2] = true; p.pk[2][0] = 0.35f; p.pk[2][1] = 0.55f; p.pk[2][2] = 0.55f;
        p.pedalOn[7] = true; p.pk[7][0] = 0.30f; p.pk[7][1] = 0.40f; p.pk[7][2] = 0.30f;
        p.pedalOn[8] = true; p.pk[8][0] = 0.30f; p.pk[8][1] = 0.30f; p.pk[8][2] = 0.20f;
        return p;
    }
    inline TonePreset acidRock()
    {
        float a[7] = { 0.55f, 0.50f, 0.70f, 0.55f, 0.45f, 0.35f, 0.50f };
        auto p = make (a, false, false, 2, 0.55f, 0.35f, 0.30f);
        p.pedalOn[1] = true; p.pk[1][0] = 0.55f; p.pk[1][1] = 0.60f; p.pk[1][2] = 0.40f;
        p.pedalOn[7] = true; p.pk[7][0] = 0.35f; p.pk[7][1] = 0.60f; p.pk[7][2] = 0.45f;
        p.pedalOn[9] = true; p.pk[9][0] = 0.50f; p.pk[9][1] = 0.50f; p.pk[9][3] = 0.25f;
        return p;
    }
    inline TonePreset spaceRock()
    {
        float a[7] = { 0.40f, 0.50f, 0.50f, 0.55f, 0.55f, 0.20f, 0.50f };
        auto p = make (a, false, false, 8, 0.45f, 0.60f, 0.40f);
        p.pedalOn[2] = true; p.pk[2][0] = 0.30f; p.pk[2][1] = 0.55f; p.pk[2][2] = 0.45f;
        p.pedalOn[7] = true; p.pk[7][0] = 0.20f; p.pk[7][1] = 0.65f; p.pk[7][2] = 0.50f;
        p.pedalOn[8] = true; p.pk[8][0] = 0.55f; p.pk[8][1] = 0.60f; p.pk[8][2] = 0.45f;
        p.pedalOn[9] = true; p.pk[9][0] = 0.80f; p.pk[9][1] = 0.40f; p.pk[9][3] = 0.40f;
        return p;
    }
    inline TonePreset dreamySwirl()
    {
        float a[7] = { 0.30f, 0.50f, 0.55f, 0.55f, 0.55f, 0.15f, 0.50f };
        auto p = make (a, false, false, 8, 0.40f, 0.65f, 0.35f);
        p.pedalOn[2] = true; p.pk[2][0] = 0.25f; p.pk[2][1] = 0.55f; p.pk[2][2] = 0.50f;
        p.pedalOn[7] = true; p.pk[7][0] = 0.40f; p.pk[7][1] = 0.75f; p.pk[7][2] = 0.60f;
        p.pedalOn[8] = true; p.pk[8][0] = 0.45f; p.pk[8][1] = 0.50f; p.pk[8][2] = 0.40f;
        p.pedalOn[9] = true; p.pk[9][0] = 0.70f; p.pk[9][1] = 0.40f; p.pk[9][3] = 0.35f;
        return p;
    }
    inline TonePreset soundscape()
    {
        float a[7] = { 0.10f, 0.50f, 0.45f, 0.50f, 0.50f, 0.05f, 0.45f };
        auto p = make (a, false, true, 9, 0.35f, 0.55f, 0.50f);
        p.pedalOn[0] = true; p.pk[0][0] = 0.75f; p.pk[0][1] = 0.35f;
        p.pedalOn[7] = true; p.pk[7][0] = 0.15f; p.pk[7][1] = 0.80f; p.pk[7][2] = 0.55f;
        p.pedalOn[8] = true; p.pk[8][0] = 0.75f; p.pk[8][1] = 0.80f; p.pk[8][2] = 0.55f;
        p.pedalOn[9] = true; p.pk[9][0] = 0.95f; p.pk[9][1] = 0.30f; p.pk[9][3] = 0.65f;
        return p;
    }
    inline TonePreset stonerFuzz()
    {
        float a[7] = { 0.65f, 0.75f, 0.45f, 0.40f, 0.35f, 0.55f, 0.50f };
        auto p = make (a, true, true, 6, 0.75f, 0.20f, 0.20f);
        p.pedalOn[1] = true; p.pk[1][0] = 0.70f; p.pk[1][1] = 0.30f; p.pk[1][2] = 0.35f;
        p.pedalOn[3] = true; p.pk[3][0] = 0.40f; p.pk[3][1] = 0.60f;
        p.pedalOn[9] = true; p.pk[9][0] = 0.40f; p.pk[9][1] = 0.60f; p.pk[9][3] = 0.15f;
        return p;
    }
    inline TonePreset shoegaze()
    {
        float a[7] = { 0.60f, 0.50f, 0.40f, 0.60f, 0.55f, 0.50f, 0.50f };
        auto p = make (a, true, false, 8, 0.45f, 0.60f, 0.40f);
        p.pedalOn[1] = true; p.pk[1][0] = 0.60f; p.pk[1][1] = 0.55f; p.pk[1][2] = 0.55f;
        p.pedalOn[7] = true; p.pk[7][0] = 0.30f; p.pk[7][1] = 0.80f; p.pk[7][2] = 0.65f;
        p.pedalOn[8] = true; p.pk[8][0] = 0.40f; p.pk[8][1] = 0.55f; p.pk[8][2] = 0.40f;
        p.pedalOn[9] = true; p.pk[9][0] = 0.90f; p.pk[9][1] = 0.35f; p.pk[9][3] = 0.60f;
        return p;
    }

    inline bool search (juce::String q, TonePreset& out)
    {
        q = q.toLowerCase().trim();
        if (q.isEmpty()) return false;
        auto has = [&] (std::initializer_list<const char*> words)
        { for (auto* w : words) if (q.contains (w)) return true; return false; };

        // Psychedelic and soundscape
        if (has ({ "my bloody valentine", "slowdive", "shoegaze", "wall of sound", "lush" }))
            { out = shoegaze(); return true; }
        if (has ({ "kyuss", "sleep", "electric wizard", "stoner", "desert", "fu manchu", "monster magnet", "doom" }))
            { out = stonerFuzz(); return true; }
        if (has ({ "brian eno", "soundscape", "drone", "atmospheric", "cinematic", "ethereal", "textural", "sigur" }))
            { out = soundscape(); return true; }
        if (has ({ "pink floyd", "gilmour", "hawkwind", "space rock", "cosmic", "spacey", "krautrock" }))
            { out = spaceRock(); return true; }
        if (has ({ "tame impala", "mgmt", "psych pop", "swirl", "dreamy", "groovy", "king gizzard", "psychedelic pop" }))
            { out = dreamySwirl(); return true; }
        if (has ({ "hendrix", "cream", "jefferson airplane", "grateful dead", "acid rock", "psychedelic", "psych", "60s", "trippy", "doors" }))
            { out = acidRock(); return true; }

        // Deathcore and slam
        if (has ({ "slaughter to prevail", "alex terrible", "slam", "brutal death", "cannibal corpse", "devourment", "infant annihilator", "lorna shore" }))
            { out = slam(); return true; }
        if (has ({ "whitechapel", "suicide silence", "carnifex", "thy art is murder", "chelsea grin", "job for a cowboy", "the acacia strain", "born of osiris", "deathcore", "despised icon", "fit for an autopsy", "oceano" }))
            { out = deathcore(); return true; }

        // Metalcore
        if (has ({ "killswitch", "as i lay dying", "trivium", "bullet for my valentine", "architects", "parkway drive", "august burns red", "avenged sevenfold", "metalcore", "underoath", "bring me the horizon" }))
            { out = metalcore(); return true; }

        // Early 2000s punk and pop punk
        if (has ({ "green day", "blink", "sum 41", "good charlotte", "simple plan", "new found glory", "yellowcard", "jimmy eat world", "alkaline trio", "pop punk", "pop-punk", "fall out boy", "paramore", "all american rejects", "mxpx", "rise against" }))
            { out = popPunk(); return true; }
        if (has ({ "nofx", "bad religion", "pennywise", "rancid", "lagwagon", "strung out", "face to face", "skate punk", "descendents", "millencolin" }))
            { out = skatePunk(); return true; }
        if (has ({ "my chemical romance", "taking back sunday", "dashboard", "hawthorne heights", "the used", "emo", "saves the day", "brand new", "story of the year", "thursday" }))
            { out = emoRock(); return true; }
        if (has ({ "ramones", "offspring", "misfits", "clash", "sex pistols", "dead kennedys", "social distortion", "classic punk", "punk", "hardcore" }))
            { out = classicPunk(); return true; }

        // Core metal and rock
        if (has ({ "meshuggah", "periphery", "djent", "tosin", "animals as leaders", "vildhjarta", "tight modern", "modern metal", "polyphia" }))
            { out = djent(); return true; }
        if (has ({ "metallica", "slayer", "megadeth", "anthrax", "thrash", "testament", "exodus" }))
            { out = thrash(); return true; }
        if (has ({ "iron maiden", "judas priest", "dio", "black sabbath", "classic metal", "nwobhm", "ozzy" }))
            { out = classicMetal(); return true; }
        if (has ({ "ambient", "clean", "post rock", "post-rock", "explosions" }))
            { out = ambientClean(); return true; }
        if (has ({ "blues", "srv", "stevie ray", "crunch", "classic rock", "ac/dc", "acdc" }))
            { out = bluesCrunch(); return true; }

        // Keyword fallback
        if (has ({ "heavy", "dark", "tight", "bright", "wet", "fuzzy", "metal", "brutal" }))
        {
            out = djent();
            if (has ({ "dark" }))   { out.amp[3] = 0.35f; out.amp[4] = 0.35f; out.superCut = true; }
            if (has ({ "bright" })) { out.amp[3] = 0.75f; out.amp[4] = 0.70f; }
            if (has ({ "wet" }))    { out.pedalOn[9] = true; out.pk[9][0] = 0.7f; out.pk[9][1] = 0.4f; out.pk[9][3] = 0.35f; }
            if (has ({ "fuzzy" }))  { out.pedalOn[1] = true; out.pk[1][0] = 0.6f; out.pk[1][1] = 0.5f; out.pk[1][2] = 0.5f; }
            return true;
        }
        return false;
    }
}
