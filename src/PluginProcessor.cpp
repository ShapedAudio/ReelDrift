#include <cmath>
#include "PluginProcessor.h"
#include "PluginEditor.h"

ReelDriftAudioProcessor::ReelDriftAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout ReelDriftAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "time", "Time",
        juce::NormalisableRange<float> (20.0f, 1500.0f, 0.1f, 0.5f), 380.0f));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        "sync", "Sync", false));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        "noteDiv", "Note Division",
        juce::StringArray { "1/16", "1/8", "1/8D", "1/4", "1/4D", "1/2" }, 2));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "feedback", "Feedback",
        juce::NormalisableRange<float> (0.0f, 0.95f, 0.001f), 0.48f));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        "pingPong", "Ping-Pong", true));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "wow", "Wow",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.25f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "flutter", "Flutter",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.20f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "drive", "Drive",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.30f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "tone", "Tone",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.62f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "mix", "Mix",
        juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.38f));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        "power", "Power", true));

    return { params.begin(), params.end() };
}

void ReelDriftAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (samplesPerBlock);
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 48000.0;

    maxDelaySamples = static_cast<int> (currentSampleRate * 2.5) + 4;
    delayBufferL.assign (static_cast<size_t> (maxDelaySamples), 0.0f);
    delayBufferR.assign (static_cast<size_t> (maxDelaySamples), 0.0f);
    delayWritePos = 0;

    lpState[0] = lpState[1] = 0.0f;
    hpPrevIn[0] = hpPrevIn[1] = 0.0f;
    hpPrevOut[0] = hpPrevOut[1] = 0.0f;
    hpCoeff = std::exp (-2.0f * juce::MathConstants<float>::pi * 120.0f / static_cast<float> (currentSampleRate));

    wowPhase = 0.0;
    flutterPhase = 0.0;

    delayMsSmoothed.reset (currentSampleRate, 0.08);
    feedbackSmoothed.reset (currentSampleRate, 0.02);
    wowSmoothed.reset (currentSampleRate, 0.02);
    flutterSmoothed.reset (currentSampleRate, 0.02);
    driveSmoothed.reset (currentSampleRate, 0.02);
    toneSmoothed.reset (currentSampleRate, 0.02);
    mixSmoothed.reset (currentSampleRate, 0.02);
    powerSmoothed.reset (currentSampleRate, 0.015);

    delayMsSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("time")->load());
    feedbackSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("feedback")->load());
    wowSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("wow")->load());
    flutterSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("flutter")->load());
    driveSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("drive")->load());
    toneSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("tone")->load());
    mixSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("mix")->load());
    powerSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("power")->load() > 0.5f ? 1.0f : 0.0f);

    feedbackMeterRms.store (0.0f, std::memory_order_relaxed);
    outputMeterRms.store (0.0f, std::memory_order_relaxed);
    activeDelayMs.store (apvts.getRawParameterValue ("time")->load(), std::memory_order_relaxed);
    motionOffset.store (0.0f, std::memory_order_relaxed);
}

void ReelDriftAudioProcessor::releaseResources()
{
}

bool ReelDriftAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == out;
}

float ReelDriftAudioProcessor::readDelayInterpolated (int ch, float delaySamples) const noexcept
{
    const auto& buf = (ch == 0) ? delayBufferL : delayBufferR;
    const float clamped = juce::jlimit (1.0f, static_cast<float> (maxDelaySamples - 2), delaySamples);
    float readPos = static_cast<float> (delayWritePos) - clamped;
    while (readPos < 0.0f)
        readPos += static_cast<float> (maxDelaySamples);

    const int i0 = static_cast<int> (readPos) % maxDelaySamples;
    const int i1 = (i0 + 1) % maxDelaySamples;
    const float frac = readPos - std::floor (readPos);

    return buf[static_cast<size_t> (i0)] * (1.0f - frac) + buf[static_cast<size_t> (i1)] * frac;
}

float ReelDriftAudioProcessor::computeTargetDelayMs() noexcept
{
    const bool syncOn = apvts.getRawParameterValue ("sync")->load() > 0.5f;
    if (! syncOn)
        return apvts.getRawParameterValue ("time")->load();

    if (auto* ph = getPlayHead())
    {
        if (const auto pos = ph->getPosition())
        {
            if (pos->getBpm().hasValue() && *pos->getBpm() > 20.0)
                lastHostBpm = *pos->getBpm();
        }
    }

    const double quarterMs = 60000.0 / lastHostBpm;
    static constexpr double multipliers[6] = { 0.25, 0.5, 0.75, 1.0, 1.5, 2.0 };
    const int idx = juce::jlimit (0, 5, static_cast<int> (std::round (apvts.getRawParameterValue ("noteDiv")->load())));
    return juce::jlimit (20.0f, 1500.0f, static_cast<float> (quarterMs * multipliers[idx]));
}

void ReelDriftAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();
    if (numChannels <= 0 || numSamples <= 0 || maxDelaySamples <= 4)
        return;

    const float targetMs = computeTargetDelayMs();
    delayMsSmoothed.setTargetValue (targetMs);
    feedbackSmoothed.setTargetValue (apvts.getRawParameterValue ("feedback")->load());
    wowSmoothed.setTargetValue (apvts.getRawParameterValue ("wow")->load());
    flutterSmoothed.setTargetValue (apvts.getRawParameterValue ("flutter")->load());
    driveSmoothed.setTargetValue (apvts.getRawParameterValue ("drive")->load());
    toneSmoothed.setTargetValue (apvts.getRawParameterValue ("tone")->load());
    mixSmoothed.setTargetValue (apvts.getRawParameterValue ("mix")->load());
    powerSmoothed.setTargetValue (apvts.getRawParameterValue ("power")->load() > 0.5f ? 1.0f : 0.0f);

    const bool pingPong = apvts.getRawParameterValue ("pingPong")->load() > 0.5f;

    float fbSumSq = 0.0f;
    float outSumSq = 0.0f;
    float lastMod = 0.0f;
    float lastDelayMs = targetMs;

    for (int s = 0; s < numSamples; ++s)
    {
        const float dMs = delayMsSmoothed.getNextValue();
        const float fb = feedbackSmoothed.getNextValue();
        const float wowAmt = wowSmoothed.getNextValue();
        const float flutAmt = flutterSmoothed.getNextValue();
        const float driveAmt = driveSmoothed.getNextValue();
        const float toneAmt = toneSmoothed.getNextValue();
        const float mix = mixSmoothed.getNextValue();
        const float power = powerSmoothed.getNextValue();

        lastDelayMs = dMs;

        const double wowInc = 0.55 / currentSampleRate;
        const double flutInc = 5.80 / currentSampleRate;
        wowPhase = std::fmod (wowPhase + wowInc, 1.0);
        flutterPhase = std::fmod (flutterPhase + flutInc, 1.0);

        const float wowLfo = std::sin (static_cast<float> (wowPhase * juce::MathConstants<double>::twoPi));
        const float flutLfo = std::sin (static_cast<float> (flutterPhase * juce::MathConstants<double>::twoPi));
        const float modMs = wowLfo * wowAmt * 4.5f + flutLfo * flutAmt * 0.9f;
        lastMod = modMs;

        const float baseSamples = dMs * static_cast<float> (currentSampleRate) * 0.001f;
        const float modSamples = modMs * static_cast<float> (currentSampleRate) * 0.001f;

        const float wetL = readDelayInterpolated (0, baseSamples + modSamples);
        const float wetR = readDelayInterpolated (1, baseSamples - modSamples * 0.65f);

        const float cutoffHz = 900.0f * std::pow (12.0f, toneAmt);
        const float lpCoeff = std::exp (-2.0f * juce::MathConstants<float>::pi * cutoffHz / static_cast<float> (currentSampleRate));
        const float satGain = 1.0f + driveAmt * 3.8f;

        auto colorFeedback = [&] (int ch, float x)
        {
            const float sat = std::tanh (x * satGain) / std::tanh (satGain);
            lpState[ch] = sat * (1.0f - lpCoeff) + lpState[ch] * lpCoeff;
            const float hpOut = lpState[ch] - hpPrevIn[ch] + hpCoeff * hpPrevOut[ch];
            hpPrevIn[ch] = lpState[ch];
            hpPrevOut[ch] = hpOut;
            return juce::jlimit (-1.2f, 1.2f, hpOut);
        };

        const float dryL = buffer.getReadPointer (0)[s];
        const float dryR = numChannels > 1 ? buffer.getReadPointer (1)[s] : dryL;

        const float fbL = colorFeedback (0, wetL * fb);
        const float fbR = colorFeedback (1, wetR * fb);

        const float monoIn = (dryL + dryR) * 0.5f;
        const float writeL = pingPong ? (monoIn + fbR) : (dryL + fbL);
        const float writeR = pingPong ? fbL : (dryR + fbR);

        delayBufferL[static_cast<size_t> (delayWritePos)] = writeL;
        delayBufferR[static_cast<size_t> (delayWritePos)] = writeR;
        delayWritePos = (delayWritePos + 1) % maxDelaySamples;

        const float blendedL = dryL * (1.0f - mix) + wetL * mix;
        const float blendedR = dryR * (1.0f - mix) + wetR * mix;

        const float finalL = dryL * (1.0f - power) + blendedL * power;
        const float finalR = dryR * (1.0f - power) + blendedR * power;

        buffer.getWritePointer (0)[s] = finalL;
        if (numChannels > 1)
            buffer.getWritePointer (1)[s] = finalR;

        fbSumSq += 0.5f * (wetL * wetL + wetR * wetR);
        outSumSq += 0.5f * (finalL * finalL + finalR * finalR);
    }

    feedbackMeterRms.store (std::sqrt (fbSumSq / static_cast<float> (numSamples)), std::memory_order_relaxed);
    outputMeterRms.store (std::sqrt (outSumSq / static_cast<float> (numSamples)), std::memory_order_relaxed);
    activeDelayMs.store (lastDelayMs, std::memory_order_relaxed);
    motionOffset.store (lastMod, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* ReelDriftAudioProcessor::createEditor()
{
    return new ReelDriftAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ReelDriftAudioProcessor();
}

void ReelDriftAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void ReelDriftAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}
