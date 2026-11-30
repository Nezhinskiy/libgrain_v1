//
//  GrApp.cpp
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#include "GrApp.h"
#include "GrHardware.h"
#include "GrScreen.h"
#include "GrLook.h"
#include "GrPanel.h"
#include "GrWindow.h"
#include "GrView.h"
#include "GrAudio.h"
#include "GrFont.h"
#include "GrIcon.h"
#include "GrImage.h"
#include "GrLUT1.h"
#include "GrFile.h"
#include "GrConfigFile.h"
#include "GrCalendar.h"
#include "GrYUV.h"
#include "GrCIEXYZ.h"
#include "GrMessage.h"
#include "GrString.h"
#include "GrComponent.h"
#include "GrModularSynth.h"

#import <SystemConfiguration/SCDynamicStore.h>

#include <IOKit/hidsystem/ev_keymap.h>
#include <IOKit/hidsystem/IOHIDLib.h>
#include <IOKit/hid/IOHIDManager.h>
#include <IOKit/hid/IOHIDValue.h>




GrApp *GrApp::gInstance = nullptr;
GrString GrApp::mDesktopDirPath;
GrString GrApp::mDocumentDirPath;
GrString GrApp::mAppSupportDirPath;
GrString GrApp::mAppDataDirPath;



/*
 *	GrAppObject
 *
 ********************************************************************************/


GrAppObject::GrAppObject(const char *type, const char *name, void *ptr) noexcept {

	mType = strdup(type);
	mName = strdup(name);
	mPtr = ptr;
}



GrAppObject::~GrAppObject() noexcept {

	free(mType);
	free(mName);
}



void GrAppObject::print() const noexcept {

	printf("Type: %s, name: %s, ptr: %ld\n", mType, mName, (long)mPtr);
}



bool GrAppObject::compareName(const char *name) const noexcept {
	
	return strcmp(name, mName) == 0;
}



gr_err_t GrAppObject::sendMessage(const char *message, void *ref) const noexcept {

	if (GrOb *ob = (GrOb *)mPtr) {
		return ob->receiveMessage(message, ref);
	}
	
	return Gr::ERR_SPECIFIC;
}



/*
 *	GrAppObjectManager
 *
 ********************************************************************************/


GrAppObjectManager::GrAppObjectManager() noexcept {
	
    mObjects.reserve(128);
}



GrAppObjectManager::~GrAppObjectManager() noexcept {
    
}



bool GrAppObjectManager::addObject(const char *type, const char *name, void *ptr) noexcept {

    GrAppObject *object = nullptr;

    try {
        object = new GrAppObject(type, name, ptr);
        Gr::exc(object == nullptr, Gr::ERR_MEM_CANT_ALLOCATE);
        mObjects.push_back(object);
    }
    catch (gr_err_t excValue) {
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        delete object;
        object = nullptr;
    }

    return object != nullptr;
}



GrAppObject *GrAppObjectManager::objectByName(const char *name) const noexcept {
	
	if (name) {
        for (auto &o : mObjects) {
			if (o->compareName(name)) {
				return o;
			}
		}
	}
	
	return nullptr;
}



gr_err_t GrAppObjectManager::sendMessage(const char *name, const char *message, void *ref) const noexcept {
	
	if (GrAppObject *object = GrAppObjectManager::objectByName(name)) {
		return object->sendMessage(message, ref);
	}
	
	return Gr::ERR_SPECIFIC;
}



/*
 *	GrApp
 *
 ********************************************************************************/


GrApp::GrApp(i32_t version, ReleaseStatus releaseStatus) noexcept : GrOb() {
	
	if (GrApp::gInstance)	// Prevent multiple instantiation.
		return;


    gInstance = this;

	// Important: Initialize static tables first!

	Gr::init();
	
    
	mAppStartTime = Gr::timeStamp();

	mBigEndian = CFByteOrderGetCurrent() == CFByteOrderBigEndian;
	mPhysicalCoresCount = Gr_HardwarePhysicalCores();
	mLogicalCoresCount = Gr_HardwareLogicalCores();
	mMemSize = Gr_HardwareMemSize();
	
    
    // Network.

	mAppVersion = version;
	mReleaseStatus = releaseStatus;


	// Build version string.

    mFrameworkVersionString = "1.0.0 alpha";

	i32_t main = version / 10000;
	i32_t temp = version - main * 10000;
	i32_t sub1 = temp / 100;
	i32_t sub2 = temp - sub1 * 100;
    mAppVersionString.setFormatted(100, "%d.%d.%d", main, sub1, sub2);


	// Colors.
	
	mColorSet.initUiColors();

    _readConfiguration();

    // At this stage, user defined colors are ready and can be used.

    mSpatialLocationColorRamp.addSpot(uiColorByIndex(Gr::UI_COLOR_POS_CIRCLE_1));
    mSpatialLocationColorRamp.addSpot(uiColorByIndex(Gr::UI_COLOR_POS_CIRCLE_2));
    mSpatialLocationColorRamp.addSpot(uiColorByIndex(Gr::UI_COLOR_POS_CIRCLE_3));
    mSpatialLocationColorRamp.addSpot(uiColorByIndex(Gr::UI_COLOR_POS_CIRCLE_4));


	// Fonts

    if (mDefaultUiFont == nullptr) {
        mDefaultUiFont = new GrFont(13);
    }

    if (mSmallUiFont == nullptr) {
        mSmallUiFont = new GrFont(11);
    }

    if (mTitleUiFont == nullptr) {
        mTitleUiFont = new GrFont(18);
    }

	
	mDeviceRGBColorSpace = CGColorSpaceCreateDeviceRGB();


	// Icons

	Gr::clearPtr((void **)mIcons, ICONS_COUNT);

	
	// Screens

	Gr::clearPtr((void **)mScreens, MAX_SCREENS_COUNT);

	
	// Windows
	
	mWindows.reserve(32);


	// Ui

	mLook = new GrLook();

	
	// Calendar

	mCalendar = new GrCalendar();

	
	// Audio

	GrAudio::_init();


    //

    [NSEvent addLocalMonitorForEventsMatchingMask:(NSEventMaskKeyDown)
										  handler:^NSEvent *(NSEvent *nsEvent) {
		if (GrApp::gInstance) {
			if (GrApp::gInstance->mKeyAction) {
				if ([nsEvent type] == NSEventTypeKeyDown) {
                    if (GrApp::gInstance->mKeyAction([nsEvent keyCode], GrEvent::_keyMaskFromNSEvent(nsEvent))) {
                        // Event was handled, return nil to consume it.
                        return nil;
                    }
				}
			}
		}

        // Return the event to allow the system to continue processing it.
        return nsEvent;
	}];

    mMessageList = new GrMessageList();
}



GrApp::~GrApp() noexcept {

    /* TODO: !
	if (Py_IsInitialized()) {
		Py_Finalize();
	}
     */

	
	// TODO: Release all(!) resources

	
	for (i32_t i = 0; i < ICONS_COUNT; i++) {
		delete mIcons[i];
	}

	
	for (i32_t i = 0; i < MAX_SCREENS_COUNT; i++) {
		delete mScreens[i];
	}


	delete mColorWheelImage;
	delete mAudioLocationImage;
	

	delete mCalendar;
	

	GrAudio::_exit();
    
    
    delete mMessageList;
}



bool GrApp::init(i32_t version, ReleaseStatus releaseStatus) noexcept {
	
	new GrApp(version, releaseStatus);
	return canRun();
}



void GrApp::exit() noexcept {
	
	if (gInstance)
		delete gInstance;

	gInstance = nullptr;
}



void GrApp::checkFFMPEG() noexcept {

    /* Todo
	if (gInstance) {
		if (gInstance->mLibAVCodecVersion == 0) {
			gInstance->mLibAVCodecVersion = avcodec_version();
			av_register_all();	// TODO: deprecated, works without?
			avcodec_register_all();
		}
	}
     */
}



void GrApp::_readConfiguration() noexcept {

    // Try to read from main bundle of GrainLib Framework.
    GrApp::_readConfiguration(GrApp::nsFrameworkBundle());

    // Try to read from main bundle of application.
    GrApp::_readConfiguration([NSBundle mainBundle]);
}



/**
 *  @brief Handle one line of a configuration file.
 */
void GrApp::_readConfAction(GrConfigFile *file, void *infoPtr) {

    auto app = (GrApp *)infoPtr;
    
    if (app != nullptr) {
        if (file->actionType() == GrConfigFile::ActionType::OpenGroup) {
        }
        else if (file->actionType() == GrConfigFile::ActionType::CloseGroup) {
        }
        else if (file->actionType() == GrConfigFile::ActionType::SetParam) {

            std::cout << "groupName: " << file->groupName() << std::endl;

            if (file->isGroupName("ui-color")) {
                i32_t colorIndex = uiColorIndexByName(file->paramName().utf8());
                std::cout << colorIndex << ": " << file->paramName() << std::endl;
                if (colorIndex >= 0) {
                    GrApp::uiSetColorAtIndex(colorIndex, GrRGB(file->paramValue()));
                }
            }
            else if (file->isGroupName("audio")) {
                if (file->isParamName("sample-rate")) {
                    app->setAudioSampleRate(file->paramValue().int32());
                }
            }
            else if (file->isGroupName("modular-synth")) {
                GrModularSynth::setConfigParam(file);
            }
            else {
                if (file->isParamName("default-ui-font")) {
                    app->mDefaultUiFont = new GrFont(file->paramValue());
                }
                else if (file->isParamName("small-ui-font")) {
                    app->mSmallUiFont = new GrFont(file->paramValue());
                }
                else if (file->isParamName("title-ui-font")) {
                    app->mTitleUiFont = new GrFont(file->paramValue());
                }
            }
        }
    }
}



void GrApp::_readConfiguration(NSBundle *nsBundle) noexcept {

	NSString *nsFilePath = [nsBundle pathForResource:@"grain" ofType:@"conf"];

    if (nsFilePath != nil) {
        
        gr_err_t errCode = Gr::SUCCESS;
        GrConfigFile *configFile = nullptr;

        try {
            configFile = new GrConfigFile([nsFilePath UTF8String]);
            configFile->setLineAction(_readConfAction, this);
            configFile->enableGlobalParameterHandling();    // Handle all parameters, incl. globals.
            configFile->execute();
            configFile->close();
        }
        catch (gr_err_t excValue) {
            if (excValue != Gr::ERR_FILE_NO_MORE_DATA_TO_READ) {
                errCode = excValue;
            }
        }
         
        delete configFile;
    }
}



/*
 *	Debug
 *
 ********************************************************************************/


bool GrApp::addObject(const char *type, const char *name, void *ptr) noexcept {
	
	return gInstance->mObjectManager.addObject(type, name, ptr);
}



GrAppObject *GrApp::objectByName(const char *name) noexcept {
	
	return gInstance->mObjectManager.objectByName(name);
}



gr_err_t GrApp::sendMessageToObject(const char *name, const char *message, void *ref) noexcept {
	
	return gInstance->mObjectManager.sendMessage(name, message, ref);
}



/*
 *	Network
 *
 ********************************************************************************/


GrNetworkInterfaceInfo *GrApp::networkInterfaceInfoAtIndex(i32_t index) noexcept {

	if (gInstance->mNetworkInterfaceInfosValid &&
		index >= 0 && index < gInstance->mNetworkInterfaceCount &&
		gInstance->mNetworkInterfaceInfos)
		return gInstance->mNetworkInterfaceInfos[index];
	return nullptr;
}



void GrApp::_removeNetworkInterfaceInfos() noexcept {
	
	if (mNetworkInterfaceInfos) {
		for (i32_t i = 0; i < mNetworkInterfaceCount; i++) {
			GrNetworkInterfaceInfo *info = networkInterfaceInfoAtIndex(i);
			delete info;
		}

		free(mNetworkInterfaceInfos);
		mNetworkInterfaceInfosValid = false;
		mNetworkInterfaceInfos = nullptr;
		mNetworkInterfaceCount = 0;
	}
}



void GrApp::_updateNetworkInterfaceInfos() noexcept {
	
	_removeNetworkInterfaceInfos();

	
	SCDynamicStoreRef storeRef = SCDynamicStoreCreate(NULL, (CFStringRef)@"FindCurrentInterfaceIpMac", NULL, NULL);
	CFPropertyListRef global = SCDynamicStoreCopyValue(storeRef, CFSTR("State:/Network/Interface"));
	NSDictionary *primaryInterface = [(__bridge NSDictionary *)global valueForKey:@"Interfaces"];
	
	
	mNetworkInterfaceCount = (i32_t)[primaryInterface count];
	if (mNetworkInterfaceCount > 0) {

		mNetworkInterfaceInfos = (GrNetworkInterfaceInfo **)calloc(mNetworkInterfaceCount, sizeof(GrNetworkInterfaceInfo *));
		
		if (!mNetworkInterfaceInfos) {
			mNetworkInterfaceInfosValid = false;
			mNetworkInterfaceCount = 0;
			return;
		}


		i32_t index = 0;
		for (NSString *item in primaryInterface) {
			mNetworkInterfaceInfos[index] = new GrNetworkInterfaceInfo((const char *)[item UTF8String]);
			if (mNetworkInterfaceInfos[index]) {
				GrNetworkInterfaceInfo *info = mNetworkInterfaceInfos[index];

				Gr_GetInterfaceIPAddr((char *)[item UTF8String], (u8_t *)info->getIPAddrPtr());
				Gr_GetInterfaceMACAddr((char *)[item UTF8String], (u8_t *)info->getMACAddrPtr());
			}

			
			index++;
			if (index >= mNetworkInterfaceCount)
				break;
		}
		
		mNetworkInterfaceInfosValid = true;
	}
	
	
	CFRelease(storeRef);
}



/*
 *  Colors
 *
 ********************************************************************************/


i32_t GrApp::uiColorIndexByName(const char *name) noexcept {

    GrKeyValue items[] = {
        { "view", Gr::UI_COLOR_VIEW },
        { "label", Gr::UI_COLOR_LABEL },
        { "line", Gr::UI_COLOR_LINE },
        { "frame", Gr::UI_COLOR_FOCUS_FRAME },
        { "bg", Gr::UI_COLOR_BG },
        { "bg-selected", Gr::UI_COLOR_BG_SELECTED },
        { "bg-highlighted", Gr::UI_COLOR_BG_HIGHLIGHTED },
        { "bg-selected-highlighted", Gr::UI_COLOR_BG_SELECTED_HIGHLIGHTED },
        { "fg", Gr::UI_COLOR_FG },
        { "fg-selected", Gr::UI_COLOR_FG_SELECTED },
        { "fg-highlighted", Gr::UI_COLOR_FG_HIGHLIGHTED },
        { "fg-selected-highlighted", Gr::UI_COLOR_FG_SELECTED_HIGHLIGHTED },
        { "textfield-bg", Gr::UI_COLOR_TEXTFIELD_BG },
        { "textfield-bg-focused", Gr::UI_COLOR_TEXTFIELD_BG_FOCUSED },
        { "textfield-bg-selected", Gr::UI_COLOR_TEXTFIELD_BG_SELECTED },
        { "textfield-fg", Gr::UI_COLOR_TEXTFIELD_FG },
        { "textfield-fg-focused", Gr::UI_COLOR_TEXTFIELD_FG_FOCUSED },
        { "textfield-fg-selected", Gr::UI_COLOR_TEXTFIELD_FG_SELECTED },
        { "textfield-ibeam", Gr::UI_COLOR_TEXTFIELD_IBEAM },
        { "title-bg", Gr::UI_COLOR_TITLE_BG },
        { "title-bg-selected", Gr::UI_COLOR_TITLE_BG_SELECTED },
        { "title-bg-highlighted", Gr::UI_COLOR_TITLE_BG_HIGHLIGHTED },
        { "title-bg-selected-highlighted", Gr::UI_COLOR_TITLE_BG_SELECTED_HIGHLIGHTED },
        { "title-bg-disabled", Gr::UI_COLOR_TITLE_BG_DISBALED },
        { "title-bg-selected-disabled", Gr::UI_COLOR_TITLE_BG_SELECTED_DISBALED },
        { "title", Gr::UI_COLOR_TITLE_FG },
        { "title-selected", Gr::UI_COLOR_TITLE_FG_SELECTED },
        { "title-highligted", Gr::UI_COLOR_TITLE_FG_HIGHLIGHTED },
        { "title-selected-highlighted", Gr::UI_COLOR_TITLE_FG_SELECTED_HIGHLIGHTED },
        { "title-disabled", Gr::UI_COLOR_TITLE_FG_DISBALED },
        { "title-selected-disabled", Gr::UI_COLOR_TITLE_FG_SELECTED_DISBALED },
        { "marker", Gr::UI_COLOR_MARKER },
        { "switch", Gr::UI_COLOR_SWITCH },
        { "switch-selected", Gr::UI_COLOR_SWITCH_SELECTED },
        { "switch-highlighted", Gr::UI_COLOR_SWITCH_HIGHLIGHTED },
        { "switch-selected-highlighted", Gr::UI_COLOR_SWITCH_SELECTED_HIGHLIGHTED },
        { "track", Gr::UI_COLOR_TRACK },
        { "handle", Gr::UI_COLOR_HANDLE },
        { "indicator", Gr::UI_COLOR_INDICATOR },
        { "editor-bg", Gr::UI_COLOR_EDITOR_BG },
        { "editor-fg", Gr::UI_COLOR_EDITOR_FG },
        { "editor-color1", Gr::UI_COLOR_EDITOR_COLOR1 },
        { "editor-color2", Gr::UI_COLOR_EDITOR_COLOR2 },
        { "grid", Gr::UI_COLOR_GRID },
        { "subgrid", Gr::UI_COLOR_SUBGRID },
        { "display-bg", Gr::UI_COLOR_DISPLAY_BG },
        { "display-text", Gr::UI_COLOR_DISPLAY_TEXT },
        { "display-border", Gr::UI_COLOR_DISPLAY_BORDER },
        { "wave-bg", Gr::UI_COLOR_WAVE_BG },
        { "wave-bg-selected", Gr::UI_COLOR_WAVE_BG_SELECTED },
        { "wave", Gr::UI_COLOR_WAVE },
        { "element-default", Gr::UI_COLOR_ELEMENT_DEFAULT },
        { "pos-circle-1", Gr::UI_COLOR_POS_CIRCLE_1 },
        { "pos-circle-2", Gr::UI_COLOR_POS_CIRCLE_2 },
        { "pos-circle-3", Gr::UI_COLOR_POS_CIRCLE_3 },
        { "pos-circle-4", Gr::UI_COLOR_POS_CIRCLE_4 },
        { "intensity-ramp-1", Gr::UI_COLOR_INTENSITY_RAMP_1 },
        { "intensity-ramp-2", Gr::UI_COLOR_INTENSITY_RAMP_2 },
        { "intensity-ramp-3", Gr::UI_COLOR_INTENSITY_RAMP_3 },
        { "intensity-ramp-4", Gr::UI_COLOR_INTENSITY_RAMP_4 },
        { "elevation-ramp-1", Gr::UI_COLOR_ELEVATION_RAMP_1 },
        { "elevation-ramp-2", Gr::UI_COLOR_ELEVATION_RAMP_2 },
        { "elevation-ramp-3", Gr::UI_COLOR_ELEVATION_RAMP_3 },
        { nullptr },
    };
    
    return Gr::valueForKey(name, items);
}



/*
 *  Fonts
 *
 ********************************************************************************/


void GrApp::listAllFonts() noexcept {

	NSFontManager *fontManager = [NSFontManager sharedFontManager];
	NSArray *fontsArray = [fontManager availableFonts];
	
	NSLog(@"Number of active fonts: %lu", [fontsArray count]);
	
	int i = 0;
	for (id name in fontsArray) {
		if (name != nil)
			printf("%d: %s\n", i, [name UTF8String]);
		i++;
	}
	
	[fontsArray release];
}



bool GrApp::hasFont(const char *name) noexcept {

	NSArray *fonts = [[NSFontManager sharedFontManager] availableFonts];
	return [fonts containsObject:[NSString stringWithUTF8String:name]];
}


gr_err_t GrApp::activateFont(const char *name, const char *extension) noexcept {
	
	return GrApp::activateFont([NSBundle mainBundle], name, extension);
}



gr_err_t GrApp::activateFrameworkFont(const char *name, const char *extension) noexcept {

	return GrApp::activateFont(nsFrameworkBundle(), name, extension);
}



gr_err_t GrApp::activateFont(NSBundle *bundle, const char *name, const char *extension) noexcept {
	
	if (hasFont(name))
		return Gr::SUCCESS;

	NSURL *fontURL = [bundle URLForResource:[NSString stringWithUTF8String:name]
							  withExtension:[NSString stringWithUTF8String:extension]];
	if (fontURL == nil)
		return Gr::ERR_RESOURCE_NOT_FOUND;
	
	if (!CTFontManagerIsSupportedFont((__bridge CFURLRef)fontURL))
		return Gr::ERR_UNSUPPORTED_APP_FONT;
	
	CFErrorRef error;
	if (!CTFontManagerRegisterFontsForURL((__bridge CFURLRef)fontURL, kCTFontManagerScopeProcess, &error)) {
		CFShow(error);
		return Gr::ERR_UNABLE_TO_REGISTER_APP_FONT;
	}
	
	return Gr::SUCCESS;
}



/*
 *	Screen
 *
 ********************************************************************************/


i32_t GrApp::updateScreenInfos() noexcept {

	if (gInstance->mScreenCount > 0)
		return gInstance->mScreenCount;

	NSArray *screenArray = [NSScreen screens];
	gInstance->mScreenCount = (i32_t)[screenArray count];

	if (gInstance->mScreenCount > MAX_SCREENS_COUNT)
		gInstance->mScreenCount = MAX_SCREENS_COUNT;


	if (gInstance->mScreenCount > 0) {

		gInstance->mSmallestScreenIndex = -1;	// Undefined
		gInstance->mLargestScreenIndex = -1;	// Undefined
		gInstance->mTotalScreenPixelCount = 0;

		i32_t minPixelCount = INT32_MAX;
		i32_t maxPixelCount = INT32_MIN;
		i32_t currPixelCount = 0;

		for (i32_t i = 0; i < gInstance->mScreenCount; i++) {
			
			if (!gInstance->mScreens[i])
				gInstance->mScreens[i] = new GrScreen();

			GrScreen *screen = gInstance->mScreens[i];
				
			NSScreen *nsScreen = [screenArray objectAtIndex:(NSUInteger)i];
			NSRect nsScreenRect = [nsScreen frame];
			NSRect nsVisibleRect = [nsScreen visibleFrame];

			screen->mWidth = nsScreenRect.size.width;
			screen->mHeight = nsScreenRect.size.height;
			screen->mVisibleWidth = nsVisibleRect.size.width;
			screen->mVisibleHeight = nsVisibleRect.size.height;
			screen->mNSScreen = nsScreen;
				
			currPixelCount = screen->getPixelCount();
			if (currPixelCount > maxPixelCount) {
				maxPixelCount = currPixelCount;
				gInstance->mLargestScreenIndex = i;
			}
			if (currPixelCount < minPixelCount) {
				minPixelCount = currPixelCount;
				gInstance->mSmallestScreenIndex = i;
			}
				
			gInstance->mTotalScreenPixelCount += currPixelCount;
		}
	}

	return gInstance->mScreenCount;
}



i32_t GrApp::screenCount() noexcept {
	
	GrApp::updateScreenInfos();
	return gInstance->mScreenCount;
}



GrScreen *GrApp::smallestScreen() noexcept {
	
	return GrApp::screenAtIndex(gInstance->mSmallestScreenIndex);
}



GrScreen *GrApp::largestScreen() noexcept {
	
	return GrApp::screenAtIndex(gInstance->mLargestScreenIndex);
}



i32_t GrApp::totalScreenPixelCount() noexcept {
	
	GrApp::updateScreenInfos();
	return gInstance->mTotalScreenPixelCount;
}



GrScreen *GrApp::mainScreen() noexcept {
	
	return GrApp::screenAtIndex(0);
}



GrScreen *GrApp::screenAtIndex(i32_t index) noexcept {

	GrApp::updateScreenInfos();
	return index < 0 || index >= gInstance->mScreenCount ? nullptr : gInstance->mScreens[index];
}



bool GrApp::areKeysPressed() {

    // Define the key codes for the desired keys (e.g., 'A' and 'B' keys)
    CGKeyCode keyCodes[] = { 8 };
    int numKeys = sizeof(keyCodes) / sizeof(keyCodes[0]);

    // Check if all specified keys are pressed
    for (int i = 0; i < numKeys; ++i) {
        if (!isKeyPressed(keyCodes[i])) {
            return false;
        }
    }

    return true;
}



bool GrApp::isKeyPressed(i32_t asciiCode) {
    
    printf("GrApp::isKeyPressed asciiCode: %d", asciiCode);

    CGKeyCode keyCode = 0;  // TODO:!!!!! Convert ASCII to CGKeyCode
    // Create an event source and get the current keyboard state
    CGEventSourceRef source = CGEventSourceCreate(kCGEventSourceStateHIDSystemState);
    CGEventRef event = CGEventCreateKeyboardEvent(source, keyCode, true);
    CGEventFlags state = CGEventGetFlags(event);

    // Check if the specified key is pressed
    printf(", state: 0x%llx\n", state);
    bool pressed = (state & kCGEventFlagMaskAlphaShift) != 0;
    printf(", pressed: %d\n", pressed);

    CFRelease(source);
    CFRelease(event);

    return pressed;
}



bool GrApp::areModifierKeysPressed(u32_t keyMask) {

    CGEventFlags modifierFlags = GrEvent::_keyMaskToCGEventFlags(keyMask);

    // Create an event source and get the current keyboard state
    CGEventSourceRef source = CGEventSourceCreate(kCGEventSourceStateHIDSystemState);
    CGEventRef event = CGEventCreateKeyboardEvent(source, (CGKeyCode)0, true); // Using a dummy key code
    CGEventFlags state = CGEventGetFlags(event);

    // Check if the specified modifier keys are pressed
    bool pressed = (state & modifierFlags) == modifierFlags;

    CFRelease(source);
    CFRelease(event);

    return pressed;
}



NSBundle *GrApp::nsFrameworkBundle() noexcept {
	
    return [NSBundle bundleWithPath:[[NSBundle mainBundle] pathForResource:@"libgrain" ofType:@"bundle"]];
}



GrIcon *GrApp::iconByIndex(GrApp::IconIndex index) noexcept {

	static const char *iconNames[ICONS_COUNT] = {
		"arrow_left_10x10",
		"arrow_right_10x10",
		"minus_10x10",
		"plus_10x10",
		"photo_wb_daylight",
		"photo_wb_flash",
	};

	i32_t iconIndex = (i32_t)index;
    if (iconIndex < 0 || iconIndex >= ICONS_COUNT) {
        return nullptr;
    }

    if (gInstance->mIcons[iconIndex] == nullptr) {
        gInstance->mIcons[iconIndex] = GrIcon::createFromFrameworkBundle(iconNames[iconIndex], "png");
    }

	return gInstance->mIcons[iconIndex];
}



GrLUT1 *GrApp::envelopeLUT() noexcept {

	if (!gInstance->mEnvelopeLUT) {

		GrLUT1 *lut = new GrLUT1(1024);
		if (lut) {
			r64_t f = 1.0 + (std::log(0.0001) - std::log(1.0)) / lut->getResolution();
			r64_t a = 1.0;
			
			for (i32_t i = 0; i < lut->getResolution(); i++) {
				lut->setValueAtIndex(a, i);
				a *= f;
			}

			lut->alignZero();
			lut->normalize();
			
			gInstance->mEnvelopeLUT = lut;
		}
	}

	return gInstance->mEnvelopeLUT;
}



void GrApp::activate() noexcept {

	[NSApp activateIgnoringOtherApps:YES];
}



GrImage *GrApp::colorWheelImage() noexcept {

	GrImage *image = nullptr;

	if (gInstance) {

		if (!gInstance->mColorWheelImage) {
		
			GrImage *image = new GrImage(GrColorModel::RGBA, 256, 256, GrDataType::UInt8, true);
			if (image) {
				image->fillHueWheelRect(1, 0.85f);
				image->_formatChanged();
				gInstance->mColorWheelImage = image;
			}
		}

		image = gInstance->mColorWheelImage;
	}

	
	return image;
}



GrImage *GrApp::audioLocationImage() noexcept {
	
    if (gInstance == nullptr) {
        return nullptr;
    }
	
	if (gInstance->mAudioLocationImage != nullptr) {
		
		GrImage *image = new GrImage(GrColorModel::RGBA, 256, 256, GrDataType::UInt8, true);
		if (image != nullptr) {
            
            GrRGBRamp rgbRamp;
            rgbRamp.addSpot(GrApp::uiColorByIndex(Gr::UI_COLOR_POS_CIRCLE_1));
            rgbRamp.addSpot(GrApp::uiColorByIndex(Gr::UI_COLOR_POS_CIRCLE_2));
            rgbRamp.addSpot(GrApp::uiColorByIndex(Gr::UI_COLOR_POS_CIRCLE_3));
            rgbRamp.addSpot(GrApp::uiColorByIndex(Gr::UI_COLOR_POS_CIRCLE_4));

			image->fillAudioLocationRect(rgbRamp);
			image->_formatChanged();

            gInstance->mAudioLocationImage = image;
		}
		
	}
	
	return gInstance->mAudioLocationImage;
}



/**
 *  @brief Returns the window in which a component exists.
 *
 *  @param component The component to find the window for.
 *  @return The window containing the component or nullptr.
 */
GrWindow *GrApp::_windowForComponent(const GrComponent *component) const  noexcept {
    
    for (auto &w : mWindows) {
        if (w->hasComponent(component))
            return w;
    }

    return nullptr;
}



/*
 *	Apple Metal
 *
 ********************************************************************************/


bool GrApp::checkMetal() {
	
	if (!gInstance->mMetalDevice) {
		gInstance->mMetalDevice = MTLCreateSystemDefaultDevice();
	}
	
	return gInstance->mMetalDevice != nullptr;
}



/*
 *	Window
 *
 ********************************************************************************/


void GrApp::setAboutPanel(GrPanel *panel) noexcept {
	
	if (panel != gInstance->mAboutPanel) {
        GR_RELEASE(gInstance->mAboutPanel);
		GR_RETAIN(panel);
		gInstance->mAboutPanel = panel;
	}
}



void GrApp::showAboutPanel() noexcept {
	
	if (gInstance->mAboutPanel) {
		gInstance->mAboutPanel->makeKeyAndOrderFront();
	}
}



GrWindow *GrApp::_addWindow(GrWindow *window) noexcept {
    
    try {
        Gr::exc(window == nullptr, Gr::ERR_NULL_DATA);
        gInstance->mWindows.push_back(window);
    }
    catch (gr_err_t excValue) {
        GR_RELEASE(window);
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        std::cerr << "GrApp::_addWindow std::exception: " << e.what() << std::endl; // TODO:!!!!
        GR_RELEASE(window);
    }

    return window;
}



GrWindow *GrApp::addWindow(const char *title) noexcept {

    return _addWindow(new GrWindow(title));
}



GrWindow *GrApp::addWindow(const char *title, const GrRectd &rect, u32_t windowStyle, GrScreen *screen) noexcept {
	
    return _addWindow(new GrWindow(title, rect, windowStyle, screen));
}



GrWindow *GrApp::addPanelWindow() noexcept {

	u32_t windowStyle = GrWindow::STYLE_CLOSABLE | GrWindow::STYLE_TITLED;

    return _addWindow(new GrWindow("Title", GrRectd(100, 100, 480, 360), windowStyle, nullptr));
}



void GrApp::removeWindow(GrWindow *window) noexcept {

    auto windows = gInstance->mWindows;

    windows.erase(std::remove(windows.begin(), windows.end(), window), windows.end());
}



void GrApp::setKeyWindow(GrWindow *window) noexcept {
    
    if (window->canBecomeKeyWindow()) {
        for (auto &w : gInstance->mWindows) {
            if (w->setIsKeyWindow(w == window)) {
                w->needsDisplay();
            }
        }
    }
}



void GrApp::allWindowsNeedsDisplay() noexcept {
	
    for (auto &w : gInstance->mWindows) {
        w->needsDisplay();
	}
}



/*
 *	Debug
 *
 ********************************************************************************/


void GrApp::toggleDebugInfoInViewsAction(GrComponent *component, i32_t tag, void *infoPtr) noexcept {

	if (component) {
		gInstance->mDebugInfoInViews = component->isSelected();
		GrApp::allWindowsNeedsDisplay();
	}
}



/*
 *	User Defaults
 *
 ********************************************************************************/


bool GrApp::userDefaultGetInt32(const GrString &key, i32_t &outValue) noexcept {

	if (key.isNotEmpty()) {
		outValue = (i32_t)[[NSUserDefaults standardUserDefaults] integerForKey:@(key.utf8())];
        return true;
	}
	
	return false;
}



bool GrApp::userDefaultGetString(const GrString &key, GrString &outString) noexcept {
	
    if (key.isNotEmpty()) {
		NSString *nsStr = [[NSUserDefaults standardUserDefaults] stringForKey:@(key.utf8())];
        outString.set([nsStr UTF8String]);
        return true;
	}
	
	return false;
}



void GrApp::userDefaultSetInt32(const GrString &key, i32_t value) noexcept {
	
    if (key.isNotEmpty()) {
		[[NSUserDefaults standardUserDefaults] setInteger:(NSInteger)value forKey:@(key.utf8())];
		[[NSUserDefaults standardUserDefaults] synchronize];
	}
}



void GrApp::userDefaultSetStr(const GrString &key, const char *str) noexcept {
	
    if (key.isNotEmpty()) {
		[[NSUserDefaults standardUserDefaults] setObject:@(str) forKey:@(key.utf8())];
		[[NSUserDefaults standardUserDefaults] synchronize];
	}
}



void GrApp::userDefaultSetString(const GrString &key, const GrString &str) noexcept {
	
	GrApp::userDefaultSetStr(key, str.utf8());
}
