//
//  GrSynthCombine.cpp
//  GrLib
//
//  Created by Roald Christesen on 14.12.16.
//

#include "GrSynthCombine.h"
#include "GrSynthCombineEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"



GrSynthConnectorSetupData GrSynthCombine::gConnectorSetupData[] = {
	{ "Input A", GrSynthConnector::FLAG_INPUT_AUDIO, -10, -31, 0 },
	{ "Input B", GrSynthConnector::FLAG_INPUT_AUDIO, 10, -31, 0 },
	{ "Mod A", GrSynthConnector::FLAG_INPUT_ALL, -14, -14, -90 },
	{ "Mod B", GrSynthConnector::FLAG_INPUT_ALL, -14, -2, -90 },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0, 31, 180 },
	{ nullptr }
};


GrParamSetupData GrSynthCombine::gParamSetupData[] = {
	{ PARAM_OPERATION, "Operation", OPERATION_ADD, OPERATION_ADD, OPERATION_LAST },
	{ PARAM_LEVEL_1, "Level 1", 100, 0, 100, 0, 2 },
	{ PARAM_LEVEL_2, "Level 2", 100, 0, 100, 0, 2  },
	{ PARAM_SCALE, "Scale", 100, -100, 100, 0, 2 },
	{ PARAM_OFFSET, "Offset", 0, -100, 100, 0, 2 },
	{ -1 }
};


GrSynthEditor *GrSynthCombine::gEditor = nullptr;



GrSynthCombine::GrSynthCombine(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthCombineEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory = ModuleCategory::Utility;
	setFlags(FLAG_FORCED_TRIGGER | FLAG_CUSTOM_SHAPE);

	mWidth = mHeight = 48;

    setColor(GrModularSynth::colorAtIndex(GrModularSynth::MIXER_COLOR_INDEX));
}



GrSynthCombine::~GrSynthCombine() noexcept {
}



const char *GrSynthCombine::getOperationName() const noexcept {

	static const char *names[] = { "ADD", "SUB", "MUL", "MIX", "MAX", "ABS" };

	i32_t operation = getOperation();
	if (operation >= OPERATION_ADD && operation <= OPERATION_ABSOLUTE)
		return names[operation];
	return "";
}


gr_err_t GrSynthCombine::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthCombine::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthCombine::checkConnections() noexcept {

	if (!isConnected()) {
		
		connect(CIN_A, true);
		connect(CIN_B, true);
		
		if (inputExists(CIN_A) || inputExists(CIN_B)) {
			setUsedInNetwork();
		}

		connect(CIN_MOD_A);
		connect(CIN_MOD_B);

/* TODO: Raus???
		for (i32_t i = 0; i < INPUT_COUNT; i++) {
		
			_inS[i] = connect(CONNECTOR_IN_1 + i, true);
			if (_inS[i]) {
				if (_inS[i]->isEnvelope() || _inS[i]->hasEnvelope())
					setHasEnvelope();
			}
		}

		for (i32_t i = 0; i < MOD_COUNT; i++) {
			_inMod[i] = connect(CONNECTOR_MOD_A + i);
		}
*/
		setConnected();

	}
	
	return hasOscillator();
}



void GrSynthCombine::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	triggerInput(CIN_A, renderNote, length);
	triggerInput(CIN_B, renderNote, length);
	triggerInput(CIN_MOD_A, renderNote, length);
	triggerInput(CIN_MOD_B, renderNote, length);

/* // TODO: Raus
	for (i32_t i = 0; i < INPUT_COUNT; i++) {
		trigger(_inS[i], renderNote, length);
	}

	for (i32_t i = 0; i < MOD_COUNT; i++) {
		trigger(_inMod[i], renderNote, length);
	}
 */
}



i32_t GrSynthCombine::trim(i32_t length) noexcept {
	
	trimInput(CIN_A, length);
	trimInput(CIN_B, length);
	trimInput(CIN_MOD_A, length);
	trimInput(CIN_MOD_B, length);

	return length;
}



void GrSynthCombine::initRenderValues(const GrMusicRenderNote *renderNote) noexcept {
	
	_rLevels[0] = getLevel1().real32() / 100;
	_rLevels[1] = getLevel2().real32() / 100;
	_rScale = getScale().real32() / 100;
	_rOffset = getOffset().real32() / 100;
}



bool GrSynthCombine::render(const GrMusicRenderNote *renderNote) noexcept {

	bool result = true;

	if (shouldRender(renderNote)) {

		try {

			initInputReaders(renderNote);
			
			i32_t renderLength = 0;
			i32_t inputFlags = 0x0;
			
			for (i32_t i = 0; i < INPUT_COUNT; i++) {

				i32_t l = inputSampleCount(CIN_A + i);
				if (l > renderLength)
					renderLength = l;
				if (l > 0)
					inputFlags |= 0x1 << i;
			}

            Gr::exc(inputFlags == 0x0 || renderLength < 1, Gr::SUCCESS);

			i32_t modFlags = 0x0;

			for (i32_t i = 0; i < MOD_COUNT; i++) {
				if (inputExists(CIN_MOD_A))
					modFlags |= 0x1 << i;
			}

			
			checkRenderRequirements(renderNote, renderLength, RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);

			i32_t operation = getOperation();
			
			if (inputFlags == 0x3) {	// Both inputs used
				
				r32_t value = 0;
				for (i32_t i = 0; i < renderLength; i++) {
					
					readInputs();
					
					r32_t a = inputValueFast(CIN_A) * _rLevels[0];
					r32_t b = inputValueFast(CIN_B) * _rLevels[1];
					
					if (modFlags) {
						if (modFlags & 0x1) {
							a *= inputValueFast(CIN_MOD_A);
						}
						if (modFlags & 0x2) {
							a *= inputValueFast(CIN_MOD_B);
						}
					}
					
					switch (operation) {
							
						case OPERATION_ADD: value = a + b; break;
						case OPERATION_SUBTRACT: value = a - b; break;
						case OPERATION_MULTIPLY: value = a * b; break;
						case OPERATION_MAX: value = a > b ? a : b; break;
						case OPERATION_MIN: value = a < b ? a : b; break;

						case OPERATION_ABSOLUTE:
							{
								r32_t av = std::fabs(a);
								r32_t ab = std::fabs(b);
								value = av > ab ? av - ab : -(ab - av);
							}
							break;
					}

					writeToBuffer(value * _rScale + _rOffset);
				}
			}

			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



void GrSynthCombine::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {
	
	GrRGB textColor(1.0f);

	
	GrRGB color = this->color();
	GrRGB bgColor = view->uiColor(Gr::UI_COLOR_EDITOR_BG);
	GrRGB fgColor = view->uiColor(Gr::UI_COLOR_EDITOR_FG);
	r32_t alpha = drawAlpha(highlightMode);

//	r32_t scale = view->getScale();

	GrVec2d v[10] = {
		{ 0, 0 }, { 48, 0 }, { 48, 24 }, { 24, 48 }, { 0, 24 },
		{ 3, 3 }, { 45, 3 }, { 45, 22.757f }, { 24, 43.757f }, { 3, 22.757f },
	};


	for (i32_t i = 0; i < 10; i++) {
		v[i].mX = v[i].mX - 24 + mPos.mX;
		v[i].mY = v[i].mY - 24 + mPos.mY;
//		view->transformPosToView(v[i]);
	}
	
	

    gc.moveToPoint(v[0]);
	for (i32_t i = 1; i < 5; i++)
        gc.lineToPoint(v[i]);
    gc.closePath();

    gc.setFillColor(bgColor, alpha * 0.6f);
    gc.fillPath();

    gc.moveToPoint(v[0]);
	for (i32_t i = 1; i < 5; i++)
        gc.lineToPoint(v[i]);
    gc.closePath();

    gc.moveToPoint(v[5]);
	for (i32_t i = 6; i < 10; i++)
        gc.lineToPoint(v[i]);
    gc.closePath();
	
    gc.setFillColor(color, alpha);
    gc.fillPathEvenOdd();
}



void GrSynthCombine::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}
