#include "PluginEditor.h"
#include <BinaryData.h>

BandoneonEditor::BandoneonEditor(BandoneonProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    keyboardImage = juce::ImageCache::getFromMemory(
        BinaryData::teclados_recortado_balanceado_png,
        BinaryData::teclados_recortado_balanceado_pngSize);

    auto setupToggle = [this](juce::TextButton& btn, int id) {
        btn.setClickingTogglesState(false);
        btn.onClick = [this, &btn, id] {
            bowFilter = (bowFilter == id) ? 2 : id;
            repaint();
        };
        addAndMakeVisible(btn);
    };
    setupToggle(btnOpen,  0);
    setupToggle(btnClose, 1);
    addAndMakeVisible(btnNone);
    btnNone.onClick = [this] { bowFilter = 2; repaint(); };

    btnLoadSF2.onClick = [this] {
        auto chooser = std::make_shared<juce::FileChooser>(
            "Seleccioná un archivo SF2",
            juce::File::getSpecialLocation(juce::File::userHomeDirectory),
            "*.sf2");
        chooser->launchAsync(juce::FileBrowserComponent::openMode |
                             juce::FileBrowserComponent::canSelectFiles,
            [this, chooser](const juce::FileChooser& fc) {
                auto result = fc.getResult();
                if (result.existsAsFile())
                    processor.loadSF2(result.getFullPathName());
            });
    };
    addAndMakeVisible(btnLoadSF2);

    setResizable(true, true);
    setResizeLimits(400, juce::roundToInt(400 / kAspect),
                    1280, juce::roundToInt(1280 / kAspect));
    getConstrainer()->setFixedAspectRatio(kAspect);

    setSize(640, 576);
    startTimerHz(15);
}

BandoneonEditor::~BandoneonEditor()
{
    stopTimer();
}

void BandoneonEditor::timerCallback()
{
    repaint();
}

void BandoneonEditor::resized()
{
    auto bar = getLocalBounds().removeFromTop(kBarH).reduced(6, 6);
    btnOpen .setBounds(bar.removeFromLeft(90));  bar.removeFromLeft(4);
    btnClose.setBounds(bar.removeFromLeft(90));  bar.removeFromLeft(4);
    btnNone .setBounds(bar.removeFromLeft(90));
    btnLoadSF2.setBounds(bar.removeFromRight(120));
}

void BandoneonEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xFF1a1a1a));

    // Área de teclado (bajo la barra de controles)
    auto imgArea = getLocalBounds().withTrimmedTop(kBarH).toFloat();

    g.drawImage(keyboardImage, imgArea, juce::RectanglePlacement::stretchToFit);

    const float scaleX = imgArea.getWidth()  / 640.f;
    const float scaleY = imgArea.getHeight() / 460.f;
    const float bsize  = imgArea.getWidth()  / 28.f;

    auto notes = processor.getActiveNotes();
    bool filterOpen  = (bowFilter == 0);
    bool filterClose = (bowFilter == 1);

    auto drawButtons = [&](const BandoneonButton* buttons, int count) {
        for (int i = 0; i < count; ++i)
        {
            const auto& btn = buttons[i];
            juce::Colour col = colourForButton(btn, notes, filterOpen, filterClose);
            if (col.isTransparent()) continue;

            float cx = imgArea.getX() + btn.px * scaleX;
            float cy = imgArea.getY() + btn.py * scaleY;
            juce::Rectangle<float> circle(cx - bsize * 0.5f, cy - bsize * 0.5f,
                                          bsize, bsize);
            g.setColour(col.withAlpha(0.88f));
            g.fillEllipse(circle);
            g.setColour(juce::Colour(0xFF333333));
            g.drawEllipse(circle.reduced(0.5f), 1.5f);
        }
    };

    drawButtons(treble_buttons, 38);
    drawButtons(bass_buttons,   33);

    // Resaltar botones de fuelle activos
    auto highlightBtn = [&](juce::TextButton& btn, bool active) {
        btn.setColour(juce::TextButton::buttonColourId,
            active ? juce::Colour(0xFF444444) : juce::Colour(0xFF2a2a2a));
    };
    highlightBtn(btnOpen,  bowFilter == 0);
    highlightBtn(btnClose, bowFilter == 1);
    highlightBtn(btnNone,  bowFilter == 2);
}

juce::Colour BandoneonEditor::colourForButton(const BandoneonButton& btn,
                                               const std::set<int>& notes,
                                               bool filterOpen,
                                               bool filterClose) const
{
    bool op = notes.count(btn.pitch_open)  > 0;
    bool cl = notes.count(btn.pitch_close) > 0;

    if (filterOpen)  return op ? kColOpen  : juce::Colours::transparentBlack;
    if (filterClose) return cl ? kColClose : juce::Colours::transparentBlack;

    // Sin filtro
    if (!op && !cl) return juce::Colours::transparentBlack;
    if (op && cl)   return kColBoth;
    if (op)         return kColOpen;
    return kColClose;
}
