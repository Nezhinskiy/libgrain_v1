//
//  GrModularSynth.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.04.15.
//

#include "GrModularSynth.h"

#include "GrFlags.h"
#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"

#include "GrMusicRenderNote.h"
#include "GrMusicNote.h"

#include "GrSynthMainMixer.h"
#include "GrSynthBlender.h"
#include "GrSynthCombine.h"
#include "GrSynthOsc.h"
#include "GrSynthGrainOsc.h"
#include "GrSynthWaveOsc.h"
#include "GrSynthSampler.h"
#include "GrSynthEnsembleOsc.h"
#include "GrSynthNoise.h"
#include "GrSynthEnv.h"
#include "GrSynthADSR.h"
#include "GrSynthMixer.h"
#include "GrSynthAmp.h"
#include "GrSynthFilter.h"
#include "GrSynthFormantFilter.h"
#include "GrSynthFFTFilter.h"
#include "GrSynthModulation.h"
#include "GrSynthConvolver.h"
#include "GrSynthWire.h"
#include "GrSynthLFO.h"
#include "GrSynthRandom.h"
#include "GrSynthTrackingCurve.h"
#include "GrSynthText.h"

#include "GrOpenPanel.h"
#include "GrSavePanel.h"
#include "GrFile.h"
#include "GrConfigFile.h"
#include "GrCSVString.h"

#include "GrModularSynthEditor.h"



GrModularSynthEditor *GrModularSynth::gEditor = nullptr;


const i32_t GrModularSynth::mVersion = 1000;

GrRGB GrModularSynth::gColors[] = {
    GrRGB(120, 110, 210, 255),
    GrRGB(50, 80, 180, 255),
    GrRGB(0, 130, 210, 255),
    GrRGB(50, 180, 130, 255),
    GrRGB(240, 220, 80, 255),
    GrRGB(220, 130, 80, 255),
    GrRGB(200, 70, 90, 255)
};

GrKeyValue GrModularSynth::gColorsConfigData[] = {
    { "mixer-color", GrModularSynth::MIXER_COLOR_INDEX },
    { "osc-color", GrModularSynth::OSC_COLOR_INDEX },
    { "filter-color", GrModularSynth::FILTER_COLOR_INDEX },
    { "env-color", GrModularSynth::ENV_COLOR_INDEX },
    { "amp-color", GrModularSynth::AMP_COLOR_INDEX },
    { "effect-color", GrModularSynth::EFFECT_COLOR_INDEX },
    { "mod-color", GrModularSynth::MOD_COLOR_INDEX },
    { nullptr, GR_MIN_I32 }
};



GrModularSynth_ModuleTypeInfo _gGrModularSynth_ModuleTypeInfo[] {
    { "OSC", GrModularSynth::ModuleType::OSC },
    { "Grain", GrModularSynth::ModuleType::Grain },
    { "Noise", GrModularSynth::ModuleType::Noise },
    { "Wavetable", GrModularSynth::ModuleType::Wavetable },
    { "Sampler", GrModularSynth::ModuleType::Sampler },
    { "Ensemble", GrModularSynth::ModuleType::Ensemble },
    { "Amp", GrModularSynth::ModuleType::Amp },
    { "Filter", GrModularSynth::ModuleType::Filter },
    { "FormantFilter", GrModularSynth::ModuleType::FormantFilter },
    { "FFTFilter", GrModularSynth::ModuleType::FFTFilter },
    { "ADSR", GrModularSynth::ModuleType::ADSR },
    { "Envelope", GrModularSynth::ModuleType::Env },
    { "LFO", GrModularSynth::ModuleType::LFO },
    { "TrackingCurve", GrModularSynth::ModuleType::TrackingCurve },
    { "Modulation", GrModularSynth::ModuleType::Modulation },
    { "Convolver", GrModularSynth::ModuleType::Convolver },
    { "Random", GrModularSynth::ModuleType::Random },
    { "MainMixer", GrModularSynth::ModuleType::MainMixer },
    { "Mixer", GrModularSynth::ModuleType::Mixer },
    { "Blender", GrModularSynth::ModuleType::Blender },
    { "Combine", GrModularSynth::ModuleType::Combine },
    { "Unknown", GrModularSynth::ModuleType::Unknown }
};



GrModularSynth::GrModularSynth(i32_t sampleRate) noexcept : GrAudioInstrument(sampleRate) {
	
	if (!gEditor)
		gEditor = new GrModularSynthEditor();

	
	mCanUseVibrato = true;
	
	mName = "Unnamed";
	
	mModules.reserve(64);

	updateNetwork();
}



GrModularSynth::~GrModularSynth() noexcept {
}



gr_err_t GrModularSynth::updateBeforeRender(const GrMusicRenderNote *renderNote) noexcept {
	
	gr_err_t errCode = Gr::ERR_NONE;

	if (mMustUpdateBeforeRender) {
		
		try {

			mCanRender = canRender();
			mMustUpdateBeforeRender = false;
		}
		catch (gr_err_t excValue) {
			errCode = excValue;
		}
	}

	return errCode;
}



bool GrModularSynth::canRender() noexcept {

	bool result = false;

    if (mSpatSys == nullptr) {
        return false;
    }

    for (auto &m : mModules) {
        if (m->isMainMixer()) {
            result |= m->hasOscillator();
        }
    }
	
	return result;		// TODO: Other criterias?
}



gr_err_t GrModularSynth::render(const GrMusicRenderNote *renderNote, i32_t &outSampleCount) noexcept {

	gr_err_t errCode = Gr::ERR_NONE;

    try {
		
		gr_err_t err = GrAudioInstrument::render(renderNote, outSampleCount);
        Gr::exc(err, err);
		
        i32_t samplesNeeded = renderNote->getSamplesNeeded();
		if (samplesNeeded < 1) {
			outSampleCount = 0;
			return Gr::SUCCESS;
		}

        err = updateBeforeRender(renderNote);
        Gr::exc(err, err);
			

        resetAllModules();

		i32_t maxSampleCount = 0;


		// Render all Main Mixers

        for (auto &m : mModules) {
            if (m->isMainMixer()) {
                if (m->_trigger(renderNote, -1)) {
                    m->trim(-1);
                    if (m->render(renderNote)) {
                        i32_t sampleCount = m->sampleCount();
                        if (sampleCount > maxSampleCount) {
                            maxSampleCount = sampleCount;
                        }
                    }
                }
            }
		}
		

		if (maxSampleCount > 0) {

			if (mRenderBuffer->growIfNeeded(maxSampleCount))
                Gr::exc(ERR_UNABLE_TO_GROW_RENDER_BUFFER);

			mRenderBuffer->clear(maxSampleCount);

            for (auto &m : mModules) {
                if (m->isMainMixer()) {
                    i32_t length = m->sampleCount();
                    if (length > 0) {
                        Gr::exc(!m->buffer(), Gr::ERR_FATAL);
                        // TODO: Implement rendering with effects by main mixer
                        mRenderBuffer->combineSamples(m->buffer(), length, 0, 0, GrSignalCombineMode::Add, 1.0f);
                    }
                }
            }

			outSampleCount = maxSampleCount;
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	

	return errCode;
}



size_t GrModularSynth::memorySize() const noexcept {
	
	size_t memorySize = 0;

    for (auto &m : mModules) {
        memorySize += m->bufferSize();
    }
	
	return memorySize;
}



void GrModularSynth::startRenderStatistics() noexcept {

    for (auto &m : mModules) {
        m->startRenderStatistics();
	}
}



GrModularSynth::ModuleType GrModularSynth::moduleTypeByName(const char *name) noexcept {

    if (name) {
        i32_t i = 0;
        while (_gGrModularSynth_ModuleTypeInfo[i].type != ModuleType::Unknown) {
            if (strcmp(name, _gGrModularSynth_ModuleTypeInfo[i].name) == 0)
                return _gGrModularSynth_ModuleTypeInfo[i].type;
            i++;
        }
	}
	
	return ModuleType::Unknown;
}



const char *GrModularSynth::moduleNameByType(ModuleType type) noexcept {
    
    i32_t i = 0;
    while (_gGrModularSynth_ModuleTypeInfo[i].type != ModuleType::Unknown) {
        if (type == _gGrModularSynth_ModuleTypeInfo[i].type)
            return _gGrModularSynth_ModuleTypeInfo[i].name;
        i++;
    }
    
    return _gGrModularSynth_ModuleTypeInfo[i].name;
}



GrSynthModule *GrModularSynth::addModule(ModuleType type) noexcept {
	
	GrSynthModule *synthModule = nullptr;

	switch (type) {
		
		case ModuleType::OSC: synthModule = new GrSynthOsc(this); break;
		case ModuleType::Grain: synthModule = new GrSynthGrainOsc(this); break;
		case ModuleType::Noise: synthModule = new GrSynthNoise(this); break;
		case ModuleType::Wavetable: synthModule = new GrSynthWaveOsc(this, 8192, 16); break;
		case ModuleType::Sampler: synthModule = new GrSynthSampler(this); break;
		case ModuleType::Ensemble: synthModule = new GrSynthEnsembleOsc(this); break;
		case ModuleType::Amp: synthModule = new GrSynthAmp(this); break;
		case ModuleType::Filter: synthModule = new GrSynthFilter(this); break;
		case ModuleType::FormantFilter: synthModule = new GrSynthFormantFilter(this); break;
		case ModuleType::FFTFilter: synthModule = new GrSynthFFTFilter(this); break;
		case ModuleType::ADSR: synthModule = new GrSynthADSR(this); break;
		case ModuleType::Env: synthModule = new GrSynthEnv(this); break;
		case ModuleType::LFO: synthModule = new GrSynthLFO(this); break;
		case ModuleType::TrackingCurve: synthModule = new GrSynthTrackingCurve(this); break;
		case ModuleType::Modulation: synthModule = new GrSynthModulation(this); break;
		case ModuleType::Convolver: synthModule = new GrSynthConvolver(this); break;
		case ModuleType::Random: synthModule = new GrSynthRandom(this); break;
		case ModuleType::MainMixer: synthModule = new GrSynthMainMixer(this); break;
		case ModuleType::Mixer: synthModule = new GrSynthMixer(this); break;
		case ModuleType::Blender: synthModule = new GrSynthBlender(this); break;
		case ModuleType::Combine: synthModule = new GrSynthCombine(this); break;
        case ModuleType::Text: synthModule = new GrSynthText(this); break;

		default:
			break;
	}

    if (!addModule(synthModule)) {
        // TODO: Error Message!!!!
    }

	return synthModule;
}



GrSynthModule *GrModularSynth::addModule(const char *name) noexcept {
    
    return addModule(moduleTypeByName(name));
}



GrSynthModule *GrModularSynth::addModule(const GrString &name) noexcept {
    
    return addModule(moduleTypeByName(name.utf8()));
}



bool GrModularSynth::addModule(GrSynthModule *synthModule) noexcept {

    try {
        Gr::exc(!synthModule, Gr::ERR_NULL_DATA);
        mModules.push_back(synthModule);
    }
    catch (gr_err_t excValue) {
        removeModule(synthModule);
        return false;
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        std::cerr << "GrModularSynth::addModule std::exception caught: " << e.what() << std::endl;  // Todo:!!!! Message!
        removeModule(synthModule);
        return false;
    }
	
	return true;
}



bool GrModularSynth::removeModule(GrSynthModule *synthModule) noexcept {
	
	if (synthModule != nullptr) {

        removeWires(synthModule);
        
        auto item = std::find(mModules.begin(), mModules.end(), synthModule);
        if (item != mModules.end()) {
            GR_RELEASE(synthModule);
            mModules.erase(item);
        }
	}
	
	return false;
}



i32_t GrModularSynth::removeSelectedModules() noexcept {
	
	i32_t n = 0;

    for (auto &synthModule : mModules) {
        if (synthModule->isSelected()) {
            removeWires(synthModule);
            n++;
        }
    }
    
    mModules.erase(std::remove_if(mModules.begin(), mModules.end(), _removeSelectedModulCondition), mModules.end());

    if (n > 0) {
        updateNetwork();
    }
	
	return n;
}



i32_t GrModularSynth::removeAllModules() noexcept {

	i32_t n = 0;
	
    for (auto &synthModule : mModules) {
        GR_RELEASE(synthModule);
        n++;
    }
    
    mModules.clear();
    if (n > 0) {
        updateNetwork();
    }
	
	return n;
}



GrSynthModule *GrModularSynth::findModuleByUid(i32_t uid) const noexcept {
	
    for (auto &synthModule : mModules) {
        if (synthModule->uid() == uid) {
            return synthModule;
        }
	}
	
	return nullptr;
}



i32_t GrModularSynth::selectedModuleCount() const noexcept {
	
	i32_t n = 0;

    for (auto &synthModule : mModules) {
        if (synthModule->isSelected()) {
            n++;
        }
    }
	
	return n;
}



i32_t GrModularSynth::highlightedModuleCount() const noexcept {
	
	i32_t n = 0;
	
    for (auto &synthModule : mModules) {
        if (synthModule->isHighlighted()) {
            n++;
        }
    }
	
	return n;
}



GrSynthModule *GrModularSynth::moduleAtIndex(i32_t index) const noexcept {

	return index >= 0 && index < mModules.size() ? mModules[index] : nullptr;
}



GrSynthModule *GrModularSynth::moduleByName(const GrString &name) const noexcept {
    
    for (auto &synthModule : mModules) {
        if (synthModule->name() == name)
            return synthModule;
    }
    
    return nullptr;
}



GrSynthWire *GrModularSynth::wireAtIndex(i32_t index) const noexcept {

	return index >= 0 && index < mWires.size() ? mWires[index] : nullptr;
}



GrSynthWire *GrModularSynth::wireAtModuleInputConnector(GrSynthModule *synthModule, i32_t inputConnectorIndex) const noexcept {

    if (synthModule != nullptr) {
        for (auto &wire : mWires) {
            if (wire->sameDestination(synthModule, inputConnectorIndex)) {
                return wire;
            }
        }
    }
    
    return nullptr;
}



GrSynthWire *GrModularSynth::_addWire(GrSynthWire *wire) noexcept {

    try {
        if (wire == nullptr) {
            wire = new GrSynthWire();
        }
        Gr::exc(wire == nullptr, Gr::ERR_SPECIFIC);
        mWires.push_back(wire);
    }
    catch (gr_err_t excValue) {
        delete wire;
        wire = nullptr;
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        delete wire;
        wire = nullptr;
    }

    return wire;

}



/**
 *  @brief Adds an unconfigured wire.
 */
GrSynthWire *GrModularSynth::addWire() noexcept {

    return _addWire(new GrSynthWire());
}



/**
 *  @brief Adds a defined wire.
 */
GrSynthWire *GrModularSynth::addWire(const GrSynthWire *wireDescription) noexcept {

	GrSynthWire *wire = nullptr;

	if (wireDescription) {

		if (!checkShortCircuitFault(wireDescription->getSource(), wireDescription->getDestination())) {
			return nullptr;
		}
		
		if (!wireExists(wireDescription)) {
			wire = GrSynthWire::plug(wireDescription);
			if (wire) {
                _addWire(wire);
			}
		}
	}

	return wire;
}



GrSynthWire *GrModularSynth::addWire(GrSynthModule *source, GrSynthModule *destination, i32_t outputID, i32_t inputID) noexcept {

	GrSynthWire wireDescription(source, destination, outputID, inputID);
	return addWire(&wireDescription);
}



GrSynthWire *GrModularSynth::addWire(const char *sourceName, const char *destinationName, const char *outputName, const char *inputName) noexcept {

    auto sourceModule = moduleByName(sourceName);
    if (sourceModule) {
        auto destinationModule = moduleByName(destinationName);
        if (destinationModule) {
            i32_t sourceConnectorIndex = sourceModule->connectorIndexByName(outputName);
            i32_t destinationConnectorIndex = destinationModule->connectorIndexByName(inputName);
            return addWire(sourceModule, destinationModule, sourceConnectorIndex, destinationConnectorIndex);
        }
    }
    
    return nullptr;
}



bool GrModularSynth::wireExists(const GrSynthWire *wireDescription) const noexcept {

    if (wireDescription) {
        for (auto &wire : mWires) {
            if (wireDescription->same(wire)) {
                return true;
            }
		}
	}

	return false;
}



void GrModularSynth::removeAllWires() noexcept {
	
    for (auto &wire : mWires) {
        GR_RELEASE(wire);
    }

    mWires.clear();
}


void GrModularSynth::removeWire(GrSynthModule *destination, i32_t destinationConnectorIndex) noexcept {

    for (auto &wire : mWires) {
        if (wire->getDestination() == destination && wire->getDestinationConnectorIndex() == destinationConnectorIndex) {
            wire->markToRemove();
        }
    }

    mWires.erase(std::remove_if(mWires.begin(), mWires.end(), _removeWireMarkedToRemoveCondition), mWires.end());
}



void GrModularSynth::removeWire(GrSynthWire *wire) noexcept {

    mWires.erase(std::remove(mWires.begin(), mWires.end(), wire), mWires.end());
}



i32_t GrModularSynth::removeWires(GrSynthModule *synthModule) noexcept {

    i32_t result = 0;

    for (auto &wire : mWires) {
        if (wire->getSource() == synthModule || wire->getDestination() == synthModule) {
            wire->markToRemove();
            result++;
        }
    }

    mWires.erase(std::remove_if(mWires.begin(), mWires.end(), _removeWireMarkedToRemoveCondition), mWires.end());

	return result;
}



void GrModularSynth::updateNetwork() const noexcept {

	// Clear existing connections
	// Update UID of all modules
	
	i32_t uid = 0;
	
    for (auto &m : mModules) {
        m->clearConnections();
        m->setUID(uid++);
	}


	// Update connections

    for (auto &w : mWires) {
        if (!w->isMuted()) {
            w->moduleConnect();
        }
	}


	// Check, which modules affects the sound

    for (auto &m : mModules) {
        if (m->isMainMixer()) {
            m->checkConnections();
        }
	}
}



void GrModularSynth::clear() noexcept {
	
	setName("");
	
	removeAllWires();
	removeAllModules();
	
	mCanRender = false;
}



bool GrModularSynth::checkShortCircuitFault(GrSynthModule *sourceModule, GrSynthModule *destinationModule) noexcept {
	
	if (sourceModule == destinationModule)
		return false;

	if (destinationModule) {
		if (destinationModule->isMainMixer())
			return true;
	}

	if (sourceModule && destinationModule) {
        for (auto &w : mWires) {
			if (w->getSource() == destinationModule) {
				if (w->getDestination()) {
                    if (!checkShortCircuitFault(sourceModule, w->getDestination())) {
                        return false;
                    }
				}
			}
		}
	}

	return true;
}



void GrModularSynth::resetAllModules() const noexcept {
	
    for (auto &m : mModules) {
        if (m->isUsedInNetwork()) {
            m->resetRender();
        }
	}
}



void GrModularSynth::rememberAllModulePos() const noexcept {
	
    for (auto &m : mModules) {
        m->rememberPos();
	}
}



void GrModularSynth::deselectAllModules() const noexcept {
	
    for (auto &m : mModules) {
        m->deselect();
	}
}



void GrModularSynth::dehighlightAllModules() const noexcept {
	
    for (auto &m : mModules) {
        m->dehighlight();
    }
}



void GrModularSynth::selectHighlightedModules() const noexcept {
	
    for (auto &m : mModules) {
        if (m->isHighlighted()) {
            m->select();
        }
	}
}



void GrModularSynth::dragSelectedModules(const GrVec2d &delta) const noexcept {
	
    for (auto &m : mModules) {
		if (m->isSelected()) {
            m->drag(delta);
		}
	}
}



void GrModularSynth::highlightModulesInRect(const GrRectd &rect) const noexcept {
	
    for (auto &m : mModules) {
		if (m->hit(rect)) {
            m->highlight();
		}
	}
}



bool GrModularSynth::isPartOfSynth(void *ptr) noexcept {
	
	if (ptr) {
	
        for (auto &m : mModules) {
            if (m == ptr) {
                return true;
            }
			if (m) {
                if (m->isConnector(ptr)) {
                    return true;
                }
			}
		}
	
        for (auto &w : mWires) {
			if (w == ptr)
				return true;
		}
	}
	
	return false;
}



gr_err_t GrModularSynth::saveDataFile(const GrString &filePath, bool canOverwrite) noexcept {
    
    gr_err_t result = Gr::SUCCESS;
    GrFile *file = nullptr;
    
    try {
        file = new GrFile(filePath);
        Gr::exc(file == nullptr, Gr::ERR_CLASS_INSTANTIATION_FAILED);
        
        file->startWriteOverwrite();

        updateNetwork();

        file->writeLine("#GrainFile", "ModularSynth");

        saveData(file);
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }

    delete file;

    return result;
}



void GrModularSynth::saveData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);

    file->writeClass("ModularSynth");

    // file->beginOpenLineMode();
    file->writeLineString("Name", mName);
    file->writeLineInt32("Version", mVersion);
    file->writeLineInt32("Modules", moduleCount());
    file->writeLineInt32("Wires", wireCount());

    // Write all modules

    for (auto &m : mModules) {
        m->saveData(file);
	}
    
    // Write all wires
		
    for (auto &w : mWires) {
        w->saveData(file);
	}

    file->writeClassEnd();
}



gr_err_t GrModularSynth::fileReaderAction(GrFileReader *reader) {

    return fileReaderSetValue(reader);
}



gr_err_t GrModularSynth::fileReaderNewObject(GrFileReader *reader) noexcept {

    if (auto part = reader->lastPartFromStack()) {

        if (part->value() == "Wire") {
            auto wire = addWire();
            reader->pushReceiver(wire);
            return Gr::SUCCESS;
        }
        else {
            printf("new module: %s\n", part->value().utf8());

            GrSynthModule *synthModule = addModule(part->value());
            if (synthModule) {
                reader->pushReceiver(synthModule);
                return Gr::SUCCESS;
            }
            else {
                // TODO: Add message!
                // char buffer[200];
                // snprintf(buffer, 200, "Unknown object: %s", part->value().utf8());
                // reader->mFile->messageList.addError(1, buffer);
            }
        }
    }

    return Gr::ERR_FILE_UNSUPPORTED_CONTENT;
}



gr_err_t GrModularSynth::fileReaderSetValue(GrFileReader *reader) noexcept {
    
    auto part = reader->lastPartFromStack();
    
    if (part->type() == GrFileReaderPart::VALUE) {

        if (part->param() == "Name") {
            mName = part->value();
        }
        else if (part->param() == "Version") {
        }
        else if (part->param() == "Modules") {
        }
        else if (part->param() == "Wires") {
        }
        else {
            if (part->value() == "ModularSynth")    // TODO:!!!!
                return Gr::SUCCESS;
        }
    }
        
    return Gr::SUCCESS;
}



gr_err_t GrModularSynth::readDataFile(const GrString &filePath) noexcept {

	gr_err_t result = Gr::SUCCESS;
    GrFile *file = nullptr;

	try {
        file = new GrFile(filePath);
        Gr::exc(file == nullptr, Gr::ERR_CLASS_INSTANTIATION_FAILED);
        
        file->startRead();

        clear();
        file->readFile(this);
        updateNetwork();
	}
	catch (gr_err_t excValue) {

		if (excValue != Gr::ERR_FILE_NO_MORE_DATA_TO_READ)
			result = excValue;

		// TODO: Show errors to user!
	}
    
    delete file;
	return result;
}



void GrModularSynth::loadFromFile() noexcept {
	
	GrOpenPanel *openPanel = new GrOpenPanel("ModularSynthDirPath");
	if (openPanel) {
		
		openPanel->setFileTypes("grn");
		if (openPanel->runModal()) {
			
			GrString filePath = openPanel->getFilePathAtIndex(0);
            readDataFile(filePath);
            setFilePath(filePath);

			openPanel->dirPathToUserDefaults();
		}
	}
}



void GrModularSynth::saveToFile() noexcept {

	if (hasFilePath()) {
		saveDataFile(mFilePath, true);
	}
}



void GrModularSynth::saveToFileAs() noexcept {

	GrSavePanel *savePanel = new GrSavePanel("ModularSynthDirPath");
	if (savePanel) {

		savePanel->setFileTypes("grn");
		savePanel->setNameFieldFromFilePath(hasFilePath() ? mFilePath : "Untitled Modular Synth.grn");

		if (savePanel->runModal()) {

			GrString filePath = savePanel->getFilePath();
			if (filePath.isNotEmpty()) {

                saveDataFile(filePath, true);
				setFilePath(filePath);
			}

			savePanel->dirPathToUserDefaults();
		}
	}
}



void GrModularSynth::setConfigParam(const GrConfigFile *file) noexcept {
    
    if (file != nullptr) {
        i32_t colorIndex = Gr::valueForKey(file->paramName().utf8(), gColorsConfigData);
        if (colorIndex >= 0) {
            setColorAtIndex(colorIndex, GrRGB(file->paramValue()));
        }
    }
}



void GrModularSynth::setColorAtIndex(i32_t index, const GrRGB &color) noexcept {
    if (index >= 0 && index < 7) {
        gColors[index] = color;
    }
}
    
    

    GrRGB GrModularSynth::colorAtIndex(i32_t index) noexcept {
        return gColors[Gr::clampInt32(index, 0, 6)];
    }



/*
 *
 *
 ****************************************************************************************/


GrModularSynthEditor *GrModularSynth::editorView() noexcept {

	if (gEditor)
		gEditor->setSynth(this);
		
	return gEditor;
}



/*
 *
 *
 ****************************************************************************************/


bool GrModularSynth::_removeSelectedModulCondition(GrSynthModule *m) noexcept {
	
	if (m != nullptr) {
		if (m->isSelected()) {
            GR_RELEASE(m);
			return true;
		}
	}
	
	return false;
}



bool GrModularSynth::_removeWireMarkedToRemoveCondition(GrSynthWire *w) noexcept {
    
    if (w != nullptr) {
        if (w->isMarkedToRemove()) {
            GR_RELEASE(w);
            return true;
        }
    }

    return false;
}
