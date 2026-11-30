//
//  GrModularSynth.h
//  GrLib
//
//  Created by Roald Christesen on 25.04.15.
//

#ifndef __GrModularSynth_h__
#define __GrModularSynth_h__


#include "GrAudioInstrument.h"
#include "GrRefList.h"
#include "GrString.h"
#include "GrFile.h"
#include "Gr.h"


class GrWave;
class GrSignal;
class GrSynthModule;
class GrSynthConnector;
class GrSynthWire;
class GrSynthMixer;
class GrSynthMainMixer;
class GrModularSynthEditor;
class GrFile;
class GrConfigFile;



class GrModularSynth : public GrAudioInstrument {

    friend class GrModularSynthView;
    
public:

	enum class ModuleType : i32_t {
		
		Unknown = -1,

		OSC = 0,
		Grain,
		Noise,
		Wavetable,
		Sampler,
		Ensemble,
		
		Amp,
		Filter,
		FormantFilter,
		FFTFilter,
		ADSR,
		Env,
		
		LFO,
		TrackingCurve,
		Modulation,
		Convolver,
		Random,

		MainMixer,
		Mixer,
		Blender,
		Combine,

        Text
	};
	
	enum {
        FILTER_COLOR_INDEX = 0,
        ENV_COLOR_INDEX = 1,
        OSC_COLOR_INDEX = 2,
        AMP_COLOR_INDEX = 3,
        EFFECT_COLOR_INDEX = 4,
        MIXER_COLOR_INDEX = 5,
        MOD_COLOR_INDEX = 6,
        
		STD_MODULE_COUNT = 21
	};


private:

	GrString mName;
    GrString mFilePath = "";
	
    std::vector<GrSynthModule *> mModules;
    std::vector<GrSynthWire *> mWires;
    
    i32_t mMainMixerCount = 0;
    i32_t mOscillatorCount = 0;
    i32_t mEnvelopeCount = 0;

	bool mCanRender = false;		// true, if rendering can be done and can produce sound
	
	static GrModularSynthEditor *gEditor;
    
    const static i32_t mVersion;
    static GrRGB gColors[7];
    static GrKeyValue gColorsConfigData[];

public:
	GrModularSynth(i32_t sampleRate) noexcept;
	virtual ~GrModularSynth() noexcept;

	virtual const char *className() const noexcept override { return "GrModularSynth"; }

	
	// Must override these

	virtual gr_err_t updateBeforeRender(const GrMusicRenderNote *renderNote) noexcept override;
	virtual bool canRender() noexcept override;
	virtual gr_err_t render(const GrMusicRenderNote *renderNote, i32_t &outSampleCount) noexcept override;

	virtual size_t memorySize() const noexcept override;
	virtual void startRenderStatistics() noexcept override;
	
	
	//
	
	static ModuleType moduleTypeByName(const char *name) noexcept;
    static const char *moduleNameByType(ModuleType type) noexcept;

	
	//
	
	GrString name() const noexcept { return mName; }

	void setName(const GrString &name) noexcept { mName = name; }

		
    bool hasFilePath() const noexcept { return mFilePath.isNotEmpty(); }
	GrString filePath() noexcept { return mFilePath; }
		
	void setFilePath(const GrString &filePath) noexcept {
		mFilePath.set(filePath);
	}


	GrSynthModule *addModule(ModuleType type) noexcept;
    GrSynthModule *addModule(const char *name) noexcept;
    GrSynthModule *addModule(const GrString &name) noexcept;
	bool addModule(GrSynthModule *synthModule) noexcept;
	bool removeModule(GrSynthModule *synthModule) noexcept;
	i32_t removeSelectedModules() noexcept;
	i32_t removeAllModules() noexcept;
		
	GrSynthModule *findModuleByUid(i32_t uid) const noexcept;
	
	i32_t moduleCount() const noexcept { return (i32_t)mModules.size(); }
	i32_t selectedModuleCount() const noexcept;
	i32_t highlightedModuleCount() const noexcept;
	i32_t wireCount() const noexcept { return (i32_t)mWires.size(); }

	i32_t mainMixerCount() const noexcept { return mMainMixerCount; }
    i32_t oscillatorCount() const noexcept { return mOscillatorCount; }
	i32_t envelopeCount() const noexcept { return mEnvelopeCount; }

		
	GrSynthModule *moduleAtIndex(i32_t index) const noexcept;
    GrSynthModule *moduleByName(const GrString &name) const noexcept;
	GrSynthWire *wireAtIndex(i32_t index) const noexcept;
    GrSynthWire *wireAtModuleInputConnector(GrSynthModule *synthModule, i32_t inputConnectorIndex) const noexcept;

    GrSynthWire *_addWire(GrSynthWire *wire = nullptr) noexcept;
    GrSynthWire *addWire() noexcept;
	GrSynthWire *addWire(const GrSynthWire *wireDescription) noexcept;
	GrSynthWire *addWire(GrSynthModule *source, GrSynthModule *destination, i32_t outputID, i32_t inputID) noexcept;
    GrSynthWire *addWire(const char *sourceName, const char *destinationName, const char *outputName, const char *inputName) noexcept;
	bool wireExists(const GrSynthWire *wireDescription) const noexcept;
	void removeAllWires() noexcept;
	void removeWire(GrSynthModule *destination, i32_t destinationConnectorIndex) noexcept;
	void removeWire(GrSynthWire *wire) noexcept;
	i32_t removeWires(GrSynthModule *synthModule) noexcept;
	void updateNetwork() const noexcept;

	void clear() noexcept;

	bool checkShortCircuitFault(GrSynthModule *sourceModule, GrSynthModule *destinationModule) noexcept;

	void resetAllModules() const noexcept;
		
	void rememberAllModulePos() const noexcept;
	void deselectAllModules() const noexcept;
	void dehighlightAllModules() const noexcept;
	void selectHighlightedModules() const noexcept;
	void dragSelectedModules(const GrVec2d &delta) const noexcept;
	void highlightModulesInRect(const GrRectd &rect) const noexcept;
		
	bool isPartOfSynth(void *ptr) noexcept;
		
		
	virtual gr_err_t saveDataFile(const GrString &filePath, bool canOverwrite = false) noexcept override;
    void saveData(GrFile *file);
    
    virtual gr_err_t fileReaderAction(GrFileReader *reader) override;
    virtual gr_err_t fileReaderNewObject(GrFileReader *reader) noexcept override;
    virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept override;


	gr_err_t readDataFile(const GrString &filePath) noexcept;

	void loadFromFile() noexcept;
	void saveToFile() noexcept;
	void saveToFileAs() noexcept;

		
	GrModularSynthEditor *editorView() noexcept;
    
    
    static void setConfigParam(const GrConfigFile *file) noexcept;

    static void setColorAtIndex(i32_t index, const GrRGB &color) noexcept;
    static GrRGB colorAtIndex(i32_t index) noexcept;
    
		
	static bool _removeSelectedModulCondition(GrSynthModule *synthModul) noexcept;
    static bool _removeWireMarkedToRemoveCondition(GrSynthWire *wire) noexcept;
};



struct GrModularSynth_ModuleTypeInfo {
    const char *name = nullptr;
    GrModularSynth::ModuleType type = GrModularSynth::ModuleType::Unknown;
};



#endif
