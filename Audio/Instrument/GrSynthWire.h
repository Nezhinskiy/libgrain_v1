//
//  GrSynthWire.h
//  GrLib
//
//  Created by Roald Christesen on 17.08.16.
//

#ifndef __GrSynthWire_h__
#define __GrSynthWire_h__

#include "GrRefOb.h"
#include "GrFile.h"
#include "GrView.h"
#include "GrFlags.h"



class GrModularSynth;
class GrSynthModule;
class GrSynthEditor;
class GrBezier;



class GrSynthWire : public GrRefOb {
	
public:
	enum {
		FLAG_HIDDEN = 0x1 << 0,
		FLAG_SELECTED = 0x1 << 1,
		FLAG_HIGHLIGTED = 0x1 << 2,
		FLAG_LOCKED = 0x1 << 3,
		FLAG_MUTED = 0x1 << 4,
        FLAG_DISRUPTED = 0x1 << 5,
        FLAG_MARK_TO_REMOVE = 0x1 << 6
	};


protected:
	GrView *mInstrumentView = nullptr;

	GrSynthModule *mSource = nullptr;
	GrSynthModule *mDestination = nullptr;
	i32_t mSourceConnectorIndex = -1;
	i32_t mDestinationConnectorIndex = -1;
	GrFlags mFlags;
    i32_t mTempData[4];     // For temporary use, for example when reading data fom file
	

	static GrSynthEditor *gEditor;


public:
	GrSynthWire() noexcept;
	GrSynthWire(GrSynthModule *source, GrSynthModule *destination, i32_t sourceConnectorIndex, i32_t destinationConnectorIndex) noexcept;
	GrSynthWire(const GrSynthWire *wireDescription) noexcept;
	virtual ~GrSynthWire() noexcept;

	void _init() noexcept;
	virtual const char *className() const noexcept override { return "GrSynthWire"; }

	void setInstrumentView(GrView *view) noexcept { mInstrumentView = view; }
	GrView *getInstrumentView() noexcept { return mInstrumentView; }
	
	GrSynthModule *getSource() const noexcept { return mSource; }
	GrSynthModule *getDestination() const noexcept { return mDestination; }
	i32_t getSourceConnectorIndex() const noexcept { return mSourceConnectorIndex; }
	i32_t getDestinationConnectorIndex() const noexcept { return mDestinationConnectorIndex; }
	bool getLine(GrLined &outLine) const noexcept;
	bool getBezier(GrBezier &outBezier) const noexcept;
	GrRGB getColor() const noexcept;
	
	bool hasBothModules() const noexcept;
	bool isOscillatorSource() const noexcept;
	bool isPlugable() const noexcept;
	bool sourceHasOutput(i32_t outputID) const noexcept;
	bool destinationHasInput(i32_t inputID) const noexcept;
	
	bool same(const GrSynthWire *wireDescription) const noexcept;
	bool same(GrSynthModule *source, GrSynthModule *destination, i32_t sourceConnectorIndex, i32_t destinationConnectorIndex) const noexcept;
	bool sameDestination(GrSynthModule *destination, i32_t destinationConnectorIndex) const noexcept;

 
	//

	void instrumentChanged() noexcept;
	

	// Flags
	
	void setFlags(GrFlags flags) noexcept {
		if (mFlags != flags) {
			mFlags = flags;
			instrumentChanged();
		}
	}

	bool isVisible() const noexcept { return !mFlags.hasFlag(FLAG_HIDDEN); }
	void hide() noexcept { mFlags.setFlags(FLAG_HIDDEN); }
	void show() noexcept { mFlags.removeFlags(FLAG_HIDDEN); }
	
	bool isSelected() const noexcept { return mFlags.hasFlag(FLAG_SELECTED); }
	void select() noexcept { mFlags.setFlags(FLAG_SELECTED); }
	void deselect() noexcept { mFlags.removeFlags(FLAG_SELECTED); }
	
	bool isHighlighted() const noexcept { return mFlags.hasFlag(FLAG_HIGHLIGTED); }
	void highlight() noexcept { mFlags.setFlags(FLAG_HIGHLIGTED); }
	void dehighlight() noexcept { mFlags.removeFlags(FLAG_HIGHLIGTED); }
	
	bool isLocked() const noexcept { return mFlags.hasFlag(FLAG_LOCKED); }
	void lock() noexcept { mFlags.setFlags(FLAG_LOCKED); }
	void unlock() noexcept { mFlags.removeFlags(FLAG_LOCKED); }
	void toggleLock() noexcept { mFlags.toggleFlags(FLAG_LOCKED); }

	bool isMuted() const noexcept { return mFlags.hasFlag(FLAG_MUTED); }
	void mute() noexcept { if (mFlags.setFlags(FLAG_MUTED)) instrumentChanged(); }
	void unmute() noexcept { if (mFlags.removeFlags(FLAG_MUTED)) instrumentChanged(); }
	void toggleMute() noexcept { mFlags.toggleFlags(FLAG_MUTED); instrumentChanged(); }

    void markToRemove() noexcept { mFlags.setFlags(FLAG_MARK_TO_REMOVE); }
    bool isMarkedToRemove() noexcept { return mFlags.hasFlag(FLAG_MARK_TO_REMOVE); }


	//
	
	static bool isPlugable(const GrSynthWire *wireDescription) noexcept;
	static GrSynthWire *plug(const GrSynthWire *wireDescription) noexcept;
	
	void moduleConnect() noexcept;
	
	
	// UI
	
	bool hit(const GrVec2d &pos, r32_t tolerance, r32_t *outDistance) const noexcept;
	bool hit(const GrRectd &rect) const noexcept;
	bool hitCenter(const GrVec2d &pos, r32_t radius) const noexcept;

    
    // Data file

    virtual void saveData(GrFile *file);
    virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept override;

    
	virtual GrView *getEditorView() noexcept;
};



#endif
