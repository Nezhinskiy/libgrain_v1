//
//  GrModularSynthView.h
//  GrLib
//
//  Created by Roald Christesen on 25.08.16.
//

#ifndef __GrModularSynthView_h__
#define __GrModularSynthView_h__

#include "Gr.h"
#include "GrComponent.h"
#include "GrViewport.h"



class GrModularSynth;
class GrSynthModule;
class GrSynthWire;
class GrSynthConnector;



/**
 *  @brief Component for GrModularSynthInputSelector.
 *
 *  The component represents a single input connection of a GrModularSynthInputSelector.
 */
class GrModularSynthInputComponent {

protected:
	GrSynthConnector *mConnector = nullptr;		//!< Pointer to the modules connector.
	GrSynthModule *mConnectedModule = nullptr;	//!< Pointer to the connected module.
	GrVec2f mConnectorCenter;                   //!< Relative center position of connector in GUI.
	bool mEnabled = false;                      //!< Flag for drawing in enabled/disabled version.

public:

	GrSynthConnector *connector() const noexcept { return mConnector; }
    GrSynthModule *connectedModule() const noexcept { return mConnectedModule; }
    
    bool isEnabled() const noexcept { return mEnabled; }
    bool hasConnectedModule() const noexcept { return mConnectedModule != nullptr; }

    i32_t connectorIndex() const noexcept;
    GrVec2f connectorCenter() noexcept { return mConnectorCenter; }
    const char *connectorNameUtf8() const noexcept;
    const char *connectedModuleNameUtf8() const noexcept;
    const char *connectedModuleTypeName() const noexcept;
	GrRGB connectedModuleColor() const noexcept;
	
	void setConnector(GrSynthConnector *connector) noexcept;
	void setConnectedModule(GrSynthModule *synthModule) noexcept;
	void setConnectorCenter(GrVec2f center) noexcept { mConnectorCenter = center; }
	void setEnabled(bool enabled) noexcept 	{ mEnabled = enabled; }
};



/**
 *  @brief Modular Synth Module Input Selector.
 *
 *  The input selector is a GUI component designed to facilitate the selection of inputs.
 *  It provides an overview of all inputs for a synthesizer module and indicates which inputs are already connected.
 */
class GrModularSynthInputSelector {

    friend class GrModularSynthView;

protected:
	GrSynthModule *mSourceModule = nullptr;         //!< Pointer to the connected source module.
    GrSynthModule *mDestinationModule = nullptr;    //!< Module which is the destination for connections.
	i32_t mSourceConnectorIndex = -1;               //!< Index of source module.
	i32_t mDestinationConnectorIndex = -1;          //!< Index of destination module.

	std::vector<GrModularSynthInputComponent>mComponents;   //!< Components.
	r32_t mConnectorRadius = 0.0f;                  //!< Radius of the connectors graphical representation.
	i32_t mSelectedComponentIndex = -1;             //!< Index of the selected component.
    
    GrVec2d mPos;
    

public:
	GrModularSynthInputSelector() noexcept;
	~GrModularSynthInputSelector() noexcept;
	
	i32_t componentCount() const noexcept { return (i32_t)mComponents.size(); }
    GrModularSynthInputComponent *componentAtIndex(i32_t index) noexcept;
    GrSynthConnector *connectorAtIndex(i32_t index)  noexcept;
    GrSynthConnector *selectedConnector()  noexcept;

    r32_t connectorRadius() const noexcept { return mConnectorRadius; }
	i32_t selectedComponentIndex() const noexcept { return mSelectedComponentIndex; }
	
	GrSynthModule *sourceModule() const noexcept { return mSourceModule; }
	GrSynthModule *destinationModule() const noexcept { return mDestinationModule; }
	i32_t sourceConnectorIndex() const noexcept { return mSourceConnectorIndex; }
	i32_t destinationConnectorIndex() const noexcept { return mDestinationConnectorIndex; }

    bool canConnect() const noexcept { return mDestinationModule != nullptr && mSelectedComponentIndex >= 0; }

	void setSourceModule(GrSynthModule *synthModule) noexcept { mSourceModule = synthModule; }
	void setDestinationModule(GrSynthModule *synthModule) noexcept { mDestinationModule = synthModule; }
	void setSourceConnectorIndex(i32_t index) noexcept { mSourceConnectorIndex = index; }
	void setDestinationConnectorIndex(i32_t index) noexcept { mDestinationConnectorIndex = index; }
    void setConnectorRadius(r32_t radius) noexcept { mConnectorRadius = radius; }

	void clear() noexcept { mComponents.clear(); }
	bool add(GrSynthConnector *sourceConnector, GrSynthConnector *destinationConnector, GrSynthModule *synthModule) noexcept;
		
	bool handleMouseClick(const GrVec2d &pos) noexcept;
};



/**
 *  @brief Main view for a Modulat Synth GUI.
 */
class GrModularSynthView : public GrViewport {

public:
	
	enum {
		MENU_ITEM_ADD_OSC_WAVE = 0,
		MENU_ITEM_ADD_OSC_GRAIN,
		MENU_ITEM_ADD_OSC_NOISE,
		MENU_ITEM_ADD_OSC_WAVETABLE,
		MENU_ITEM_ADD_OSC_SAMPLER,
		MENU_ITEM_ADD_OSC_ENSEMBLE,

		MENU_ITEM_ADD_AMP,
		MENU_ITEM_ADD_FILTER,
		MENU_ITEM_ADD_FORMANT_FILTER,
		MENU_ITEM_ADD_FFT_FILTER,
		MENU_ITEM_ADD_ADSR,
		MENU_ITEM_ADD_ENV,
		
		MENU_ITEM_ADD_LFO,
		MENU_ITEM_ADD_TRACKING_CURVE,
		MENU_ITEM_ADD_RANDOM,

		MENU_ITEM_ADD_MODULATION,
		MENU_ITEM_ADD_CONVOLVER,

		MENU_ITEM_ADD_MAIN_MIXER,
		MENU_ITEM_ADD_MIXER,
		MENU_ITEM_ADD_BLENDER,
		MENU_ITEM_ADD_COMBINE,

		MENU_ITEM_ADD_SYNTH_ONE_OSC,
        MENU_ITEM_ADD_SYNTH_CONVOLVER,

        MENU_ITEM_ADD_TEXT,

        MENU_ITEM_ALIGN_HORIZONTAL,
        MENU_ITEM_ALIGN_HORIZONTAL_DISTRIBUTED,
        
        MENU_ITEM_LOAD,
		MENU_ITEM_SAVE,
		MENU_ITEM_SAVE_AS,
        MENU_ITEM_SAVE_VIEW_TO_PDF
	};


	enum {
		MENU_ITEM_MUTE_WIRE = 0,
		MENU_ITEM_LOCK_WIRE,
		MENU_ITEM_REMOVE_WIRE
	};

	
	enum class DragMode : i16_t {
		Nothing = 0,
		ZoomView,
		Select,
		Module,
		NewWire
	};


protected:
	
	GrModularSynth *mSynth = nullptr;       //!< Synthesizer to be edited.
	
	r32_t mScale = 0.1f;
	r32_t mModuleRadius = 32.0f;
	r32_t mWireWidth = 4.0f;
	r32_t mDimFactor = 0.6f;
	r32_t mWireDim = 0.3f;
	
	bool mHighlightMode = false;
	DragMode mDragMode = DragMode::Nothing;
	bool mInputSelectFlag = false;
	
	GrSynthModule *mHitModule = nullptr;
	GrSynthWire *mHitWire = nullptr;
	GrSynthModule *mSourceModule = nullptr;
	GrSynthConnector *mSourceOutputConnector = nullptr;
	GrSynthModule *mDestinationModule = nullptr;
	GrSynthModule *mEditModule = nullptr;			//!< Module, which actually is in the editor.
	GrSynthConnector *mEditConnector = nullptr;		//!< Connector, which actually is in the editor.
	GrSynthWire *mEditWire = nullptr;				//!< Wire, which actually is in the editor.
	
	GrVec2d mDragMousePos;
	GrVec2d mMouseDownPos;

	GrRGB mFGColor;
	GrRGB mBGColor;

	GrModularSynthInputSelector mInputSelector;
	
	r32_t mHitTolerance = 0.0f;
	
	GrMenu *mContextMenu = nullptr;         //!< Context menu for general actions.
	GrMenu *mWireContextMenu = nullptr;     //!< Context menu for actions on wires.


public:
	GrModularSynthView(const GrRectd &rect) noexcept;
	~GrModularSynthView() noexcept;

	virtual const char *className() const noexcept override { return "GrModularSynthView"; }


	static GrModularSynthView *add(GrView *view, const GrRectd &rect);

	
	// Overwritten methods
	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleRightMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	virtual void handleRightMouseUp(const GrEvent &event) noexcept override;

	virtual void handleMouseEntered(const GrEvent &event) noexcept override;
	virtual void handleMouseExited(const GrEvent &event) noexcept override;
	virtual void handleMouseMoved(const GrEvent &event) noexcept override;

	virtual void handleKeyDown(const GrEvent &event) noexcept override;


	virtual void geometryChanged() noexcept override;


	//
	
	GrModularSynth *getModularSynth() const noexcept { return mSynth; }
	GrVec2d getMouseDownPos() const noexcept { return mMouseDownPos; }
	
	r32_t getScale() const noexcept { return mScale; }
	r32_t getDimFactor() const noexcept { return mDimFactor; }
	r32_t getWireStrokeWidth() const noexcept { return mWireWidth; }
	

	bool isModuleInEditor(GrSynthModule *module) noexcept { return module == mEditModule; }
	bool isConnectorInEditor(GrSynthConnector *connector) noexcept { return connector == mEditConnector; }
	bool isWireInEditor(GrSynthWire *wire) noexcept { return wire == mEditWire; }
	
	
	// Set

	void setSynth(GrModularSynth *synth) noexcept;
	bool setDestinationModule(GrSynthModule *module) noexcept;
	bool resetSourceModule() noexcept;
	bool resetDestinationModule() noexcept;
	
	
	//
	
	bool getWireBezier(GrSynthWire *wire, GrBezier &outBezier) const noexcept;
	
	void drawWires(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawNewWire(GrGraphicContext &gc, const GrVec2d &pos) noexcept;
	void drawModules(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawInputSelector(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	

	//
	
    void deselectAllModules() noexcept;
    void zoomSelectedModules() noexcept;
	void fitToView() noexcept;
	void removeSelectedModules() noexcept;
    
    //
    
    void alignModules(i32_t mode) noexcept;
	
	
	//
	
	void checkEditor() noexcept;
	void editSynth() noexcept;
	void editModule(GrSynthModule *module) noexcept;
	void editModuleConnector(GrSynthConnector *connector) noexcept;
	void editWire(GrSynthWire *wire) noexcept;

	
	//
	
	GrSynthWire *getWireAtPos(const GrVec2d pos, r32_t tolerance) noexcept;
	GrSynthWire *getWireCenterAtViewPos(const GrVec2d pos, r32_t radius) noexcept;

	
	//
	
	void buildInputSelector(GrSynthModule *sourceModule, GrSynthModule *destinationModule) noexcept;
	
	
	// Context sensitive menu
	
	GrMenu *buildContextMenu() noexcept;
	GrMenu *buildWireContextMenu() noexcept;

	static void _menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept;
	static void _wireMenuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept;
};



#endif  /* __GrModularSynthView_h__ */
