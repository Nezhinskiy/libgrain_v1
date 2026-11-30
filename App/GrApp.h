//
//  GrApp.h
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

/**
 *  @brief Grain Application.
 *
 */

#ifndef __GrApp_h__
#define __GrApp_h__


#include "Gr.h"
#include "GrOb.h"
#include "GrRect.h"
#include "GrColorSet.h"
#include "GrAudio.h"
#include "GrMessage.h"
#include "GrString.h"

#import <MetalKit/MetalKit.h>

#include <atomic>



// Forward declarations

class GrNetworkInterfaceInfo;
class GrScreen;
class GrLook;
class GrPanel;
class GrLUT1;
class GrRGBLUT1;
class GrIcon;
class GrImage;
class GrWindow;
class GrFont;
class GrCalendar;
class GrString;
class GrComponent;
class GrConfigFile;



class GrAppObject {		// TODO: What for? Check concept!

protected:
	char *mType = nullptr;
	char *mName = nullptr;
	void *mPtr = nullptr;
	
public:
	GrAppObject(const char *type, const char *name, void *ptr) noexcept;
	~GrAppObject() noexcept;
	
	void print() const noexcept;
	bool compareName(const char *name) const noexcept;
	gr_err_t sendMessage(const char *message, void *ref = nullptr) const noexcept;
};



class GrAppObjectManager {		// TODO: What for? Check concept!
	
protected:
	std::vector<GrAppObject *> mObjects;

public:
	GrAppObjectManager() noexcept;
	~GrAppObjectManager() noexcept;
	
	bool addObject(const char *type, const char *name, void *ptr) noexcept;
	GrAppObject *objectByName(const char *name) const noexcept;
	gr_err_t sendMessage(const char *name, const char *message, void *ref = nullptr) const noexcept;
};



typedef bool (*GrAppKeyAction)(u16_t keyCode, u32_t keyMask);



class GrApp : public GrOb {
    
public:
    
    enum class ReleaseStatus {
        Alpha = 0,			//!< During the development of the software, very early stage
        Beta,				//!< Intended for testing, limited user group
        ReleaseCandidate,	//!< Release candidate (rc), final testing version
        ReleaseFinal		//!< Final version
    };
    
    
    enum class ColorIndex {
        DefaultPaletteBG = 0,
        SelectionBGColor,
        SelectionFGColor,
        Signal,
        Deco1,
        
        FirstColor = DefaultPaletteBG,
        LastColor = Deco1
    };
    
    
    enum class IconIndex {
        TinyLeftArrow = 0,
        TinyRightArrow,
        TinyMinus,
        TinyPlus,
        PhotoWhiteBalanceDaylight,
        PhotoWhiteBalanceFlash,
        
        FirstIcon = TinyLeftArrow,
        LastIcon = PhotoWhiteBalanceFlash
    };
    
    
    enum {
        ICONS_COUNT = (i32_t)IconIndex::LastIcon + 1,
        MAX_SCREENS_COUNT = 32
    };
    
    
    
private:
    static GrApp *gInstance;
    
    i32_t mAppVersion = 0;
    GrString mAppVersionString;
    GrString mFrameworkVersionString;
    ReleaseStatus mReleaseStatus = ReleaseStatus::Alpha;
    
    gr_time_t mAppStartTime = 0;
    
    bool mBigEndian = true;
    i32_t mPhysicalCoresCount = 0;
    i32_t mLogicalCoresCount = 0;
    size_t mMemSize = 0;
    
    GrAppObjectManager mObjectManager;
    
    
    // File
    
    static GrString mDesktopDirPath;
    static GrString mDocumentDirPath;
    static GrString mAppSupportDirPath;
    
    static GrString mAppDataDirPath;
    
    
    // Debug
    
    bool mDebugMode = false;					// For debugging purposes, can be turned on/off
    bool mDebugInfoInViews = false;			// Can be used to display extra debugging information
    bool mDebugUiRect = false;
    bool mDebugTextRect = false;
    
    
    GrMessageList *mMessageList = nullptr;
    
    
    // Network
    
    bool mNetworkInterfaceInfosValid = false;
    i32_t mNetworkInterfaceCount = 0;
    GrNetworkInterfaceInfo **mNetworkInterfaceInfos = nullptr;
    
    
    // Colors
    
    r32_t mUiDisabledAlpha = 0.4f;
    CGColorSpaceRef mDeviceRGBColorSpace = nullptr;
    r32_t mDarkColorThreshold = 0.6f;
    GrColorSet mColorSet;
    
    GrRGBRamp mSpatialLocationColorRamp;

    
    // Fonts
    
    GrFont *mDefaultUiFont = nullptr;
    GrFont *mSmallUiFont = nullptr;
    GrFont *mTitleUiFont = nullptr;
    
    
    // Ioncs
    
    GrIcon *mIcons[ICONS_COUNT];
    
    
    // Screens
    
    i32_t mSmallestScreenIndex = -1;
    i32_t mLargestScreenIndex = -1;
    i32_t mTotalScreenPixelCount = 0;
    
    i32_t mScreenCount = 0;			// How many screens are available
    GrScreen *mScreens[MAX_SCREENS_COUNT];
    
    
    // Apple Metal
    
    id<MTLDevice> mMetalDevice = nullptr;
    
    
    // Keyboard
    
    GrAppKeyAction mKeyAction = nullptr;
    
    
    // Audio
    
    i32_t mAudioSampleRate = 44100;
    
    
    // User interface
    
    GrPanel *mAboutPanel = nullptr;
    
    GrLook *mLook = nullptr;					// Default look
    r32_t mDefaultCornerRadius = 4;
    gr_time_t mDoubleKlickTime = 250;			// 250 msec ~ 1/4 sec
    r32_t mScrollWheelSpeed = 4;
    
    GrImage *mColorWheelImage = nullptr;
    GrImage *mAudioLocationImage = nullptr;
    
    
    // FFMPEG
    
    u32_t mLibAVCodecVersion = 0;
    
    
    //
    
    GrCalendar *mCalendar = nullptr;
    GrLUT1 *mEnvelopeLUT = nullptr;
    
    std::vector<GrWindow *> mWindows;		// All windows are referenced here
    GrWindow *mKeyWindow = nullptr;
    GrComponent *mKeyComponent = nullptr;
    
    
    std::atomic<int> _mClassCounters[10];
    
    
private:
    GrApp(i32_t version, ReleaseStatus releaseStatus) noexcept;
    ~GrApp() noexcept;
    
    
    void _readConfiguration() noexcept;
    static void _readConfAction(GrConfigFile *file, void *infoPtr);
    void _readConfiguration(NSBundle *bundle) noexcept;
    
    
public:
    
    // GrOb
    
    virtual const char *className() const noexcept override { return "GrApp"; }
    
    virtual void print(FILE *stream = stdout) const override {
        
        fprintf(stream, "GrApp\n");
        fprintf(stream, "  mAppVersion: %d, %s\n", mAppVersion, mAppVersionString.utf8());
        fprintf(stream, "  mFrameworkVersionString: %s\n", mFrameworkVersionString.utf8());
        fprintf(stream, "  mReleaseStatus: %d\n", (i32_t)mReleaseStatus);
        fprintf(stream, "  mAppStartTime: %lld\n", mAppStartTime);
        fprintf(stream, "  mBigEndian: %d\n", mBigEndian);
        fprintf(stream, "  mPhysicalCoresCount: %d\n", mPhysicalCoresCount);
        fprintf(stream, "  mLogicalCoresCount: %d\n", mLogicalCoresCount);
        fprintf(stream, "  mMemSize: %zu, %zu GB\n", mMemSize, mMemSize >> 30);
    }
    
    
    static bool init(i32_t version, ReleaseStatus releaseStatus = ReleaseStatus::ReleaseFinal) noexcept;
    static bool canRun() noexcept { return gInstance != nullptr; }
    static GrApp *instance() noexcept { return gInstance; }
    static void exit() noexcept;
    
    static void checkFFMPEG() noexcept;
    
    static i32_t frameworkVersion() noexcept { return 10000; }
    static const GrString& frameworkVersionString() noexcept { return gInstance->mFrameworkVersionString; }
    
    static i32_t version() noexcept { return gInstance->mAppVersion; }
    static const GrString& versionString() noexcept { return gInstance->mAppVersionString; }
    static gr_time_t startTime() noexcept { return gInstance->mAppStartTime; }
    static bool isBigEndian() noexcept { return gInstance->mBigEndian; }
    static i32_t physicalCoresCount() noexcept { return gInstance->mPhysicalCoresCount; }
    static i32_t logicalCoresCount() noexcept { return gInstance->mLogicalCoresCount; }
    static size_t memSize() noexcept { return gInstance->mMemSize; }
    
    static const GrString& desktopDirPath() noexcept {
        if (mDesktopDirPath.isEmpty()) {
            NSArray *paths = NSSearchPathForDirectoriesInDomains(NSDesktopDirectory, NSUserDomainMask, YES);
            mDesktopDirPath = GrString([[paths objectAtIndex:0] UTF8String]);
        }
        return mDesktopDirPath;
    }
    
    static const GrString& documentsDirPath() noexcept {
        if (mDocumentDirPath.isEmpty()) {
            NSArray *paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
            mDocumentDirPath = GrString([[paths objectAtIndex:0] UTF8String]);
        }
        return mDocumentDirPath;
    }
    
    static const GrString& appSupportDirPath() noexcept {
        if (mAppSupportDirPath.isEmpty()) {
            NSArray *paths = NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory, NSUserDomainMask, YES);
            mDocumentDirPath = GrString([[paths objectAtIndex:0] UTF8String]);
        }
        return mAppSupportDirPath;
    }
    
    static void setAppDataDirPath(const GrString &dirPath) noexcept { mAppDataDirPath = dirPath; }
    static GrString& appDataDirPath() noexcept { return mAppDataDirPath; }
    
    static bool isDebugMode() noexcept { return gInstance->mDebugMode; }
    static bool isDebugInfoInViews() noexcept { return gInstance->mDebugInfoInViews; }
    static bool isDebugUiRect() noexcept { return gInstance->mDebugUiRect; }
    static bool isDebugTextRect() noexcept { return gInstance->mDebugTextRect; }
    
    static void setDebugMode(bool mode) noexcept { gInstance->mDebugMode = mode; }
    static void setDebugInfoInViews(bool flag) noexcept { gInstance->mDebugInfoInViews = flag; }
    static void setDebugUiRect(bool flag) noexcept { gInstance->mDebugUiRect = flag; }
    static void setDebugTextRect(bool flag) noexcept { gInstance->mDebugTextRect = flag; }
    
    static void addInfo(i32_t code, const char *text) noexcept { gInstance->mMessageList->addInfo(code, text); }
    static void addWarning(i32_t code, const char *text) noexcept { gInstance->mMessageList->addWarning(code, text); }
    static void addError(i32_t code, const char *text) noexcept { gInstance->mMessageList->addError(code, text); }
    static void addFatalError(i32_t code, const char *text) noexcept { gInstance->mMessageList->addFatalError(code, text); }
    
    static bool addObject(const char *type, const char *name, void *ptr) noexcept;
    static GrAppObject *objectByName(const char *name) noexcept;
    static gr_err_t sendMessageToObject(const char *name, const char *message, void *ref = nullptr) noexcept;
    
    
    // Network
    
    static i32_t networkInterfaceCount() noexcept { return gInstance->mNetworkInterfaceCount; }
    static GrNetworkInterfaceInfo *networkInterfaceInfoAtIndex(i32_t index) noexcept;
    static void updateNetworkInterfaceInfos() noexcept { gInstance->_updateNetworkInterfaceInfos(); }
    void _removeNetworkInterfaceInfos() noexcept;
    void _updateNetworkInterfaceInfos() noexcept;
    
    
    // Colors
    
    static r32_t uiDisabledAlpha() noexcept { return gInstance->mUiDisabledAlpha; }
    static r32_t uiDisabledAlpha(bool enabled) noexcept { return enabled ? 1 : gInstance->mUiDisabledAlpha; }
    static CGColorSpaceRef deviceRGBColorSpace() noexcept { return gInstance->mDeviceRGBColorSpace; }
    static r32_t darkColorThreshold() noexcept { return gInstance->mDarkColorThreshold; }
    static GrRGB uiColorByIndex(i32_t index) noexcept { return gInstance->mColorSet.colorAtIndex(index); }
    static void uiSetColorAtIndex(i32_t index, const GrRGB &color) noexcept {
        gInstance->mColorSet.setColor(index, color);
    }
    
    static i32_t uiColorIndexByName(const char *name) noexcept;

    static GrRGBRamp *spatialLocationColorRamp() noexcept { return &gInstance->mSpatialLocationColorRamp; }
    
    
    // Fonts
    
    static GrFont *defaultUiFont() noexcept { return gInstance->mDefaultUiFont; }
    static GrFont *smallUiFont() noexcept { return gInstance->mSmallUiFont; }
    static GrFont *titleUiFont() noexcept { return gInstance->mTitleUiFont; }
    
    static void listAllFonts() noexcept;
    static bool hasFont(const char *name) noexcept;
    static gr_err_t activateFont(const char *name, const char *extension) noexcept;
    static gr_err_t activateFrameworkFont(const char *name, const char *extension) noexcept;
    static gr_err_t activateFont(NSBundle *bundle, const char *name, const char *extension) noexcept;
    
    
    // Screen
    
    static i32_t updateScreenInfos() noexcept;
    static i32_t screenCount() noexcept;
    static GrScreen *mainScreen() noexcept;
    static GrScreen *screenAtIndex(i32_t index) noexcept;
    static GrScreen *smallestScreen() noexcept;
    static GrScreen *largestScreen() noexcept;
    static i32_t totalScreenPixelCount() noexcept;
    
    
    // Keyboard
    
    static void setKeyAction(GrAppKeyAction action) noexcept { gInstance->mKeyAction = action; }
    
    static bool areKeysPressed();
    static bool isKeyPressed(i32_t asciiCode);
    static bool areModifierKeysPressed(u32_t keyMask);

    
    // Audio
    
    static i32_t audioSampleRate() noexcept { return gInstance->mAudioSampleRate; }
    static void setAudioSampleRate(i32_t sampleRate) noexcept { gInstance->mAudioSampleRate = Gr::clampInt32(sampleRate, 1, GrAudio::MAX_SAMPLE_RATE); }
    
    
    // User interface
    
    static GrLook *lookPtr() noexcept { return gInstance->mLook; }
    static r32_t defaultCornerRadius() noexcept { return gInstance->mDefaultCornerRadius; }
    static r32_t scrollWheelSpeed() noexcept { return gInstance->mScrollWheelSpeed; }
    static gr_time_t doubleKlickTime() noexcept { return gInstance->mDoubleKlickTime; }
    
    
    static NSBundle *nsFrameworkBundle() noexcept;
    
    
    static GrIcon *iconByIndex(GrApp::IconIndex index) noexcept;
    
    static GrCalendar *calendar() noexcept { return gInstance->mCalendar; }
    
    static GrLUT1 *envelopeLUT() noexcept;
    
    static void activate() noexcept;
    
    static GrImage *colorWheelImage() noexcept;
    static GrImage *audioLocationImage() noexcept;
    
    static bool hasComponent(GrComponent *component) noexcept { return gInstance->_windowForComponent(component) != nullptr; }
    GrWindow *windowForComponent(GrComponent *component) noexcept { return gInstance->_windowForComponent(component); }
    GrWindow *_windowForComponent(const GrComponent *component) const noexcept;
    
    
    
    // Apple Metal
    
    static bool checkMetal();
    static id<MTLDevice> metalDevice() {
        GrApp::checkMetal();
        return gInstance->mMetalDevice;
    }
    
    
    // Window
    
    static void setAboutPanel(GrPanel *panel) noexcept;
    static void showAboutPanel() noexcept;
    
    static i32_t windowCount() noexcept { return (i32_t)gInstance->mWindows.size(); }
    static GrWindow *_addWindow(GrWindow *window) noexcept;
    static GrWindow *addWindow(const char *title) noexcept;
    static GrWindow *addWindow(const char *title, const GrRectd &rect, u32_t windowStyle, GrScreen *screen = nullptr) noexcept;
    static GrWindow *addPanelWindow() noexcept;
    static void removeWindow(GrWindow *window) noexcept;
    
    
    static void setKeyWindow(GrWindow *window) noexcept;
    static void allWindowsNeedsDisplay() noexcept;
    
    
    // Debug
    
    static void toggleDebugInfoInViewsAction(GrComponent *component, i32_t tag, void *infoPtr) noexcept;
    
    
    // User Defaults
    
    static bool userDefaultGetInt32(const GrString &key, i32_t &outValue) noexcept;
    static bool userDefaultGetString(const GrString &key, GrString &outString) noexcept;
    
    static void userDefaultSetInt32(const GrString &key, i32_t value) noexcept;
    static void userDefaultSetStr(const GrString &key, const char *str) noexcept;
    static void userDefaultSetString(const GrString &key, const GrString &string) noexcept;
    
    
    //
  
    static void counterPrint(i32_t index, FILE *stream = stderr) {
        // TODO:!!!!
        fprintf(stream, "GrApp counteer[%d]: %d\n", index, gInstance->_mClassCounters[index].load(std::memory_order_relaxed));
    }

    static void counterIncrease(i32_t index) {
        // TODO:!!!!
        gInstance->_mClassCounters[index].fetch_add(1, std::memory_order_relaxed);
    }

    static void counterDecrease(i32_t index) {
        // TODO:!!!!
        gInstance->_mClassCounters[index].fetch_sub(1, std::memory_order_relaxed);
    }

};



#endif  /* __GrApp_h__ */

