#pragma once
#include "PluginProcessor.h"

struct ThemePalette {
    juce::Colour bgMain;
    juce::Colour bgHeader;
    juce::Colour bgPanel;
    juce::Colour bgSubPanel;
    juce::Colour accentPrimary;
    juce::Colour accentSecondary;
    juce::Colour accentWarm;
    juce::Colour accentPink;
    juce::Colour vuFace;
    juce::Colour textMain;
    juce::Colour textDim;
};

class LilacLookAndFeel : public juce::LookAndFeel_V4 {
public:
    void setPalette (const ThemePalette& p) { palette = p; }
    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour& backgroundColour,
                               bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool shouldDrawButtonAsHighlighted,
                         bool shouldDrawButtonAsDown) override;
    void drawComboBox (juce::Graphics&, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH, juce::ComboBox&) override;
    void drawLabel (juce::Graphics&, juce::Label&) override;
private:
    ThemePalette palette;
};

class FineTuneSlider : public juce::Slider {
public:
    void mouseDown (const juce::MouseEvent& e) override {
        updateSensitivity (e.mods);
        juce::Slider::mouseDown (e);
    }
    void mouseDrag (const juce::MouseEvent& e) override {
        updateSensitivity (e.mods);
        juce::Slider::mouseDrag (e);
    }
    void mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override {
        auto w = wheel;
        if (e.mods.isShiftDown() || e.mods.isCommandDown() || e.mods.isCtrlDown()) {
            w.deltaX *= 0.22f;
            w.deltaY *= 0.22f;
        }
        juce::Slider::mouseWheelMove (e, w);
    }
private:
    void updateSensitivity (const juce::ModifierKeys& mods) {
        setMouseDragSensitivity ((mods.isShiftDown() || mods.isCommandDown() || mods.isCtrlDown()) ? 780 : 210);
    }
};

class API2500XAudioProcessorEditor : public juce::AudioProcessorEditor,
                                      private juce::Timer {
public:
    explicit API2500XAudioProcessorEditor (API2500XAudioProcessor&);
    ~API2500XAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    bool keyPressed (const juce::KeyPress& key) override;

private:
    void timerCallback() override;
    void applyTheme (int themeIdx);
    void showCategorizedPresetMenu();
    void stepPreset (int delta);
    void updatePresetButtonLabel();
    void promptSaveUserPreset();
    void setupKnob (FineTuneSlider& s, juce::Label& l, const juce::String& name,
                    const juce::String& unitSuffix, int decimals,
                    const juce::String& helpText, double defaultVal, int colorRole);
    void styleToggleButton (juce::TextButton& b, juce::Colour activeGlowCol);
    void bindHoverHelp (juce::Component& comp, const juce::String& helpText);

    static constexpr int kBaseW = 1240;
    static constexpr int kBaseH = 656;

    API2500XAudioProcessor& audioProcessor;
    LilacLookAndFeel lilacLNF;
    ThemePalette currentPalette;
    int lastThemeIdx = -1;
    bool isAdjustingAspect = false;
    int selectedPresetIndex = 0;
    juce::String currentUserPresetName;

    float smoothVuGr = 0.0f;
    float vuPeakHold = 0.0f;
    int vuPeakHoldFrames = 0;
    float smoothDriveLed = 0.0f;

    juce::Component contentContainer;
    std::unique_ptr<juce::ComponentBoundsConstrainer> resizeConstrainer;
    std::unique_ptr<juce::ResizableCornerComponent> resizerCorner;

    juce::String hoverInfoText;

    // Header controls (including Oversampling & Phase moved here)
    juce::ComboBox oversBox, phaseBox;
    juce::TextButton bankBtns[4];
    juce::TextButton quickAbBtn { "A/B" };
    juce::TextButton copyBankBtn { "COPY" };
    juce::TextButton initBtn { "INIT" };
    juce::TextButton undoBtn { "UNDO" };
    juce::TextButton redoBtn { "REDO" };
    juce::TextButton historyBtn { "HIST" };
    juce::TextButton lockBtn { "LOCK" };
    juce::TextButton prevPresetBtn { "<" };
    juce::TextButton presetMenuBtn { "Init (Neutro)" };
    juce::TextButton nextPresetBtn { ">" };
    juce::TextButton savePresetBtn { "SAVE" };
    juce::TextButton delPresetBtn { "DEL" };
    juce::ComboBox themeBox;
    juce::TextButton activeBtn { "ACTIVE" };

    // Knobs
    FineTuneSlider inputSlider, threshSlider, ratioSlider, attackSlider, releaseSlider, holdSlider;
    FineTuneSlider scHpfSlider, linkSlider, widthSlider, driveSlider, biasSlider, scTiltSlider;
    FineTuneSlider makeupSlider, mixSlider;

    juce::Label inputLbl, threshLbl, ratioLbl, attackLbl, releaseLbl, holdLbl;
    juce::Label scHpfLbl, linkLbl, widthLbl, driveLbl, biasLbl, scTiltLbl;
    juce::Label makeupLbl, mixLbl;

    // Selectors & Toggles
    juce::ComboBox kneeBox, typeBox, modeBox, coreBox, thrustBox, headroomBox, trafoBox;
    juce::TextButton deltaBtn { "DELTA" }, softClipBtn { "SOFT CLIP" }, autoTargetBtn { "AUTO-TARGET" };
    juce::TextButton scListenBtn { "SC LISTEN" }, toneBtn { "TONE 2520" }, extScBtn { "EXT SC" };
    juce::TextButton autoGainBtn { "AUTO GAIN" }, gainMatchBtn { "GAIN MATCH" }, resetMaxGrBtn { "MAX GR: 0.0 dB" };

    // Analyzer
    juce::ComboBox anTimeBox, anGoalBox;
    juce::TextButton analyzeBtn { "ANALYZE" };

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using BtnAtt    = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAtt> inputAtt, threshAtt, ratioAtt, attackAtt, releaseAtt, holdAtt;
    std::unique_ptr<SliderAtt> scHpfAtt, linkAtt, widthAtt, driveAtt, biasAtt, scTiltAtt;
    std::unique_ptr<SliderAtt> makeupAtt, mixAtt;

    std::unique_ptr<ComboAtt> kneeAtt, typeAtt, modeAtt, coreAtt, oversAtt, phaseAtt, thrustAtt, headroomAtt, trafoAtt;
    std::unique_ptr<ComboAtt> anTimeAtt, anGoalAtt, themeAtt;
    std::unique_ptr<BtnAtt> deltaAtt, softClipAtt, autoTargetAtt, scListenAtt, toneAtt, extScAtt, autoGainAtt, gainMatchAtt, activeAtt, lockAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (API2500XAudioProcessorEditor)
};
