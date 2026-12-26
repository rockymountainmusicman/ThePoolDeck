#pragma once
// Bookends in a JUCE plugin. What each plugin does with it (the same few lines everywhere):
//   parameters   Bookends::with (createLayout()) adds the switch (off by default) and the volume, last, so automation keeps its order
//   processor    a member after the value tree: umberfield::Bookends bookends { *this, apvts };
//   prepare      bookends.prepare (sampleRate);
//   processBlock const auto bookended = bookends.around (buffer);    first line: the booster now, the Fetzer Valve on the way out
//   state        bookends.restored (*xml); after a saved state is put back, so songs from before Bookends open without it
//   editor       return umberfield::withBookends (new Editor (*this), apvts);    the strip under the panel (BookendsStrip.h)
#include "BookendsDsp.h"
#include <juce_audio_processors/juce_audio_processors.h>

namespace umberfield
{
class Bookends
{
public:
    using Tree = juce::AudioProcessorValueTreeState;
    static constexpr const char* switchId = "bookends";
    static constexpr const char* volumeId = "bookendsVolume";
    static constexpr const char* matchId  = "bookendsMatch";

    // where the stages go: around the plugin; both behind it (instruments, which have nothing coming in); or both in front (a
    // limiter, whose ceiling has to stay the last word)
    enum class Place { around, behind, inFront };

    // how a freshly added plugin opens. Saved songs always bring their own, and ones from before Bookends open with it off
    struct Start { bool on = false; float volume = 0.0f; bool match = false; };

    static Tree::ParameterLayout with (Tree::ParameterLayout layout) { return with (std::move (layout), Start()); }
    static Tree::ParameterLayout with (Tree::ParameterLayout layout, Start start)
    {
        // a two-way choice rather than AudioParameterBool, which reports in-between values that a saved session then rounds
        layout.add (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { switchId, 1 }, "Bookends", juce::StringArray { "Off", "On" }, start.on ? 1 : 0));
        layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { volumeId, 1 }, "Bookends Volume",
            juce::NormalisableRange<float> (-24.0f, 18.0f, 0.1f), start.volume, juce::AudioParameterFloatAttributes().withLabel ("dB")
                .withStringFromValueFunction ([] (float v, int) { return juce::String (std::abs (v) < 0.05f ? 0.0f : v, 1); })
                .withValueFromStringFunction ([] (const juce::String& t) { return t.trim().getFloatValue(); })));
        layout.add (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { matchId, 1 }, "Bookends Match", juce::StringArray { "Off", "On" }, start.match ? 1 : 0));
        return layout;
    }

    // every parameter but these three: choosing a factory preset leaves Bookends as it is
    static juce::Array<juce::AudioProcessorParameter*> others (const juce::Array<juce::AudioProcessorParameter*>& all)
    {
        juce::Array<juce::AudioProcessorParameter*> list;
        for (auto* p : all)
            if (auto* q = dynamic_cast<juce::AudioProcessorParameterWithID*> (p); q == nullptr || (q->paramID != switchId && q->paramID != volumeId && q->paramID != matchId)) list.add (p);
        return list;
    }

    Bookends (juce::AudioProcessor& p, Tree& t, Place where = Place::around)
        : processor (p), tree (t), place (where), on (t.getRawParameterValue (switchId)), volume (t.getRawParameterValue (volumeId)), match (t.getRawParameterValue (matchId)), bypass (t.getRawParameterValue ("bypass"))
    {
        jassert (on != nullptr && volume != nullptr && match != nullptr);
    }

    void prepare (double rate) { front.prepare (rate); back.prepare (rate); }

    // call after a saved state is back in the tree: what it doesn't mention is off, whatever a fresh plugin opens with. So songs from
    // before Bookends (and from before Match) sound as they did
    void restored (const juce::XmlElement& saved)
    {
        for (auto* id : { switchId, volumeId, matchId })
            if (auto* p = tree.getParameter (id); p != nullptr && saved.getChildByAttribute ("id", id) == nullptr) p->setValueNotifyingHost (p->convertTo0to1 (0.0f));
    }

    class Around
    {
    public:
        Around (Bookends& b, juce::AudioBuffer<float>& a) : bookends (b), buffer (a) { bookends.before (buffer); }
        ~Around() { bookends.after (buffer); }
    private:
        Bookends& bookends; juce::AudioBuffer<float>& buffer;
        JUCE_DECLARE_NON_COPYABLE (Around)
    };
    [[nodiscard]] Around around (juce::AudioBuffer<float>& buffer) { return { *this, buffer }; }

private:
    bool playing() const { return on->load() > 0.5f && (bypass == nullptr || bypass->load() < 0.5f); }

    void before (juce::AudioBuffer<float>& b)
    {
        const juce::ScopedNoDenormals noDenormals; const int channels = juce::jmin (2, processor.getMainBusNumInputChannels(), b.getNumChannels());
        if (place == Place::behind || channels < 1) return;
        front.process (b.getArrayOfWritePointers(), channels, b.getNumSamples(), playing());
        if (place == Place::inFront) back.process (b.getArrayOfWritePointers(), channels, b.getNumSamples(), playing(), gain(), match->load() > 0.5f);
    }
    void after (juce::AudioBuffer<float>& b)
    {
        const juce::ScopedNoDenormals noDenormals; const int channels = juce::jmin (2, processor.getMainBusNumOutputChannels(), b.getNumChannels());
        if (place == Place::inFront || channels < 1) return;
        if (place == Place::behind) front.process (b.getArrayOfWritePointers(), channels, b.getNumSamples(), playing());
        back.process (b.getArrayOfWritePointers(), channels, b.getNumSamples(), playing(), gain(), match->load() > 0.5f);
    }
    double gain() const { return juce::Decibels::decibelsToGain ((double) volume->load()); }

    juce::AudioProcessor& processor; Tree& tree; const Place place;
    std::atomic<float>*on, *volume, *match, *bypass;
    bookends::Front front; bookends::Back back;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Bookends)
};
}
