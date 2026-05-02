#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout BandoneonProcessor::createParams()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterChoice>(
        "bellows", "Fuelle",
        juce::StringArray{"Abriendo", "Cerrando"}, 0));
    return layout;
}

BandoneonProcessor::BandoneonProcessor()
    : AudioProcessor(BusesProperties()
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "State", createParams())
{
    fluidSettings = new_fluid_settings();
    fluid_settings_setstr(fluidSettings, "synth.reverb.active", "no");
    fluid_settings_setstr(fluidSettings, "synth.chorus.active", "no");
    fluidSynth = new_fluid_synth(fluidSettings);
}

BandoneonProcessor::~BandoneonProcessor()
{
    if (fluidSynth)    delete_fluid_synth(fluidSynth);
    if (fluidSettings) delete_fluid_settings(fluidSettings);
}

bool BandoneonProcessor::loadSF2(const juce::String& path)
{
    if (sfontId >= 0)
        fluid_synth_sfunload(fluidSynth, sfontId, 1);

    sfontId = fluid_synth_sfload(fluidSynth, path.toRawUTF8(), 1);
    if (sfontId < 0)
        return false;

    sf2Path = path;
    return true;
}

void BandoneonProcessor::prepareToPlay(double sampleRate, int)
{
    fluid_synth_set_sample_rate(fluidSynth, static_cast<float>(sampleRate));
}

void BandoneonProcessor::releaseResources() {}

void BandoneonProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                       juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    auto* bellowsParam = dynamic_cast<juce::AudioParameterChoice*>(apvts.getParameter("bellows"));
    bool isOpening = (bellowsParam && bellowsParam->getIndex() == 0);

    {
        juce::ScopedLock sl(notesLock);
        for (const auto meta : midiMessages)
        {
            const auto msg = meta.getMessage();
            if (msg.isNoteOn())
            {
                int pitch = msg.getNoteNumber();
                fluid_synth_noteon(fluidSynth, isOpening ? 0 : 1,
                                   pitch, msg.getVelocity());
                activeNotes.insert(pitch);
            }
            else if (msg.isNoteOff())
            {
                int pitch = msg.getNoteNumber();
                fluid_synth_noteoff(fluidSynth, isOpening ? 0 : 1, pitch);
                activeNotes.erase(pitch);
            }
            else if (msg.isAllNotesOff() || msg.isAllSoundOff())
            {
                fluid_synth_all_notes_off(fluidSynth, 0);
                fluid_synth_all_notes_off(fluidSynth, 1);
                activeNotes.clear();
            }
        }
    }

    if (sfontId >= 0)
    {
        fluid_synth_write_float(fluidSynth, buffer.getNumSamples(),
                                buffer.getWritePointer(0), 0, 1,
                                buffer.getWritePointer(1), 0, 1);
    }
}

std::set<int> BandoneonProcessor::getActiveNotes() const
{
    juce::ScopedLock sl(notesLock);
    return activeNotes;
}

void BandoneonProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty("sf2path", sf2Path, nullptr);
    auto xml = state.createXml();
    copyXmlToBinary(*xml, destData);
}

void BandoneonProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    auto xml = getXmlFromBinary(data, sizeInBytes);
    if (!xml) return;

    auto state = juce::ValueTree::fromXml(*xml);
    apvts.replaceState(state);

    juce::String path = state.getProperty("sf2path", "").toString();
    if (path.isNotEmpty() && juce::File(path).existsAsFile())
        loadSF2(path);
}

juce::AudioProcessorEditor* BandoneonProcessor::createEditor()
{
    return new BandoneonEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BandoneonProcessor();
}
