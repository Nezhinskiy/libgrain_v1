//
//  GrSynthCombine.h
//  GrLib
//
//  Created by Roald Christesen on 14.12.16.
//

#ifndef __GrSynthCombine_h__
#define __GrSynthCombine_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "Gr.h"



class GrSynthCombine : public GrSynthModule {

public:
	
	enum {
		CIN_A = 0,
		CIN_B,
		CIN_MOD_A,
		CIN_MOD_B,
		CONNECTOR_OUT,

		INPUT_COUNT = 2,
		MOD_COUNT = 2
	};
	
	enum {
		OPERATION_ADD = 0,
		OPERATION_SUBTRACT,
		OPERATION_MULTIPLY,
		OPERATION_MIN,
		OPERATION_MAX,
		OPERATION_ABSOLUTE,

		OPERATION_LAST = OPERATION_ABSOLUTE
	};

	enum {
		PARAM_OPERATION = 0,
		PARAM_LEVEL_1,
		PARAM_LEVEL_2,
		PARAM_SCALE,
		PARAM_OFFSET
	};

protected:

	// Render variables
	
	r32_t _rLevels[INPUT_COUNT];
	r32_t _rScale;
	r32_t _rOffset;
	

	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;
	
	
public:
	GrSynthCombine(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthCombine() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthCombine"; }
	virtual const char *typeName() const noexcept override { return "Combine"; }
	
	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }

	
	// Parameter get/set

	i32_t getOperation() const noexcept { return paramInt(PARAM_OPERATION); }
	GrFix getLevel1() const noexcept { return paramFix(PARAM_LEVEL_1); }
	GrFix getLevel2() const noexcept { return paramFix(PARAM_LEVEL_2); }
	GrFix getScale() const noexcept { return paramFix(PARAM_SCALE); }
	GrFix getOffset() const noexcept { return paramFix(PARAM_OFFSET); }
	
	const char *getOperationName() const noexcept;
	
	bool setOperation(i32_t value) noexcept { return setParam(PARAM_OPERATION, value); }
	bool setLevel1(GrFix value) noexcept { return setParam(PARAM_LEVEL_1, value); }
	bool setLevel2(GrFix value) noexcept { return setParam(PARAM_LEVEL_2, value); }
	bool setScale(GrFix value) noexcept { return setParam(PARAM_SCALE, value); }
	bool setOffset(GrFix value) noexcept { return setParam(PARAM_OFFSET, value); }

	
	//
	
	virtual gr_err_t validateSpecific() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;

	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual void initRenderValues(const GrMusicRenderNote *renderNote) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;

	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;
};



#endif
