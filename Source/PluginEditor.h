#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "BandoneonData.h"

class BandoneonEditor : public juce::AudioProcessorEditor,
                        private juce::Timer
{
public:
    explicit BandoneonEditor(BandoneonProcessor&);
    ~BandoneonEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void constrainAspectRatio();

    juce::Colour colourForButton(const BandoneonButton& btn,
                                 const std::set<int>& notes,
                                 bool filterOpen, bool filterClose) const;

    BandoneonProcessor& processor;

    juce::Image keyboardImage;

    juce::TextButton btnOpen   { "Abriendo" };
    juce::TextButton btnClose  { "Cerrando" };
    juce::TextButton btnNone   { "Sin filtro" };
    juce::TextButton btnLoadSF2 { "Cargar SF2..." };

    // 0=open 1=close 2=none
    int bowFilter { 2 };

    // Relación de aspecto fija: 640 × 576
    static constexpr float kAspect = 640.f / 576.f;
    // Altura de la barra de controles
    static constexpr int   kBarH   = 44;

    static constexpr juce::Colour kColOpen  { 0xFFFFD600u };
    static constexpr juce::Colour kColClose { 0xFFF44336u };
    static constexpr juce::Colour kColBoth  { 0xFF00BCD4u };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BandoneonEditor)
};
