#include "MainComponent.h"

static const char* pedalNames[10] = { "XPLODE+", "OCTANE", "DRIVE", "BOOST", "KILLGATE",
                                      "SHAPE EQ", "MASTER EQ", "MULTI-MOD", "DELAY", "REVERB" };
static const char* pedalKnobNames[10][4] = {
    { "SHIFT", "MIX", "", "" },             { "DRIVE", "MIX", "FILTER", "" },
    { "DRIVE", "LEVEL", "TONE", "" },       { "TONE", "LEVEL", "", "" },
    { "THRESH", "AMOUNT", "", "" },         { "LOW", "LOW-MID", "HI-MID", "HIGH" },
    { "LOW", "LOW-MID", "HI-MID", "HIGH" }, { "RATE", "DEPTH", "MIX", "" },
    { "TIME", "FEEDBACK", "MIX", "" },      { "SIZE", "DAMP", "", "MIX" } };

void MainComponent::addKnob (juce::Slider& s, juce::Label& l, const juce::String& name,
                             juce::Colour accent, double lo, double hi, double init,
                             std::function<void (float)> onChange)
{
    Theme::Knob* lf = &goldKnobs;
    if (accent == Theme::red) lf = &redKnobs;
    else if (accent == Theme::neonGreen) lf = &greenKnobs;
    else if (accent == Theme::neonBlue) lf = &blueKnobs;
    s.setLookAndFeel (lf);
    s.setSliderStyle (juce::Slider::RotaryVerticalDrag);
    s.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    s.setRange (lo, hi, 0.001);
    s.setValue (init, juce::dontSendNotification);
    s.onValueChange = [&s, onChange] { onChange ((float) s.getValue()); };
    addAndMakeVisible (s);
    l.setText (name, juce::dontSendNotification);
    l.setJustificationType (juce::Justification::centred);
    l.setColour (juce::Label::textColourId, Theme::text);
    l.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    addAndMakeVisible (l);
}

MainComponent::MainComponent()
{
    goldKnobs.accent = Theme::gold;       redKnobs.accent = Theme::red;
    greenKnobs.accent = Theme::neonGreen; blueKnobs.accent = Theme::neonBlue;

    addKnob (gain,     gainL,     "GAIN",     Theme::red,       0, 1, 0.5, [this] (float v) { amp.gain = v; });
    addKnob (bass,     bassL,     "BASS",     Theme::gold,      0, 1, 0.5, [this] (float v) { amp.bass = v; });
    addKnob (middle,   middleL,   "MIDDLE",   Theme::gold,      0, 1, 0.5, [this] (float v) { amp.middle = v; });
    addKnob (treble,   trebleL,   "TREBLE",   Theme::gold,      0, 1, 0.5, [this] (float v) { amp.treble = v; });
    addKnob (presence, presenceL, "PRESENCE", Theme::neonBlue,  0, 1, 0.5, [this] (float v) { amp.presence = v; });
    addKnob (push,     pushL,     "PUSH",     Theme::neonGreen, 0, 1, 0.3, [this] (float v) { amp.push = v; });
    addKnob (master,   masterL,   "MASTER",   Theme::gold,      0, 1, 0.5, [this] (float v) { amp.master = v; });

    channelBtn.setColour (juce::ToggleButton::textColourId, Theme::neonGreen);
    channelBtn.onClick = [this] { amp.lead = channelBtn.getToggleState(); };
    superCutBtn.setColour (juce::ToggleButton::textColourId, Theme::neonBlue);
    superCutBtn.onClick = [this] { amp.superCut = superCutBtn.getToggleState(); };
    addAndMakeVisible (channelBtn); addAndMakeVisible (superCutBtn);

    for (int i = 0; i < 10; ++i)
    {
        speakerBtns[i].setButtonText (juce::String (i + 1));
        speakerBtns[i].setClickingTogglesState (true);
        speakerBtns[i].setRadioGroupId (1);
        speakerBtns[i].setColour (juce::TextButton::buttonOnColourId, Theme::gold);
        speakerBtns[i].setColour (juce::TextButton::buttonColourId, Theme::panel);
        speakerBtns[i].onClick = [this, i] { amp.cab.speaker = i; amp.cab.useIR = false; };
        addAndMakeVisible (speakerBtns[i]);
    }
    speakerBtns[0].setToggleState (true, juce::dontSendNotification);

    irBtn.onClick = [this]
    {
        auto chooser = std::make_shared<juce::FileChooser> ("Pick an impulse response", juce::File(), "*.wav");
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                              [this, chooser] (const juce::FileChooser& fc)
                              { if (fc.getResult().existsAsFile()) amp.cab.loadIR (fc.getResult()); });
    };
    addAndMakeVisible (irBtn);

    addKnob (resonance, resonanceL, "RESONANCE", Theme::red,       0, 1, 0.5, [this] (float v) { amp.cab.resonance = v; });
    addKnob (air,       airL,       "AIR",       Theme::neonBlue,  0, 1, 0.5, [this] (float v) { amp.cab.air = v; });
    addKnob (room,      roomL,      "ROOM",      Theme::neonGreen, 0, 1, 0.2, [this] (float v) { amp.cab.room = v; });

    for (int p = 0; p < 10; ++p)
    {
        pedalOn[p].setButtonText (pedalNames[p]);
        pedalOn[p].setColour (juce::ToggleButton::textColourId, Theme::text);
        pedalOn[p].setColour (juce::ToggleButton::tickColourId, Theme::neonGreen);
        pedalOn[p].onClick = [this, p] { amp.pedalOn[p] = pedalOn[p].getToggleState(); };
        addAndMakeVisible (pedalOn[p]);
        for (int k = 0; k < 4; ++k)
        {
            if (juce::String (pedalKnobNames[p][k]).isEmpty()) continue;
            addKnob (pedalKnob[p][k], pedalKnobL[p][k], pedalKnobNames[p][k],
                     (p % 2 == 0) ? Theme::gold : Theme::neonGreen, 0, 1, 0.5,
                     [this, p, k] (float v) { amp.pk[p][k] = v; });
        }
    }

    // tone search
    toneBox.setTextToShowWhenEmpty ("Describe a tone or type a band...", Theme::text.withAlpha (0.5f));
    toneBox.setColour (juce::TextEditor::backgroundColourId, Theme::panel);
    toneBox.setColour (juce::TextEditor::textColourId, Theme::neonGreen);
    toneBox.setColour (juce::TextEditor::outlineColourId, Theme::gold);
    toneBox.onReturnKey = [this] { runToneSearch(); };
    toneBtn.onClick = [this] { runToneSearch(); };
    toneStatus.setColour (juce::Label::textColourId, Theme::neonBlue);
    addAndMakeVisible (toneBox); addAndMakeVisible (toneBtn); addAndMakeVisible (toneStatus);

    // quality and recording
    qualityBox.addItem ("Normal 44.1k / 16-bit", 1);
    qualityBox.addItem ("High 48k / 24-bit", 2);
    qualityBox.addItem ("Studio 96k / 24-bit", 3);
    qualityBox.addItem ("Ultra 192k / 32-bit", 4);
    qualityBox.setSelectedId (2, juce::dontSendNotification);
    qualityBox.onChange = [this] { applyQuality (qualityBox.getSelectedId()); };

    rateBox.addItem ("44.1 kHz", 1);  rateBox.addItem ("48 kHz", 2);
    rateBox.addItem ("96 kHz", 3);    rateBox.addItem ("192 kHz", 4);
    rateBox.setSelectedId (2, juce::dontSendNotification);
    rateBox.onChange = [this]
    {
        static const double r[4] = { 44100.0, 48000.0, 96000.0, 192000.0 };
        applyRate (r[juce::jlimit (0, 3, rateBox.getSelectedId() - 1)]);
    };

    depthBox.addItem ("16-bit", 1);  depthBox.addItem ("24-bit", 2);  depthBox.addItem ("32-bit float", 3);
    depthBox.setSelectedId (2, juce::dontSendNotification);

    recBtn.onClick = [this] { toggleRecording(); };
    for (auto* c : { (juce::Component*) &qualityBox, (juce::Component*) &rateBox,
                     (juce::Component*) &depthBox, (juce::Component*) &recBtn })
        addAndMakeVisible (c);

    settingsBtn.onClick = [this] { showAudioSettings(); };
    addAndMakeVisible (settingsBtn);

    setSize (1320, 760);
    setAudioChannels (1, 2);
    startTimerHz (30);
}

MainComponent::~MainComponent()
{
    for (auto* s : { &gain, &bass, &middle, &treble, &presence, &push, &master, &resonance, &air, &room })
        s->setLookAndFeel (nullptr);
    for (auto& row : pedalKnob) for (auto& s : row) s.setLookAndFeel (nullptr);
    recorder.stop();
    shutdownAudio();
}

void MainComponent::showAudioSettings()
{
    auto* sel = new juce::AudioDeviceSelectorComponent (deviceManager, 1, 2, 2, 2, false, false, true, false);
    sel->setSize (500, 420);
    juce::DialogWindow::LaunchOptions o;
    o.content.setOwned (sel);
    o.dialogTitle = "Audio Settings";
    o.dialogBackgroundColour = Theme::panel;
    o.launchAsync();
}

void MainComponent::prepareToPlay (int samplesPerBlock, double sampleRate)
{
    currentRate = sampleRate;
    amp.prepare (sampleRate, samplesPerBlock);
}

void MainComponent::getNextAudioBlock (const juce::AudioSourceChannelInfo& info)
{
    auto* buf = info.buffer;
    if (buf->getNumChannels() < 1) { info.clearActiveBufferRegion(); return; }
    amp.process (*buf);
    recorder.write (*buf);
    meterLevel = amp.level.load();
}

void MainComponent::releaseResources() {}

void MainComponent::applyRate (double rate)
{
    auto setup = deviceManager.getAudioDeviceSetup();
    setup.sampleRate = rate;
    deviceManager.setAudioDeviceSetup (setup, true);
}

void MainComponent::applyQuality (int idx)
{
    static const double rates[4]  = { 44100.0, 48000.0, 96000.0, 192000.0 };
    static const int    depths[4] = { 1, 2, 2, 3 };
    int i = juce::jlimit (0, 3, idx - 1);
    depthBox.setSelectedId (depths[i], juce::dontSendNotification);
    rateBox.setSelectedId (i + 1, juce::dontSendNotification);
    applyRate (rates[i]);
}

void MainComponent::toggleRecording()
{
    if (recorder.isRecording())
    {
        recorder.stop();
        recBtn.setButtonText ("REC");
        recBtn.setColour (juce::TextButton::buttonColourId, Theme::panel);
        return;
    }
    static const int bits[3] = { 16, 24, 32 };
    int depth = bits[juce::jlimit (0, 2, depthBox.getSelectedId() - 1)];
    auto dir  = juce::File::getSpecialLocation (juce::File::userMusicDirectory)
                    .getChildFile ("Golden Metal Zone");
    dir.createDirectory();
    auto file = dir.getChildFile ("Take " + juce::Time::getCurrentTime().formatted ("%Y-%m-%d %H-%M-%S") + ".wav");
    if (recorder.start (file, currentRate, depth))
    {
        recBtn.setButtonText ("STOP");
        recBtn.setColour (juce::TextButton::buttonColourId, Theme::red);
    }
}

void MainComponent::applyTone (const TonePreset& t)
{
    juce::Slider* hs[7] = { &gain, &bass, &middle, &treble, &presence, &push, &master };
    for (int i = 0; i < 7; ++i) hs[i]->setValue (t.amp[i], juce::sendNotificationSync);

    channelBtn.setToggleState (t.lead, juce::dontSendNotification);      amp.lead = t.lead;
    superCutBtn.setToggleState (t.superCut, juce::dontSendNotification); amp.superCut = t.superCut;

    speakerBtns[t.speaker].setToggleState (true, juce::dontSendNotification);
    amp.cab.speaker = t.speaker; amp.cab.useIR = false;
    resonance.setValue (t.cab[0], juce::sendNotificationSync);
    air.setValue       (t.cab[1], juce::sendNotificationSync);
    room.setValue      (t.cab[2], juce::sendNotificationSync);

    for (int p = 0; p < 10; ++p)
    {
        pedalOn[p].setToggleState (t.pedalOn[p], juce::dontSendNotification);
        amp.pedalOn[p] = t.pedalOn[p];
        for (int k = 0; k < 4; ++k)
        {
            if (juce::String (pedalKnobNames[p][k]).isEmpty()) continue;
            float v = t.pedalOn[p] ? t.pk[p][k] : 0.5f;
            pedalKnob[p][k].setValue (v, juce::sendNotificationSync);
        }
    }
}

void MainComponent::runToneSearch()
{
    TonePreset t {};
    if (ToneSearch::search (toneBox.getText(), t))
    {
        applyTone (t);
        toneStatus.setText ("Tone matched. Tweak to taste.", juce::dontSendNotification);
    }
    else
        toneStatus.setText ("No match. Try a band or words like heavy, clean, dark.", juce::dontSendNotification);
}

void MainComponent::paint (juce::Graphics& g)
{
    g.fillAll (Theme::bg);
    auto b = getLocalBounds().toFloat();

    auto head = juce::Rectangle<float> (b.getWidth() * 0.18f, 80.0f, b.getWidth() * 0.64f, 110.0f);
    g.setColour (Theme::panel); g.fillRoundedRectangle (head, 8.0f);
    g.setColour (Theme::gold);  g.drawRoundedRectangle (head, 8.0f, 2.0f);
    g.setFont (juce::FontOptions (22.0f, juce::Font::bold));
    g.drawText ("GOLDEN METAL ZONE", head.removeFromTop (30.0f), juce::Justification::centred);

    auto cab = juce::Rectangle<float> (b.getWidth() * 0.12f, 205.0f, b.getWidth() * 0.76f, 300.0f);
    g.setColour (Theme::panel.darker (0.4f)); g.fillRoundedRectangle (cab, 6.0f);
    g.setColour (Theme::red.withAlpha (0.7f)); g.drawRoundedRectangle (cab, 6.0f, 2.0f);

    auto m = juce::Rectangle<float> (b.getWidth() - 34.0f, 205.0f, 14.0f, 300.0f);
    g.setColour (Theme::panel); g.fillRect (m);
    g.setColour (meterLevel > 0.9f ? Theme::red : Theme::neonGreen);
    g.fillRect (m.withTop (m.getBottom() - m.getHeight() * juce::jlimit (0.0f, 1.0f, meterLevel)));
}

void MainComponent::resized()
{
    auto b = getLocalBounds();
    int W = b.getWidth();

    // top bar: tone search left, quality right
    toneBox.setBounds    (20, 16, 300, 28);
    toneBtn.setBounds    (326, 16, 110, 28);
    toneStatus.setBounds (20, 48, 420, 20);
    qualityBox.setBounds (W - 600, 16, 190, 28);
    rateBox.setBounds    (W - 404, 16, 90, 28);
    depthBox.setBounds   (W - 308, 16, 110, 28);
    recBtn.setBounds     (W - 192, 16, 80, 28);
    settingsBtn.setBounds (W - 106, 16, 86, 28);

    // amp head
    int hx = (int) (W * 0.18f) + 20, hw = (int) (W * 0.64f) - 40;
    juce::Slider* hs[7] = { &gain, &bass, &middle, &treble, &presence, &push, &master };
    juce::Label*  hl[7] = { &gainL, &bassL, &middleL, &trebleL, &presenceL, &pushL, &masterL };
    int cw = hw / 9;
    channelBtn.setBounds (hx, 125, cw, 24);
    for (int i = 0; i < 7; ++i)
    {
        hs[i]->setBounds (hx + (i + 1) * cw + 4, 112, cw - 8, cw - 8);
        hl[i]->setBounds (hx + (i + 1) * cw, 112 + cw - 6, cw, 16);
    }
    superCutBtn.setBounds (hx + 8 * cw, 125, cw + 20, 24);

    // cab
    int cx = (int) (W * 0.12f) + 20, cy = 222, cwid = (int) (W * 0.76f) - 40;
    int bw = 44;
    for (int i = 0; i < 10; ++i) speakerBtns[i].setBounds (cx + i * (bw + 6), cy, bw, 34);
    irBtn.setBounds (cx + 10 * (bw + 6), cy, bw, 34);
    juce::Slider* cs[3] = { &resonance, &air, &room };
    juce::Label*  cl[3] = { &resonanceL, &airL, &roomL };
    for (int i = 0; i < 3; ++i)
    {
        int kx = cx + cwid - (3 - i) * 90;
        cs[i]->setBounds (kx, cy + 70, 56, 56);
        cl[i]->setBounds (kx - 14, cy + 126, 84, 16);
    }

    // pedal row
    int py = 520, pw = (W - 40) / 10;
    for (int p = 0; p < 10; ++p)
    {
        int px = 20 + p * pw;
        pedalOn[p].setBounds (px + 4, py, pw - 8, 24);
        int shown = 0;
        for (int k = 0; k < 4; ++k)
        {
            if (juce::String (pedalKnobNames[p][k]).isEmpty())
            { pedalKnob[p][k].setBounds (0, 0, 0, 0); pedalKnobL[p][k].setBounds (0, 0, 0, 0); continue; }
            int kx = px + 4 + (shown % 2) * (pw / 2 - 2);
            int ky = py + 34 + (shown / 2) * 78;
            pedalKnob[p][k].setBounds (kx, ky, pw / 2 - 8, pw / 2 - 8);
            pedalKnobL[p][k].setBounds (kx - 4, ky + pw / 2 - 8, pw / 2, 14);
            ++shown;
        }
    }
}
