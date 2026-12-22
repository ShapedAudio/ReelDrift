#include <cmath>
#include "PluginEditor.h"

namespace Palette
{
    const juce::Colour woodDark    (0xff261409);
    const juce::Colour woodMid     (0xff4a2d18);
    const juce::Colour woodWarm    (0xff5f3b21);
    const juce::Colour woodLight   (0xff784c2b);

    const juce::Colour chassisTop  (0xff1b1917);
    const juce::Colour chassisBot  (0xff0f0d0c);
    const juce::Colour bayFill     (0xff100f0e);
    const juce::Colour bayBorder   (0xff2d2925);
    const juce::Colour bezelDark   (0xff080706);

    const juce::Colour cream       (0xffeae2d3);
    const juce::Colour creamDim    (0xff9e9485);
    const juce::Colour creamMuted  (0xff6e665c);

    const juce::Colour amberBright (0xfffff1cc);
    const juce::Colour amberCore   (0xffffb347);
    const juce::Colour amberHot    (0xffff7a1a);
    const juce::Colour amberDeep   (0xff6e3706);
    const juce::Colour redZone     (0xffcc2b18);

    const juce::Colour crtDark     (0xff060c09);
    const juce::Colour crtInner    (0xff0d1c15);
    const juce::Colour sage        (0xff86b8a2);
}

void ReelDriftLookAndFeel::drawRotarySlider (juce::Graphics& g,
                                             int x, int y, int width, int height,
                                             float sliderPos,
                                             float startAngle,
                                             float endAngle,
                                             juce::Slider& slider)
{
    const auto bounds = juce::Rectangle<float> (static_cast<float> (x), static_cast<float> (y),
                                                static_cast<float> (width), static_cast<float> (height));
    const float cx = bounds.getCentreX();
    const float cy = bounds.getCentreY();
    const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.38f;
    const float angle = startAngle + sliderPos * (endAngle - startAngle);
    const bool isHero = slider.getComponentID() == "hero";

    const int tickCount = isHero ? 19 : 15;
    for (int i = 0; i < tickCount; ++i)
    {
        const float norm = static_cast<float> (i) / static_cast<float> (tickCount - 1);
        const float a = startAngle + norm * (endAngle - startAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == tickCount / 2 || i == tickCount - 1);
        const float r1 = radius + 6.0f;
        const float r2 = r1 + (major ? 6.0f : 3.5f);
        g.setColour (major ? Palette::creamDim.withAlpha (0.85f) : Palette::creamMuted.withAlpha (0.45f));
        g.drawLine (cx + std::cos (a) * r1, cy + std::sin (a) * r1,
                    cx + std::cos (a) * r2, cy + std::sin (a) * r2,
                    major ? 1.4f : 1.0f);
    }

    g.setColour (juce::Colours::black.withAlpha (0.68f));
    g.fillEllipse (cx - radius + 1.5f, cy - radius + 5.0f, radius * 2.0f, radius * 2.0f);

    juce::ColourGradient outerGrad (juce::Colour (0xff3a3530), cx - radius * 0.4f, cy - radius * 0.6f,
                                    juce::Colour (0xff0a0908), cx + radius * 0.7f, cy + radius * 0.8f, true);
    g.setGradientFill (outerGrad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    const float skirtR = radius * 0.90f;
    const int flutes = isHero ? 28 : 22;
    for (int i = 0; i < flutes; ++i)
    {
        const float a = static_cast<float> (i) * juce::MathConstants<float>::twoPi / static_cast<float> (flutes);
        g.setColour (juce::Colour (0x22ffffff));
        g.drawLine (cx + std::cos (a) * (skirtR * 0.82f), cy + std::sin (a) * (skirtR * 0.82f),
                    cx + std::cos (a) * (radius * 0.98f), cy + std::sin (a) * (radius * 0.98f),
                    1.0f);
    }

    const float capR = radius * 0.74f;
    juce::ColourGradient capGrad (juce::Colour (0xff2e2a26), cx - capR * 0.45f, cy - capR * 0.55f,
                                  juce::Colour (0xff12100e), cx + capR * 0.55f, cy + capR * 0.65f, true);
    g.setGradientFill (capGrad);
    g.fillEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);
    g.setColour (juce::Colour (0x38eae2d3));
    g.drawEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 1.0f);

    if (isHero)
    {
        g.setColour (Palette::amberHot.withAlpha (0.28f));
        g.drawEllipse (cx - radius - 2.0f, cy - radius - 2.0f, (radius + 2.0f) * 2.0f, (radius + 2.0f) * 2.0f, 1.8f);
    }

    const float pAngle = angle - juce::MathConstants<float>::halfPi;
    const float px1 = cx + std::cos (pAngle) * (isHero ? capR * 0.10f : capR * 0.28f);
    const float py1 = cy + std::sin (pAngle) * (isHero ? capR * 0.10f : capR * 0.28f);
    const float px2 = cx + std::cos (pAngle) * (capR * 0.94f);
    const float py2 = cy + std::sin (pAngle) * (capR * 0.94f);

    if (isHero)
    {
        g.setColour (Palette::amberHot.withAlpha (0.45f));
        g.drawLine (px1, py1, px2, py2, 5.2f);
        g.setColour (Palette::amberCore);
        g.drawLine (px1, py1, px2, py2, 2.4f);
    }
    else
    {
        g.setColour (Palette::cream);
        g.drawLine (px1, py1, px2, py2, 1.9f);
    }
}

void ReelDriftLookAndFeel::drawToggleButton (juce::Graphics& g,
                                             juce::ToggleButton& button,
                                             bool isHighlighted,
                                             bool isDown)
{
    juce::ignoreUnused (isDown);
    const auto bounds = button.getLocalBounds().toFloat();
    const bool on = button.getToggleState();

    if (button.getComponentID() == "power")
    {
        const float lampX = bounds.getX() + 6.0f;
        const float lampY = bounds.getCentreY() - 5.0f;
        if (on)
        {
            juce::ColourGradient glow (Palette::amberHot.withAlpha (0.85f), lampX + 5.0f, lampY + 5.0f,
                                       Palette::amberHot.withAlpha (0.0f), lampX + 5.0f, lampY - 8.0f, true);
            g.setGradientFill (glow);
            g.fillEllipse (lampX - 7.0f, lampY - 7.0f, 24.0f, 24.0f);
        }
        g.setColour (on ? Palette::amberBright : juce::Colour (0xff2b2723));
        g.fillEllipse (lampX, lampY, 10.0f, 10.0f);
        g.setColour (on ? Palette::amberHot : (isHighlighted ? Palette::creamDim : Palette::bayBorder));
        g.drawEllipse (lampX, lampY, 10.0f, 10.0f, 1.0f);
        g.setColour (on ? Palette::cream : Palette::creamMuted);
        g.setFont (juce::FontOptions ("Avenir Next", 10.0f, juce::Font::bold));
        g.drawText ("POWER", juce::Rectangle<float> (lampX + 16.0f, bounds.getY(), bounds.getWidth() - 22.0f, bounds.getHeight()),
                    juce::Justification::centredLeft, false);
        return;
    }

    g.setColour (on ? juce::Colour (0xff3a210c) : juce::Colour (0xff141210));
    g.fillRoundedRectangle (bounds.reduced (0.5f), 4.0f);
    g.setColour (on ? Palette::amberCore.withAlpha (0.85f) : (isHighlighted ? Palette::creamDim : Palette::bayBorder));
    g.drawRoundedRectangle (bounds.reduced (0.5f), 4.0f, 1.0f);
    g.setColour (on ? Palette::amberCore : Palette::creamDim);
    g.setFont (juce::FontOptions ("Menlo", 9.5f, juce::Font::bold));
    g.drawText (button.getButtonText(), bounds, juce::Justification::centred, false);
}

ReelDriftAudioProcessorEditor::ReelDriftAudioProcessorEditor (ReelDriftAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lookAndFeel);

    auto setupKnob = [this] (juce::Slider& slider, const juce::String& role, double defaultVal)
    {
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        slider.setComponentID (role);
        slider.setDoubleClickReturnValue (true, defaultVal);
        addAndMakeVisible (slider);
    };

    setupKnob (timeSlider,     "hero", 380.0);
    setupKnob (feedbackSlider, "core", 0.48);
    setupKnob (wowSlider,      "core", 0.25);
    setupKnob (flutterSlider,  "core", 0.20);
    setupKnob (driveSlider,    "core", 0.30);
    setupKnob (toneSlider,     "core", 0.62);
    setupKnob (mixSlider,      "core", 0.38);

    syncButton.setButtonText ("SYNC");
    syncButton.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    addAndMakeVisible (syncButton);

    pingPongButton.setButtonText ("PING-PONG");
    pingPongButton.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    addAndMakeVisible (pingPongButton);

    powerButton.setComponentID ("power");
    powerButton.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    addAndMakeVisible (powerButton);

    noteDivBox.addItemList (juce::StringArray { "1/16", "1/8", "1/8D", "1/4", "1/4D", "1/2" }, 1);
    noteDivBox.setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff141210));
    noteDivBox.setColour (juce::ComboBox::outlineColourId, Palette::bayBorder);
    noteDivBox.setColour (juce::ComboBox::textColourId, Palette::amberCore);
    noteDivBox.setColour (juce::ComboBox::arrowColourId, Palette::creamDim);
    addAndMakeVisible (noteDivBox);

    auto styleTabButton = [this] (juce::TextButton& btn, int groupId)
    {
        btn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff141210));
        btn.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xff3a210c));
        btn.setColour (juce::TextButton::textColourOffId, Palette::creamDim);
        btn.setColour (juce::TextButton::textColourOnId, Palette::amberCore);
        btn.setClickingTogglesState (true);
        btn.setRadioGroupId (groupId);
        addAndMakeVisible (btn);
    };

    styleTabButton (slotAButton, 401);
    styleTabButton (slotBButton, 401);
    slotAButton.setToggleState (true, juce::dontSendNotification);
    slotAButton.onClick = [this] { switchAbSlot (false); };
    slotBButton.onClick = [this] { switchAbSlot (true); };

    styleTabButton (presetSlapButton, 201);
    styleTabButton (presetWarmButton, 201);
    styleTabButton (presetDubButton, 201);
    styleTabButton (presetGhostButton, 201);
    presetWarmButton.setToggleState (true, juce::dontSendNotification);

    presetSlapButton.onClick  = [this] { applyPreset (0); };
    presetWarmButton.onClick  = [this] { applyPreset (1); };
    presetDubButton.onClick   = [this] { applyPreset (2); };
    presetGhostButton.onClick = [this] { applyPreset (3); };

    zoomButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff141210));
    zoomButton.setColour (juce::TextButton::textColourOffId, Palette::creamDim);
    zoomButton.onClick = [this]
    {
        static constexpr std::array<float, 3> scales { 0.8f, 1.0f, 1.2f };
        static constexpr std::array<const char*, 3> labels { "80%", "100%", "120%" };
        zoomIndex = (zoomIndex + 1) % 3;
        zoomButton.setButtonText (labels[static_cast<size_t> (zoomIndex)]);
        setScaleFactor (scales[static_cast<size_t> (zoomIndex)]);
    };
    addAndMakeVisible (zoomButton);

    timeAttachment     = std::make_unique<SliderAttachment> (audioProcessor.apvts, "time",     timeSlider);
    feedbackAttachment = std::make_unique<SliderAttachment> (audioProcessor.apvts, "feedback", feedbackSlider);
    wowAttachment      = std::make_unique<SliderAttachment> (audioProcessor.apvts, "wow",      wowSlider);
    flutterAttachment  = std::make_unique<SliderAttachment> (audioProcessor.apvts, "flutter",  flutterSlider);
    driveAttachment    = std::make_unique<SliderAttachment> (audioProcessor.apvts, "drive",    driveSlider);
    toneAttachment     = std::make_unique<SliderAttachment> (audioProcessor.apvts, "tone",     toneSlider);
    mixAttachment      = std::make_unique<SliderAttachment> (audioProcessor.apvts, "mix",      mixSlider);
    syncAttachment     = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "sync",     syncButton);
    pingPongAttachment = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "pingPong", pingPongButton);
    powerAttachment    = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "power",    powerButton);
    noteDivAttachment  = std::make_unique<ComboAttachment>  (audioProcessor.apvts, "noteDiv",  noteDivBox);

    stateA = audioProcessor.apvts.copyState();

    setSize (1100, 680);
    startTimerHz (60);
}

ReelDriftAudioProcessorEditor::~ReelDriftAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void ReelDriftAudioProcessorEditor::switchAbSlot (bool selectB)
{
    if (selectB == slotBActive)
        return;

    if (slotBActive)
        stateB = audioProcessor.apvts.copyState();
    else
        stateA = audioProcessor.apvts.copyState();

    slotBActive = selectB;

    if (selectB)
    {
        if (! slotBInitialized)
        {
            stateB = stateA.createCopy();
            slotBInitialized = true;
        }
        audioProcessor.apvts.replaceState (stateB.createCopy());
    }
    else
    {
        audioProcessor.apvts.replaceState (stateA.createCopy());
    }
    repaint();
}

void ReelDriftAudioProcessorEditor::applyPreset (int index)
{
    auto setParam = [this] (const juce::String& id, float value)
    {
        if (auto* param = audioProcessor.apvts.getParameter (id))
            param->setValueNotifyingHost (param->convertTo0to1 (value));
    };

    auto setAll = [&] (float timeMs, float fb, float wow, float flut, float drive, float tone, float mix, bool pp)
    {
        setParam ("time", timeMs);
        setParam ("feedback", fb);
        setParam ("wow", wow);
        setParam ("flutter", flut);
        setParam ("drive", drive);
        setParam ("tone", tone);
        setParam ("mix", mix);
        setParam ("pingPong", pp ? 1.0f : 0.0f);

        timeSlider.setDoubleClickReturnValue (true, timeMs);
        feedbackSlider.setDoubleClickReturnValue (true, fb);
        wowSlider.setDoubleClickReturnValue (true, wow);
        flutterSlider.setDoubleClickReturnValue (true, flut);
        driveSlider.setDoubleClickReturnValue (true, drive);
        toneSlider.setDoubleClickReturnValue (true, tone);
        mixSlider.setDoubleClickReturnValue (true, mix);
    };

    if (index == 0)
        setAll (115.0f, 0.22f, 0.12f, 0.15f, 0.35f, 0.68f, 0.34f, false);
    else if (index == 1)
        setAll (380.0f, 0.48f, 0.25f, 0.20f, 0.30f, 0.62f, 0.38f, true);
    else if (index == 2)
        setAll (520.0f, 0.72f, 0.52f, 0.38f, 0.58f, 0.44f, 0.48f, true);
    else
        setAll (740.0f, 0.80f, 0.65f, 0.28f, 0.45f, 0.36f, 0.45f, true);

    repaint();
}

float ReelDriftAudioProcessorEditor::rmsToVuNormalized (float rms) noexcept
{
    const float db = juce::Decibels::gainToDecibels (rms, -60.0f);
    return juce::jlimit (0.0f, 1.0f, (db + 26.0f) / 30.0f);
}

juce::String ReelDriftAudioProcessorEditor::formatDb (float db)
{
    if (db <= -59.5f)
        return "-inf dB";
    return (db > 0.0f ? "+" : "") + juce::String (db, 1) + " dB";
}

void ReelDriftAudioProcessorEditor::timerCallback()
{
    const bool powered = audioProcessor.apvts.getRawParameterValue ("power")->load() > 0.5f;
    const float delayMs = audioProcessor.getActiveDelayMs();
    const float mod = audioProcessor.getMotionOffset();
    if (powered)
    {
        const float speed = juce::jlimit (0.015f, 0.11f, 22.0f / juce::jmax (80.0f, delayMs));
        reelAngle = std::fmod (reelAngle + speed + mod * 0.002f, juce::MathConstants<float>::twoPi);
    }

    const float rms = audioProcessor.getFeedbackMeterRms();
    const float target = rmsToVuNormalized (rms);
    vuDisplay += (target - vuDisplay) * (target > vuDisplay ? 0.28f : 0.09f);
    vuDbDisplay = juce::Decibels::gainToDecibels (rms, -60.0f);

    const bool syncOn = audioProcessor.apvts.getRawParameterValue ("sync")->load() > 0.5f;
    noteDivBox.setEnabled (syncOn);
    noteDivBox.setAlpha (syncOn ? 1.0f : 0.45f);

    repaint();
}

juce::String ReelDriftAudioProcessorEditor::formatReadout (const juce::String& paramId) const
{
    if (paramId == "time")
    {
        const bool syncOn = audioProcessor.apvts.getRawParameterValue ("sync")->load() > 0.5f;
        if (syncOn)
            return noteDivBox.getText() + " (" + juce::String (static_cast<int> (std::round (audioProcessor.getActiveDelayMs()))) + " ms)";
        return juce::String (static_cast<int> (std::round (audioProcessor.apvts.getRawParameterValue ("time")->load()))) + " ms";
    }
    const float v = audioProcessor.apvts.getRawParameterValue (paramId)->load();
    return juce::String (static_cast<int> (std::round (v * 100.0f))) + "%";
}

void ReelDriftAudioProcessorEditor::drawWoodPanel (juce::Graphics& g, juce::Rectangle<float> area, bool isLeft) const
{
    juce::ColourGradient baseGrad (isLeft ? Palette::woodLight : Palette::woodMid,
                                   area.getX(), area.getY(),
                                   isLeft ? Palette::woodDark : Palette::woodWarm,
                                   area.getRight(), area.getY(), false);
    g.setGradientFill (baseGrad);
    g.fillRect (area);

    for (float x = area.getX(); x < area.getRight(); x += 3.0f)
    {
        const float wave = std::sin (x * 0.42f + (isLeft ? 0.5f : 1.8f));
        const float alpha = 0.09f + 0.08f * std::abs (wave);
        g.setColour (wave > 0.0f ? Palette::woodDark.withAlpha (alpha)
                                 : Palette::woodLight.withAlpha (alpha * 0.55f));
        g.drawVerticalLine (static_cast<int> (x), area.getY(), area.getBottom());
    }

    const float bevelX = isLeft ? area.getRight() - 2.0f : area.getX();
    g.setColour (juce::Colours::black.withAlpha (0.85f));
    g.fillRect (bevelX, area.getY(), 2.0f, area.getHeight());
}

void ReelDriftAudioProcessorEditor::drawChassisScrew (juce::Graphics& g, float cx, float cy, float r) const
{
    juce::ColourGradient grad (juce::Colour (0xff5c5750), cx - r * 0.4f, cy - r * 0.4f,
                               juce::Colour (0xff121110), cx + r * 0.6f, cy + r * 0.6f, true);
    g.setGradientFill (grad);
    g.fillEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f);
    g.setColour (juce::Colour (0xff070605));
    g.drawEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f, 1.0f);
    g.drawLine (cx - r * 0.6f, cy - r * 0.35f, cx + r * 0.6f, cy + r * 0.35f, 1.3f);
}

void ReelDriftAudioProcessorEditor::drawBayFrame (juce::Graphics& g, juce::Rectangle<float> area) const
{
    g.setColour (Palette::bayFill);
    g.fillRoundedRectangle (area, 8.0f);
    g.setColour (Palette::bayBorder);
    g.drawRoundedRectangle (area, 8.0f, 1.2f);
}

void ReelDriftAudioProcessorEditor::drawReel (juce::Graphics& g, float cx, float cy, float r, float angle, float tapeFill) const
{
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillEllipse (cx - r + 2.0f, cy - r + 4.0f, r * 2.0f, r * 2.0f);

    const float tapeR = r * (0.48f + 0.42f * tapeFill);
    g.setColour (juce::Colour (0xff2b1b11));
    g.fillEllipse (cx - tapeR, cy - tapeR, tapeR * 2.0f, tapeR * 2.0f);

    juce::ColourGradient metal (juce::Colour (0xff6e6a64), cx - r * 0.6f, cy - r * 0.6f,
                                juce::Colour (0xff2a2724), cx + r * 0.7f, cy + r * 0.7f, true);
    g.setGradientFill (metal);
    g.fillEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f);

    g.setColour (juce::Colour (0xff1a1816));
    for (int i = 0; i < 3; ++i)
    {
        const float a = angle + static_cast<float> (i) * juce::MathConstants<float>::twoPi / 3.0f;
        juce::Path cutout;
        cutout.addPieSegment (cx - r * 0.84f, cy - r * 0.84f, r * 1.68f, r * 1.68f, a - 0.56f, a + 0.56f, 0.48f);
        g.fillPath (cutout);
    }

    g.setColour (Palette::cream.withAlpha (0.25f));
    g.drawEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f, 1.4f);

    const float hubR = r * 0.28f;
    g.setColour (juce::Colour (0xff181614));
    g.fillEllipse (cx - hubR, cy - hubR, hubR * 2.0f, hubR * 2.0f);
    g.setColour (Palette::amberCore.withAlpha (0.65f));
    g.drawEllipse (cx - hubR * 0.62f, cy - hubR * 0.62f, hubR * 1.24f, hubR * 1.24f, 2.0f);

    g.setColour (juce::Colour (0xffd8d3ca));
    g.fillEllipse (cx - 5.0f, cy - 5.0f, 10.0f, 10.0f);
}

void ReelDriftAudioProcessorEditor::drawTapeTransportBay (juce::Graphics& g, juce::Rectangle<float> area) const
{
    drawBayFrame (g, area);

    const auto deck = area.reduced (12.0f, 12.0f).withTrimmedBottom (28.0f);
    juce::ColourGradient deckBg (juce::Colour (0xff181512), deck.getCentreX(), deck.getY(),
                                 juce::Colour (0xff0a0908), deck.getCentreX(), deck.getBottom(), false);
    g.setGradientFill (deckBg);
    g.fillRoundedRectangle (deck, 6.0f);

    const float reelR = 64.0f;
    const float reelY = deck.getY() + 80.0f;
    const float leftX = deck.getX() + deck.getWidth() * 0.28f;
    const float rightX = deck.getX() + deck.getWidth() * 0.72f;

    const float headY = deck.getBottom() - 26.0f;
    g.setColour (juce::Colour (0xff5c3519));
    g.drawLine (leftX - reelR * 0.62f, reelY + reelR * 0.35f, deck.getX() + 34.0f, headY, 2.4f);
    g.drawLine (deck.getX() + 34.0f, headY, deck.getRight() - 34.0f, headY, 2.4f);
    g.drawLine (deck.getRight() - 34.0f, headY, rightX + reelR * 0.62f, reelY + reelR * 0.35f, 2.4f);

    g.setColour (juce::Colour (0xff8a847c));
    g.fillEllipse (deck.getX() + 28.0f, headY - 6.0f, 12.0f, 12.0f);
    g.fillEllipse (deck.getRight() - 40.0f, headY - 6.0f, 12.0f, 12.0f);

    const juce::Rectangle<float> headBlock (deck.getCentreX() - 38.0f, headY - 12.0f, 76.0f, 22.0f);
    g.setColour (juce::Colour (0xff2b2723));
    g.fillRoundedRectangle (headBlock, 3.0f);
    g.setColour (Palette::bayBorder);
    g.drawRoundedRectangle (headBlock, 3.0f, 1.0f);
    g.setColour (Palette::amberCore.withAlpha (0.8f));
    g.drawLine (headBlock.getCentreX() - 10.0f, headBlock.getY() + 4.0f,
                headBlock.getCentreX() + 10.0f, headBlock.getY() + 4.0f, 1.6f);

    const float timeNorm = juce::jlimit (0.0f, 1.0f, audioProcessor.getActiveDelayMs() / 1500.0f);
    drawReel (g, leftX, reelY, reelR, reelAngle, 0.78f - timeNorm * 0.25f);
    drawReel (g, rightX, reelY, reelR, reelAngle * 1.04f + 0.4f, 0.32f + timeNorm * 0.40f);

    g.setColour (Palette::bayBorder);
    g.drawRoundedRectangle (deck, 6.0f, 1.0f);

    const float footerY = area.getBottom() - 26.0f;
    g.setColour (Palette::cream);
    g.setFont (juce::FontOptions ("Avenir Next", 10.5f, juce::Font::bold));
    g.drawText ("TAPE TRANSPORT",
                juce::Rectangle<float> (area.getX() + 12.0f, footerY, 150.0f, 16.0f),
                juce::Justification::centredLeft, false);

    g.setColour (Palette::amberCore);
    g.setFont (juce::FontOptions ("Menlo", 9.5f, juce::Font::bold));
    const bool powered = audioProcessor.apvts.getRawParameterValue ("power")->load() > 0.5f;
    g.drawText (powered ? "ROLLING" : "STOPPED",
                juce::Rectangle<float> (area.getRight() - 80.0f, footerY, 68.0f, 16.0f),
                juce::Justification::centredRight, false);
}

void ReelDriftAudioProcessorEditor::drawEchoMonitorBay (juce::Graphics& g, juce::Rectangle<float> area) const
{
    drawBayFrame (g, area);

    const auto screen = area.reduced (12.0f, 12.0f).withTrimmedBottom (28.0f);
    g.setColour (Palette::bezelDark);
    g.fillRoundedRectangle (screen.expanded (2.0f), 8.0f);

    juce::ColourGradient crtBg (Palette::crtInner, screen.getCentreX(), screen.getCentreY(),
                                Palette::crtDark, screen.getX(), screen.getY(), true);
    g.setGradientFill (crtBg);
    g.fillRoundedRectangle (screen, 6.0f);

    g.saveState();
    juce::Path clip;
    clip.addRoundedRectangle (screen, 6.0f);
    g.reduceClipRegion (clip);

    g.setColour (Palette::sage.withAlpha (0.11f));
    for (int i = 1; i < 8; ++i)
    {
        const float gx = screen.getX() + screen.getWidth() * (static_cast<float> (i) / 8.0f);
        g.drawLine (gx, screen.getY(), gx, screen.getBottom(), 1.0f);
    }
    for (int j = 1; j < 5; ++j)
    {
        const float gy = screen.getY() + screen.getHeight() * (static_cast<float> (j) / 5.0f);
        g.drawLine (screen.getX(), gy, screen.getRight(), gy, 1.0f);
    }

    const float fb = audioProcessor.apvts.getRawParameterValue ("feedback")->load();
    const float drive = audioProcessor.apvts.getRawParameterValue ("drive")->load();
    const float tone = audioProcessor.apvts.getRawParameterValue ("tone")->load();
    const float delayMs = audioProcessor.getActiveDelayMs();
    const float mod = audioProcessor.getMotionOffset();
    const bool pp = audioProcessor.apvts.getRawParameterValue ("pingPong")->load() > 0.5f;

    const float padX = 24.0f;
    const float plotW = screen.getWidth() - padX * 2.0f;
    const float baseY = screen.getBottom() - 28.0f;
    const float maxH = screen.getHeight() - 62.0f;

    g.setColour (Palette::sage.withAlpha (0.28f));
    g.drawLine (screen.getX() + padX, baseY, screen.getRight() - padX, baseY, 1.2f);

    const float dryX = screen.getX() + padX;
    g.setColour (Palette::sage);
    g.fillRoundedRectangle (dryX - 3.0f, baseY - maxH, 6.0f, maxH, 2.0f);

    const float timeScale = juce::jlimit (0.08f, 0.30f, delayMs / 1600.0f);
    float amp = 1.0f;
    for (int tap = 1; tap <= 10; ++tap)
    {
        amp *= fb;
        if (amp < 0.04f)
            break;

        const float wobblePx = mod * 1.4f * static_cast<float> (tap) * 0.5f;
        const float xNorm = static_cast<float> (tap) * timeScale;
        if (xNorm > 1.0f)
            break;

        const float tx = dryX + plotW * xNorm + wobblePx;
        const float h = maxH * amp;
        const float w = 6.0f + drive * 6.0f + (1.0f - tone) * 4.0f;
        const float yShift = pp ? ((tap % 2 == 1) ? -4.0f : 4.0f) : 0.0f;

        g.setColour (Palette::amberHot.withAlpha (0.26f * amp));
        g.fillRoundedRectangle (tx - w * 1.2f, baseY - h + yShift - 4.0f, w * 2.4f, h + 4.0f, 5.0f);

        const auto tapColour = Palette::sage.interpolatedWith (Palette::amberCore, juce::jlimit (0.0f, 1.0f, 0.35f + drive * 0.65f));
        g.setColour (tapColour.withAlpha (juce::jlimit (0.18f, 0.96f, amp)));
        g.fillRoundedRectangle (tx - w * 0.5f, baseY - h + yShift, w, h, 2.5f);
    }

    for (float y = screen.getY(); y < screen.getBottom(); y += 3.0f)
    {
        g.setColour (juce::Colours::black.withAlpha (0.13f));
        g.drawHorizontalLine (static_cast<int> (y), screen.getX(), screen.getRight());
    }

    g.setFont (juce::FontOptions ("Menlo", 9.0f, juce::Font::plain));
    g.setColour (Palette::sage);
    g.drawText ("- DRY", juce::Rectangle<float> (screen.getX() + 10.0f, screen.getY() + 8.0f, 60.0f, 14.0f),
                juce::Justification::centredLeft, false);

    g.setColour (Palette::amberCore);
    g.drawText ("- ECHO TAPS", juce::Rectangle<float> (screen.getX() + 62.0f, screen.getY() + 8.0f, 110.0f, 14.0f),
                juce::Justification::centredLeft, false);

    g.setColour (Palette::creamMuted);
    g.drawText (formatReadout ("time"),
                juce::Rectangle<float> (screen.getRight() - 130.0f, screen.getY() + 8.0f, 120.0f, 14.0f),
                juce::Justification::centredRight, false);

    g.restoreState();

    const float footerY = area.getBottom() - 26.0f;
    g.setColour (Palette::cream);
    g.setFont (juce::FontOptions ("Avenir Next", 10.5f, juce::Font::bold));
    g.drawText ("ECHO & DRIFT",
                juce::Rectangle<float> (area.getX() + 12.0f, footerY, 130.0f, 16.0f),
                juce::Justification::centredLeft, false);
}

void ReelDriftAudioProcessorEditor::drawVuBay (juce::Graphics& g, juce::Rectangle<float> area,
                                               float needleNorm, float dbValue, const juce::String& title) const
{
    drawBayFrame (g, area);

    const auto face = area.reduced (12.0f, 12.0f).withTrimmedBottom (28.0f);
    g.setColour (Palette::bezelDark);
    g.fillRoundedRectangle (face.expanded (2.0f), 6.0f);

    juce::ColourGradient backGrad (Palette::amberBright, face.getCentreX(), face.getY() + face.getHeight() * 0.25f,
                                   Palette::amberDeep, face.getCentreX(), face.getBottom() + 12.0f, true);
    g.setGradientFill (backGrad);
    g.fillRoundedRectangle (face, 4.0f);

    g.saveState();
    juce::Path clip;
    clip.addRoundedRectangle (face, 4.0f);
    g.reduceClipRegion (clip);

    const float pivotX = face.getCentreX();
    const float pivotY = face.getBottom() + 10.0f;
    const float arcRadius = face.getWidth() * 0.68f;
    const float startA = -0.62f;
    const float endA = 0.62f;

    juce::Path mainArc;
    mainArc.addCentredArc (pivotX, pivotY, arcRadius, arcRadius, 0.0f, startA, 0.26f, true);
    g.setColour (juce::Colour (0xff23160a));
    g.strokePath (mainArc, juce::PathStrokeType (1.8f));

    juce::Path redArc;
    redArc.addCentredArc (pivotX, pivotY, arcRadius, arcRadius, 0.0f, 0.26f, endA, true);
    g.setColour (Palette::redZone);
    g.strokePath (redArc, juce::PathStrokeType (3.2f));

    g.setColour (juce::Colour (0xff23160a).withAlpha (0.85f));
    g.setFont (juce::FontOptions ("Georgia", 18.0f, juce::Font::bold));
    g.drawText ("VU", juce::Rectangle<float> (face.getX(), face.getY() + face.getHeight() * 0.44f, face.getWidth(), 24.0f),
                juce::Justification::centred, false);

    const float needleA = startA + juce::jlimit (0.0f, 1.0f, needleNorm) * (endA - startA) - juce::MathConstants<float>::halfPi;
    const float nx = pivotX + std::cos (needleA) * (arcRadius + 8.0f);
    const float ny = pivotY + std::sin (needleA) * (arcRadius + 8.0f);

    g.setColour (juce::Colours::black.withAlpha (0.28f));
    g.drawLine (pivotX + 2.0f, pivotY + 2.0f, nx + 2.0f, ny + 2.0f, 2.2f);
    g.setColour (juce::Colour (0xff120f0c));
    g.drawLine (pivotX, pivotY, nx, ny, 2.0f);

    g.setColour (juce::Colour (0xff171412));
    g.fillEllipse (pivotX - 18.0f, face.getBottom() - 12.0f, 36.0f, 28.0f);
    g.restoreState();

    const float footerY = area.getBottom() - 26.0f;
    g.setColour (Palette::cream);
    g.setFont (juce::FontOptions ("Avenir Next", 10.5f, juce::Font::bold));
    g.drawText (title,
                juce::Rectangle<float> (area.getX() + 12.0f, footerY, 100.0f, 16.0f),
                juce::Justification::centredLeft, false);

    g.setColour (Palette::amberCore);
    g.setFont (juce::FontOptions ("Menlo", 10.0f, juce::Font::plain));
    g.drawText (formatDb (dbValue),
                juce::Rectangle<float> (area.getRight() - 88.0f, footerY, 76.0f, 16.0f),
                juce::Justification::centredRight, false);
}

void ReelDriftAudioProcessorEditor::drawControlDeck (juce::Graphics& g, juce::Rectangle<float> area) const
{
    drawBayFrame (g, area);

    g.setColour (Palette::bayBorder.withAlpha (0.9f));
    g.drawVerticalLine (static_cast<int> (delayGroupBounds.getRight()), area.getY() + 18.0f, area.getBottom() - 18.0f);
    g.drawVerticalLine (static_cast<int> (motionGroupBounds.getRight()), area.getY() + 18.0f, area.getBottom() - 18.0f);

    g.setColour (Palette::creamMuted);
    g.setFont (juce::FontOptions ("Avenir Next", 10.0f, juce::Font::bold));
    g.drawText ("DELAY",
                juce::Rectangle<float> (delayGroupBounds.getX() + 20.0f, area.getY() + 16.0f, 160.0f, 14.0f),
                juce::Justification::centredLeft, false);
    g.drawText ("TAPE MOTION",
                juce::Rectangle<float> (motionGroupBounds.getX() + 20.0f, area.getY() + 16.0f, 180.0f, 14.0f),
                juce::Justification::centredLeft, false);
    g.drawText ("FEEDBACK COLOR",
                juce::Rectangle<float> (colorGroupBounds.getX() + 20.0f, area.getY() + 16.0f, 200.0f, 14.0f),
                juce::Justification::centredLeft, false);
}

void ReelDriftAudioProcessorEditor::drawKnobMeta (juce::Graphics& g, const juce::Slider& slider,
                                                  const juce::String& label, const juce::String& paramId) const
{
    const auto sb = slider.getBounds().toFloat();
    g.setColour (Palette::cream);
    g.setFont (juce::FontOptions ("Avenir Next", 10.5f, juce::Font::bold));
    g.drawText (label,
                juce::Rectangle<float> (sb.getX() - 10.0f, sb.getBottom() + 4.0f, sb.getWidth() + 20.0f, 14.0f),
                juce::Justification::centred, false);

    g.setColour (Palette::creamDim);
    g.setFont (juce::FontOptions ("Menlo", 9.5f, juce::Font::plain));
    g.drawText (formatReadout (paramId),
                juce::Rectangle<float> (sb.getX() - 18.0f, sb.getBottom() + 19.0f, sb.getWidth() + 36.0f, 14.0f),
                juce::Justification::centred, false);
}

void ReelDriftAudioProcessorEditor::paint (juce::Graphics& g)
{
    drawWoodPanel (g, leftWoodBounds, true);
    drawWoodPanel (g, rightWoodBounds, false);

    juce::ColourGradient chassisGrad (Palette::chassisTop, chassisBounds.getX(), chassisBounds.getY(),
                                      Palette::chassisBot, chassisBounds.getX(), chassisBounds.getBottom(), false);
    g.setGradientFill (chassisGrad);
    g.fillRect (chassisBounds);

    for (float y = chassisBounds.getY(); y < chassisBounds.getBottom(); y += 3.0f)
    {
        const float alpha = 0.018f + 0.012f * std::abs (std::sin (y * 0.19f));
        g.setColour (juce::Colours::white.withAlpha (alpha));
        g.drawHorizontalLine (static_cast<int> (y), chassisBounds.getX(), chassisBounds.getRight());
    }

    drawChassisScrew (g, leftWoodBounds.getCentreX(), 20.0f, 5.5f);
    drawChassisScrew (g, leftWoodBounds.getCentreX(), static_cast<float> (getHeight()) - 20.0f, 5.5f);
    drawChassisScrew (g, rightWoodBounds.getCentreX(), 20.0f, 5.5f);
    drawChassisScrew (g, rightWoodBounds.getCentreX(), static_cast<float> (getHeight()) - 20.0f, 5.5f);

    const auto brandPlaque = juce::Rectangle<float> (chassisBounds.getX() + 30.0f, 18.0f, 152.0f, 40.0f);
    g.setColour (juce::Colour (0xff0b0a09));
    g.fillRoundedRectangle (brandPlaque, 6.0f);
    g.setColour (Palette::bayBorder);
    g.drawRoundedRectangle (brandPlaque, 6.0f, 1.0f);
    g.setColour (Palette::cream);
    g.setFont (juce::FontOptions ("Georgia", 24.0f, juce::Font::bold | juce::Font::italic));
    g.drawText ("ReelDrift", brandPlaque, juce::Justification::centred, false);

    g.setColour (Palette::bayBorder);
    g.drawHorizontalLine (72, chassisBounds.getX() + 26.0f, chassisBounds.getRight() - 26.0f);

    drawTapeTransportBay (g, tapeBayBounds);
    drawEchoMonitorBay (g, monitorBayBounds);
    drawVuBay (g, vuBayBounds, vuDisplay, vuDbDisplay, "ECHO VU");
    drawControlDeck (g, deckBounds);

    drawKnobMeta (g, timeSlider,     "TIME",     "time");
    drawKnobMeta (g, feedbackSlider, "FEEDBACK", "feedback");
    drawKnobMeta (g, wowSlider,      "WOW",      "wow");
    drawKnobMeta (g, flutterSlider,  "FLUTTER",  "flutter");
    drawKnobMeta (g, driveSlider,    "DRIVE",    "drive");
    drawKnobMeta (g, toneSlider,     "TONE",     "tone");
    drawKnobMeta (g, mixSlider,      "MIX",      "mix");

    g.setColour (Palette::creamMuted.withAlpha (0.8f));
    g.setFont (juce::FontOptions ("Menlo", 9.0f, juce::Font::plain));
    g.drawText ("BUILT BY SHAPED AUDIO",
                juce::Rectangle<float> (chassisBounds.getX() + 30.0f, chassisBounds.getBottom() - 24.0f, 170.0f, 14.0f),
                juce::Justification::centredLeft, false);

    g.drawText ("DOUBLE-CLICK KNOBS TO RESET",
                juce::Rectangle<float> (chassisBounds.getRight() - 310.0f, chassisBounds.getBottom() - 24.0f, 210.0f, 14.0f),
                juce::Justification::centredRight, false);
}

void ReelDriftAudioProcessorEditor::resized()
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());
    const float woodW = 30.0f;

    leftWoodBounds  = { 0.0f, 0.0f, woodW, h };
    rightWoodBounds = { w - woodW, 0.0f, woodW, h };
    chassisBounds   = { woodW, 0.0f, w - woodW * 2.0f, h };

    const float padX = chassisBounds.getX() + 26.0f;
    const float innerW = chassisBounds.getWidth() - 52.0f;

    const float presetY = 26.0f;
    const int presetH = 24;
    const float presetRight = chassisBounds.getRight() - 120.0f;
    presetGhostButton.setBounds (static_cast<int> (presetRight - 88.0f),  static_cast<int> (presetY), 84, presetH);
    presetDubButton.setBounds   (static_cast<int> (presetRight - 178.0f), static_cast<int> (presetY), 86, presetH);
    presetWarmButton.setBounds  (static_cast<int> (presetRight - 274.0f), static_cast<int> (presetY), 92, presetH);
    presetSlapButton.setBounds  (static_cast<int> (presetRight - 360.0f), static_cast<int> (presetY), 82, presetH);

    slotAButton.setBounds (static_cast<int> (presetRight - 432.0f), static_cast<int> (presetY), 28, presetH);
    slotBButton.setBounds (static_cast<int> (presetRight - 400.0f), static_cast<int> (presetY), 28, presetH);
    powerButton.setBounds (static_cast<int> (chassisBounds.getRight() - 102.0f), 26, 76, 24);

    const float heroY = 92.0f;
    const float heroH = 248.0f;
    const float gap = 14.0f;
    const float tapeW = 356.0f;
    const float vuW = 200.0f;
    const float monW = innerW - tapeW - vuW - gap * 2.0f;

    tapeBayBounds    = { padX, heroY, tapeW, heroH };
    monitorBayBounds = { tapeBayBounds.getRight() + gap, heroY, monW, heroH };
    vuBayBounds      = { monitorBayBounds.getRight() + gap, heroY, vuW, heroH };

    syncButton.setBounds     (static_cast<int> (monitorBayBounds.getRight() - 216.0f),
                              static_cast<int> (monitorBayBounds.getBottom() - 28.0f), 50, 18);
    noteDivBox.setBounds     (static_cast<int> (monitorBayBounds.getRight() - 162.0f),
                              static_cast<int> (monitorBayBounds.getBottom() - 28.0f), 74, 18);
    pingPongButton.setBounds (static_cast<int> (monitorBayBounds.getRight() - 84.0f),
                              static_cast<int> (monitorBayBounds.getBottom() - 28.0f), 74, 18);

    deckBounds = { padX, heroY + heroH + 20.0f, innerW, 274.0f };

    delayGroupBounds  = { deckBounds.getX(), deckBounds.getY(), 300.0f, deckBounds.getHeight() };
    motionGroupBounds = { delayGroupBounds.getRight(), deckBounds.getY(), 268.0f, deckBounds.getHeight() };
    colorGroupBounds  = { motionGroupBounds.getRight(), deckBounds.getY(), deckBounds.getRight() - motionGroupBounds.getRight(), deckBounds.getHeight() };

    const int heroKnob = 122;
    const int medKnob = 100;
    const int heroY2 = static_cast<int> (deckBounds.getY() + 68.0f);
    const int medY = static_cast<int> (deckBounds.getY() + 80.0f);

    timeSlider.setBounds     (static_cast<int> (delayGroupBounds.getX() + 30.0f),  heroY2, heroKnob, heroKnob);
    feedbackSlider.setBounds (static_cast<int> (delayGroupBounds.getX() + 174.0f), medY,   medKnob, medKnob);

    wowSlider.setBounds     (static_cast<int> (motionGroupBounds.getX() + 26.0f),  medY, medKnob, medKnob);
    flutterSlider.setBounds (static_cast<int> (motionGroupBounds.getX() + 142.0f), medY, medKnob, medKnob);

    driveSlider.setBounds (static_cast<int> (colorGroupBounds.getX() + 28.0f),  medY, medKnob, medKnob);
    toneSlider.setBounds  (static_cast<int> (colorGroupBounds.getX() + 158.0f), medY, medKnob, medKnob);
    mixSlider.setBounds   (static_cast<int> (colorGroupBounds.getX() + 288.0f), medY, medKnob, medKnob);

    const int footerBtnY = static_cast<int> (chassisBounds.getBottom() - 27.0f);
    zoomButton.setBounds (static_cast<int> (chassisBounds.getRight() - 82.0f), footerBtnY, 52, 18);
}
