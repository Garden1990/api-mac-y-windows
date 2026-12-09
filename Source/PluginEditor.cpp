#include "PluginEditor.h"

namespace {
class HoverHelpListener : public juce::MouseListener {
public:
    HoverHelpListener (juce::String& targetStr, juce::String textToShow)
        : target (targetStr), text (std::move (textToShow)) {}

    void mouseEnter (const juce::MouseEvent&) override { target = text; }
    void mouseExit  (const juce::MouseEvent&) override { target.clear(); }

private:
    juce::String& target;
    juce::String text;
};

static std::vector<std::unique_ptr<HoverHelpListener>> gHoverListeners;

ThemePalette getThemePalette (int idx) {
    switch (idx) {
        case 1: // Classic API 2500
            return {
                juce::Colour (0xff101724), juce::Colour (0xff182234), juce::Colour (0xff1b263b), juce::Colour (0xff131c2c),
                juce::Colour (0xff3b82f6), juce::Colour (0xffef4444), juce::Colour (0xfff59e0b), juce::Colour (0xff60a5fa),
                juce::Colour (0xfff6e9b2), juce::Colour (0xfff1f5f9), juce::Colour (0xff94a3b8)
            };
        case 2: // Midnight Emerald
            return {
                juce::Colour (0xff0f1613), juce::Colour (0xff16201c), juce::Colour (0xff192520), juce::Colour (0xff111916),
                juce::Colour (0xff10b981), juce::Colour (0xff34d399), juce::Colour (0xfffbbf24), juce::Colour (0xff6ee7b7),
                juce::Colour (0xffece4ce), juce::Colour (0xfff0fdf4), juce::Colour (0xff86efac)
            };
        case 3: // Warm Vintage Console
            return {
                juce::Colour (0xff1e1714), juce::Colour (0xff281f1b), juce::Colour (0xff2f241f), juce::Colour (0xff201815),
                juce::Colour (0xffd97706), juce::Colour (0xfff59e0b), juce::Colour (0xffef4444), juce::Colour (0xfffbbf24),
                juce::Colour (0xfff7e2b8), juce::Colour (0xfffffbeb), juce::Colour (0xffd6c2a8)
            };
        case 4: // Stealth Neon
            return {
                juce::Colour (0xff101015), juce::Colour (0xff171720), juce::Colour (0xff1d1d28), juce::Colour (0xff13131b),
                juce::Colour (0xff06b6d4), juce::Colour (0xffec4899), juce::Colour (0xffa855f7), juce::Colour (0xff22d3ee),
                juce::Colour (0xffe2dcd0), juce::Colour (0xfff8fafc), juce::Colour (0xff94a3b8)
            };
        default: // 0: Lilac Pro Moderno
            return {
                juce::Colour (0xff161321), juce::Colour (0xff1e1a2e), juce::Colour (0xff211d32), juce::Colour (0xff181526),
                juce::Colour (0xffb794f4), juce::Colour (0xff5ec3e2), juce::Colour (0xffe5b55c), juce::Colour (0xffe682a1),
                juce::Colour (0xfff2d4a2), juce::Colour (0xfff3f0fc), juce::Colour (0xffc5bce2)
            };
    }
}
}

void LilacLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float rotaryStartAngle,
                                         float rotaryEndAngle, juce::Slider& slider)
{
    g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
    auto radius = (float)juce::jmin (width / 2, height / 2) - 5.0f;
    auto centreX = (float)x + (float)width * 0.5f;
    auto centreY = (float)y + (float)height * 0.5f;
    auto rx = centreX - radius;
    auto ry = centreY - radius;
    auto rw = radius * 2.0f;
    auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    g.setColour (juce::Colours::black.withAlpha (0.40f));
    g.fillEllipse (rx + 1.5f, ry + 2.5f, rw, rw);

    juce::ColourGradient knobGrad (palette.bgSubPanel.brighter (0.36f), centreX, ry,
                                   palette.bgSubPanel.darker (0.18f), centreX, ry + rw, false);
    g.setGradientFill (knobGrad);
    g.fillEllipse (rx, ry, rw, rw);

    auto ringCol = slider.findColour (juce::Slider::rotarySliderOutlineColourId);
    g.setColour (ringCol.withAlpha (0.26f));
    g.drawEllipse (rx, ry, rw, rw, 2.5f);

    juce::Path valueArc;
    valueArc.addCentredArc (centreX, centreY, radius, radius, 0.0f, rotaryStartAngle, angle, true);
    g.setColour (ringCol);
    g.strokePath (valueArc, juce::PathStrokeType (3.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    g.setColour (juce::Colours::white.withAlpha (0.12f));
    g.drawEllipse (rx + 4.5f, ry + 4.5f, rw - 9.0f, rw - 9.0f, 1.0f);

    juce::Path p;
    auto pointerLength = radius * 0.68f;
    auto pointerThickness = 3.0f;
    p.addRoundedRectangle (-pointerThickness * 0.5f, -radius + 3.0f, pointerThickness, pointerLength, 1.4f);
    p.applyTransform (juce::AffineTransform::rotation (angle).translated (centreX, centreY));
    g.setColour (juce::Colours::white);
    g.fillPath (p);
}

void LilacLookAndFeel::drawLabel (juce::Graphics& g, juce::Label& label) {
    auto bounds = label.getLocalBounds().toFloat();
    if (dynamic_cast<juce::Slider*> (label.getParentComponent()) != nullptr && !label.isBeingEdited()) {
        g.setColour (palette.bgSubPanel.darker (0.20f));
        g.fillRoundedRectangle (bounds.reduced (2.0f, 1.0f), 4.5f);
        g.setColour (palette.accentPrimary.withAlpha (0.24f));
        g.drawRoundedRectangle (bounds.reduced (2.0f, 1.0f), 4.5f, 0.8f);
        g.setColour (palette.textMain);
        g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
        g.drawFittedText (label.getText(), label.getLocalBounds().reduced (3, 0), juce::Justification::centred, 1);
        return;
    }
    juce::LookAndFeel_V4::drawLabel (g, label);
}

void LilacLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                             const juce::Colour&, bool isHighlighted, bool isDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced (1.0f);
    bool isOn = button.getToggleState();
    auto glowCol = button.findColour (juce::TextButton::buttonOnColourId);
    if (glowCol.isTransparent())
        glowCol = palette.accentPrimary;

    if (isOn) {
        g.setColour (glowCol.withAlpha (0.30f));
        g.fillRoundedRectangle (bounds.expanded (2.2f), 8.0f);
        g.setColour (glowCol.withAlpha (0.15f));
        g.fillRoundedRectangle (bounds.expanded (4.0f), 9.5f);
    }

    juce::Colour baseTop = isOn ? glowCol.brighter (0.14f) : palette.bgSubPanel.brighter (isHighlighted ? 0.25f : 0.16f);
    juce::Colour baseBot = isOn ? glowCol.darker (0.24f)   : palette.bgSubPanel.darker (0.10f);
    if (isDown) {
        baseTop = baseTop.darker (0.16f);
        baseBot = baseBot.darker (0.16f);
    }

    juce::ColourGradient grad (baseTop, bounds.getX(), bounds.getY(),
                               baseBot, bounds.getX(), bounds.getBottom(), false);
    g.setGradientFill (grad);
    g.fillRoundedRectangle (bounds, 6.5f);

    if (isOn) {
        g.setColour (glowCol.brighter (0.58f));
        g.drawRoundedRectangle (bounds, 6.5f, 1.9f);
    } else {
        g.setColour (juce::Colours::white.withAlpha (isHighlighted ? 0.28f : 0.15f));
        g.drawRoundedRectangle (bounds, 6.5f, 1.1f);
    }
}

void LilacLookAndFeel::drawButtonText (juce::Graphics& g, juce::TextButton& button,
                                       bool, bool)
{
    bool isOn = button.getToggleState();
    auto bounds = button.getLocalBounds();

    if (button.getClickingTogglesState() && bounds.getWidth() >= 66) {
        float ledSize = 7.0f;
        float lx = (float)bounds.getX() + 7.5f;
        float ly = (float)bounds.getCentreY() - ledSize * 0.5f;
        g.setColour (isOn ? juce::Colours::white : juce::Colours::white.withAlpha (0.24f));
        g.fillEllipse (lx, ly, ledSize, ledSize);
        bounds.removeFromLeft (12);
    }

    g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    g.setColour (isOn ? juce::Colours::white : palette.textMain.withAlpha (button.isEnabled() ? 0.96f : 0.42f));
    g.drawFittedText (button.getButtonText(), bounds.reduced (3, 1), juce::Justification::centred, 1);
}

void LilacLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                                     int, int, int, int, juce::ComboBox&)
{
    auto bounds = juce::Rectangle<float> (0.0f, 0.0f, (float)width, (float)height).reduced (1.0f);
    juce::ColourGradient grad (palette.bgSubPanel.brighter (isButtonDown ? 0.14f : 0.22f), 0.0f, 0.0f,
                               palette.bgSubPanel.darker (0.08f), 0.0f, (float)height, false);
    g.setGradientFill (grad);
    g.fillRoundedRectangle (bounds, 6.5f);

    g.setColour (juce::Colours::white.withAlpha (0.18f));
    g.drawRoundedRectangle (bounds, 6.5f, 1.1f);

    juce::Path arrow;
    float ax = (float)width - 14.0f;
    float ay = (float)height * 0.5f - 2.0f;
    arrow.startNewSubPath (ax, ay);
    arrow.lineTo (ax + 4.5f, ay + 4.5f);
    arrow.lineTo (ax + 9.0f, ay);
    g.setColour (palette.textDim);
    g.strokePath (arrow, juce::PathStrokeType (1.7f));
}

void API2500XAudioProcessorEditor::bindHoverHelp (juce::Component& comp, const juce::String& helpText) {
    auto listener = std::make_unique<HoverHelpListener> (hoverInfoText, helpText);
    comp.addMouseListener (listener.get(), true);
    gHoverListeners.push_back (std::move (listener));
}

void API2500XAudioProcessorEditor::styleToggleButton (juce::TextButton& b, juce::Colour activeGlowCol) {
    b.setClickingTogglesState (true);
    b.setColour (juce::TextButton::buttonOnColourId, activeGlowCol);
}

API2500XAudioProcessorEditor::API2500XAudioProcessorEditor (API2500XAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    gHoverListeners.clear();
    setLookAndFeel (&lilacLNF);
    setWantsKeyboardFocus (true);

    addAndMakeVisible (contentContainer);
    contentContainer.setSize (kBaseW, kBaseH);

    resizeConstrainer = std::make_unique<juce::ComponentBoundsConstrainer>();
    resizeConstrainer->setFixedAspectRatio ((double)kBaseW / (double)kBaseH);
    resizeConstrainer->setSizeLimits ((int)(kBaseW * 0.80), (int)(kBaseH * 0.80),
                                      (int)(kBaseW * 1.65), (int)(kBaseH * 1.65));
    resizerCorner = std::make_unique<juce::ResizableCornerComponent> (this, resizeConstrainer.get());
    addAndMakeVisible (*resizerCorner);
    setResizable (true, true);
    setResizeLimits ((int)(kBaseW * 0.80), (int)(kBaseH * 0.80),
                     (int)(kBaseW * 1.65), (int)(kBaseH * 1.65));

    // Oversampling & Phase en cabecera superior
    oversBox.addItemList ({ "OS: Off", "OS: 2x", "OS: 4x", "OS: 8x" }, 1);
    phaseBox.addItemList ({ "Min-Ph", "Lin-Ph" }, 1);
    oversBox.setScrollWheelEnabled (true);
    phaseBox.setScrollWheelEnabled (true);
    bindHoverHelp (oversBox, "OVERSAMPLING (Off, 2x, 4x, 8x): antialiasing polifasico real para saturacion limpia.");
    bindHoverHelp (phaseBox, "OS PHASE: filtro Min-Ph (latencia minima) o Lin-Ph (fase lineal para mastering).");
    contentContainer.addAndMakeVisible (oversBox);
    contentContainer.addAndMakeVisible (phaseBox);

    const char* bankNames[4] = { "A", "B", "C", "D" };
    for (int i = 0; i < 4; ++i) {
        bankBtns[i].setButtonText (bankNames[i]);
        bankBtns[i].onClick = [this, i] { audioProcessor.switchBank (i); repaint(); };
        bindHoverHelp (bankBtns[i], "Banco " + juce::String (bankNames[i]) + ": cambia entre 4 memorias A/B/C/D independientes.");
        contentContainer.addAndMakeVisible (bankBtns[i]);
    }

    quickAbBtn.onClick  = [this] { audioProcessor.toggleQuickAB(); repaint(); };
    copyBankBtn.onClick = [this] { audioProcessor.copyCurrentBankToNext(); repaint(); };
    initBtn.onClick     = [this] {
        audioProcessor.resetToInit();
        currentUserPresetName.clear();
        presetMenuBtn.setButtonText ("Init (Neutro)");
        repaint();
    };
    bindHoverHelp (quickAbBtn,  "A/B RAPIDO: alterna con un clic entre el Banco A y el Banco B para comparar.");
    bindHoverHelp (copyBankBtn, "COPY: clona el ajuste del banco actual al siguiente (A->B, B->C...) para comparar.");
    bindHoverHelp (initBtn,     "INIT: reinicia todos los controles a estado limpio y neutro.");
    contentContainer.addAndMakeVisible (quickAbBtn);
    contentContainer.addAndMakeVisible (copyBankBtn);
    contentContainer.addAndMakeVisible (initBtn);

    undoBtn.onClick = [this] { audioProcessor.undoHistory(); repaint(); };
    redoBtn.onClick = [this] { audioProcessor.redoHistory(); repaint(); };
    bindHoverHelp (undoBtn, "UNDO (Ctrl+Z): deshace el ultimo ajuste realizado.");
    bindHoverHelp (redoBtn, "REDO (Ctrl+Y): rehace el ajuste deshecho.");
    contentContainer.addAndMakeVisible (undoBtn);
    contentContainer.addAndMakeVisible (redoBtn);

    historyBtn.onClick = [this] {
        juce::PopupMenu menu;
        int cnt = audioProcessor.getHistoryCount();
        for (int i = 0; i < cnt; ++i)
            menu.addItem (i + 1, audioProcessor.getHistoryLabel (i), true, i == audioProcessor.getHistoryPos());
        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&historyBtn), [this] (int res) {
            if (res > 0) {
                audioProcessor.jumpToHistory (res - 1);
                repaint();
            }
        });
    };
    bindHoverHelp (historyBtn, "HISTORIAL: despliega los ultimos 25 cambios para volver a cualquier punto.");
    contentContainer.addAndMakeVisible (historyBtn);

    bindHoverHelp (lockBtn, "LOCK: mantiene Mix, SC HPF y Width fijos al cambiar de banco o preset.");
    contentContainer.addAndMakeVisible (lockBtn);

    prevPresetBtn.onClick = [this] { stepPreset (-1); };
    nextPresetBtn.onClick = [this] { stepPreset (1); };
    presetMenuBtn.onClick = [this] { showCategorizedPresetMenu(); };
    presetMenuBtn.setButtonText ("Init (Neutro)");

    bindHoverHelp (prevPresetBtn, "Preset anterior (<): navega paso a paso sin abrir el menu.");
    bindHoverHelp (nextPresetBtn, "Preset siguiente (>): navega paso a paso sin abrir el menu.");
    bindHoverHelp (presetMenuBtn, "PRESETS POR CATEGORIA: Mix Bus, Bateria, Bajo, Guitarras, Voz, Teclados y Usuario.");
    contentContainer.addAndMakeVisible (prevPresetBtn);
    contentContainer.addAndMakeVisible (presetMenuBtn);
    contentContainer.addAndMakeVisible (nextPresetBtn);

    savePresetBtn.onClick = [this] { promptSaveUserPreset(); };
    delPresetBtn.onClick = [this] {
        if (currentUserPresetName.isNotEmpty()) {
            audioProcessor.deleteUserPreset (currentUserPresetName);
            currentUserPresetName.clear();
            presetMenuBtn.setButtonText ("Init (Neutro)");
        } else {
            audioProcessor.setInfoText ("Carga primero un preset de [Usuario] para poder eliminarlo.");
        }
    };
    bindHoverHelp (savePresetBtn, "SAVE: guarda el ajuste actual como preset de usuario.");
    bindHoverHelp (delPresetBtn,  "DEL: borra el preset de usuario activo.");
    contentContainer.addAndMakeVisible (savePresetBtn);
    contentContainer.addAndMakeVisible (delPresetBtn);

    themeBox.addItemList ({ "Lilac Pro", "Classic 2500", "Emerald", "Warm Vintage", "Stealth Neon" }, 1);
    bindHoverHelp (themeBox, "TEMAS DE COLOR: cambia la paleta visual del compresor (5 estilos disponibles).");
    contentContainer.addAndMakeVisible (themeBox);

    bindHoverHelp (activeBtn, "ACTIVE (Espacio): activa o pone en bypass general todo el procesamiento.");
    contentContainer.addAndMakeVisible (activeBtn);

    // Knobs con sufijos de unidades y precision
    setupKnob (inputSlider,   inputLbl,   "INPUT",      " dB", 1, "INPUT (-18 a +18 dB): ganancia de entrada. (Shift = fino | Doble clic en pantalla = escribir)", 0.0, 0);
    setupKnob (threshSlider,  threshLbl,  "THRESHOLD",  " dB", 1, "THRESHOLD (-40 a 0 dB): umbral de compresion. (Shift = fino | Doble clic en pantalla = escribir)", 0.0, 1);
    setupKnob (ratioSlider,   ratioLbl,   "RATIO",      "",    0, "RATIO (1.5:1 a 10:1): relacion de compresion. (Doble clic en boton: 1.5:1)", 0.0, 0);
    setupKnob (attackSlider,  attackLbl,  "ATTACK",     "",    0, "ATTACK (0.1 a 30 ms): velocidad ante transitorios. (Doble clic en boton: 10 ms)", 4.0, 1);
    setupKnob (releaseSlider, releaseLbl, "RELEASE",    "",    0, "RELEASE (50 a 1000 ms / Auto): recuperacion. (Doble clic en boton: Auto)", 5.0, 1);
    setupKnob (holdSlider,    holdLbl,    "HOLD",       " ms", 1, "HOLD (0-20 ms): retiene la reduccion antes de soltar. (Shift = fino)", 0.0, 2);

    setupKnob (scHpfSlider,   scHpfLbl,   "SC HPF",     " Hz", 0, "SC HPF (20-250 Hz): filtra graves en el detector. (Shift = fino | Doble clic = escribir)", 20.0, 1);
    setupKnob (linkSlider,    linkLbl,    "L/R LINK",   "%",   0, "L/R LINK (0-100%): 0% dual-mono, 100% estereo enlazado. (Doble clic: 85%)", 85.0, 0);
    setupKnob (widthSlider,   widthLbl,   "WIDTH",      "%",   0, "WIDTH (0-200%): anchura estereo / canal Side. (Shift = fino | Doble clic: 100%)", 100.0, 0);
    setupKnob (driveSlider,   driveLbl,   "2520 DRIVE", "%",   0, "2520 DRIVE (0-100%): saturacion armonica op-amp API 2520. (Shift = fino)", 0.0, 2);
    setupKnob (biasSlider,    biasLbl,    "VCA BIAS",   "%",   0, "VCA BIAS (0-100%): asimetria armonica y calidez VCA. (Shift = fino)", 0.0, 3);
    setupKnob (scTiltSlider,  scTiltLbl,  "SC TILT",    " dB", 1, "SC TILT (-12 a +12 dB): inclina el detector hacia graves o agudos.", 0.0, 1);

    setupKnob (makeupSlider,  makeupLbl,  "MAKEUP",     " dB", 1, "MAKEUP (-18 a +18 dB): ganancia de salida. (Shift = fino | Doble clic en pantalla = escribir)", 0.0, 3);
    setupKnob (mixSlider,     mixLbl,     "MIX",        "%",   0, "MIX (0-100%): mezcla paralela Dry/Wet. (Shift = fino | Doble clic: 100%)", 100.0, 0);

    kneeBox.addItemList     ({ "Knee: Hard", "Knee: Med", "Knee: Soft" }, 1);
    typeBox.addItemList     ({ "New (FF)", "Old (FB)" }, 1);
    modeBox.addItemList     ({ "Stereo", "M/S" }, 1);
    coreBox.addItemList     ({ "Core: Steel", "Core: Nickel", "Core: Hybrid" }, 1);
    thrustBox.addItemList   ({ "Thrust: Norm", "Thrust: Med", "Thrust: Loud" }, 1);
    headroomBox.addItemList ({ "Cal: -18dB", "Cal: -14dB", "Cal: -10dB" }, 1);
    trafoBox.addItemList    ({ "Trafo: Clean", "Trafo: Iron", "Trafo: Warm" }, 1);

    bindHoverHelp (kneeBox,     "KNEE: curvatura de entrada en compresion (Hard, Med o Soft).");
    bindHoverHelp (typeBox,     "TOPOLOGY: New (Feed-Forward preciso) u Old (Feed-Back clasico y musical).");
    bindHoverHelp (modeBox,     "MODE: Stereo tradicional o Mid/Side (procesa centro y lados por separado).");
    bindHoverHelp (coreBox,     "2520 CORE: nucleo Steel (pegada), Nickel (suave) o Hybrid.");
    bindHoverHelp (thrustBox,   "THRUST: circuito de enfasis en agudos del detector para mantener graves firmes.");
    bindHoverHelp (headroomBox, "HEADROOM: calibracion de referencia (-18, -14 o -10 dBFS) para la saturacion.");
    bindHoverHelp (trafoBox,    "OUT TRAFO: transformador de salida Clean, Iron (firme) o Warm (calido).");

    for (auto* cb : { &kneeBox, &typeBox, &modeBox, &coreBox, &thrustBox, &headroomBox, &trafoBox }) {
        cb->setScrollWheelEnabled (true);
        contentContainer.addAndMakeVisible (*cb);
    }

    bindHoverHelp (deltaBtn,      "DELTA: escucha unicamente la diferencia que esta comprimiendo o anadiendo.");
    bindHoverHelp (softClipBtn,   "SOFT CLIP: limitador suave de salida para controlar picos rapidos.");
    bindHoverHelp (autoTargetBtn, "AUTO-TARGET: adapta dinamicamente el Threshold al nivel de la senal.");
    bindHoverHelp (scListenBtn,   "SC LISTEN: monitoriza la senal filtrada que llega al detector.");
    bindHoverHelp (toneBtn,       "TONE 2520: activa la etapa de saturacion op-amp 2520 (con indicador LED dinamico).");
    bindHoverHelp (extScBtn,      "EXT SC: activa la entrada de Sidechain externo enviada desde el DAW.");
    bindHoverHelp (autoGainBtn,   "AUTO GAIN: compensacion automatica estimada segun Threshold y Ratio.");
    bindHoverHelp (gainMatchBtn,  "GAIN MATCH: iguala automaticamente el volumen RMS de salida con el de entrada.");

    for (auto* b : { &deltaBtn, &softClipBtn, &autoTargetBtn, &scListenBtn, &toneBtn, &extScBtn, &autoGainBtn, &gainMatchBtn }) {
        b->setClickingTogglesState (true);
        contentContainer.addAndMakeVisible (*b);
    }

    resetMaxGrBtn.onClick = [this] { audioProcessor.resetMaxGR(); };
    bindHoverHelp (resetMaxGrBtn, "MAX GR: pico maximo de reduccion y picos IN/OUT; pulsa para reiniciar a 0.");
    contentContainer.addAndMakeVisible (resetMaxGrBtn);

    for (int s = 5; s <= 15; ++s)
        anTimeBox.addItem (juce::String (s) + " sec", s);
    anGoalBox.addItemList ({ "Glue / Bus", "Punch", "Leveling" }, 1);
    analyzeBtn.onClick = [this] { audioProcessor.startAnalyzer(); };

    bindHoverHelp (anTimeBox,  "ANALYZER TIME: tiempo de escucha (5 a 15 s) para analizar la pista.");
    bindHoverHelp (anGoalBox,  "ANALYZER GOAL: objetivo del ajuste automatico (Glue/Bus, Punch o Leveling).");
    bindHoverHelp (analyzeBtn, "ANALYZE: analiza la dinamica de la pista y configura Threshold, Ratio y Attack.");

    anTimeBox.setScrollWheelEnabled (true);
    anGoalBox.setScrollWheelEnabled (true);
    contentContainer.addAndMakeVisible (anTimeBox);
    contentContainer.addAndMakeVisible (anGoalBox);
    contentContainer.addAndMakeVisible (analyzeBtn);

    inputAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "input", inputSlider);
    threshAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "thresh", threshSlider);
    ratioAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "ratio", ratioSlider);
    attackAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "attack", attackSlider);
    releaseAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "release", releaseSlider);
    holdAtt    = std::make_unique<SliderAtt> (audioProcessor.apvts, "hold", holdSlider);

    scHpfAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "schpf", scHpfSlider);
    linkAtt    = std::make_unique<SliderAtt> (audioProcessor.apvts, "link", linkSlider);
    widthAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "width", widthSlider);
    driveAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "drive", driveSlider);
    biasAtt    = std::make_unique<SliderAtt> (audioProcessor.apvts, "bias", biasSlider);
    scTiltAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "sctilt", scTiltSlider);

    makeupAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "makeup", makeupSlider);
    mixAtt     = std::make_unique<SliderAtt> (audioProcessor.apvts, "mix", mixSlider);

    kneeAtt     = std::make_unique<ComboAtt> (audioProcessor.apvts, "knee", kneeBox);
    typeAtt     = std::make_unique<ComboAtt> (audioProcessor.apvts, "type", typeBox);
    modeAtt     = std::make_unique<ComboAtt> (audioProcessor.apvts, "mode", modeBox);
    coreAtt     = std::make_unique<ComboAtt> (audioProcessor.apvts, "core2520", coreBox);
    oversAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "overs", oversBox);
    phaseAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "os_phase", phaseBox);
    thrustAtt   = std::make_unique<ComboAtt> (audioProcessor.apvts, "thrust", thrustBox);
    headroomAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "headroom", headroomBox);
    trafoAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "trafo", trafoBox);
    anTimeAtt   = std::make_unique<ComboAtt> (audioProcessor.apvts, "an_time", anTimeBox);
    anGoalAtt   = std::make_unique<ComboAtt> (audioProcessor.apvts, "an_goal", anGoalBox);
    themeAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "theme", themeBox);

    deltaAtt      = std::make_unique<BtnAtt> (audioProcessor.apvts, "delta", deltaBtn);
    softClipAtt   = std::make_unique<BtnAtt> (audioProcessor.apvts, "softclip", softClipBtn);
    autoTargetAtt = std::make_unique<BtnAtt> (audioProcessor.apvts, "autotarget", autoTargetBtn);
    scListenAtt   = std::make_unique<BtnAtt> (audioProcessor.apvts, "sclisten", scListenBtn);
    toneAtt       = std::make_unique<BtnAtt> (audioProcessor.apvts, "tone2520", toneBtn);
    extScAtt      = std::make_unique<BtnAtt> (audioProcessor.apvts, "extsc", extScBtn);
    autoGainAtt   = std::make_unique<BtnAtt> (audioProcessor.apvts, "autogain", autoGainBtn);
    gainMatchAtt  = std::make_unique<BtnAtt> (audioProcessor.apvts, "gainmatch", gainMatchBtn);
    activeAtt     = std::make_unique<BtnAtt> (audioProcessor.apvts, "active", activeBtn);
    lockAtt       = std::make_unique<BtnAtt> (audioProcessor.apvts, "lock", lockBtn);

    applyTheme (0);
    setSize (kBaseW, kBaseH);
    startTimerHz (30);
}

API2500XAudioProcessorEditor::~API2500XAudioProcessorEditor() {
    setLookAndFeel (nullptr);
    gHoverListeners.clear();
}

void API2500XAudioProcessorEditor::updatePresetButtonLabel() {
    if (currentUserPresetName.isNotEmpty()) {
        presetMenuBtn.setButtonText ("[User] " + currentUserPresetName);
    } else if (selectedPresetIndex >= 0 && selectedPresetIndex < API2500XAudioProcessor::kNumPresets) {
        juce::String full = API2500XAudioProcessor::kFactoryPresets[selectedPresetIndex].name;
        int bracketEnd = full.indexOf ("] ");
        presetMenuBtn.setButtonText (bracketEnd >= 0 ? full.substring (bracketEnd + 2) : full);
    }
}

void API2500XAudioProcessorEditor::stepPreset (int delta) {
    currentUserPresetName.clear();
    selectedPresetIndex = (selectedPresetIndex + delta + API2500XAudioProcessor::kNumPresets) % API2500XAudioProcessor::kNumPresets;
    audioProcessor.setCurrentProgram (selectedPresetIndex);
    updatePresetButtonLabel();
    repaint();
}

void API2500XAudioProcessorEditor::showCategorizedPresetMenu() {
    juce::PopupMenu root;
    root.addItem (999, "Init (Neutro)", true, false);
    root.addSeparator();

    const char* categories[] = { "Mix Bus", "Bateria", "Bajo", "Guit. Elec.", "Acustica", "Voz", "Teclados" };
    for (const char* cat : categories) {
        juce::PopupMenu sub;
        for (int i = 0; i < API2500XAudioProcessor::kNumPresets; ++i) {
            if (juce::String (API2500XAudioProcessor::kFactoryPresets[i].category) == cat) {
                juce::String full = API2500XAudioProcessor::kFactoryPresets[i].name;
                int bracketEnd = full.indexOf ("] ");
                juce::String shortName = bracketEnd >= 0 ? full.substring (bracketEnd + 2) : full;
                bool isTicked = (currentUserPresetName.isEmpty() && selectedPresetIndex == i);
                sub.addItem (i + 1, shortName, true, isTicked);
            }
        }
        root.addSubMenu (cat, sub);
    }

    auto userNames = audioProcessor.getUserPresetNames();
    root.addSeparator();
    juce::PopupMenu userSub;
    if (userNames.isEmpty()) {
        userSub.addItem (-1, "(Sin presets guardados)", false);
    } else {
        for (int i = 0; i < userNames.size(); ++i)
            userSub.addItem (100 + i, userNames[i], true, currentUserPresetName == userNames[i]);
    }
    root.addSubMenu ("Usuario (" + juce::String (userNames.size()) + ")", userSub);

    root.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&presetMenuBtn), [this, userNames] (int res) {
        if (res == 999) {
            audioProcessor.resetToInit();
            currentUserPresetName.clear();
            presetMenuBtn.setButtonText ("Init (Neutro)");
        } else if (res >= 1 && res <= API2500XAudioProcessor::kNumPresets) {
            currentUserPresetName.clear();
            selectedPresetIndex = res - 1;
            audioProcessor.setCurrentProgram (selectedPresetIndex);
            updatePresetButtonLabel();
        } else if (res >= 100 && (res - 100) < userNames.size()) {
            currentUserPresetName = userNames[res - 100];
            audioProcessor.loadUserPreset (currentUserPresetName);
            updatePresetButtonLabel();
        }
        repaint();
    });
}

void API2500XAudioProcessorEditor::promptSaveUserPreset() {
    auto* aw = new juce::AlertWindow ("Guardar Preset de Usuario",
                                      "Escribe un nombre para guardar este ajuste:",
                                      juce::MessageBoxIconType::NoIcon);
    aw->addTextEditor ("name", "Mi Preset", "Nombre:");
    aw->addButton ("Guardar", 1, juce::KeyPress (juce::KeyPress::returnKey));
    aw->addButton ("Cancelar", 0, juce::KeyPress (juce::KeyPress::escapeKey));
    aw->enterModalState (true, juce::ModalCallbackFunction::create ([this, aw] (int res) {
        if (res == 1) {
            auto name = aw->getTextEditorContents ("name").trim();
            if (audioProcessor.saveUserPreset (name)) {
                currentUserPresetName = name;
                updatePresetButtonLabel();
            }
        }
        delete aw;
    }));
}

void API2500XAudioProcessorEditor::applyTheme (int themeIdx) {
    if (themeIdx == lastThemeIdx) return;
    lastThemeIdx = themeIdx;
    currentPalette = getThemePalette (themeIdx);
    lilacLNF.setPalette (currentPalette);

    auto getCol = [this] (int role) {
        if (role == 1) return currentPalette.accentSecondary;
        if (role == 2) return currentPalette.accentWarm;
        if (role == 3) return currentPalette.accentPink;
        return currentPalette.accentPrimary;
    };

    inputSlider.setColour   (juce::Slider::rotarySliderOutlineColourId, getCol (0));
    threshSlider.setColour  (juce::Slider::rotarySliderOutlineColourId, getCol (1));
    ratioSlider.setColour   (juce::Slider::rotarySliderOutlineColourId, getCol (0));
    attackSlider.setColour  (juce::Slider::rotarySliderOutlineColourId, getCol (1));
    releaseSlider.setColour (juce::Slider::rotarySliderOutlineColourId, getCol (1));
    holdSlider.setColour    (juce::Slider::rotarySliderOutlineColourId, getCol (2));
    scHpfSlider.setColour   (juce::Slider::rotarySliderOutlineColourId, getCol (1));
    linkSlider.setColour    (juce::Slider::rotarySliderOutlineColourId, getCol (0));
    widthSlider.setColour   (juce::Slider::rotarySliderOutlineColourId, getCol (0));
    driveSlider.setColour   (juce::Slider::rotarySliderOutlineColourId, getCol (2));
    biasSlider.setColour    (juce::Slider::rotarySliderOutlineColourId, getCol (3));
    scTiltSlider.setColour  (juce::Slider::rotarySliderOutlineColourId, getCol (1));
    makeupSlider.setColour  (juce::Slider::rotarySliderOutlineColourId, getCol (3));
    mixSlider.setColour     (juce::Slider::rotarySliderOutlineColourId, getCol (0));

    styleToggleButton (activeBtn,     juce::Colour (0xff16a34a));
    styleToggleButton (lockBtn,       currentPalette.accentWarm);
    styleToggleButton (toneBtn,       currentPalette.accentWarm);
    styleToggleButton (softClipBtn,   juce::Colour (0xffea580c));
    styleToggleButton (deltaBtn,      currentPalette.accentPink);
    styleToggleButton (scListenBtn,   currentPalette.accentSecondary);
    styleToggleButton (extScBtn,      currentPalette.accentSecondary);
    styleToggleButton (autoTargetBtn, currentPalette.accentPrimary);
    styleToggleButton (autoGainBtn,   currentPalette.accentPrimary);
    styleToggleButton (gainMatchBtn,  juce::Colour (0xff0ea5e9));

    repaint();
}

void API2500XAudioProcessorEditor::setupKnob (FineTuneSlider& s, juce::Label& l, const juce::String& name,
                                               const juce::String& unitSuffix, int decimals,
                                               const juce::String& helpText, double defaultVal, int colorRole) {
    juce::ignoreUnused (colorRole);
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);
    s.setTextBoxIsEditable (true);
    if (unitSuffix.isNotEmpty()) {
        s.setTextValueSuffix (unitSuffix);
        s.setNumDecimalPlacesToDisplay (decimals);
    }
    s.setDoubleClickReturnValue (true, defaultVal);
    s.setScrollWheelEnabled (true);
    s.onDragEnd = [this, name] { audioProcessor.pushHistory (name); };
    s.onValueChange = [this, &s, name] {
        if (!s.isMouseButtonDown())
            audioProcessor.pushHistory (name);
    };
    bindHoverHelp (s, helpText);
    contentContainer.addAndMakeVisible (s);

    l.setText (name, juce::dontSendNotification);
    l.setJustificationType (juce::Justification::centred);
    l.setFont (juce::FontOptions (12.2f, juce::Font::bold));
    bindHoverHelp (l, helpText);
    contentContainer.addAndMakeVisible (l);
}

bool API2500XAudioProcessorEditor::keyPressed (const juce::KeyPress& key) {
    if (key == juce::KeyPress ('z', juce::ModifierKeys::commandModifier, 0)) {
        audioProcessor.undoHistory();
        repaint();
        return true;
    }
    if (key == juce::KeyPress ('y', juce::ModifierKeys::commandModifier, 0) ||
        key == juce::KeyPress ('z', juce::ModifierKeys::commandModifier | juce::ModifierKeys::shiftModifier, 0)) {
        audioProcessor.redoHistory();
        repaint();
        return true;
    }
    if (key == juce::KeyPress::spaceKey) {
        activeBtn.triggerClick();
        repaint();
        return true;
    }
    return false;
}

void API2500XAudioProcessorEditor::timerCallback() {
    int th = (int)*audioProcessor.apvts.getRawParameterValue ("theme");
    applyTheme (th);

    int curB = audioProcessor.getCurrentBank();
    for (int i = 0; i < 4; ++i) {
        bankBtns[i].setToggleState (i == curB, juce::dontSendNotification);
        bankBtns[i].setColour (juce::TextButton::buttonOnColourId, currentPalette.accentPrimary);
    }

    undoBtn.setEnabled (audioProcessor.canUndo());
    redoBtn.setEnabled (audioProcessor.canRedo());

    bool extOn = extScBtn.getToggleState();
    bool extConn = audioProcessor.extScConnected.load();
    extScBtn.setButtonText (extOn ? (extConn ? "EXT SC (OK)" : "EXT SC (SIN BUS)") : "EXT SC");

    float rawDrv = audioProcessor.driveActivity.load();
    smoothDriveLed = 0.65f * smoothDriveLed + 0.35f * rawDrv;
    if (toneBtn.getToggleState()) {
        juce::Colour dynTone = currentPalette.accentWarm.interpolatedWith (juce::Colour (0xffef4444), juce::jlimit (0.0f, 1.0f, smoothDriveLed));
        toneBtn.setColour (juce::TextButton::buttonOnColourId, dynTone);
    }

    float rawGr = std::abs (audioProcessor.currentGR_dB.load());
    if (rawGr > smoothVuGr)
        smoothVuGr = 0.65f * rawGr + 0.35f * smoothVuGr;
    else
        smoothVuGr = 0.86f * smoothVuGr + 0.14f * rawGr;

    if (smoothVuGr >= vuPeakHold) {
        vuPeakHold = smoothVuGr;
        vuPeakHoldFrames = 45;
    } else if (vuPeakHoldFrames > 0) {
        vuPeakHoldFrames--;
    } else {
        vuPeakHold = std::max (smoothVuGr, vuPeakHold - 0.25f);
    }

    float maxGr = audioProcessor.maxGR_dB.load();
    resetMaxGrBtn.setButtonText ("MAX GR: -" + juce::String (maxGr, 1) + " dB");
    repaint();
}

void API2500XAudioProcessorEditor::paint (juce::Graphics& g) {
    g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);

    float scaleX = (float)getWidth() / (float)kBaseW;
    float scaleY = (float)getHeight() / (float)kBaseH;
    g.addTransform (juce::AffineTransform::scale (scaleX, scaleY));

    g.fillAll (currentPalette.bgMain);

    // Cabecera superior
    g.setColour (currentPalette.bgHeader);
    g.fillRoundedRectangle (8.0f, 8.0f, (float)kBaseW - 16.0f, 52.0f, 8.0f);
    g.setColour (juce::Colours::white.withAlpha (0.08f));
    g.drawRoundedRectangle (8.0f, 8.0f, (float)kBaseW - 16.0f, 52.0f, 8.0f, 1.0f);

    g.setColour (currentPalette.accentPrimary);
    g.fillRoundedRectangle (14.0f, 15.0f, 40.0f, 38.0f, 7.0f);
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f, juce::Font::bold));
    g.drawText ("API", 14, 15, 40, 38, juce::Justification::centred);

    g.setFont (juce::FontOptions (17.0f, juce::Font::bold));
    g.drawText ("2500-X", 60, 13, 84, 21, juce::Justification::left);
    g.setColour (currentPalette.textDim);
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    int latSpls = audioProcessor.getLatencySamples();
    g.drawText ("LILAC PRO v3.5 | " + juce::String (latSpls) + " spls", 60, 34, 128, 16, juce::Justification::left);

    // Paneles principales
    const float panelTop = 68.0f;
    const float panelH   = 518.0f;
    g.setColour (currentPalette.bgPanel);
    g.fillRoundedRectangle (12.0f, panelTop, 360.0f, panelH, 9.0f);
    g.fillRoundedRectangle (384.0f, panelTop, 400.0f, panelH, 9.0f);
    g.fillRoundedRectangle (796.0f, panelTop, 432.0f, panelH, 9.0f);

    g.setColour (juce::Colours::white.withAlpha (0.07f));
    g.drawRoundedRectangle (12.0f, panelTop, 360.0f, panelH, 9.0f, 1.0f);
    g.drawRoundedRectangle (384.0f, panelTop, 400.0f, panelH, 9.0f, 1.0f);
    g.drawRoundedRectangle (796.0f, panelTop, 432.0f, panelH, 9.0f, 1.0f);

    g.setColour (currentPalette.textMain);
    g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
    g.drawText ("COMPRESSOR & SSL-STYLE RATIO", 12, 76, 360, 22, juce::Justification::centred);
    g.drawText ("SIDECHAIN, DUAL 2520 & ANALYZER", 384, 76, 400, 22, juce::Justification::centred);
    g.drawText ("TRANSFER CURVE, VU & OUTPUT", 796, 76, 432, 22, juce::Justification::centred);

    // LED indicador dinamico de saturacion 2520 (separado limpiamente a la derecha de "2520 DRIVE")
    float ledGlow = juce::jlimit (0.0f, 1.0f, smoothDriveLed);
    g.setColour (toneBtn.getToggleState() ? currentPalette.accentWarm.interpolatedWith (juce::Colour (0xffef4444), ledGlow)
                                          : juce::Colours::white.withAlpha (0.16f));
    g.fillEllipse (484.0f, 244.0f, 8.0f, 8.0f);
    if (toneBtn.getToggleState() && ledGlow > 0.08f) {
        g.setColour (currentPalette.accentWarm.withAlpha (0.45f * ledGlow));
        g.fillEllipse (481.0f, 241.0f, 14.0f, 14.0f);
    }

    // Caja Smart Track Analyzer
    g.setColour (currentPalette.bgSubPanel);
    g.fillRoundedRectangle (398.0f, 444.0f, 372.0f, 130.0f, 7.0f);
    g.setColour (currentPalette.accentSecondary);
    g.setFont (juce::FontOptions (12.5f, juce::Font::bold));
    g.drawText ("SMART TRACK ANALYZER v3.5 (5s - 15s)", 398, 450, 372, 20, juce::Justification::centred);

    g.setColour (currentPalette.bgPanel.brighter (0.18f));
    g.fillRoundedRectangle (410.0f, 510.0f, 348.0f, 10.0f, 5.0f);
    if (audioProcessor.isAnalyzerActive()) {
        g.setColour (juce::Colour (0xff41c37d));
        g.fillRoundedRectangle (410.0f, 510.0f, 348.0f * audioProcessor.getAnalyzerProgress(), 10.0f, 5.0f);
    }
    g.setColour (currentPalette.textMain);
    g.setFont (juce::FontOptions (14.5f, juce::Font::bold));
    g.drawFittedText (audioProcessor.getAnalyzerStatus(), 410, 524, 348, 44, juce::Justification::topLeft, 2);

    // Curva de transferencia
    juce::Rectangle<float> curveRect (810.0f, 106.0f, 174.0f, 176.0f);
    g.setColour (currentPalette.bgSubPanel);
    g.fillRoundedRectangle (curveRect, 6.0f);
    g.setColour (currentPalette.accentPrimary.withAlpha (0.48f));
    g.drawRoundedRectangle (curveRect, 6.0f, 1.2f);

    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    const float dbTicks[3] = { -40.0f, -20.0f, 0.0f };
    for (float tDb : dbTicks) {
        float norm = (tDb + 40.0f) / 40.0f;
        float gy = curveRect.getBottom() - norm * curveRect.getHeight();
        float gx = curveRect.getX() + norm * curveRect.getWidth();
        g.setColour (currentPalette.bgPanel.brighter (0.14f));
        g.drawHorizontalLine ((int)gy, curveRect.getX() + 1.0f, curveRect.getRight() - 1.0f);
        g.drawVerticalLine ((int)gx, curveRect.getY() + 1.0f, curveRect.getBottom() - 1.0f);
        g.setColour (currentPalette.textDim);
        g.drawText (juce::String ((int)tDb), (int)curveRect.getX() + 5, (int)gy - 13, 34, 14, juce::Justification::left);
    }

    float thresh = *audioProcessor.apvts.getRawParameterValue ("thresh");
    float thNorm = juce::jlimit (0.0f, 1.0f, (thresh + 40.0f) / 40.0f);
    float thX = curveRect.getX() + thNorm * curveRect.getWidth();
    g.setColour (currentPalette.accentWarm.withAlpha (0.55f));
    g.drawVerticalLine ((int)thX, curveRect.getY() + 1.0f, curveRect.getBottom() - 1.0f);

    g.setColour (currentPalette.textDim.withAlpha (0.35f));
    g.drawLine (curveRect.getX(), curveRect.getBottom(), curveRect.getRight(), curveRect.getY(), 1.1f);

    int rIdx = (int)*audioProcessor.apvts.getRawParameterValue ("ratio");
    int kIdx = (int)*audioProcessor.apvts.getRawParameterValue ("knee");
    float ratio = API2500XAudioProcessor::kRatioVals[juce::jlimit (0, 5, rIdx)];
    const char* ratioStrs[6] = { "1.5:1", "2:1", "3:1", "4:1", "6:1", "10:1" };
    const char* kneeStrs[3]  = { "Hard", "Med", "Soft" };

    // Subtitulo dinamico en la esquina superior izquierda de la curva
    g.setColour (currentPalette.textDim);
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText (juce::String (ratioStrs[juce::jlimit (0, 5, rIdx)]) + " | " + juce::String (kneeStrs[juce::jlimit (0, 2, kIdx)]),
                (int)curveRect.getX() + 6, (int)curveRect.getY() + 5, 92, 15, juce::Justification::left);

    juce::Path curvePath;
    juce::Path shadePath;
    shadePath.startNewSubPath (curveRect.getX(), curveRect.getBottom());

    for (int step = 0; step <= 174; ++step) {
        float inDB = -40.0f + ((float)step / 174.0f) * 40.0f;
        float gr = (inDB > thresh) ? (inDB - thresh) * (1.0f / ratio - 1.0f) : 0.0f;
        float outDB = inDB + gr;
        float px = curveRect.getX() + (float)step;
        float py = curveRect.getBottom() - ((outDB + 40.0f) / 40.0f) * curveRect.getHeight();
        py = juce::jlimit (curveRect.getY(), curveRect.getBottom(), py);
        if (step == 0) curvePath.startNewSubPath (px, py);
        else curvePath.lineTo (px, py);
        shadePath.lineTo (px, py);
    }
    shadePath.lineTo (curveRect.getRight(), curveRect.getY());
    shadePath.closeSubPath();

    g.setColour (currentPalette.accentPrimary.withAlpha (0.18f));
    g.fillPath (shadePath);

    g.setColour (currentPalette.accentPrimary);
    g.strokePath (curvePath, juce::PathStrokeType (2.4f));

    float envDB = juce::jlimit (-40.0f, 0.0f, audioProcessor.currentEnv_dB.load());
    float grDB  = audioProcessor.currentGR_dB.load();
    float outLiveDB = juce::jlimit (-40.0f, 0.0f, envDB + grDB);
    float dotX = curveRect.getX() + ((envDB + 40.0f) / 40.0f) * curveRect.getWidth();
    float dotY = curveRect.getBottom() - ((outLiveDB + 40.0f) / 40.0f) * curveRect.getHeight();
    g.setColour (juce::Colour (0xff5fe19b));
    g.fillEllipse (dotX - 4.5f, dotY - 4.5f, 9.0f, 9.0f);

    float absGr = std::abs (grDB);
    g.setColour (juce::Colour (0xff5fe19b));
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText ("GR: -" + juce::String (absGr, 1) + " dB", (int)curveRect.getRight() - 84, (int)curveRect.getY() + 5, 80, 15, juce::Justification::right);

    // Vumetro analogico
    juce::Rectangle<float> vuRect (992.0f, 106.0f, 170.0f, 140.0f);
    g.setColour (currentPalette.vuFace);
    g.fillRoundedRectangle (vuRect, 6.0f);
    g.setColour (juce::Colour (0xff5c4932));
    g.drawRoundedRectangle (vuRect, 6.0f, 1.6f);

    bool isCompressing = absGr > 0.15f;
    juce::Colour ledCol = !isCompressing ? juce::Colour (0xff6b5e4c)
                        : (absGr > 8.0f ? juce::Colour (0xffdc2626) : juce::Colour (0xff16a34a));
    g.setColour (ledCol);
    g.fillEllipse (vuRect.getX() + 9.0f, vuRect.getY() + 8.0f, 10.0f, 10.0f);
    g.setColour (juce::Colour (0xff2d2319));
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText (isCompressing ? "COMP" : "IDLE", (int)vuRect.getX() + 23, (int)vuRect.getY() + 6, 46, 15, juce::Justification::left);

    float pivX = vuRect.getCentreX();
    float pivY = vuRect.getBottom() - 19.0f;
    const int vuScaleDb[6] = { 0, 2, 5, 10, 15, 20 };
    g.setFont (juce::FontOptions (11.5f, juce::Font::bold));

    for (int d : vuScaleDb) {
        float frac = juce::jlimit (0.0f, 1.0f, (float)d / 20.0f);
        float ang = (-0.73f + frac * 0.46f) * juce::MathConstants<float>::pi;
        float x1 = pivX + std::cos (ang) * 64.0f;
        float y1 = pivY + std::sin (ang) * 64.0f;
        float x2 = pivX + std::cos (ang) * 73.0f;
        float y2 = pivY + std::sin (ang) * 73.0f;

        g.setColour (d >= 10 ? juce::Colour (0xffb92323) : juce::Colour (0xff2d2319));
        g.drawLine (x1, y1, x2, y2, 1.9f);

        float tx = pivX + std::cos (ang) * 87.0f;
        float ty = pivY + std::sin (ang) * 87.0f;
        g.drawText (d == 0 ? "0" : ("-" + juce::String (d)), (int)tx - 15, (int)ty - 8, 30, 16, juce::Justification::centred);
    }

    if (vuPeakHold > 0.2f) {
        float pkAngle = (-0.73f + juce::jlimit (0.0f, 1.0f, vuPeakHold / 20.0f) * 0.46f) * juce::MathConstants<float>::pi;
        g.setColour (juce::Colour (0xffd97706).withAlpha (0.82f));
        g.drawLine (pivX, pivY, pivX + std::cos (pkAngle) * 76.0f, pivY + std::sin (pkAngle) * 76.0f, 1.7f);
    }

    float vuAngle = (-0.73f + juce::jlimit (0.0f, 1.0f, smoothVuGr / 20.0f) * 0.46f) * juce::MathConstants<float>::pi;
    g.setColour (juce::Colour (0xffb92323));
    g.drawLine (pivX, pivY, pivX + std::cos (vuAngle) * 79.0f, pivY + std::sin (vuAngle) * 79.0f, 2.6f);
    g.fillEllipse (pivX - 4.2f, pivY - 4.2f, 8.4f, 8.4f);

    g.setColour (juce::Colour (0xff2d2319));
    g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    g.drawText ("GR: -" + juce::String (smoothVuGr, 1) + " dB", (int)vuRect.getX(), (int)vuRect.getBottom() - 18, (int)vuRect.getWidth(), 16, juce::Justification::centred);

    // Medidores verticales IN / GR / OUT con texto completo
    float inDb  = juce::jlimit (-60.0f, 0.0f, audioProcessor.inLevel_dB.load());
    float outDb = juce::jlimit (-60.0f, 0.0f, audioProcessor.outLevel_dB.load());
    float inPk  = juce::jlimit (-60.0f, 0.0f, audioProcessor.inPeak_dB.load());
    float outPk = juce::jlimit (-60.0f, 0.0f, audioProcessor.outPeak_dB.load());

    auto drawVertMeter = [&] (float mx, float my, float mw, float mh, float normVal, float normPeak, juce::Colour fillCol, const juce::String& tag) {
        g.setColour (currentPalette.bgSubPanel);
        g.fillRoundedRectangle (mx, my, mw, mh, 2.5f);
        float fillH = juce::jlimit (0.0f, 1.0f, normVal) * mh;
        g.setColour (fillCol);
        g.fillRect (mx + 1.0f, my + mh - fillH, mw - 2.0f, fillH);
        if (normPeak > 0.02f) {
            float pkY = my + mh - juce::jlimit (0.0f, 1.0f, normPeak) * mh;
            g.setColour (juce::Colours::white);
            g.fillRect (mx + 1.0f, pkY, mw - 2.0f, 1.8f);
        }
        g.setColour (currentPalette.textDim);
        g.setFont (juce::FontOptions (9.0f, juce::Font::bold));
        g.drawText (tag, (int)mx - 6, (int)(my + mh + 3.0f), (int)mw + 12, 13, juce::Justification::centred);
    };

    float inNorm  = (inDb + 60.0f) / 60.0f;
    float outNorm = (outDb + 60.0f) / 60.0f;
    float grBarNorm = juce::jlimit (0.0f, 1.0f, smoothVuGr / 20.0f);

    drawVertMeter (1168.0f, 106.0f, 11.0f, 160.0f, inNorm,    (inPk + 60.0f) / 60.0f,  currentPalette.accentSecondary, "IN");
    drawVertMeter (1186.0f, 106.0f, 12.0f, 160.0f, grBarNorm, vuPeakHold / 20.0f,       currentPalette.accentWarm,      "GR");
    drawVertMeter (1205.0f, 106.0f, 11.0f, 160.0f, outNorm,   (outPk + 60.0f) / 60.0f, currentPalette.accentPrimary,   "OUT");

    const int grMarks[4] = { 3, 6, 10, 15 };
    g.setColour (juce::Colours::white.withAlpha (0.45f));
    for (int gm : grMarks) {
        float myPos = 106.0f + 160.0f - ((float)gm / 20.0f) * 160.0f;
        g.drawHorizontalLine ((int)myPos, 1186.0f, 1198.0f);
    }

    // Correlacion de fase bien encajada entre filas superiores e inferiores
    float corr = audioProcessor.phaseCorrelation.load();
    juce::Rectangle<float> phaseRect (678.0f, 214.0f, 92.0f, 9.0f);
    g.setColour (currentPalette.bgSubPanel);
    g.fillRoundedRectangle (phaseRect, 3.0f);
    float midX = phaseRect.getCentreX();
    float barW = std::abs (corr) * (phaseRect.getWidth() * 0.48f);
    g.setColour (corr >= 0.0f ? juce::Colour (0xff41c37d) : juce::Colour (0xffef4444));
    if (corr >= 0.0f) g.fillRect (midX, phaseRect.getY() + 1.0f, barW, phaseRect.getHeight() - 2.0f);
    else              g.fillRect (midX - barW, phaseRect.getY() + 1.0f, barW, phaseRect.getHeight() - 2.0f);
    g.setColour (currentPalette.textDim);
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
    g.drawText ("PHASE: " + juce::String (corr, 2), (int)phaseRect.getX(), (int)phaseRect.getBottom() + 1, (int)phaseRect.getWidth(), 12, juce::Justification::centred);

    // Lectura digital IN / GR / OUT
    g.setColour (currentPalette.bgSubPanel);
    g.fillRoundedRectangle (810.0f, 540.0f, 404.0f, 34.0f, 6.0f);
    g.setColour (currentPalette.textMain);
    g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
    g.drawText ("IN: " + juce::String (inDb, 1) + " dB   |   GR: -" + juce::String (smoothVuGr, 1) + " dB   |   OUT: " + juce::String (outDb, 1) + " dB",
                814, 546, 396, 22, juce::Justification::centred);

    // Barra inferior INFO ampliada con texto grande y altamente legible (hasta 2 lineas)
    g.setColour (currentPalette.bgHeader);
    g.fillRoundedRectangle (8.0f, (float)kBaseH - 60.0f, (float)kBaseW - 16.0f, 52.0f, 8.0f);
    g.setColour (currentPalette.accentPrimary);
    g.fillRoundedRectangle (14.0f, (float)kBaseH - 48.0f, 56.0f, 28.0f, 6.0f);
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (13.5f, juce::Font::bold));
    g.drawText ("INFO", 14, kBaseH - 48, 56, 28, juce::Justification::centred);

    juce::String bottomText = hoverInfoText.isNotEmpty() ? hoverInfoText : audioProcessor.getInfoText();
    g.setColour (hoverInfoText.isNotEmpty() ? juce::Colours::white : currentPalette.textMain);
    g.setFont (juce::FontOptions (16.5f, hoverInfoText.isNotEmpty() ? juce::Font::bold : juce::Font::plain));
    g.drawFittedText (bottomText, 80, kBaseH - 56, kBaseW - 102, 44, juce::Justification::centredLeft, 2);
}

void API2500XAudioProcessorEditor::resized() {
    if (!isAdjustingAspect && getWidth() > 0 && getHeight() > 0) {
        double targetRatio = (double)kBaseW / (double)kBaseH;
        double currentRatio = (double)getWidth() / (double)getHeight();
        if (std::abs (currentRatio - targetRatio) > 0.015) {
            isAdjustingAspect = true;
            int correctedH = juce::jlimit ((int)(kBaseH * 0.80), (int)(kBaseH * 1.65),
                                           (int)std::round ((double)getWidth() / targetRatio));
            setSize (getWidth(), correctedH);
            isAdjustingAspect = false;
            return;
        }
    }

    float scaleX = (float)getWidth() / (float)kBaseW;
    float scaleY = (float)getHeight() / (float)kBaseH;
    contentContainer.setTransform (juce::AffineTransform::scale (scaleX, scaleY));
    contentContainer.setBounds (0, 0, kBaseW, kBaseH);

    if (resizerCorner != nullptr)
        resizerCorner->setBounds (getWidth() - 18, getHeight() - 18, 18, 18);

    // Cabecera superior con Oversampling + Phase integrados limpiamente
    oversBox.setBounds      (192, 19, 78, 30);
    phaseBox.setBounds      (273, 19, 76, 30);

    for (int i = 0; i < 4; ++i)
        bankBtns[i].setBounds (355 + i * 24, 19, 22, 30);

    quickAbBtn.setBounds    (453, 19, 36, 30);
    copyBankBtn.setBounds   (492, 19, 44, 30);
    initBtn.setBounds       (539, 19, 40, 30);
    undoBtn.setBounds       (584, 19, 44, 30);
    redoBtn.setBounds       (631, 19, 44, 30);
    historyBtn.setBounds    (678, 19, 42, 30);
    lockBtn.setBounds       (723, 19, 44, 30);

    prevPresetBtn.setBounds (772, 19, 22, 30);
    presetMenuBtn.setBounds (796, 19, 152, 30);
    nextPresetBtn.setBounds (950, 19, 22, 30);
    savePresetBtn.setBounds (976, 19, 42, 30);
    delPresetBtn.setBounds  (1021, 19, 36, 30);

    themeBox.setBounds      (1062, 19, 88, 30);
    activeBtn.setBounds     (1154, 19, 74, 30);

    // Panel Izquierdo
    inputLbl.setBounds   (26,  106, 86, 18); inputSlider.setBounds   (26,  124, 86, 92);
    threshLbl.setBounds  (150, 106, 86, 18); threshSlider.setBounds  (150, 124, 86, 92);
    ratioLbl.setBounds   (274, 106, 86, 18); ratioSlider.setBounds   (274, 124, 86, 92);

    attackLbl.setBounds  (26,  234, 86, 18); attackSlider.setBounds  (26,  252, 86, 92);
    releaseLbl.setBounds (150, 234, 86, 18); releaseSlider.setBounds (150, 252, 86, 92);
    holdLbl.setBounds    (274, 234, 86, 18); holdSlider.setBounds    (274, 252, 86, 92);

    kneeBox.setBounds    (26,  366, 108, 29);
    typeBox.setBounds    (139, 366, 108, 29);
    modeBox.setBounds    (252, 366, 108, 29);

    deltaBtn.setBounds      (26,  408, 108, 31);
    softClipBtn.setBounds   (139, 408, 108, 31);
    autoTargetBtn.setBounds (252, 408, 108, 31);

    // Panel Central: espaciado amplio y 2 filas anchas de desplegables + 1 fila de botones LED
    scHpfLbl.setBounds   (402, 102, 86, 18); scHpfSlider.setBounds   (402, 120, 86, 90);
    linkLbl.setBounds    (542, 102, 86, 18); linkSlider.setBounds    (542, 120, 86, 90);
    widthLbl.setBounds   (682, 102, 86, 18); widthSlider.setBounds   (682, 120, 86, 90);

    driveLbl.setBounds   (402, 239, 86, 18); driveSlider.setBounds   (402, 257, 86, 90);
    biasLbl.setBounds    (542, 239, 86, 18); biasSlider.setBounds    (542, 257, 86, 90);
    scTiltLbl.setBounds  (682, 239, 86, 18); scTiltSlider.setBounds  (682, 257, 86, 90);

    coreBox.setBounds     (398, 355, 182, 25);
    thrustBox.setBounds   (588, 355, 182, 25);

    headroomBox.setBounds (398, 384, 182, 25);
    trafoBox.setBounds    (588, 384, 182, 25);

    extScBtn.setBounds    (398, 413, 120, 26);
    scListenBtn.setBounds (524, 413, 120, 26);
    toneBtn.setBounds     (650, 413, 120, 26);

    anTimeBox.setBounds  (410, 473, 88, 29);
    anGoalBox.setBounds  (505, 473, 122, 29);
    analyzeBtn.setBounds (634, 473, 124, 29);

    // Panel Derecho: knobs MAKEUP y MIX ligeramente mas grandes y centrados
    resetMaxGrBtn.setBounds (992, 252, 170, 29);

    makeupLbl.setBounds (854, 316, 112, 19); makeupSlider.setBounds (854, 336, 112, 116);
    mixLbl.setBounds    (1056, 316, 112, 19); mixSlider.setBounds   (1056, 336, 112, 116);

    autoGainBtn.setBounds  (810, 492, 194, 32);
    gainMatchBtn.setBounds (1016, 492, 194, 32);
}
