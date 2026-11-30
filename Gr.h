//
//  Gr.h
//  GrLib
//
//  Created by Roald Christesen on 06.05.14.
//

#ifndef __Gr_h__
#define __Gr_h__

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <cfloat>
#include <iostream>
#include <random>
#include <sys/time.h>   // For timeval structure
#include <dirent.h>
#include <fstream>
#include <libgen.h>
#include <vector>


#if __APPLE__
#import <Cocoa/Cocoa.h>
#import <Foundation/Foundation.h>
#endif



/*
 *  Constants
 *
 ********************************************************************************/


#define GR_MIN_I8 -128
#define GR_MAX_I8 127
#define GR_MAX_U8 255
#define GR_MIN_I16 -32768
#define GR_MAX_I16 32767
#define GR_MAX_U16 65535
#define GR_MIN_I32 -2147483648
#define GR_MAX_I32 2147483647
#define GR_MAX_U32 4294967295
#define GR_MIN_I64 -9223372036854775808
#define GR_MAX_I64 9223372036854775807
#define GR_MAX_U64 18446744073709551615
#define GR_MAX_U32_RECIPROCAL 2.3283064370808E-10


#define GR_EARTH_RADIUS 6378.137    // Eart radius im km


#define GR_VECTORSCOPE_RED_ANGLE 12.905752f

#define GR_LUMINA_709_SCALE_R 0.212593f
#define GR_LUMINA_709_SCALE_G 0.715215f
#define GR_LUMINA_709_SCALE_B 0.072192f

#define GR_LUMINA_601_SCALE_R 0.29899f
#define GR_LUMINA_601_SCALE_G 0.58702f
#define GR_LUMINA_601_SCALE_B 0.11399f


#define GR_AUDIO_TPS 1000000 // Ticks per second, one tick is a mircosecond long
#define GR_AUDIO_TICKS_PER_MINUTE 60000000
#define GR_AUDIO_TICKS_PER_HOUR 3600000000
#define GR_AUDIO_TICKS_PER_DAY 86400000000


#define GR_NOTE_LENGTH_WHOLE 1048576
#define GR_NOTE_LENGTH_HALF 524288
#define GR_NOTE_LENGTH_QUARTER 262144
#define GR_NOTE_LENGTH_EIGHTH 131072
#define GR_NOTE_LENGTH_SIXTEENTH 65536
#define GR_NOTE_LENGTH_THIRTY_SECOND 32768
#define GR_NOTE_LENGTH_SIXTY_FOURTH 16384
#define GR_NOTE_LENGTH_MIN 256  // 1/4096 note

#define GR_NOTE_TO_SCORE_FACTOR 0.00006103515625 // Similar to 1.0 / 16384
#define GR_SCORE_TO_NOTE_FACTOR 16384


#define GR_AUDIO_MIN_PARAM_VALUE 0.0001f


#define GR_PIANO_WHITE_KEY_WIDTH 23.6 // Standard key dimensions of a piano in mm
#define GR_PIANO_WHITE_KEY_HEIGHT 145.0
#define GR_PIANO_BLACK_KEY_WIDTH 12.7
#define GR_PIANO_BLACK_KEY_HEIGHT 100.0


#define GR_SPEED_OF_SOUND 343.2 // Speed of sound in meters per second

#ifndef M_TAU
#define M_TAU 6.28318530717958647692528676655900576
#endif


#define GR_GOLDEN_RATIO 1.618033988749894902525739  // M_PI * (3.0 - std::sqrt(5.0))

#define M_SIN_45_DEG 0.707106781186547524


#define GR_FOURCC_STRING_LENGTH 5
#define GR_FOURCC_UNDEFINED '    '

#define GR_DEFAULT_STR_BUFFER_SIZE 50


#define GR_SECONDS_FROM_1904_TO_2001 3061152000
#define GR_SECONDS_FROM_1904_TO_1970 2082844800


#define GR_DIDOT_PT_MM 0.376 // Size of Didot point in millimeter



/*
 *  GrainDataType
 *
 *  Changes here must reflect in methods
 *      Gr::dataTypeSize
 *      Gr::dataTypeName
 */

enum class GrDataType {
    
    Undefined = 0,
    Bool,
    Char,
    Int8,
    Int16,
    Int32,
    Int64,
    UInt8,
    UInt16,
    UInt32,
    UInt64,
    Real32,
    Real64,
    FourCC,
    Fix,
    Pointer
};


enum class GrMemAllocMode {
    Init = 0,
    Clean = 1
};




/**
 *  @brief GrComponentType
 */
enum class GrComponentType {
    
    Undefined = -1,
    View = 0,
    MetalView,
    SplitView,
    Viewport,
    ScrollView,
    ScrollAreaView,
    ScrollBar,
    Separator,
    Label,
    Button,
    PopUpButton,
    IconButton,
    SymbolButton,
    TransportButton,
    CheckBox,
    Toggle,
    TextField,
    TextEditor,
    Knob,
    Slider,
    ProgressBar,
    GrSpatSysControl,
    ColorWell,
    ColorWheel,
    ColorPaletteControl,
    GradientControl,
    SignalView,
    SignalOverview,
    PartialsView,
    MusicScoreView,
    MusicSegmentView,
    AudioLocationControl,
    ImageView,
    TableView,
    TableScrollAreaView,
    AudioSampleMapView,
    ModularSynthView,
    SynthModuleConnectorView,
    Custom,
//  Control,    TODO:!!!!
//  Tabs,
//  ValueControl,
//  TextDisplay,
//  PopUpButton,
//  ButtonGroup,
//  Icon,
//  Knob,
//  Gradient,
//  LevelCurve,
//  HSVCurve,
//  AudioLocation,
//  ColorModeControl,
//  ColorPalette,
//  TransportButton,
//  AlignControl
};



/*
 *  GrAlignment
 */

enum class GrAlignment {
    
    Center = 0,
    Top,
    TopRight,
    Right,
    BottomRight,
    Bottom,
    BottomLeft,
    Left,
    TopLeft,
    Zero
};



/*
 *  GrDirection
 */

enum class GrDirection {
    
    LeftToRight = 0,
    RightToLeft,
    TopToBottom,
    BottomToTop,
    DiagonalRightUp,
    DiagonalRightDown,
    DiagonalLeftUp,
    DiagonalLeftDown
};



/*
 *  GrColorModel
 *
 *  Changes here must reflect in:
 *      Gr::colorModelComponentsPerPixel
 *      Gr::colorModelComponentName
 */

enum class GrColorModel {
    
    Undefined = -1,
    Lumina = 0,
    LuminaAlpha,
    RGB,
    RGBA,
    CMYK,
    YUV,
    XYZ,
    HSV,
    L_a_b,
    Bayer,
    
    TwoChannel = LuminaAlpha
};



/*
 *  GrColorSpace
 *
 *  Changes here must reflect in:
 *      Gr::colorSpaceComponentName
 */

enum class GrColorSpace {
    
    Undefined = 0,
    sRGB,
    AdobeRGB_1998,
    CIE,
    Apple,
    ProPhoto,
    Rec601, // SD Video
    Rec709, // HD Video
};



/*
 *  GrPixelLayout
 */

enum class GrPixelLayout {
    
    Undefined = 0,
    YUV420P8,           // YUV planar 420, 8 bit
    YUV420Biplanar8,    // YUV biplanar 420, 8 bit
    YUV422P10_16,       // YUV planar 422, 10 bit in 16 bit data
    ARGB32,             // kCVPixelFormatType_32ARGB
    ARGB64,             // kCVPixelFormatType_64ARGB
    YUV422S8,           // kCVPixelFormatType_422YpCbCr8
    YUV422S10,          // kCVPixelFormatType_422YpCbCr10,
    YUV422S16,          // kCVPixelFormatType_422YpCbCr16
    YUV4444S16          // kCVPixelFormatType_4444AYpCbCr16
};



/*
 *  GrColorCalibrationReference
 *
 *  Changes here must reflect in:
 *      Gr::colorCalibrationReferenceName
 */

enum class GrColorCalibrationReference {
    
    Undefined = 0,
    D50,
    D65
};



/*
 *  GrColorCombine
 */

enum class GrColorCombine {
    
    Normal,
    Add,
    Subtract,
    Multiply,
    Screen,
    Overlay,
    SoftLight,
    HardLight,
    Hue,
    Color,
    Luminosity
};



enum class GrColorSkinType {
    
    European = 0,
    Indian,
    African
    
    // TODO: Complete list
};



enum class GrGretagMacbethColor {
    
    DarkSkin = 0,
    LightSkin,
    BlueSky,
    Foliage,
    BlueFlower,
    BluishGreen,
    Orange,
    PurpischBlue,
    ModerateRed,
    Purple,
    YellowGreen,
    OrangeYellow,
    Blue,
    Green,
    Red,
    Yellow,
    Magenta,
    Cyan,
    White95,
    Neutral80,
    Neutral65,
    Neutral50,
    Neutral35,
    Black20
};
    
    
    
enum class GrCrayolaColor {
    
    Red = 0,
    RedOrange,
    Orange,
    Yellow,
    YellowGreen,
    Green,
    SkyBlue,
    Blue,
    Violet,
    White,
    Brown,
    Black,
    AquaGreen,
    GoldenYellow,
    Gray,
    JadeGreen,
    LightBlue,
    Magenta,
    Mahogany,
    Peach,
    Pink,
    Tan,
    LightBrown,
    YellowOrange,
    BronzeYellow,
    CoolGray,
    DarkBrown,
    GreenBlue,
    LemonYellow,
    LightOrange,
    Maroon,
    PineGreen,
    Raspberry,
    Salmon,
    Slate,
    Turquoise,
    BubbleGum,
    Cerulean,
    Gold,
    HarvestGold,
    LimeGreen,
    Mango,
    Mauve,
    NavyBlue,
    Orchid,
    PaleRose,
    Sand,
    Silver,
    Taupe,
    Teal,
    Amethyst,
    AuroMetalSaurus,
    BabyBlue,
    BallBlue,
    DollarBill,
    ElectricGreen,
    GuppieGreen,
    MeatBrown,
    Latinum,
    RoseRed,
    Sandstorm,
    SpiroDiscoBall,
    Toolbox,
    UFOGreen
};


    
enum class GrWBColor {

    Candle = 0,
    Tungsten40W,
    Tungsten100W,
    Halogen,
    CarbonArc,
    HighNiinSun,
    DirectSunlight,
    OvercastSky,
    ClearBlueSky,
    WarmFluorescent,
    StandardFluorescent,
    WhiteFluorescent,
    FullSpectrumFluorescent,
    GrowLightFluorescent,
    MercuryVapor,
    SodiumVapor,
    MetalHalide,
    HightPressureSodium
};



enum class GrStrokeJoinStyle {

    Miter = 0,
    Round,
    Bevel
};



enum class GrStrokeCapStyle {

    Butt = 0,
    Round,
    Square
};

    

enum class GrWindingRule {
    
    NoneZero = 0,
    EvenOdd
};

    
        
enum class GrSignalCombineMode {
            
    Replace = 0,
    Add,
    Subtract,
    Multiply
};



enum class GrAudioListeningSystem {
    
    Mono = 0,
    Stereo = 1,
    Quadra = 2,
    // TODO: Penta, Hexa, Octa, Cube, 5.1, 7.1 ...
};



enum class GrMusicScoreHitDetail {

    Nothing = 0,
    Head,
    Tail,
    PartLoop,
    PartNewLoop,
    Playhead
};



enum class GrTechProvider {

    Undefined = -1,
    AppleCoreVideo,
    FFMPEG
};



enum class GrWeekDay {
    
    Monday = 0,
    Tuesday,
    Wednesday,
    Thursday,
    Friday,
    Saturday,
    Sunday
};
    
    
    
enum class GrMonth {
    
    January = 1,
    February,
    March,
    April,
    May,
    June,
    July,
    August,
    September,
    October,
    November,
    December
};



/*
 *  Types
 *
 ********************************************************************************/


// Integer types

typedef char i8_t;
typedef unsigned char u8_t;
typedef short i16_t;
typedef unsigned short u16_t;
typedef int i32_t;
typedef unsigned int u32_t;
typedef long long i64_t;
typedef unsigned long long u64_t;
typedef u32_t fourcc_t;     // Four Character Code


// Floating point types

typedef float r32_t;        // Floating point with 32 bit precision
typedef double r64_t;       // Floating point with 64 bit precision


// UTF types

typedef short utf16_t;      // Unicode 16 bit character type


// Grain types

typedef i32_t gr_err_t;     // Error codes
typedef i64_t gr_time_t;    // For time meassuring


// Rational types

class GrRational {

public:
    i32_t mN;   // Numerator
    u32_t mD;   // Denominator

    GrRational() : mN(0), mD(0) {}
    GrRational(i32_t n, u32_t d) : mN(n), mD(d) {}

    r64_t real64() noexcept {
        return mD == 0 ? NAN : (r64_t)mN / mD;
    }
};


class GrURational {

public:
    u32_t mN;   // Numerator
    u32_t mD;   // Denominator
    
    GrURational() : mN(0), mD(0) {}
    GrURational(i32_t n, u32_t d) : mN(n), mD(d) {}
    
    r64_t real64() const noexcept {
        return mD == 0 ? NAN : (r64_t)mN / mD;
    }
};


//

class GrFrameTime {

public:
    i32_t mMinutes;
    i8_t mSeconds;      // 0 - 59
    i16_t mFrames;      // 0 - (frame rate - 1)

    GrFrameTime() : mMinutes(0), mSeconds(0), mFrames(0) {}
    GrFrameTime(i32_t m, i8_t s, i16_t f) : mMinutes(m), mSeconds(s), mFrames(f) {}
    GrFrameTime(i32_t frameIndex, r32_t fps) { setByFrameIndex(frameIndex, fps); }

    void setByFrameIndex(i32_t frameIndex, r32_t fps) noexcept {
        if (fps <= 0) {
            mMinutes = 0;
            mSeconds = 0;
            mFrames = 0;
        }
        else {
            i32_t seconds = (i32_t)(frameIndex / fps);
            i32_t frames = (i32_t)(frameIndex - seconds * fps);
            i32_t minutes = (i32_t)(seconds / 60);
            seconds = seconds - minutes * 60;
            mMinutes = minutes;
            mSeconds = (i8_t)seconds;
            mFrames = (i16_t)frames;
        }
    }

    void toTimeStr(i32_t strSize, char *outStr) noexcept {
        if (outStr) {
            snprintf(outStr, strSize, "%02d:%02d:%02d", mMinutes, mSeconds, mFrames);
        }
    }
};


// Key/Value Structures

typedef struct {
    const char *key;
    i32_t value;
} GrKeyValue;


typedef struct {
    fourcc_t key;
    char *name;
} GrFourCCKeyName;


class GrString;

typedef void (*GrSimpleAction)(void *infoPtr);
typedef i32_t (*GrSortCompareFunction)(const void *a, const void *b);
typedef void (*GrArrayMemAction)(void *mem, GrMemAllocMode mode);

enum class GrFileActionType {
    Directory = 1,
    File = 2
};

typedef bool (*GrFileAction)(GrString &path, GrFileActionType type, void *infoPtr);



/*
 *  Macros
 *
 ********************************************************************************/


#define GR_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define GR_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define GR_MIN3(x, y, z) ((y) <= (z) ? ((x) <= (y) ? (x) : (y)) : ((x) <= (z) ? (x) : (z)))
#define GR_MAX3(x, y, z) ((y) >= (z) ? ((x) >= (y) ? (x) : (y)) : ((x) >= (z) ? (x) : (z)))

#define GR_IN_RANGE(a, min, max) ((a) < (min) ? (min) : ((a) > (max) ? (max) : (a)))
#define GR_CLAMP(a, min, max) if (a < min) a = min; else if (a > max) a = max
#define GR_CLAMP_MIN(a, min) if (a < min) a = min
#define GR_CLAMP_MAX(a, max) if (a > max) a = max

#define GR_LERP(a, b, t) ((a) + ((b) - (a)) * (t))

#define GR_IS_NAN(a) ((a) != (a))


// Time macros

#define GR_SECONDS_TO_MILLISECONDS(v) (v * 1000)
#define GR_MINUTES_TO_MILLISECONDS(v) (v * 60000)
#define GR_HOURS_TO_MILLISECONDS(v) (v * 3600000)
#define GR_DAYS_TO_MILLISECONDS(v) (v * 86400000)
#define GR_WEEKS_TO_MILLISECONDS(v) (v * 604800000)

#define GR_MILLISECONDS_TO_SECONDS(v) ((r64_t)v / 1000)
#define GR_MILLISECONDS_TO_MINUTES(v) ((r64_t)v / 60000)
#define GR_MILLISECONDS_TO_HOURS(v) ((r64_t)v / 3600000)
#define GR_MILLISECONDS_TO_DAYS(v) ((r64_t)v / 86400000)
#define GR_MILLISECONDS_TO_WEEKS(v) ((r64_t)v / 604800000)



class Gr {
    
public:
    
    enum {
        SUCCESS = 0,                        //!< Success, no error.
        ERR_NONE = 0,
        
        ERR_UNKNOWN = 1,                    //!< Unknwon error.
        ERR_BAD_ARGS = 2,                   //!< A call had bad arguments, typically arguments out of range.
        ERR_NULL_DATA = 3,                  //!< nullptr where program expected a valid pointer.
        ERR_NO_DATA = 4,                    //!< A data buffer was not allocated.
        ERR_UNEXPECTED_DATA = 5,            //!< Data are not as expected.
        ERR_UNSUPPORTED_DATA_TYPE = 6,      //!< A call could not be processed with the specified data type.
        ERR_UNSUPPORTED_RESOLUTION = 7,     //!< A call could not be processed with the specified resolution.
        ERR_UNSUPPORTED_SIZE = 8,           //!< A call could not be processed with the specified size.

        ERR_BUFFER_TO_SMALL = 10,
        ERR_DUMMY_VIRTUAL_METHOD_CALLED,
        ERR_CLASS_INSTANTIATION_FAILED,
        
        ERR_WRONG_UTF8_CODING = 99,         //
        
        // Memory errors
        
        ERR_MEM_CANT_ALLOCATE = 100,        //!< Memory allocation error.
        ERR_MEM_CANT_GROW = 101,            //!< A buffer could not grow.
        ERR_MEM_POINTS_TO_ITSELF = 102,     //!< Two pointers to memory must differ, but they don´t.
        
        // File errors
        
        ERR_FILE_NO_HANDLE = 200,           //!< A file handle is missing.
        ERR_FILE_NO_PATH,                   //
        ERR_FILE_NO_DATA_FILE,              //
        ERR_FILE_NOT_FOUND,                 //!< The specified file could not be found.
        ERR_FILE_ALLREADY_OPEN,             //!< The file is allready opened.
        ERR_FILE_CANT_OPEN,                 //!< The specified file could not be opened.
        ERR_FILE_CANT_WRITE,                //!< Unable to write to the specified file.
        ERR_FILE_CANT_READ,                 //!< Unable to read from the specified file.
        ERR_FILE_CANT_CLOSE,                //!< Unable to close the specified file.
        ERR_FILE_CANT_CREATE,               //!< Unable to create the specified file.
        ERR_FILE_CANT_REMOVE,               //!< Unable to remove the specified file.
        ERR_FILE_CANT_SET_POS,              //!< Unable to set position.
        ERR_FILE_CANT_GET_POS,              //!< Unable to get position.
        ERR_FILE_OVERWRITE_NOT_ALLOWED,     //!< Overwrite is not allowed.
        ERR_FILE_NO_MORE_DATA_TO_READ,      //!< No more data to read from the specified file.
        ERR_FILE_BAD_CONTENT,               //!< The specified file contains unexpected (bad) data.
        ERR_FILE_UNSUPPORTED_CONTENT,       //!< The specified file contains unsupported (bad) data.
        ERR_FILE_NOT_OPENED,                //!< The program needs an open file, which is not the case.
        ERR_FILE_UNKNOWN_PROPERTY,          //!< Used in data files, property is unknown by the program version.
        ERR_FILE_MULTIPLE_PROPERTY,         //!< Used in data files, property is present more than one time.
        ERR_FILE_TO_MANY_PROPERTIES,        //!< Used in data files, to many properties in file.
        ERR_FILE_PROPERTY_NOT_FOUND,        //!< Used in data files, property is required but could not be found in file.
        ERR_FILE_IS_EMPTY,                  //!< File is empty (has no data to read).
        ERR_FILE_NO_DIR_PATH,
        ERR_FILE_NO_FILE_NAME,
        ERR_FILE_EOF,                       //!< End Of File.
        ERR_FILE_READ_NEEDS_RECEIVER,
        ERR_FILE_READ_RECEIVER_MISMATCH,
        ERR_FILE_UTF8_ERROR,
        ERR_FILE_READER_WITHOUT_FILE,
        ERR_FILE_LINE_SIZE_TO_BIG,
        ERR_FILE_INVALID_STREAM = 297,
        ERR_FILE_READ_ERROR = 298,
        ERR_FILE_FATAL = 299,
        
        // System
        
        ERR_RESOURCE_NOT_FOUND = 300,       //!< The program needs a resource which could not be find.
        ERR_UNSUPPORTED_APP_FONT,           //!< The font is not supported.
        ERR_UNABLE_TO_REGISTER_APP_FONT,    //!< The program could not register the font.
        ERR_FONT_ACTIVATION_FAILED,
        
        // String
        
        ERR_CSV_CANT_CREATE = 400,          //!< CSV string could not be initialised.
        ERR_CSV_CANT_READ,                  //!< CSV string read failed.
        
        // Numbers
        
        ERR_NOT_A_VALID_NUMBER = 500,

        // Parameter
        
        ERR_PARAM_UNKNOWN_PARAMETER = 600,
        ERR_PARAM_UNKNOWN_VALUE,
        ERR_PARAM_SYNTAX_ERROR,

        //

        ERR_CONFIG_SYNTAX_ERROR = 650,
        ERR_CONFIG_GROUP_LEVEL_ERROR,

        //

        ERR_MISSING_ACTION_METHOD = 700,


        // Image errors
        
        ERR_IMG_UNSUPPORTED_DATA_TYPE = 1000,   //!< Unsupported image type.
        ERR_IMG_UNSUPPORTED_DIMENSION,          //!< Unsupported image dimension.
        ERR_IMG_UNSUPPORTED_PLANARITY,          //!< Unsupported image plane structure.
        ERR_IMG_UNSUPPORTED_COLOR_MODEL,        //!< Unsupported image color model.
        ERR_IMG_UNUSABLE,                       //!< The image can not be used for some reason.
        ERR_IMG_MUST_BE_SAME_FORMAT,            //!< Some images must be in same format, but the are not.
                
        // OpenGL/Metal errors
        
        // Signal
        
        ERR_SIGNAL_SAMPLE_RATE_OUT_OF_RANGE = 3000,
        ERR_SIGNAL_SAMPLE_RATE_MISMATCH,
        ERR_SIGNAL_UNKNOWN_FILE_FORMAT,
        ERR_SIGNAL_CHANNEL_OUT_OF_RANGE,
        ERR_SIGNAL_INVALID_FILTER,
        ERR_SIGNAL_SAME_BUFFER_NOT_ALLOWED,
        
        // Movie
        
        ERR_MOVIE_CANT_GET_DECODER = 3500,
        ERR_MOVIE_FILE_NOT_SCANNED,
        ERR_MOVIE_FRAME_DIMENSION_OUT_OF_RANGE,
        ERR_MOVIE_PLANE_COUNT_OUT_OF_RANGE,
        ERR_MOVIE_FRAME_PIXEL_FORMAT_MISSING,
        ERR_MOVIE_FRAME_CANT_ALLOCATE,
        ERR_MOVIE_FRAME_READ_FAILED,
        ERR_MOVIE_FRAME_DIMENSION_CHANGED,
        ERR_MOVIE_FRAME_UNKNOWN_PIXEL_FORMAT,
        ERR_MOVIE_FRAME_PIXEL_FORMAT_CHANGED,
        
        // QuickTime
        
        ERR_QUICKTIME_BAD_ATOM_SIZE = 4000,
        ERR_QUICKTIME_UNKNOWN_ATOM,
        ERR_QUICKTIME_UNKNOWN_COMPONENT_SUBTYPE,
        ERR_QUICKTIME_UNSUPPORTED_VIDEO_CONTENT,
        ERR_QUICKTIME_UNSUPPORTED_AUDIO_CONTENT,
        
        // GrOb
        
        ERR_OB_SET_VALUE_UNDEFINED = 5000,
        
        
        // File Reader
        
        ERR_FILE_READER_NO_RECEIVER_STACK = 8000,
        ERR_FILE_READER_PUSH_RECEIVER_FAILED = 8001,
        
        //
        
        ERR_OTHER_EXCEPTION = 9997,
        ERR_STD_EXCEPTION = 9998,

        // Fatal
        
        ERR_FATAL = 9999,                   //!< A fatal error occurred, the program may be instable.
        ERR_SPECIFIC = 10000                //!< A more specific error occurred, when 'errCode' >= ERR_SPECIFIC.
    };
    
    
    // Uniform Type Identifier
    
    enum {
        FILE_UTI_UNKNOWN = -1,
        
        FILE_UTI_AUDIOVISUAL_CONTENT = 0,
        FILE_UTI_MOVIE,
        FILE_UTI_VIDEO,
        FILE_UTI_AUDIO,
        FILE_UTI_QUICKTIME_MOVIE,
        FILE_UTI_MPEG,
        FILE_UTI_MPEG2_VIDEO,
        FILE_UTI_MPEG2_TRANSPORT_STREAM,
        FILE_UTI_MP3,
        FILE_UTI_MPEG4,
        FILE_UTI_MPEG4_AUDIO,
        FILE_UTI_APPLE_PROTECTED_MPEG4_AUDIO,
        FILE_UTI_APPLE_PROTECTED_MPEG4_VIDEO,
        FILE_UTI_AVI_MOVIE,
        FILE_UTI_AIFF,
        FILE_UTI_AIFC,
        FILE_UTI_WAVEFORM_AUDIO,
        FILE_UTI_MIDI,
        
        FILE_UTI_COUNT
    };
    
    
    enum {
        EDGE_TOP = 0, EDGE_RIGHT, EDGE_BOTTOM, EDGE_LEFT
    };
    
    enum {
        CORNER_TOP_LEFT = 0, CORNER_TOP_RIGHT, CORNER_BOTTOM_RIGHT, CORNER_BOTTOM_LEFT
    };
    
    enum {
        EDGE_FLAG_TOP = 0x1,
        EDGE_FLAG_RIGHT = 0x2,
        EDGE_FLAG_BOTTOM = 0x4,
        EDGE_FLAG_LEFT = 0x8,
        EDGE_FLAG_ALL = 0xF
    };
    
    enum {
        CORNER_FLAG_TOP_LEFT = 0x1,
        CORNER_FLAG_TOP_RIGHT = 0x2,
        CORNER_FLAG_BOTTOM_RIGHT = 0x4,
        CORNER_FLAG_BOTTOM_LEFT = 0x8,
        CORNER_FLAG_ALL = 0xF
    };
    
    enum {
        UI_UPDATE_MODE_NONE = 0,
        UI_UPDATE_MODE_DRAG = 1,
        UI_UPDATE_MODE_RELEASE = 2,
        UI_UPDATE_MODE_FORCED = 3
    };
    
    
    
    enum {
        UI_COLOR_VIEW = 0,
        UI_COLOR_LABEL,
        UI_COLOR_LINE,
        UI_COLOR_FOCUS_FRAME,
        
        UI_COLOR_BG,
        UI_COLOR_BG_SELECTED,
        UI_COLOR_BG_HIGHLIGHTED,
        UI_COLOR_BG_SELECTED_HIGHLIGHTED,
        
        UI_COLOR_FG,
        UI_COLOR_FG_SELECTED,
        UI_COLOR_FG_HIGHLIGHTED,
        UI_COLOR_FG_SELECTED_HIGHLIGHTED,
        
        UI_COLOR_TEXTFIELD_BG,
        UI_COLOR_TEXTFIELD_BG_FOCUSED,
        UI_COLOR_TEXTFIELD_BG_SELECTED,
        UI_COLOR_TEXTFIELD_FG,
        UI_COLOR_TEXTFIELD_FG_FOCUSED,
        UI_COLOR_TEXTFIELD_FG_SELECTED,
        UI_COLOR_TEXTFIELD_IBEAM,
        
        UI_COLOR_TITLE_BG,  // TODO:!!!!!
        UI_COLOR_TITLE_BG_SELECTED,
        UI_COLOR_TITLE_BG_HIGHLIGHTED,
        UI_COLOR_TITLE_BG_SELECTED_HIGHLIGHTED,
        UI_COLOR_TITLE_BG_DISBALED,
        UI_COLOR_TITLE_BG_SELECTED_DISBALED,
        
        UI_COLOR_TITLE_FG,
        UI_COLOR_TITLE_FG_SELECTED,
        UI_COLOR_TITLE_FG_HIGHLIGHTED,
        UI_COLOR_TITLE_FG_SELECTED_HIGHLIGHTED,
        UI_COLOR_TITLE_FG_DISBALED,
        UI_COLOR_TITLE_FG_SELECTED_DISBALED,
        
        UI_COLOR_MARKER,
        
        UI_COLOR_SWITCH,
        UI_COLOR_SWITCH_SELECTED,
        UI_COLOR_SWITCH_HIGHLIGHTED,
        UI_COLOR_SWITCH_SELECTED_HIGHLIGHTED,
        
        UI_COLOR_TRACK,
        
        UI_COLOR_HANDLE,
        
        UI_COLOR_INDICATOR,
        
        UI_COLOR_EDITOR_BG,
        UI_COLOR_EDITOR_FG,
        UI_COLOR_EDITOR_COLOR1,
        UI_COLOR_EDITOR_COLOR2,
        UI_COLOR_GRID,
        UI_COLOR_SUBGRID,
        
        UI_COLOR_DISPLAY_BG,
        UI_COLOR_DISPLAY_TEXT,
        UI_COLOR_DISPLAY_BORDER,
        
        UI_COLOR_WAVE_BG,
        UI_COLOR_WAVE_BG_SELECTED,
        UI_COLOR_WAVE,

        UI_COLOR_ELEMENT_DEFAULT,

        UI_COLOR_POS_CIRCLE_1,
        UI_COLOR_POS_CIRCLE_2,
        UI_COLOR_POS_CIRCLE_3,
        UI_COLOR_POS_CIRCLE_4,

        UI_COLOR_INTENSITY_RAMP_1,
        UI_COLOR_INTENSITY_RAMP_2,
        UI_COLOR_INTENSITY_RAMP_3,
        UI_COLOR_INTENSITY_RAMP_4,
        
        UI_COLOR_ELEVATION_RAMP_1,
        UI_COLOR_ELEVATION_RAMP_2,
        UI_COLOR_ELEVATION_RAMP_3,

        UI_COLOR_COUNT,
        UI_COLOR_FIRST = 0,
        UI_COLOR_LAST = UI_COLOR_COUNT - 1,
        
        UI_COLOR_TEXTFIELD_FIRST = UI_COLOR_TEXTFIELD_BG,
        UI_COLOR_TEXTFIELD_LAST = UI_COLOR_TEXTFIELD_IBEAM,
        UI_COLOR_TEXTFIELD_COUNT = UI_COLOR_TEXTFIELD_LAST - UI_COLOR_TEXTFIELD_FIRST + 1,
        
        UI_COLOR_BG_FIRST = UI_COLOR_BG,
        UI_COLOR_BG_LAST = UI_COLOR_BG_SELECTED_HIGHLIGHTED,
        
        UI_COLOR_FG_FIRST = UI_COLOR_FG,
        UI_COLOR_FG_LAST = UI_COLOR_FG_SELECTED_HIGHLIGHTED,
        
        UI_COLOR_SWITCH_FIRST = UI_COLOR_SWITCH,
        UI_COLOR_SWITCH_LAST = UI_COLOR_SWITCH_SELECTED_HIGHLIGHTED,
        
        UI_COLOR_OFFSET_NORMAL = 0,
        UI_COLOR_OFFSET_SELECTED,
        UI_COLOR_OFFSET_HIGHLIGHTED,
        UI_COLOR_OFFSET_SELECTED_HIGHLIGHTED,
    };
    
    
    enum {
        UI_LOOK_SIMPLE = 0,
        UI_LOOK_SEPARATED,
        UI_LOOK_BUTTON,
        UI_LOOK_CIRCLE_BUTTON,
        UI_LOOK_CIRCLE_SELECT,
        UI_LOOK_CIRCLE,
        UI_LOOK_TAB1,
        UI_LOOK_TAB2,
        
        UI_LOOK_COUNT,
        UI_LOOK_FIRST = 0,
        UI_LOOK_LAST = UI_LOOK_COUNT - 1,
        
        
        UI_SLIDER_LOOK_CIRCLE = 0,
        UI_SLIDER_LOOK_ARROW = 1,
        
        UI_KNOB_LOOK_CIRCLE = 0,
        UI_KNOB_LOOK_VECTOR = 1
    };
    
    
    // Bayer pattern CFA modes
    
    enum {
        CFA_PATTERN_UNKNOWN = 0,
        CFA_PATTERN_GRBG = 1,
        CFA_PATTERN_RGGB = 2,
        CFA_PATTERN_GBRG = 3,
        CFA_PATTERN_BGGR = 4,
        
        CFA_PATTERN_FIRST_BAYER = 1,
        CFA_PATTERN_LAST_BAYER = 4,
    };
    
    
    // CFA pixel types
    
    enum {
        CFA_G_R = 0,    // Green at red rows binary 00
        CFA_G_B = 2,    // Green at blue rows binary 10
        CFA_R = 1,      // binary 01
        CFA_B = 3,      // binary 11
    };
    
    
    // CFA pixel mask bits
    
    enum {
        CFA_PIXEL_G_R = 1,      // 0001
        CFA_PIXEL_G_B = 4,      // 0100
        CFA_PIXEL_ALL_G = 5,    // 0101
        CFA_PIXEL_R = 2,        // 0010
        CFA_PIXEL_B = 8,        // 1000
        CFA_PIXEL_R_AND_B = 10, // 1010
        CFA_PIXEL_ROW_R = 3,    // 0011
        CFA_PIXEL_ROW_B = 12,   // 1100
        CFA_PIXEL_COL_R = 6,    // 0110
        CFA_PIXEL_COL_B = 9,    // 1001
        CFA_PIXEL_ALL = 15,     // 1111
    };
    
    
    // Window types, used for filtering, FFT etc.
    
    enum class SignalWindowType {
        
        // TODO: Move to GrSignal!
        
        Kaiser = 0,
        Sinc,   // Lanczos
        Sine,   // Hanning if Beta = 2
        Hanning,
        Hamming,
        Blackman,
        FlatTop,
        BlackmanHarris,
        BlackmanNuttall,
        Nuttall,
        KaiserBessel,
        Trapezoid,
        Gauss,
        Last = Gauss,
    };
    
    
public:
    static r32_t gUInt8ToReal32LUT[256];
    static const char *gUtf8WhiteSpaces[];
    
    
public:
    static void init() noexcept;
    
#if __APPLE__
    static void beep() noexcept { NSBeep(); }
#elif
    static void beep() noexcept {}
#endif
    
    
    static inline void exc(gr_err_t errCode) { throw (errCode); }
    static inline void exc(bool flag, gr_err_t errCode) { if (flag) throw (errCode); }
    static inline void excOnError(gr_err_t errCode) { if (errCode != Gr::SUCCESS) throw (errCode); }

    
    template <typename T>
    static const char* typeName() {
        if (std::is_same<T, i8_t>::value) { return "i8_t"; }
        else if (std::is_same<T, i16_t>::value) { return "i16_t"; }
        else if (std::is_same<T, i32_t>::value) { return "i32_t"; }
        else if (std::is_same<T, i64_t>::value) { return "i64_t"; }
        else if (std::is_same<T, u8_t>::value) { return "u8_t"; }
        else if (std::is_same<T, u16_t>::value) { return "u16_t"; }
        else if (std::is_same<T, u32_t>::value) { return "u32_t"; }
        else if (std::is_same<T, u64_t>::value) { return "u64_t"; }
        else if (std::is_same<T, r32_t>::value) { return "r32_t"; }
        else if (std::is_same<T, r64_t>::value) { return "r64_t"; }
        else if (std::is_pointer<T>::value) { return "pointer"; }
        else { return "unknown"; }
    }
    
    static void print(const char *str, FILE *stream = stdout) {
        fprintf(stream, "%s", str);
    }

    static void printHeading(const char *str, FILE *stream = stdout) {
        fprintf(stream, "\n/**\n *  %s\n */\n\n", str);
    }

    
    // FourCC

    static char *fourCCToStr(fourcc_t value, char *outStr) noexcept;
    static fourcc_t fourCCFromStr(const char *str) noexcept;
    static fourcc_t buildFourCC(u8_t a, u8_t b, u8_t c, u8_t d) noexcept;

    static const char *toBoolStr(bool value) noexcept { return value ? "true" : "false"; }
    static const char *toBoolStrYesNo(bool value) noexcept { return value ? "YES" : "NO"; }
    
    static const char *errToStr(gr_err_t errCode) noexcept;
    static void printErr(gr_err_t errCode, FILE *stream = stdout) {
        if (errCode != Gr::SUCCESS) {
            fprintf(stream, "errCode: %d, %s\n", errCode, Gr::errToStr(errCode));
        }
    }


    // Data Type
    
    static size_t dataTypeSize(GrDataType dataType) noexcept;
    static i32_t dataTypeBitCount(GrDataType dataType) noexcept;
    static const char *dataTypeName(GrDataType dataType) noexcept;
    static bool dataTypeIsInteger(GrDataType dataType) noexcept;
    static bool dataTypeIsReal(GrDataType dataType) noexcept;
    static GrDataType dataTypeByName(const char *name) noexcept;
    
    
    // Utilities
    
    
    static i64_t dataChecksum(void *data, size_t len) noexcept;

    
    static inline i32_t minOfInt32(i32_t a, i32_t b) noexcept { return a < b ? a : b; }
    static inline i32_t maxOfInt32(i32_t a, i32_t b) noexcept { return a > b ? a : b; }

    static inline i64_t minOfInt64(i64_t a, i64_t b) noexcept { return a < b ? a : b; }
    static inline i64_t maxOfInt64(i64_t a, i64_t b) noexcept { return a > b ? a : b; }

    static inline r32_t minOfReal32(r32_t a, r32_t b) noexcept { return a < b ? a : b; }
    static inline r32_t maxOfReal32(r32_t a, r32_t b) noexcept { return a > b ? a : b; }

    static inline r64_t minOfReal64(r64_t a, r64_t b) noexcept { return a < b ? a : b; }
    static inline r64_t maxOfReal64(r64_t a, r64_t b) noexcept { return a > b ? a : b; }

    
    static bool hasTrueBits(const bool *ptr, size_t n) noexcept {
        for (i32_t i = 0; i < n; i++) {
            if (ptr[i])
                return true;
        }
        return false;
    }

    static i32_t countTrueBits(const bool *ptr, size_t n) noexcept {
        i32_t result = 0;
        for (i32_t i = 0; i < n; i++) {
            if (ptr[i])
                result++;
        }
        return result;
    }

    static void setBool(bool *ptr, size_t n, size_t step, bool value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }

    static void setInt8(i8_t *ptr, size_t n, size_t step, i8_t value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }

    static void setUInt8(u8_t *ptr, size_t n, size_t step, u8_t value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }

    static void setInt16(i16_t *ptr, size_t n, size_t step, i16_t value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }

    static void setUInt16(u16_t *ptr, size_t n, size_t step, u16_t value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }

    static void setInt32(i32_t *ptr, size_t n, size_t step, i32_t value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }
    
    static void setUInt32(u32_t *ptr, size_t n, size_t step, u32_t value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }

    static void setInt64(i64_t *ptr, size_t n, size_t step, i64_t value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }

    static void setUInt64(u64_t *ptr, size_t n, size_t step, u64_t value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }

    static void setReal32(r32_t *ptr, size_t n, size_t step, r32_t value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }

    static void setReal64(r64_t *ptr, size_t n, size_t step, r64_t value) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = value; ptr += step; } }
    }
    

    template <typename T>
    static void clear(T *ptr, size_t n) noexcept {
        if (ptr && n > 0) { while (n--) { *ptr = 0; ptr++; } }
    }

    static void clearPtr(void **ptr, size_t n) noexcept { if (ptr && n > 0) while (n--) *ptr++ = nullptr; }


    template <typename T>
    static void add(T *a, const T *b, size_t n) noexcept {
        if (a && b) { for (size_t i = 0; i < n; i++) { *a++ += *b++; } }
    }

    template <typename T>
    static void sub(T *a, const T *b, size_t n) noexcept {
        if (a && b) { for (size_t i = 0; i < n; i++) { *a++ -= *b++; } }
    }

    template <typename T>
    static void mul(T *a, const T *b, size_t n) noexcept {
        if (a && b) { for (size_t i = 0; i < n; i++) { *a++ *= *b++; } }
    }
    
    static r32_t minOfReal32(const r32_t *ptr, size_t n) noexcept {
        r32_t min = FLT_MAX; if (ptr && n > 0) { while (n--) { if (*ptr < min) min = *ptr; ptr++; } }
        return min;
    }

    static r64_t minOfReal64(const r64_t *ptr, size_t n) noexcept {
        r64_t min = DBL_MAX; if (ptr && n > 0) { while (n--) { if (*ptr < min) min = *ptr; ptr++; } }
        return min;
    }

    static r32_t maxOfReal32(const r32_t *ptr, size_t n) noexcept {
        r32_t max = -FLT_MAX; if (ptr && n > 0) { while (n--) { if (*ptr > max) max = *ptr; ptr++; } }
        return max;
    }

    static r64_t maxOfReal64(const r64_t *ptr, size_t n) noexcept {
        r64_t max = -DBL_MAX; if (ptr && n > 0) { while (n--) { if (*ptr > max) max = *ptr; ptr++; } }
        return max;
    }

    static r32_t absMaxReal32(const r32_t *ptr, size_t n) noexcept {
        r32_t max = 0;
        if (ptr && n > 0) {
            while (n--) {
                r32_t v = *ptr;
                if (v < 0)
                    v = -v;
                if (v > max)
                    max = v;
                ptr++;
            }
        }
        return max;
    }

    static r64_t absMaxReal64(const r64_t *ptr, size_t n) noexcept {
        r64_t max = 0;
        if (ptr && n > 0) {
            while (n--) {
                r64_t v = *ptr;
                if (v < 0)
                    v = -v;
                if (v > max)
                    max = v;
                ptr++;
            }
        }
        return max;
    }

    static void scaleReal32(r32_t *ptr, size_t n, r32_t scale) noexcept {
        if (ptr && n > 0) {
            while (n--)
                *ptr++ *= scale;
        }
    }

    static void scaleReal64(r64_t *ptr, size_t n, r64_t scale) noexcept {
        if (ptr && n > 0) {
            while (n--)
                *ptr++ *= scale;
        }
    }

    static void scaleReal32(r32_t *ptr, size_t n, const r32_t *scale) noexcept {
        if (ptr && scale && n > 0) {
            while (n--)
                *ptr++ *= *scale++;
        }
    }

    static void scaleReal64(r64_t *ptr, size_t n, const r64_t *scale) noexcept {
        if (ptr && scale && n > 0) {
            while (n--)
                *ptr++ *= *scale++;
        }
    }

    static void normalizeReal32(r32_t *ptr, size_t n, r32_t value = 1) noexcept {
        if (ptr && n > 0) {
            r32_t max = absMaxReal32(ptr, n);
            if (max > 0)
                scaleReal32(ptr, n, value / max);
        }
    }

    static void normalizeReal64(r64_t *ptr, size_t n, r64_t value = 1) noexcept {
        if (ptr && n > 0) {
            r64_t max = absMaxReal64(ptr, n);
            if (max > 0)
                scaleReal64(ptr, n, value / max);
        }
    }

    template <typename T>
    static void flipHorizontal(T *ptr, size_t n) noexcept {
        if (ptr && n > 1) {
            T *a = ptr;
            T *b = &ptr[n - 1];
            size_t m = n / 2;
            while (m--) {
                T temp = *a;
                *a++ = *b;
                *b-- = temp;
            }
        }
    }


    static void fillRandomReal32(r32_t *ptr, size_t n) noexcept { if (ptr && n > 0) while (n--) *ptr++ = random(); }
    static void fillRandomReal64(r64_t *ptr, size_t n) noexcept { if (ptr && n > 0) while (n--) *ptr++ = random64(); }

    template <typename T>
    static void copy(T *d, const T *s, size_t n) noexcept {
        if (d != s)
            memcpy(d, s, n * sizeof(T));
    }

    template <typename T>
    static void copy(T *d, const T *s, size_t dStep, size_t sStep, size_t n) noexcept {
        if (d && s && d && n > 0) {
            while (n--) {
                *d = *s;
                s += sStep;
                d += dStep;
            }
        }
    }


    inline static i8_t clampInt8(i8_t v, i8_t min, i8_t max) noexcept { return v < min ? min : v > max ? max : v; }
    inline static u8_t clampUInt8(u8_t v, u8_t min, u8_t max) noexcept { return v < min ? min : v > max ? max : v; }
    inline static i16_t clampInt16(i16_t v, i16_t min, i16_t max) noexcept { return v < min ? min : v > max ? max : v; }
    inline static u16_t clampUInt16(u16_t v, u16_t min, u16_t max) noexcept { return v < min ? min : v > max ? max : v; }
    inline static i32_t clampInt32(i32_t v, i32_t min, i32_t max) noexcept { return v < min ? min : v > max ? max : v; }
    inline static u32_t clampUInt32(u32_t v, u32_t min, u32_t max) noexcept { return v < min ? min : v > max ? max : v; }
    inline static i64_t clampInt64(i64_t v, i64_t min, i64_t max) noexcept { return v < min ? min : v > max ? max : v; }
    inline static u64_t clampUInt64(u64_t v, u64_t min, u64_t max) noexcept { return v < min ? min : v > max ? max : v; }
    inline static r32_t clampReal32(r32_t v) noexcept { return v < 0.0f ? 0.0f : (v > 1.0f) ? 1.0f : v; }
    inline static r32_t clampReal32(r32_t v, r32_t min, r32_t max) noexcept { return v < min ? min : v > max ? max : v; }
    inline static r64_t clampReal64(r64_t v) noexcept { return v < 0.0 ? 0.0 : (v > 1.0) ? 1.0 : v; }
    inline static r64_t clampReal64(r64_t v, r64_t min, r64_t max) noexcept { return v < min ? min : v > max ? max : v; }

    
    template <typename T>
    static void clampData(T *data, i64_t length, T min, T max) {
        if (data) {
            for (int i = 0; i < length; i++) {
                if (data[i] < min) {
                    data[i] = min;
                }
                else if (data[i] > max) {
                    data[i] = max;
                }
            }
        }
    }

    template <typename T>
    inline static bool valueInRange(T a, T b, T c) {
        return b < c ? a >= b && a <= c : a >= c && a <= b;
    }


    inline static r32_t wrappedReal32(r32_t value, r32_t min, r32_t max) noexcept {
        r32_t t = fmodf(value - min, max - min);
        return t < 0 ? t + max : t + min;
    }

    inline static r64_t wrappedReal64(r64_t value, r64_t min, r64_t max) noexcept {
        r64_t t = std::fmod(value - min, max - min);
        return t < 0 ? t + max : t + min;
    }


    static u8_t real32ToUInt8(r32_t v) noexcept { return v <= 0.0f ? 0.0f : v >= 1.0f ? 255 : (u8_t)(v * 255.996f); }
    static u16_t real32ToUInt16(r32_t v) noexcept { return v <= 0.0f ? 0.0f : v >= 1.0f ? GR_MAX_U16 : (u16_t)(v * 65534.976f); }
    static u32_t real32ToUInt24(r32_t v) noexcept { return v <= 0.0f ? 0.0f : v >= 1.0f ? 16777215 : (u32_t)(v * 16776953.856f); }

    
    static bool setBool(bool &var, bool value) noexcept { if (value != var) { var = value; return true; } return false; }
    static bool setInt8(i8_t &var, i8_t value) noexcept { if (value != var) { var = value; return true; } return false; }
    static bool setUInt8(u8_t &var, u8_t value) noexcept { if (value != var) { var = value; return true; } return false; }
    static bool setInt16(i16_t &var, i16_t value) noexcept { if (value != var) { var = value; return true; } return false; }
    static bool setUInt16(u16_t &var, u16_t value) noexcept { if (value != var) { var = value; return true; } return false; }
    static bool setInt32(i32_t &var, i32_t value) noexcept { if (value != var) { var = value; return true; } return false; }
    static bool setUInt32(u32_t &var, u32_t value) noexcept { if (value != var) { var = value; return true; } return false; }
    static bool setInt64(i64_t &var, i64_t value) noexcept { if (value != var) { var = value; return true; } return false; }
    static bool setUInt64(u64_t &var, u64_t value) noexcept { if (value != var) { var = value; return true; } return false; }
    static bool setReal32(r32_t &var, r32_t value) noexcept { if (value != var) { var = value; return true; } return false; }
    static bool setReal64(r64_t &var, r64_t value) noexcept { if (value != var) { var = value; return true; } return false; }

        
    static bool checkIndexInt32(i32_t index, i32_t minIndex, i32_t maxIndex, i32_t defaultIndex) noexcept {
        return index < minIndex || index > maxIndex ? defaultIndex : index;
    }

    static bool checkIndexInt64(i64_t index, i64_t minIndex, i64_t maxIndex, i64_t defaultIndex) noexcept {
        return index < minIndex || index > maxIndex ? defaultIndex : index;
    }


    static i32_t popCountInt32(i32_t v) noexcept;
    static i32_t popCountInt64(i64_t v) noexcept;
        

    static inline i32_t fastfloor(r32_t fp) noexcept {
        i32_t i = static_cast<i32_t>(fp);
        return (fp < i) ? (i - 1) : (i);
    }

    static i64_t key64two32(i32_t a, i32_t b) noexcept;
    
    
    // Key/value pairs
    
    static i32_t valueForKey(const char *key, const GrKeyValue *items) noexcept;
    static const char *keyForValue(i32_t value, const GrKeyValue *items) noexcept;
    
    
    // Random
    
    static r32_t random() noexcept { return (r32_t)((r64_t)arc4random() * GR_MAX_U32_RECIPROCAL); }
    static r32_t random64() noexcept { return (r64_t)arc4random() * GR_MAX_U32_RECIPROCAL; }
    static r32_t random(r32_t max) noexcept { return (r32_t)((r64_t)arc4random() * GR_MAX_U32_RECIPROCAL * max); }
    static r32_t random(r32_t min, r32_t max) noexcept {
        return (r32_t)((r64_t)arc4random() * GR_MAX_U32_RECIPROCAL * (max - min) + min);
    }
    static r32_t randomBipolar() noexcept { return (r32_t)((r64_t)arc4random() * GR_MAX_U32_RECIPROCAL * 2.0 - 1.0); }
    static r32_t randomBipolar(r32_t max) noexcept { return (r32_t)((r64_t)arc4random() * GR_MAX_U32_RECIPROCAL * 2.0 - 1.0) * max; }
    static r32_t randomF(r32_t f) noexcept { return Gr::random(1.0f / f, f); }
    static i32_t randomInt32() noexcept { return Gr::randomInt32(0, INT_MAX); }
    static i32_t randomInt32(i32_t max) noexcept { return Gr::randomInt32(0, max); }
    static i32_t randomInt32(i32_t min, i32_t max) noexcept {
        i32_t v = (i32_t)std::roundf(random((r32_t)min - 0.5f, (r32_t)max + 0.5f));
        return GR_IN_RANGE(v, min, max);
    }
    
    static char randomChar(const char *table, i32_t tableLength) noexcept;
    
    static bool chance() noexcept { return random() > 0.5f; }
    static bool chance(r32_t threshold) noexcept { return random() > threshold; }

    static r32_t whiteNoise() noexcept {
        static std::mt19937 generator;
        static std::uniform_real_distribution<r32_t> distribution(-1, 1);
        return distribution(generator);
    }


    //
    
    static i32_t copyBoundsInt32(i32_t length, i32_t srcSize, i32_t srcOffset, i32_t desSize, i32_t desOffset, i32_t &outSrcOffset, i32_t &outDesOffset) noexcept;

    static i64_t copyBoundsInt64(i64_t length, i64_t srcSize, i64_t srcOffset, i64_t desSize, i64_t desOffset, i64_t &outSrcOffset, i64_t &outDesOffset) noexcept;

    static bool checkBoundsInt32(i32_t length, i32_t srcSize, i32_t srcIndex, i32_t desSize, i32_t desIndex) noexcept {
        i32_t copySrcOffset, copyDesOffset;
        return copyBoundsInt32(length, srcSize, srcIndex, desSize, desIndex, copySrcOffset, copyDesOffset) > 0;
    }

    static bool checkBoundsInt64(i64_t length, i64_t srcSize, i64_t srcIndex, i64_t desSize, i64_t desIndex) noexcept {
        i64_t copySrcOffset, copyDesOffset;
        return copyBoundsInt64(length, srcSize, srcIndex, desSize, desIndex, copySrcOffset, copyDesOffset) > 0;
    }


    // Math
    
    static r64_t quotient(r64_t dividend, r64_t divisor) {
        return (divisor <= FLT_EPSILON) ? std::numeric_limits<double>::quiet_NaN() : dividend / divisor;
    }

    static r64_t percent(r64_t part, r64_t full) {
        return (full <= FLT_EPSILON) ? std::numeric_limits<double>::quiet_NaN() : part / full * 100.0;
    }

    static r64_t xpery(r64_t x, r64_t y) {
        return (y <= FLT_EPSILON) ? std::numeric_limits<double>::quiet_NaN() : x / y;
    }

    static i64_t xpery_int(r64_t x, r64_t y) {
        return (y <= FLT_EPSILON) ? std::numeric_limits<double>::quiet_NaN() : (i64_t)std::round(x / y);
    }


    static r32_t powf_inverse(r32_t value) noexcept { return std::log(value) / M_LN2; }
    static r32_t powf_inverse(r32_t value, r32_t factor) noexcept { return std::log(value) / std::log(factor); }
    static r64_t pow_inverse(r64_t value) noexcept { return std::log(value) / M_LN2; }
    static r64_t pow_inverse(r64_t value, r64_t factor) noexcept { return std::log(value) / std::log(factor); }

    static i64_t next_pow2(i64_t x) noexcept;
    static i32_t pad_two(i32_t length) noexcept;

    inline static r64_t degtorad(r64_t deg) { return deg * M_PI / 180.0; }
    inline static r64_t radtodeg(r64_t rad) { return rad * 180.0 / M_PI; }
    
    inline static r64_t lerp(r64_t a, r64_t b, r64_t t) noexcept { return a + t * (b - a); }
    inline static r32_t lerpf(r32_t a, r32_t b, r32_t t) noexcept { return a + t * (b - a); }
    inline static r64_t invlerp(r64_t a, r64_t b, r64_t v) noexcept { return a != b ? (v - a) / (b - a) : 0.0; }
    inline static r32_t invlerpf(r32_t a, r32_t b, r32_t v) noexcept { return a != b ? (v - a) / (b - a) : 0.0f; }
    inline static r64_t remap(r64_t iMin, r64_t iMax, r64_t oMin, r64_t oMax, r64_t v) noexcept {
        return iMax != iMin ? ((v - iMin) / (iMax - iMin)) * (oMax - oMin) + oMin : oMin;
    }
    inline static r32_t remapf(r32_t iMin, r32_t iMax, r32_t oMin, r32_t oMax, r32_t v) noexcept {
        return iMax != iMin ? ((v - iMin) / (iMax - iMin)) * (oMax - oMin) + oMin : oMin;
    }
    inline static r64_t remapnorm(r64_t iMin, r64_t iMax, r64_t v) noexcept {
        return iMax != iMin ? ((v - iMin) / (iMax - iMin)) : 0.0;
    }
    inline static r32_t remapnormf(r32_t iMin, r32_t iMax, r32_t v) noexcept {
        return iMax != iMin ? ((v - iMin) / (iMax - iMin)) : 0.0f;
    }
    inline static r64_t remapclamped(r64_t iMin, r64_t iMax, r64_t oMin, r64_t oMax, r64_t v) noexcept {
        r64_t result = iMax != iMin ? ((v - iMin) / (iMax - iMin)) * (oMax - oMin) + oMin : oMin;
        return result < oMin ? oMin : result > oMax ? oMax : result;
    }
    inline static r32_t remapclampedf(r32_t iMin, r32_t iMax, r32_t oMin, r32_t oMax, r32_t v) noexcept {
        r64_t result = iMax != iMin ? ((v - iMin) / (iMax - iMin)) * (oMax - oMin) + oMin : oMin;
        return result < oMin ? oMin : result > oMax ? oMax : result;
    }
    inline static r64_t unitstep(r64_t threshold, r64_t v) noexcept {
        return v < threshold ? 0.0 : 1.0;
    }
    inline static r32_t unitstepf(r32_t threshold, r32_t v) noexcept {
        return v < threshold ? 0.0f : 1.0f;
    }
    inline static r64_t unitstep(r64_t threshold, r64_t range, r64_t v) noexcept {
        if (v < threshold - range) return 0.0;
        if (v > threshold + range) return 1.0;
        return remapnorm(threshold - range, threshold + range, v);
    }
    inline static r32_t unitstepf(r32_t threshold, r32_t range, r32_t v) noexcept {
        if (v < threshold - range) return 0.0f;
        if (v > threshold + range) return 1.0f;
        return remapnormf(threshold - range, threshold + range, v);
    }

    static r64_t smoothstep(r64_t t) noexcept { return  t * t * (3.0 - 2.0 * t); }
    static r32_t smoothstepf(r32_t t) noexcept { return  t * t * (3.0f - 2.0f * t); }
    static r64_t smoothstep(r64_t a, r64_t b, r64_t t) noexcept {
        t = t * t * (3.0 - 2.0 * t);
        return a + t * (b - a);
    }
    static r32_t smoothstepf(r32_t a, r32_t b, r32_t t) noexcept {
        t = t * t * (3.0f - 2.0f * t);
        return a + t * (b - a);
    }

    static r64_t smootherstep(r64_t t) noexcept { return t * t * t * (t * (6.0 * t - 15.0) + 10.0); }
    static r32_t smootherstepf(r32_t t) noexcept { return t * t * t * (t * (6.0f * t - 15.0f) + 10.0f); }
    static r64_t smootherstep(r64_t a, r64_t b, r64_t t) noexcept {
        t = t * t * t * (t * (6.0 * t - 15.0) + 10.0);
        return a + t * (b - a);
    }
    static r32_t smootherstepf(r32_t a, r32_t b, r32_t t) noexcept {
        t = t * t * t * (t * (6.0f * t - 15.0f) + 10.0f);
        return a + t * (b - a);
    }

    

    // Time
    
    static gr_time_t timeStamp() noexcept;
    static void wait(r32_t seconds) noexcept;
    

    
    // Type methods
    
    static void swapInt8(i8_t &a, i8_t &b) noexcept { i8_t temp = a; a = b; b = temp; }
    static void swapUInt8(u8_t &a, u8_t &b) noexcept { u8_t temp = a; a = b; b = temp; }
    static void swapInt16(i16_t &a, i16_t &b) noexcept { i16_t temp = a; a = b; b = temp; }
    static void swapUInt16(u16_t &a, u16_t &b) noexcept { u16_t temp = a; a = b; b = temp; }
    static void swapInt32(i32_t &a, i32_t &b) noexcept { i32_t temp = a; a = b; b = temp; }
    static void swapUInt32(u32_t &a, u32_t &b) noexcept { u32_t temp = a; a = b; b = temp; }
    static void swapReal32(r32_t &a, r32_t &b) noexcept { r32_t temp = a; a = b; b = temp; }
    static void swapReal64(r64_t &a, r64_t &b) noexcept { r64_t temp = a; a = b; b = temp; }

    static bool swapMinInt32(i32_t &a, i32_t &b) noexcept {
        if (a > b) {
            i32_t temp = a;
            a = b;
            b = temp;
            return true;
        }
        return false;
    }
    

    // Swap 16-bit integer from big-endian to little-endian and vice versa.
    static i16_t swapBytesInt16(i16_t value) noexcept {
        return (i16_t)(((value & 0xFF) << 8) | ((value >> 8) & 0xFF));
    }

    // Swap 16-bit unsigned integer from big-endian to little-endian and vice versa.
    static u16_t swapBytesUInt16(u16_t value) noexcept {
        return (u16_t)(((value & 0xFF) << 8) | ((value >> 8) & 0xFF));
    }

    // Swap 32-bit integer from big-endian to little-endian and vice versa.
    static i32_t swapBytesInt32(i32_t value) noexcept {
        return (i32_t)(((value & 0xFF) << 24) | (((value >> 8) & 0xFF) << 16) | (((value >> 16) & 0xFF) << 8) | ((value >> 24) & 0xFF));
    }

    // Swap 32-bit unsigned integer from big-endian to little-endian and vice versa.
    static u32_t swapBytesUInt32(u32_t value) noexcept {
        return (u32_t)(((value & 0xFF) << 24) | (((value >> 8) & 0xFF) << 16) | (((value >> 16) & 0xFF) << 8) | ((value >> 24) & 0xFF));
    }
    
    // Swap 64-bit integer from big-endian to little-endian and vice versa.
    static i64_t swapBytesInt64(i64_t value) noexcept {
        return (i64_t)(((value & 0xFF) << 56) | (((value >> 8) & 0xFF) << 48) | (((value >> 16) & 0xFF) << 40) | (((value >> 24) & 0xFF) << 32) | (((value >> 32) & 0xFF) << 24) | (((value >> 40) & 0xFF) << 16) | (((value >> 48) & 0xFF) << 8) | ((value >> 56) & 0xFF));
    }

    // Swap 64-bit unsigned integer from big-endian to little-endian and vice versa.
    static u64_t swapBytesUInt64(i64_t value) noexcept {
        return (u64_t)(((value & 0xFF) << 56) | (((value >> 8) & 0xFF) << 48) | (((value >> 16) & 0xFF) << 40) | (((value >> 24) & 0xFF) << 32) |
                          (((value >> 32) & 0xFF) << 24) | (((value >> 40) & 0xFF) << 16) | (((value >> 48) & 0xFF) << 8) | ((value >> 56) & 0xFF));
    }

    
    static u8_t reflectLowNibble(u8_t value) noexcept {
        u8_t a = (u8_t)((value & 0x1) << 3);
        u8_t b = (u8_t)((value & 0x2) << 1);
        u8_t c = (u8_t)((value & 0x4) >> 1);
        u8_t d = (u8_t)((value & 0x8) >> 3);
        return a | b | c | d;
    }

    inline static r32_t litteEndianUInt16ToReal(u16_t v) noexcept {
        return (r32_t)((v >> 8) | ((v & 0xFF) << 8)) / UINT16_MAX;
    }
    
    inline static u16_t real32ToLitteEndianUInt16(r32_t v) noexcept {
        if (v < 0.0f)
            v = 0.0f;
        else if (v > 1.0f)
            v = 1.0f;
        u16_t i = (u16_t)(v * UINT16_MAX);
        return (i >> 8) | ((i & 0xFF) << 8);
    }

    
    
    // Math, Signal

    static void buildPowLookUpTable(r32_t power, i32_t resolution, r32_t *outLUT) noexcept;
    
    static r64_t gaussKernel(r64_t x, r64_t sigmaSqr) noexcept;
    static r64_t sinc(r64_t x) noexcept { return x != 0 ? std::sin(x) / x : 1; }
    static r64_t bessel(r64_t x) noexcept;
    static bool hanningWindow(i32_t windowSize, r32_t *outData) noexcept;
    static bool window(i32_t width, SignalWindowType windowType, r32_t alpha, r32_t beta, bool unityGain, r32_t *outCoef) noexcept;

    
    
    static r64_t freqToPos(r64_t freq, r64_t lowFreq, r64_t highFreq, r64_t lowPos, r64_t highPos) noexcept;
    static r64_t freqToPosFast(r64_t freq, r64_t lowFreq, r64_t fMax, r64_t lowPos, r64_t width) noexcept;
    static r64_t posToFreq(r64_t pos, r64_t lowFreq, r64_t highFreq, r64_t lowPos, r64_t highPos) noexcept;
    static r64_t posToFreqFast(r64_t pos, r64_t lowFreq, r64_t fMax, r64_t lowPos, r64_t highPos) noexcept;
    static r64_t freqPosConversionFMax(r64_t lowFreq, r64_t highFreq) noexcept;

    
    //
    
    static r64_t limitDegree360(r64_t angle) noexcept;
    static r64_t shortestAngleOnCircle(r64_t a, r64_t b) noexcept;

    
    //
    
    static i32_t uiGetColorOffset(bool selected, bool highlighted) noexcept;



    // Alignment

    static i32_t aligmnentToIndex(GrAlignment alignment) noexcept;
    static GrAlignment aligmnentByIndex(i32_t index) noexcept;
    static const char *aligmnentName(GrAlignment alignment) noexcept;
    
    
    // Color Model
    static i32_t colorModelComponentsPerPixel(GrColorModel colorModel) noexcept;
    static const char *colorModelName(GrColorModel colorModel) noexcept;
    

    // Color Space
    static const char *colorSpaceName(GrColorSpace colorSpace) noexcept;


    // Color Calibration Reference
    static const char *colorCalibrationReferenceName(GrColorCalibrationReference colorCalibrationReference) noexcept;
    
    
    // Color Combination Modes
    static const char *colorCombinationModeName(GrColorCombine colorCombination) noexcept;
    
    
    // Pixel Layout
    static const char *pixelLayoutName(GrPixelLayout pixelLayout) noexcept;
};



#endif  /* __Gr_h__ */
