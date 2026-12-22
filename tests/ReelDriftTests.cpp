#include <cmath>
#include <iostream>
#include <string>
#include "../src/PluginProcessor.h"

namespace
{
    int failures = 0;

    void check (bool condition, const std::string& name)
    {
        if (condition)
            std::cout << "[PASS] " << name << "\n";
        else
        {
            std::cerr << "[FAIL] " << name << "\n";
            ++failures;
        }
    }

    void setParam (ReelDriftAudioProcessor& proc, const juce::String& id, float value)
    {
        if (auto* param = proc.apvts.getParameter (id))
            param->setValueNotifyingHost (param->convertTo0to1 (value));
    }

    bool allFinite (const juce::AudioBuffer<float>& buffer)
    {
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            for (int s = 0; s < buffer.getNumSamples(); ++s)
                if (! std::isfinite (buffer.getSample (ch, s)))
                    return false;
        return true;
    }

    void settle (ReelDriftAudioProcessor& proc, double sr, int blockSize)
    {
        juce::AudioBuffer<float> buf (2, blockSize);
        juce::MidiBuffer midi;
        const int blocks = juce::jmax (1, static_cast<int> (sr * 0.35) / blockSize);
        for (int i = 0; i < blocks; ++i)
        {
            buf.clear();
            proc.processBlock (buf, midi);
        }
    }

    void testFiniteExtreme()
    {
        ReelDriftAudioProcessor proc;
        proc.prepareToPlay (48000.0, 512);
        setParam (proc, "feedback", 0.95f);
        setParam (proc, "wow", 1.0f);
        setParam (proc, "flutter", 1.0f);
        setParam (proc, "drive", 1.0f);
        setParam (proc, "tone", 0.0f);
        setParam (proc, "mix", 1.0f);
        setParam (proc, "time", 20.0f);

        juce::AudioBuffer<float> buf (2, 512);
        buf.clear();
        buf.setSample (0, 0, 4.0f);
        buf.setSample (1, 0, 4.0f);
        juce::MidiBuffer midi;
        bool ok = true;
        for (int i = 0; i < 60; ++i)
        {
            proc.processBlock (buf, midi);
            if (! allFinite (buf))
                ok = false;
            buf.clear();
        }
        check (ok, "Finite output under extreme feedback and drive");
    }

    void testDryPassThrough()
    {
        ReelDriftAudioProcessor proc;
        proc.prepareToPlay (48000.0, 512);
        setParam (proc, "mix", 0.0f);
        setParam (proc, "power", 1.0f);
        settle (proc, 48000.0, 512);

        juce::AudioBuffer<float> in (2, 512);
        for (int s = 0; s < 512; ++s)
        {
            const float v = 0.5f * std::sin (2.0f * juce::MathConstants<float>::pi * 220.0f * static_cast<float> (s) / 48000.0f);
            in.setSample (0, s, v);
            in.setSample (1, s, v);
        }
        juce::AudioBuffer<float> out (in);
        juce::MidiBuffer midi;
        proc.processBlock (out, midi);

        float maxDiff = 0.0f;
        for (int ch = 0; ch < 2; ++ch)
            for (int s = 0; s < 512; ++s)
                maxDiff = juce::jmax (maxDiff, std::abs (out.getSample (ch, s) - in.getSample (ch, s)));

        check (maxDiff < 1e-4f, "Mix 0% is clean dry pass-through");
    }

    void testDelayProducesEchoes()
    {
        ReelDriftAudioProcessor proc;
        proc.prepareToPlay (48000.0, 512);
        setParam (proc, "sync", 0.0f);
        setParam (proc, "time", 100.0f);
        setParam (proc, "feedback", 0.5f);
        setParam (proc, "wow", 0.0f);
        setParam (proc, "flutter", 0.0f);
        setParam (proc, "drive", 0.0f);
        setParam (proc, "tone", 1.0f);
        setParam (proc, "mix", 1.0f);
        setParam (proc, "pingPong", 0.0f);
        settle (proc, 48000.0, 512);

        juce::MidiBuffer midi;
        juce::AudioBuffer<float> buf (2, 512);
        buf.clear();
        buf.setSample (0, 0, 1.0f);
        buf.setSample (1, 0, 1.0f);
        proc.processBlock (buf, midi);

        float maxEcho = 0.0f;
        for (int b = 0; b < 20; ++b)
        {
            buf.clear();
            proc.processBlock (buf, midi);
            maxEcho = juce::jmax (maxEcho, buf.getMagnitude (0, 0, 512));
        }

        check (maxEcho > 0.2f, "Delay produces audible echo taps");
    }

    void testPowerBypass()
    {
        ReelDriftAudioProcessor proc;
        proc.prepareToPlay (48000.0, 512);
        setParam (proc, "mix", 1.0f);
        setParam (proc, "power", 0.0f);
        settle (proc, 48000.0, 512);

        juce::AudioBuffer<float> in (2, 512);
        for (int s = 0; s < 512; ++s)
        {
            const float v = 0.4f * std::sin (2.0f * juce::MathConstants<float>::pi * 330.0f * static_cast<float> (s) / 48000.0f);
            in.setSample (0, s, v);
            in.setSample (1, s, v);
        }
        juce::AudioBuffer<float> out (in);
        juce::MidiBuffer midi;
        proc.processBlock (out, midi);

        float maxDiff = 0.0f;
        for (int ch = 0; ch < 2; ++ch)
            for (int s = 0; s < 512; ++s)
                maxDiff = juce::jmax (maxDiff, std::abs (out.getSample (ch, s) - in.getSample (ch, s)));

        check (maxDiff < 1e-4f, "Power bypass passes dry input untouched");
    }

    void testPingPongAlternates()
    {
        ReelDriftAudioProcessor proc;
        proc.prepareToPlay (48000.0, 512);
        setParam (proc, "sync", 0.0f);
        setParam (proc, "time", 60.0f);
        setParam (proc, "feedback", 0.6f);
        setParam (proc, "wow", 0.0f);
        setParam (proc, "flutter", 0.0f);
        setParam (proc, "drive", 0.0f);
        setParam (proc, "tone", 1.0f);
        setParam (proc, "mix", 1.0f);
        setParam (proc, "pingPong", 1.0f);
        settle (proc, 48000.0, 512);

        juce::MidiBuffer midi;
        juce::AudioBuffer<float> buf (2, 512);
        buf.clear();
        buf.setSample (0, 0, 1.0f);
        buf.setSample (1, 0, 0.0f);
        proc.processBlock (buf, midi);

        float maxL = 0.0f;
        float maxR = 0.0f;
        for (int b = 0; b < 16; ++b)
        {
            buf.clear();
            proc.processBlock (buf, midi);
            maxL = juce::jmax (maxL, buf.getMagnitude (0, 0, 512));
            maxR = juce::jmax (maxR, buf.getMagnitude (1, 0, 512));
        }

        check (maxL > 0.1f && maxR > 0.1f, "Ping-pong bounces echoes across stereo field");
    }

    void testStateRoundTrip()
    {
        ReelDriftAudioProcessor writer;
        writer.prepareToPlay (48000.0, 512);
        setParam (writer, "time", 525.0f);
        setParam (writer, "feedback", 0.72f);
        setParam (writer, "wow", 0.61f);
        setParam (writer, "flutter", 0.44f);
        setParam (writer, "drive", 0.53f);
        setParam (writer, "tone", 0.37f);
        setParam (writer, "mix", 0.64f);
        setParam (writer, "sync", 0.0f);
        setParam (writer, "pingPong", 0.0f);
        setParam (writer, "power", 0.0f);

        juce::MemoryBlock state;
        writer.getStateInformation (state);

        ReelDriftAudioProcessor reader;
        reader.setStateInformation (state.getData(), static_cast<int> (state.getSize()));

        auto near = [&] (const juce::String& id, float expected)
        {
            return std::abs (reader.apvts.getRawParameterValue (id)->load() - expected) < 0.05f;
        };

        check (near ("time", 525.0f)
            && near ("feedback", 0.72f)
            && near ("wow", 0.61f)
            && near ("flutter", 0.44f)
            && near ("drive", 0.53f)
            && near ("tone", 0.37f)
            && near ("mix", 0.64f)
            && reader.apvts.getRawParameterValue ("sync")->load() < 0.5f
            && reader.apvts.getRawParameterValue ("pingPong")->load() < 0.5f
            && reader.apvts.getRawParameterValue ("power")->load() < 0.5f,
            "State save/load round-trips all parameters");
    }

    void testVariableBufferSizes()
    {
        ReelDriftAudioProcessor proc;
        proc.prepareToPlay (44100.0, 512);
        juce::MidiBuffer midi;
        bool ok = true;

        for (int blockSize : { 1, 7, 32, 64, 513, 1024 })
        {
            juce::AudioBuffer<float> buf (2, blockSize);
            buf.clear();
            buf.setSample (0, 0, 0.4f);
            proc.processBlock (buf, midi);
            if (! allFinite (buf))
                ok = false;
        }

        check (ok, "Handles variable buffer sizes (FL Studio compatibility)");
    }
}

int main()
{
    juce::ScopedJuceInitialiser_GUI init;

    testFiniteExtreme();
    testDryPassThrough();
    testDelayProducesEchoes();
    testPowerBypass();
    testPingPongAlternates();
    testStateRoundTrip();
    testVariableBufferSizes();

    std::cout << "\nFinished with " << failures << " failure(s).\n";
    return failures == 0 ? 0 : 1;
}
