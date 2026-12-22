#pragma once
#include <array>
#include "PluginProcessor.h"

class ReelDriftLookAndFeel : public juce::LookAndFeel_V4
{
public:
    ReelDriftLookAndFeel() = default;

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawToggleButton (juce::Graphics& g,
                           juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted,
                           bool shouldDrawButtonAsDown) override;
};

class ReelDriftAudioProcessorEditor : public juce::AudioProcessorEditor,
                                      private juce::Timer
{
public:
    explicit ReelDriftAudioProcessorEditor (ReelDriftAudioProcessor&);
    ~ReelDriftAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void applyPreset (int index);
    void switchAbSlot (bool selectB);

    void drawWoodPanel (juce::Graphics& g, juce::Rectangle<float> area, bool isLeft) const;
    void drawChassisScrew (juce::Graphics& g, float cx, float cy, float radius) const;
    void drawBayFrame (juce::Graphics& g, juce::Rectangle<float> area) const;
    void drawTapeTransportBay (juce::Graphics& g, juce::Rectangle<float> area) const;
    void drawReel (juce::Graphics& g, float cx, float cy, float radius, float angle, float tapeFill) const;
    void drawEchoMonitorBay (juce::Graphics& g, juce::Rectangle<float> area) const;
    void drawVuBay (juce::Graphics& g, juce::Rectangle<float> area, float needleNorm, float dbValue, const juce::String& title) const;
    void drawControlDeck (juce::Graphics& g, juce::Rectangle<float> area) const;
    void drawKnobMeta (juce::Graphics& g, const juce::Slider& slider, const juce::String& label, const juce::String& paramId) const;

    static float rmsToVuNormalized (float rms) noexcept;
    static juce::String formatDb (float db);
    juce::String formatReadout (const juce::String& paramId) const;

    ReelDriftAudioProcessor& audioProcessor;
    ReelDriftLookAndFeel lookAndFeel;

    juce::Slider timeSlider;
    juce::Slider feedbackSlider;
    juce::Slider wowSlider;
    juce::Slider flutterSlider;
    juce::Slider driveSlider;
    juce::Slider toneSlider;
    juce::Slider mixSlider;

    juce::ToggleButton syncButton;
    juce::ToggleButton pingPongButton;
    juce::ToggleButton powerButton;
    juce::ComboBox noteDivBox;

    juce::TextButton slotAButton { "A" };
    juce::TextButton slotBButton { "B" };

    juce::TextButton presetSlapButton  { "SLAPBACK" };
    juce::TextButton presetWarmButton  { "WARM ECHO" };
    juce::TextButton presetDubButton   { "DUB DRIFT" };
    juce::TextButton presetGhostButton { "GHOST TAIL" };

    juce::TextButton zoomButton { "100%" };
    int zoomIndex = 1;

    bool slotBActive = false;
    bool slotBInitialized = false;
    juce::ValueTree stateA;
    juce::ValueTree stateB;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboAttachment  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<SliderAttachment> timeAttachment;
    std::unique_ptr<SliderAttachment> feedbackAttachment;
    std::unique_ptr<SliderAttachment> wowAttachment;
    std::unique_ptr<SliderAttachment> flutterAttachment;
    std::unique_ptr<SliderAttachment> driveAttachment;
    std::unique_ptr<SliderAttachment> toneAttachment;
    std::unique_ptr<SliderAttachment> mixAttachment;
    std::unique_ptr<ButtonAttachment> syncAttachment;
    std::unique_ptr<ButtonAttachment> pingPongAttachment;
    std::unique_ptr<ButtonAttachment> powerAttachment;
    std::unique_ptr<ComboAttachment>  noteDivAttachment;

    juce::Rectangle<float> leftWoodBounds;
    juce::Rectangle<float> rightWoodBounds;
    juce::Rectangle<float> chassisBounds;
    juce::Rectangle<float> tapeBayBounds;
    juce::Rectangle<float> monitorBayBounds;
    juce::Rectangle<float> vuBayBounds;
    juce::Rectangle<float> deckBounds;
    juce::Rectangle<float> delayGroupBounds;
    juce::Rectangle<float> motionGroupBounds;
    juce::Rectangle<float> colorGroupBounds;

    float reelAngle = 0.0f;
    float vuDisplay = 0.0f;
    float vuDbDisplay = -60.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ReelDriftAudioProcessorEditor)
};
