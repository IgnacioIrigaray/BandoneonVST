#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <fluidsynth.h>
#include <set>

class BandoneonProcessor : public juce::AudioProcessor
{
public:
    BandoneonProcessor();
    ~BandoneonProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    using AudioProcessor::processBlock;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Bandoneon VST"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Default"; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    bool loadSF2(const juce::String& path);
    juce::String getSF2Path() const { return sf2Path; }

    // Hilo de audio → editor (lock-free read)
    std::set<int> getActiveNotes() const;

    juce::AudioProcessorValueTreeState apvts;

private:
    fluid_settings_t* fluidSettings { nullptr };
    fluid_synth_t*    fluidSynth    { nullptr };
    juce::String      sf2Path;
    int               sfontId       { -1 };

    // Notas activas: escritas en hilo de audio, leídas en hilo UI
    // Usamos atomic flag + copia doble para evitar locks
    std::set<int>        activeNotes;
    mutable juce::CriticalSection notesLock;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParams();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BandoneonProcessor)
};
