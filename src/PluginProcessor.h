#pragma once
#include <atomic>
#include <vector>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class ReelDriftAudioProcessor : public juce::AudioProcessor
{
public:
    ReelDriftAudioProcessor();
    ~ReelDriftAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    juce::AudioProcessorValueTreeState apvts;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    float getFeedbackMeterRms() const noexcept { return feedbackMeterRms.load (std::memory_order_relaxed); }
    float getOutputMeterRms() const noexcept { return outputMeterRms.load (std::memory_order_relaxed); }
    float getActiveDelayMs() const noexcept { return activeDelayMs.load (std::memory_order_relaxed); }
    float getMotionOffset() const noexcept { return motionOffset.load (std::memory_order_relaxed); }

private:
    float readDelayInterpolated (int ch, float delaySamples) const noexcept;
    float computeTargetDelayMs() noexcept;

    juce::SmoothedValue<float> delayMsSmoothed;
    juce::SmoothedValue<float> feedbackSmoothed;
    juce::SmoothedValue<float> wowSmoothed;
    juce::SmoothedValue<float> flutterSmoothed;
    juce::SmoothedValue<float> driveSmoothed;
    juce::SmoothedValue<float> toneSmoothed;
    juce::SmoothedValue<float> mixSmoothed;
    juce::SmoothedValue<float> powerSmoothed;

    std::vector<float> delayBufferL;
    std::vector<float> delayBufferR;
    int delayWritePos = 0;
    int maxDelaySamples = 1;

    float lpState[2] = { 0.0f, 0.0f };
    float hpPrevIn[2] = { 0.0f, 0.0f };
    float hpPrevOut[2] = { 0.0f, 0.0f };
    float hpCoeff = 0.98f;

    double wowPhase = 0.0;
    double flutterPhase = 0.0;
    double currentSampleRate = 48000.0;
    double lastHostBpm = 120.0;

    std::atomic<float> feedbackMeterRms { 0.0f };
    std::atomic<float> outputMeterRms { 0.0f };
    std::atomic<float> activeDelayMs { 380.0f };
    std::atomic<float> motionOffset { 0.0f };

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ReelDriftAudioProcessor)
};
