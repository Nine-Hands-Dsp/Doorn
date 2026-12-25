#pragma once
#include <cstring>

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <atomic>
#include "DoornDSP.h"
#include "NineHandsPresets.h"
#include "NineHandsSize.h"

//==============================================================================
// DOORN (NINE HANDS | DSP) - distorsion a grand gain, trois caracteres au choix, boost et egaliseur debrayable.
// Moteur audio : DoornDSP.h.
//==============================================================================

struct DoornPreset
{
    const char* name;
    float gain, boost, level, treble, mids, bass;   // 0..10 comme sur la pedale
    int   eq;                                       // 1 = EQ on, 0 = EQ retire du circuit
    int   mode;                                     // 0 = SDT-2, 1 = Laerm, 2 = SDT-1
    int   boostOn;
};

class DoornAudioProcessor : public juce::AudioProcessor,
                            private juce::AsyncUpdater,
                            private juce::Timer
{
public:
    DoornAudioProcessor();
    ~DoornAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Doorn"; }
    bool acceptsMidi() const override  { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    // presets d'usine (menu du DAW, menu de la fenetre, Program Change 1 a 10)
    static int getNumFactoryPresets();
    static const DoornPreset& getFactoryPreset (int index);
    int getNumPrograms() override { return getNumFactoryPresets(); }
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override { applyFactoryPreset (index); }
    const juce::String getProgramName (int index) override { return getFactoryPreset (index).name; }
    void changeProgramName (int, const juce::String&) override {}
    void applyFactoryPreset (int index);

    // presets utilisateur 1 a 9
    void writePreset (juce::XmlElement&) const;        // presets du dossier choisi (NineHandsPresets.h)
    void readPreset (const juce::XmlElement&);

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    void setParamValue (const juce::String& id, float plain);
    // anti-gel : pointeurs des parametres mis en cache au demarrage (aucune recherche par chaine dans processBlock)
    float raw (const char* id) const
    {
        for (int i = 0; i < numRaw; ++i)
            if (rawPtr[i] != nullptr && std::strcmp (id, rawIds[i]) == 0) return rawPtr[i]->load (std::memory_order_relaxed);
        return apvts.getRawParameterValue (id)->load();
    }
    static constexpr int numRaw = 13;
    static constexpr const char* rawIds[numRaw] = { "gain", "boost", "level", "treble", "mids", "bass",
                                                     "eq", "mode", "boostOn", "active", "holdMomentary", "midiFsMode", "gate" };
    std::atomic<float>* rawPtr[numRaw] {};

    static juce::StringArray modeNames() { return { "SDT-2", "Laerm", "SDT-1" }; }
    static juce::StringArray gateNames() { return { "Off", "Light", "Medium", "Strong" }; }

    // ---- informations pour la fenetre ----
    std::atomic<int>   currentPreset { 0 };      // 0.. usine, puis userIndex / editedIndex de NineHandsPresets.h
    NineHandsSize::OwnSize ownSize;          // taille choisie pour cette fenêtre, enregistrée avec le projet
    std::atomic<int>   presetCounter { 0 };      // incremente a chaque chargement de preset
    NineHandsPresets::Library presets { JucePlugin_Name, [this] (juce::XmlElement& x) { writePreset (x); }, [this] (const juce::XmlElement& x) { readPreset (x); },
                                        [this] { currentPreset = NineHandsPresets::userIndex; ++presetCounter; }, [] (NineHandsPresets::Library& l) { l.importSlots (l.appData().getChildFile ("Doorn").getChildFile ("UserPresets.xml")); } };
    std::atomic<int>   lastMidiCC { -1 }, lastMidiValue { 0 }, lastMidiProgram { -1 }, midiCounter { 0 };
    std::atomic<float> outLevel { 0.0f };        // niveau de sortie (animation de la LED)
    std::atomic<float> boostShown { 0.0f };      // boost reellement engage (lisse)

    enum MidiMap                                 // anciens CC d'usine (< v2.13.1), plus assignes par defaut
    {
        ccGain = 20, ccBoost = 21, ccLevel = 22, ccTreble = 23, ccMids = 24, ccBass = 25,
        ccEq = 26,            // >= 64 : EQ on
        ccMode = 27,          // 0-42 SDT-2, 43-84 Laerm, 85-127 SDT-1
        ccBoostFs = 28,       // footswitch BOOST
        ccBypassFs = 29       // footswitch BYPASS (effet on / off)
    };
    static constexpr int numKnobs = 6;
    static const char* knobId (int i);

    // v2.12 MIDI Learn : toutes les commandes de la facade (meme ordre que la file anti-gel queuedId)
    // v2.13.1 : aucun CC assigne par defaut (MIDI Learn uniquement) ; legacyCC = ancienne table d'usine (CC 20 a 29),
    // servant seulement a reconnaitre un ancien projet jamais modifie (table videe au chargement)
    enum LearnType { learnContinuous, learnToggle, learnSelector, learnFootswitch };
    struct LearnDef { const char* id; const char* name; int legacyCC; int type; int positions; };
    static constexpr int numLearn = 10;
    static const LearnDef& learnDef (int i);
    std::atomic<int> ccMap[numLearn];            // numero de CC de chaque commande, -1 = non assigne
    std::atomic<int> learnTarget { -1 };         // commande en attente d'un CC (-1 = pas de learn)
    std::atomic<int> lastLearned { -1 };         // derniere commande apprise (lue et remise a -1 par la fenetre)
    void clearMidiMap();                         // efface toutes les assignations (aucun CC par defaut)

private:
    void handleMidi (juce::MidiBuffer& midi, int numSamples);
    void setParamFromAudio (const char* id, float plain);   // thread audio : met en file, applique sur le thread de messages
    void timerCallback() override;                           // anti-gel : vide la file (aucun appel a l'hote depuis l'audio)
    static constexpr int numQueued = 10;
    static const char* queuedId (int i);
    std::atomic<float> pendingValue[numQueued];
    std::atomic<bool>  pendingSet[numQueued];
    void handleAsyncUpdate() override;
    float mapCC (int knob, float raw01);

    doorn::Engine engine;
    double sr = 48000.0;

    // pedale d'expression : rampe lineaire vers chaque nouvelle valeur sur l'intervalle mesure entre deux CC
    struct ExprRamp
    {
        bool  active = false;
        float value = 0.0f, target = 0.0f, step = 0.0f;
        int   left = 0;
        juce::int64 lastTime = 0;
        int   msb = -1;
        float lo = 1.0f, hi = 0.0f;          // course reellement envoyee par la pedale (apprise automatiquement)
    } ramps[numKnobs];
    juce::int64 sampleClock = 0;

    // footswitches MIDI : etat precedent (mode momentane = bascule a chaque appui)
    int prevFsCC[numLearn] {};

    // changements demandes par le thread audio, appliques sur le thread de messages
    std::atomic<int> pendingPreset { -1 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DoornAudioProcessor)
};
