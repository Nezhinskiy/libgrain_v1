//
//  Gr.cpp
//  GrLib
//
//  Created by Roald Christesen on 06.05.14.
//

#include "Gr.h"
#include "GrString.h"

#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>


/*
 *  Global variables
 *
 ********************************************************************************/


r32_t Gr::gUInt8ToReal32LUT[256];

const char *Gr::gUtf8WhiteSpaces[] = {
    " ",
    "\t",
    "\r",
    "\n",
    "\f",
    "\v",
    "\u00A0",   // No-Break, similar to the regular space, but it prevents line breaks at that position.
    "\u2003",   // Em Space, a space equal to the current point size of the font.
    "\u2002",   // En Space, half the width of an em space, used for horizontal spacing.
    "\u200A",   // Hair Space, a very narrow space, often used in typography.
    "\u200B",   // Zero Width Space, does not take up any visual space and is often used for fine-grained text layout.
    "\u200C",   // Zero Width Non-Joiner, used to prevent ligatures and joins between characters.
    "\u200D",   // Zero Width Joiner: A space used to enable ligatures and joins between characters.
    "\u2028",   // Line Separator, used to separate lines in text.
    "\u2029",   // Paragraph Separator, used to separate paragraphs in text.
    "\u2007",   // Figure Space, a space of the same width as a digit.
    nullptr
};



void Gr::init() noexcept {

    for (int i = 0; i < 256; i++)
        gUInt8ToReal32LUT[i] = (r32_t)i / 255;
}


/*
 *  FourCC
 *
 ********************************************************************************/


char *Gr::fourCCToStr(fourcc_t value, char *outStr) noexcept {

    if (outStr) {

        char *c = (char *)&value;

#if BYTE_ORDER == LITTLE_ENDIAN
        outStr[0] = c[3] >= 32 ? c[3] : ' ';
        outStr[1] = c[2] >= 32 ? c[2] : ' ';
        outStr[2] = c[1] >= 32 ? c[1] : ' ';
        outStr[3] = c[0] >= 32 ? c[0] : ' ';
#else
        outStr[0] = c[0] >= 32 ? c[0] : ' ';
        outStr[1] = c[1] >= 32 ? c[1] : ' ';
        outStr[2] = c[2] >= 32 ? c[2] : ' ';
        outStr[3] = c[3] >= 32 ? c[3] : ' ';
#endif
        outStr[4] = 0;
    }

    return outStr;
}



fourcc_t Gr::fourCCFromStr(const char *str) noexcept {
    if (str) {
        if (strlen(str) >= 4)
            return (fourcc_t)((((u32_t)str[0]) << 24) | (((u32_t)str[1]) << 16) | (((u32_t)str[2]) << 8) | (u32_t)str[3]);
    }

    return 0;
}



fourcc_t Gr::buildFourCC(u8_t a, u8_t b, u8_t c, u8_t d) noexcept {
    return (fourcc_t)(((u32_t)a << 24) | (((u32_t)b) << 16) | (((u32_t)c) << 8) | (u32_t)d);
}



/*
 *  Error
 *
 ********************************************************************************/


const char *Gr::errToStr(gr_err_t errCode) noexcept {

    struct Item { gr_err_t code; const char *str; };
    
    static Item items[] = {

        { Gr::SUCCESS, "success" },
        { Gr::ERR_UNKNOWN, "unknown" },
        { Gr::ERR_BAD_ARGS, "bad arguments" },
        { Gr::ERR_NULL_DATA, "nullptr where program expected a valid pointer" },
        { Gr::ERR_NO_DATA, "a data buffer was not allocated" },
        { Gr::ERR_UNSUPPORTED_DATA_TYPE, "unsupported data type(s)" },
        { Gr::ERR_UNSUPPORTED_RESOLUTION, "unsupported resolution" },
        { Gr::ERR_UNSUPPORTED_SIZE, "unsupported size" },
        
        { Gr::ERR_DUMMY_VIRTUAL_METHOD_CALLED, "a virtual method was not overridden" },
        
        { Gr::ERR_CLASS_INSTANTIATION_FAILED, "instantiation of an object failed" },
        
        // Memory

        { Gr::ERR_MEM_CANT_ALLOCATE, "memory allocation error" },
        { Gr::ERR_MEM_CANT_GROW, "memory could not grow" },
        { Gr::ERR_MEM_POINTS_TO_ITSELF, "memory pointers must be different" },

        // File
        
        { Gr::ERR_FILE_NO_HANDLE, "file handle is missing" },
        { Gr::ERR_FILE_NO_PATH, "no valid file path" },
        { Gr::ERR_FILE_NO_DATA_FILE, "file is not a data file" },
        { Gr::ERR_FILE_NOT_FOUND, "file not found" },
        { Gr::ERR_FILE_ALLREADY_OPEN, "file is allready opened" },
        { Gr::ERR_FILE_CANT_OPEN, "file could not be opened" },
        { Gr::ERR_FILE_CANT_WRITE, "unable to write to file" },
        { Gr::ERR_FILE_CANT_READ, "unable to read from file" },
        { Gr::ERR_FILE_CANT_CLOSE, "file could not be closed" },
        { Gr::ERR_FILE_CANT_CREATE, "unable to create the file" },
        { Gr::ERR_FILE_CANT_REMOVE, "unable to remove the file" },
        { Gr::ERR_FILE_CANT_SET_POS, "unable to set position in file" },
        { Gr::ERR_FILE_CANT_GET_POS, "unable to get position of file" },

        
        { Gr::ERR_FILE_OVERWRITE_NOT_ALLOWED, "file can not be overwritten" },
        { Gr::ERR_FILE_NO_MORE_DATA_TO_READ, "no more data to read" },
        { Gr::ERR_FILE_BAD_CONTENT, "file contains unexpected (bad) data" },
        { Gr::ERR_FILE_UNSUPPORTED_CONTENT, "file contains unsupported (bad) data" },
        { Gr::ERR_FILE_NOT_OPENED, "file not opened" },
        { Gr::ERR_FILE_UNKNOWN_PROPERTY, "unknown property in data file" },
        { Gr::ERR_FILE_MULTIPLE_PROPERTY, "property used multiple times in data file" },
        { Gr::ERR_FILE_TO_MANY_PROPERTIES, "to many properties in data file" },
        { Gr::ERR_FILE_PROPERTY_NOT_FOUND, "required property not found in data file" },

        { Gr::ERR_FILE_IS_EMPTY, "file is empty" },
        { Gr::ERR_FILE_NO_DIR_PATH, "no directory path" },
        { Gr::ERR_FILE_NO_FILE_NAME, "no file name" },
        { Gr::ERR_FILE_EOF, "file EOF" },
                
        { Gr::ERR_FILE_READ_NEEDS_RECEIVER, "file needs receiver" },
        { Gr::ERR_FILE_READ_RECEIVER_MISMATCH, "file receiver mismatch" },
        { Gr::ERR_FILE_UTF8_ERROR, "file utf8 error" },
        { Gr::ERR_FILE_READER_WITHOUT_FILE, "file reader without file" },
        { Gr::ERR_FILE_LINE_SIZE_TO_BIG, "file line size to big" },
        { Gr::ERR_FILE_INVALID_STREAM, "file invalid stream" },
        { Gr::ERR_FILE_READ_ERROR, "file read error" },
        { Gr::ERR_FILE_FATAL, "fatal file error" },

        { Gr::ERR_RESOURCE_NOT_FOUND, "resource not found" },
        { Gr::ERR_UNSUPPORTED_APP_FONT, "unsupported font" },
        { Gr::ERR_UNABLE_TO_REGISTER_APP_FONT, "unable to register font" },

        { Gr::ERR_FONT_ACTIVATION_FAILED, "unable to activate font" },

        { Gr::ERR_IMG_UNSUPPORTED_DATA_TYPE, "unsupported image data type" },
        { Gr::ERR_IMG_UNSUPPORTED_DIMENSION, "unsupported image dimension" },
        { Gr::ERR_IMG_UNSUPPORTED_PLANARITY, "unsupported image plane structure" },
        { Gr::ERR_IMG_UNUSABLE, "the image can not be used for some reasons" },

        
        // System

        { Gr::ERR_RESOURCE_NOT_FOUND, "resource not found" },
        { Gr::ERR_UNSUPPORTED_APP_FONT, "unsupported app font" },
        { Gr::ERR_UNABLE_TO_REGISTER_APP_FONT, "unable to register app font" },
        { Gr::ERR_FONT_ACTIVATION_FAILED, "font activation failed" },
        
        // String
        
        { Gr::ERR_CSV_CANT_CREATE, "unable to create csv string" },
        { Gr::ERR_CSV_CANT_READ, "unable to read csv string" },
        
        // Numbers
        
        { Gr::ERR_NOT_A_VALID_NUMBER, "not a valid number" },

        // Param
        
        { Gr::ERR_PARAM_UNKNOWN_PARAMETER, "unknown parameter" },
        { Gr::ERR_PARAM_UNKNOWN_VALUE, "unknown parameter value" },
        { Gr::ERR_PARAM_SYNTAX_ERROR, "parameter syntax error" },
        
        //
        
        { Gr::ERR_CONFIG_SYNTAX_ERROR, "configuration syntax error" },
        { Gr::ERR_CONFIG_GROUP_LEVEL_ERROR, "configuration group level error" },

        //
        
        { Gr::ERR_MISSING_ACTION_METHOD, "missing action method" },        

        // Signal

        { Gr::ERR_SIGNAL_SAMPLE_RATE_OUT_OF_RANGE, "signal sample rate out of range" },
        { Gr::ERR_SIGNAL_SAMPLE_RATE_MISMATCH, "signal sample rate mismatch" },
        { Gr::ERR_SIGNAL_UNKNOWN_FILE_FORMAT, "unknown signal file format" },
        { Gr::ERR_SIGNAL_CHANNEL_OUT_OF_RANGE, "signal channel out of range" },
        { Gr::ERR_SIGNAL_INVALID_FILTER, "signal filter is invalid" },
        { Gr::ERR_SIGNAL_SAME_BUFFER_NOT_ALLOWED, "same signal buffers are not allowed" },
        
        // Movie
        
        { Gr::ERR_MOVIE_CANT_GET_DECODER, "unable to get decoder for a track in the movie file" },
        { Gr::ERR_MOVIE_FILE_NOT_SCANNED, "movie file is not scanned" },

        { Gr::ERR_FATAL, "fatal error" },
        { Gr::ERR_SPECIFIC, "specific error" },

        { -1, "" }
    };
    
    
    i32_t index = 0;
    while ((int)items[index].code >= 0) {
        if (items[index].code == errCode)
            return items[index].str;
        index++;
    }

    return "unnamed error";
}



/*
 *  Data type
 *
 ********************************************************************************/


size_t Gr::dataTypeSize(enum GrDataType dataType) noexcept {
    
    switch (dataType) {
        case GrDataType::Bool: return 1;
        case GrDataType::Char: return 1;
        case GrDataType::Int8: return 1;
        case GrDataType::Int16: return 2;
        case GrDataType::Int32: return 4;
        case GrDataType::Int64: return 8;
        case GrDataType::UInt8: return 1;
        case GrDataType::UInt16: return 2;
        case GrDataType::UInt32: return 4;
        case GrDataType::UInt64: return 8;
        case GrDataType::Real32: return 4;
        case GrDataType::Real64: return 8;
        case GrDataType::FourCC: return 4;
        default: return 0;
    }
}



i32_t Gr::dataTypeBitCount(enum GrDataType dataType) noexcept {
    
    switch (dataType) {
        case GrDataType::Bool: return 1;
        case GrDataType::Char: return 8;
        case GrDataType::Int8: return 8;
        case GrDataType::Int16: return 16;
        case GrDataType::Int32: return 32;
        case GrDataType::Int64: return 64;
        case GrDataType::UInt8: return 8;
        case GrDataType::UInt16: return 16;
        case GrDataType::UInt32: return 32;
        case GrDataType::UInt64: return 64;
        case GrDataType::Real32: return 32;
        case GrDataType::Real64: return 64;
        case GrDataType::FourCC: return 32;
        case GrDataType::Fix: return 64;    // sizeof(GrFix)
        default: return 0;
    }
}



const char *Gr::dataTypeName(enum GrDataType dataType) noexcept {
    
    switch (dataType) {
        case GrDataType::Bool: return "Bool";
        case GrDataType::Char: return "Char";
        case GrDataType::Int8: return "Int8";
        case GrDataType::Int16: return "Int16";
        case GrDataType::Int32: return "Int32";
        case GrDataType::Int64: return "Int64";
        case GrDataType::UInt8: return "UInt8";
        case GrDataType::UInt16: return "UInt16";
        case GrDataType::UInt32: return "UInt32";
        case GrDataType::UInt64: return "UInt64";
        case GrDataType::Real32: return "Real32";
        case GrDataType::Real64: return "Real64";
        case GrDataType::FourCC: return "FourCC";
        case GrDataType::Fix: return "Fix";
        default: return "Undefined";
    }
}



enum GrDataType Gr::dataTypeByName(const char *name) noexcept {
    
    if (!name)
        return GrDataType::Undefined;
    
    if (!strcmp(name, "Bool")) return GrDataType::Bool;
    if (!strcmp(name, "Char")) return GrDataType::Char;
    if (!strcmp(name, "Int8")) return GrDataType::Int8;
    if (!strcmp(name, "Int16")) return GrDataType::Int16;
    if (!strcmp(name, "Int32")) return GrDataType::Int32;
    if (!strcmp(name, "Int64")) return GrDataType::Int64;
    if (!strcmp(name, "UInt8")) return GrDataType::UInt8;
    if (!strcmp(name, "UInt16")) return GrDataType::UInt16;
    if (!strcmp(name, "UInt32")) return GrDataType::UInt32;
    if (!strcmp(name, "UInt64")) return GrDataType::UInt64;
    if (!strcmp(name, "Real")) return GrDataType::Real32;
    if (!strcmp(name, "Real32")) return GrDataType::Real32;
    if (!strcmp(name, "Real64")) return GrDataType::Real64;
    if (!strcmp(name, "FourCC")) return GrDataType::FourCC;
    if (!strcmp(name, "Fix")) return GrDataType::Fix;
    if (!strcmp(name, "Pointer")) return GrDataType::Pointer;
    
    return GrDataType::Undefined;
}



bool Gr::dataTypeIsInteger(GrDataType dataType) noexcept {
    
    switch (dataType) {
        case GrDataType::Char:
        case GrDataType::Int8:
        case GrDataType::Int16:
        case GrDataType::Int32:
        case GrDataType::Int64:
        case GrDataType::UInt8:
        case GrDataType::UInt16:
        case GrDataType::UInt32:
        case GrDataType::UInt64:
        case GrDataType::FourCC:
            return true;
            
        default:
            return false;
    }
}



bool Gr::dataTypeIsReal(GrDataType dataType) noexcept {
    
    switch (dataType) {
        case GrDataType::Real32:
        case GrDataType::Real64:
            return true;
            
        default:
            return false;
    }
}



/*
 *  Utilities
 *
 ********************************************************************************/


i64_t Gr::dataChecksum(void *data, size_t len) noexcept {

    i64_t result = 0;
    i8_t *p = (i8_t *)data;
    for (size_t i = 0; i < len; i++) {
        result += *p++;
    }
    return result;
}



i32_t Gr::popCountInt32(i32_t v) noexcept {
    
    static const u32_t mask[] = { 0x55555555, 0x33333333, 0x0f0f0f0f, 0x01010101 };
    const u32_t *p;
    u32_t tmp;

    p = (u32_t *)&v;
    tmp = *p - ((*p >> 1) & mask[0]);
    tmp = (tmp & mask[1]) + ((tmp >> 2) & mask[1]);
    return ((tmp + (tmp >> 4)) & mask[2]) * mask[3] >> 24;
}



i32_t Gr::popCountInt64(i64_t v) noexcept {
    
    static const u64_t mask[] = { 0x5555555555555555, 0x3333333333333333, 0x0f0f0f0f0f0f0f0f, 0x0101010101010101 };
    const u64_t *p;
    u64_t tmp;
    
    p = (u64_t *)&v;
    
    tmp = *p - ((*p >> 1) & mask[0]);
    tmp = (tmp & mask[1]) + ((tmp >> 2) & mask[1]);
    return ((tmp + (tmp >> 4)) & mask[2]) * mask[3] >> 56;
}



i64_t Gr::key64two32(i32_t a, i32_t b) noexcept {
    
    return a < 0 || b < 0 ? -1 : a < b ? ((i64_t)a << 32) | b : ((i64_t)b << 32) | a;
}



// Key/value pairs

i32_t Gr::valueForKey(const char *key, const GrKeyValue *items) noexcept {

    if (items != nullptr) {
        auto item = items;
        while (item->key != nullptr) {
            if (strcmp(key, item->key) == 0) {
                return item->value;
            }
            item++;
        }
    }
    
    return -1;
}



const char *Gr::keyForValue(i32_t value, const GrKeyValue *items) noexcept {

    if (items != nullptr) {
        auto item = items;
        while (item->value != GR_MIN_I32) {
            if (value == item->value) {
                return item->key;
            }
            item++;
        }
    }
    
    return "";
}


char Gr::randomChar(const char *table, i32_t tableLength) noexcept {

    if (table != nullptr) {
        return table[randomInt32(tableLength - 1)];
    }
    else {
        return 0;
    }
}



i32_t Gr::copyBoundsInt32(i32_t length, i32_t srcSize, i32_t srcOffset, i32_t desSize, i32_t desOffset, i32_t &outSrcOffset, i32_t &outDesOffset) noexcept {
    
    i64_t outSrcOffset64;
    i64_t outDesOffset64;
    length = (i32_t)copyBoundsInt64(length, srcSize, srcOffset, desSize, desOffset, outSrcOffset64, outDesOffset64);
    outSrcOffset = (i32_t)outSrcOffset64;
    outDesOffset = (i32_t)outDesOffset64;
    return length;
}



i64_t Gr::copyBoundsInt64(i64_t length, i64_t srcSize, i64_t srcOffset, i64_t desSize, i64_t desOffset, i64_t &outSrcOffset, i64_t &outDesOffset) noexcept {

    outSrcOffset = outDesOffset = 0;

    if (length < 1 || srcSize < 1 || desSize < 1 ||              // Nothing to copy
        desOffset >= desSize || (desOffset + length - 1) < 0) {  // No intersection
        return 0;
    }
    
    if (srcOffset < 0) {
        i64_t n = -srcOffset;

        length -= n;
        desOffset += n;
        srcOffset = 0;

        if (length < 1)
            return 0;
    }

    if (srcOffset + length > srcSize) {
        length -= (srcOffset + length) - srcSize;
        if (length < 1)
            return 0;
    }

    if (desOffset < 0) {
        i64_t n = -desOffset;
        
        length -= n;
        srcOffset += n;
        desOffset = 0;

        if (length < 1)
            return 0;
    }
    
    if (desOffset + length > desSize) {
        length -= (desOffset + length) - desSize;
        if (length < 1)
            return 0;
    }
    
    outSrcOffset = srcOffset;
    outDesOffset = desOffset;
    
    return length;
}



i64_t Gr::next_pow2(i64_t x) noexcept {

    i32_t power = 2;
    while (x >>= 1)
        power <<= 1;
    return power;
}



i32_t Gr::pad_two(i32_t length) noexcept {
    
    i32_t n = 1;
    while (n < length)
        n <<= 1;
    return n;
}


        
gr_time_t Gr::timeStamp() noexcept {

    struct timeval  tv;
    struct timezone tz;
    gettimeofday(&tv, &tz);
    return tv.tv_sec * 1000 + tv.tv_usec / 1000;
}



void Gr::wait(r32_t seconds) noexcept {
    
    gr_time_t tEnd = timeStamp() + (gr_time_t)(seconds * 1000);
    while (timeStamp() < tEnd) {};
}



/*
 *  Math
 *
 ********************************************************************************/


void Gr::buildPowLookUpTable(r32_t power, i32_t resolution, r32_t *outLUT) noexcept {
    
    for (i32_t i = 0; i < resolution; i++)
        outLUT[i] = powf((r32_t)i / (resolution - 1), power);
}

        
        
r64_t Gr::gaussKernel(r64_t x, r64_t sigmaSqr) noexcept {

    // TODO: Check formula!
    
    r64_t p = std::pow(M_E, -((x * x) / (2 * sigmaSqr)));
    return (1.0 / (std::sqrt(M_TAU * sigmaSqr))) * p;
}



r64_t Gr::bessel(r64_t x) noexcept {
            
    r64_t sum = 1.0;
            
    for (i32_t i = 1; i < 10; i++) {
        r64_t xToIPower = std::pow(x / 2.0, (r64_t)i);
        r64_t factorial = 1.0;
        for (i32_t j = 1; j <= i; j++)
            factorial *= j;
        sum += std::pow(xToIPower / factorial, 2.0);
    }
            
    return sum;
}



bool Gr::hanningWindow(i32_t windowSize, r32_t *outData) noexcept {

    if (windowSize > 0 && outData) {
        for (i32_t i = 0; i < windowSize; i++)
            outData[i] = 0.5 * (1.0 - std::cos((M_TAU * i) / (windowSize - 1)));
        return true;
    }
    
    return false;
}



bool Gr::window(i32_t windowSize, SignalWindowType windowType, r32_t alpha, r32_t beta, bool unityGain, r32_t *outCoef) noexcept {
    
    if (windowType < (SignalWindowType)0 || windowType > SignalWindowType::Last || windowSize < 1 || !outCoef)
        return false;
    
    alpha = Gr::clampReal32(alpha);
    beta = Gr::clampReal32(beta, 0, 10);

    
    if (windowType == SignalWindowType::Kaiser || windowType == SignalWindowType::FlatTop)
        alpha = 0;


    r32_t winCoef[windowSize + 2];
    
    i32_t topWidth = (i32_t)(alpha * (r32_t)windowSize);
    if (topWidth % 2 != 0)
        topWidth++;
    if (topWidth > windowSize)
        topWidth = windowSize;
    i32_t m = windowSize - topWidth;
    r32_t dm = m + 1;

    
    // Calculate the window for with / 2 points, then fold the window over (at the bottom)
    // topWidth points will be set to 1
    
    i32_t j = 0;

    switch (windowType) {
        
        case SignalWindowType::Kaiser:
            {
                r32_t arg;
                for (j = 0; j < windowSize; j++) {
                    arg = beta * std::sqrt(1.0 - std::pow(((r64_t)(2 * j + 2) - dm) / dm, 2.0));
                    winCoef[j] = bessel(arg) / bessel(beta);
                }
            }
            break;
            
        case SignalWindowType::Sinc:    // Lanczos
            {
                for (j = 0; j < windowSize; j++)
                    winCoef[j] = sinc((r64_t)(2 * j + 1 - m) / dm * M_PI);
                for (j = 0; j < windowSize; j++)
                    winCoef[j] = std::pow(winCoef[j], beta);
            }
            break;
            
        case SignalWindowType::Sine:
            {
                for (j = 0; j < windowSize / 2; j++)
                    winCoef[j] = std::sin((r64_t)(j + 1) * M_PI / dm);
                for (j = 0; j < windowSize / 2; j++)
                    winCoef[j] = std::pow(winCoef[j], beta);
            }
            break;
            
        case SignalWindowType::Hanning:
            {
                for (j = 0; j < m / 2; j++)
                    winCoef[j] = 0.5f - 0.5f * std::cos((r64_t)(j + 1) * M_TAU / dm);
            }
            break;
            
        case SignalWindowType::Hamming:
            {
                for (j = 0; j < m / 2; j++)
                    winCoef[j] = 0.54f - 0.46f * std::cos((r64_t)(j + 1) * M_TAU / dm);
            }
            break;
        
        case SignalWindowType::Blackman:
            {
                for (j = 0; j < m / 2; j++) {
                    winCoef[j] = 0.42f
                    - 0.50f * std::cos((r64_t)(j + 1) * M_TAU / dm)
                    + 0.08f * std::cos((r64_t)(j + 1) * M_TAU * 2.0 / dm);
                }
            }
            break;
        
        case SignalWindowType::FlatTop:
            {
                for (j = 0; j <= m / 2; j++) {
                    winCoef[j] = 1
                    - 1.93293488969227f * std::cos((r64_t)(j + 1) * M_TAU / dm)
                    + 1.28349769674027f * std::cos((r64_t)(j + 1) * M_TAU * 2.0 / dm)
                    - 0.38130801681619f * std::cos((r64_t)(j + 1) * M_TAU * 3.0 / dm)
                    + 0.02929730258511f * std::cos((r64_t)(j + 1) * M_TAU * 4.0 / dm);
                }
            }
            break;
            
        case SignalWindowType::BlackmanHarris:
            {
                for (j = 0; j < m / 2; j++) {
                    winCoef[j] = 0.35875f
                    - 0.48829f * std::cos((r64_t)(j + 1) * M_TAU / dm)
                    + 0.14128f * std::cos((r64_t)(j + 1) * M_TAU * 2.0 / dm)
                    - 0.01168f * std::cos((r64_t)(j + 1) * M_TAU * 3.0 / dm);
                }
            }
            break;
            
        case SignalWindowType::BlackmanNuttall:
            {
                for (j = 0; j < m / 2; j++) {
                    winCoef[j] = 0.3535819f
                    - 0.4891775f * std::cos((r64_t)(j + 1) * M_TAU / dm)
                    + 0.1365995f * std::cos((r64_t)(j + 1) * M_TAU * 2.0 / dm)
                    - 0.0106411f * std::cos((r64_t)(j + 1) * M_TAU * 3.0 / dm);
                }
            }
            break;
            
        case SignalWindowType::Nuttall:
            {
                for (j = 0; j < m / 2; j++) {
                    winCoef[j] = 0.355768f
                    - 0.487396f * std::cos((r64_t)(j + 1) * M_TAU / dm)
                    + 0.144232f * std::cos((r64_t)(j + 1) * M_TAU * 2.0 / dm)
                    - 0.012604f * std::cos((r64_t)(j + 1) * M_TAU * 3.0 / dm);
                }
            }
            break;
        
        case SignalWindowType::KaiserBessel:
            {
                for (j = 0; j <= m / 2; j++) {
                    winCoef[j] = 0.402f
                    - 0.498f * std::cos(M_TAU * (r64_t)(j + 1) / dm)
                    + 0.098f * std::cos(2.0 * M_TAU * (r64_t)(j + 1) / dm)
                    + 0.001f * std::cos(3.0 * M_TAU * (r64_t)(j + 1) / dm);
                }
            }
            break;
            
        case SignalWindowType::Trapezoid:
            {    // Rectangle for alpha = 1, triangle for alpha = 0
                i32_t k = m / 2;
                if (m % 2)
                    k++;
                for (j = 0; j < k; j++)
                    winCoef[j] = (r64_t)(j + 1) / (r64_t)k;
            }
            break;
    
        case SignalWindowType::Gauss:
            {
                // This definition is from http://en.wikipedia.org/wiki/Window_function (Gauss Generalized normal window)
                // We set their p = 2, and use alpha in the numerator, instead of sigma in the denominator, as most others do.
                // alpha = M_E puts the Gauss window response midway between the Hanning and the Flattop (basically what we want).
                // It also gives the same bw as the Gauss window used in the HP 89410A Vector Signal Analyzer.
                // alpha = 1.8 puts it quite close to the Hanning.
                
                for (j = 0; j < m / 2; j++) {
                    winCoef[j] = ((r64_t)(j + 1) - dm / 2.0) / (dm / 2.0) * M_E;
                    winCoef[j] *= winCoef[j];
                    winCoef[j] = std::exp(-winCoef[j]);
                }
            }
            break;
    }


    
    // Fold the coefficients over

    for (j = 0; j < m / 2; j++)
        winCoef[windowSize - j - 1] = winCoef[j];
    

    // This is the flat top if alpha > 0. Cannot be applied to a Kaiser or Flat Top.
    
    if (windowType != SignalWindowType::Kaiser && windowType != SignalWindowType::FlatTop) {
        for (j = m / 2; j < windowSize - m / 2; j++)
            winCoef[j] = 1;
    }

 
    // This will set the gain of the window to 1. Only the Flattop window has unity gain by design.

    if (unityGain) {
        double sum = 0.0;
        for (j = 0; j < windowSize; j++)
            sum += winCoef[j];
         sum /= (r64_t)windowSize;
        if (sum != 0.0) {
            for (j = 0; j < windowSize; j++)
                winCoef[j] /= sum;
        }
    }


    // The result

    Gr::copy(outCoef, winCoef, windowSize);
    
    return true;
}



/*
 *
 *
 ********************************************************************************/


r64_t Gr::freqToPos(r64_t freq, r64_t lowFreq, r64_t highFreq, r64_t lowPos, r64_t highPos) noexcept {

    if (lowFreq >= highFreq || lowFreq <= 0.0)
        return -1.0;
    
    r64_t fMax = std::log(highFreq / lowFreq) / M_LN2;
    r64_t f = (std::log(freq / lowFreq) / M_LN2) / fMax;
    return (r32_t)(lowPos + f * (highPos - lowPos));
}



r64_t Gr::freqToPosFast(r64_t freq, r64_t lowFreq, r64_t fMax, r64_t lowPos, r64_t width) noexcept {

    r64_t f = (std::log(freq / lowFreq) / M_LN2) / fMax;
    return (r32_t)(lowPos + f * width);
}



r64_t Gr::posToFreq(r64_t pos, r64_t lowFreq, r64_t highFreq, r64_t lowPos, r64_t highPos) noexcept {
    
    r64_t fMax = std::log(highFreq / lowFreq) / M_LN2;
    return std::exp((((pos - lowPos) / (highPos - lowPos)) * fMax) * M_LN2) * lowFreq;
}



r64_t Gr::posToFreqFast(r64_t pos, r64_t lowFreq, r64_t fMax, r64_t lowPos, r64_t highPos) noexcept {

    return std::exp((((pos - lowPos) / (highPos - lowPos)) * fMax) * M_LN2) * lowFreq;
}



r64_t Gr::freqPosConversionFMax(r64_t lowFreq, r64_t highFreq) noexcept {

    return lowFreq >= highFreq ? 1.0 : std::log(highFreq / lowFreq) / M_LN2;
}



r64_t Gr::limitDegree360(r64_t angle) noexcept {

    angle = fmod(angle, 360.0);
    if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}



r64_t Gr::shortestAngleOnCircle(r64_t a, r64_t b) noexcept {

    r64_t signedDelta = 0.0;
    r64_t rawDelta = a > b ? a - b : b - a;
    r64_t modDelta = std::fmod(rawDelta, 360.0);
    if (modDelta > 180.0) {
        signedDelta = 360.0 - modDelta;    // There is a shorter path in opposite direction
        if (b > a)
            return -signedDelta;
    }
    else {
        signedDelta = modDelta;
        if (a > b)
            return -signedDelta;
    }

    return signedDelta;
}



/*
 *
 *
 ********************************************************************************/


i32_t Gr::uiGetColorOffset(bool selected, bool highlighted) noexcept {

    if (selected)
        return highlighted ? UI_COLOR_OFFSET_SELECTED_HIGHLIGHTED : UI_COLOR_OFFSET_SELECTED;
    else
        return highlighted ? UI_COLOR_OFFSET_HIGHLIGHTED : UI_COLOR_OFFSET_NORMAL;
}



/*
 *  Alignment
 *
 ********************************************************************************/


i32_t Gr::aligmnentToIndex(GrAlignment alignment) noexcept {
    
    switch (alignment) {
        case GrAlignment::TopLeft: return 0;
        case GrAlignment::Top: return 1;
        case GrAlignment::TopRight: return 2;
        case GrAlignment::Left: return 3;
        case GrAlignment::Center: return 4;
        case GrAlignment::Right: return 5;
        case GrAlignment::BottomLeft: return 6;
        case GrAlignment::Bottom: return 7;
        case GrAlignment::BottomRight: return 8;
        case GrAlignment::Zero: return 9;
    }
}



GrAlignment Gr::aligmnentByIndex(i32_t index) noexcept {
    
    switch (index) {
        case 0: return GrAlignment::TopLeft;
        case 1: return GrAlignment::Top;
        case 2: return GrAlignment::TopRight;
        case 3: return GrAlignment::Left;
        case 4: return GrAlignment::Center;
        case 5: return GrAlignment::Right;
        case 6: return GrAlignment::BottomLeft;
        case 7: return GrAlignment::Bottom;
        case 8: return GrAlignment::BottomRight;
        case 9: return GrAlignment::Zero;
        default: return GrAlignment::Center;
    }
}



const char *Gr::aligmnentName(GrAlignment alignment) noexcept {
    
    switch (alignment) {
        case GrAlignment::TopLeft: return "Top left";
        case GrAlignment::Top: return "Top";
        case GrAlignment::TopRight: return "Top right";
        case GrAlignment::Left: return "Left";
        case GrAlignment::Center: return "Center";
        case GrAlignment::Right: return "Right";
        case GrAlignment::BottomLeft: return "Bottom left";
        case GrAlignment::Bottom: return "Bottom";
        case GrAlignment::BottomRight: return "Bottom right";
        case GrAlignment::Zero: return "Zero";
    }
}



/*
 *  Color Model
 *
 ********************************************************************************/


i32_t Gr::colorModelComponentsPerPixel(GrColorModel colorModel) noexcept {
    
    switch (colorModel) {
        case GrColorModel::Bayer:
        case GrColorModel::Lumina:
            return 1;
        case GrColorModel::LuminaAlpha:
            return 2;
        case GrColorModel::RGB:
        case GrColorModel::YUV:
        case GrColorModel::XYZ:
        case GrColorModel::HSV:
        case GrColorModel::L_a_b:
            return 3;
        case GrColorModel::RGBA:
        case GrColorModel::CMYK:
            return 4;
        default:
            return 0;
    }
}



const char *Gr::colorModelName(GrColorModel colorModel) noexcept {
    
    switch (colorModel) {
        case GrColorModel::Lumina: return "Lumina";
        case GrColorModel::LuminaAlpha: return "Lumina Alpha";
        case GrColorModel::RGB: return "RGB";
        case GrColorModel::RGBA: return "RGBA";
        case GrColorModel::CMYK: return "CMYK";
        case GrColorModel::YUV: return "YUV";
        case GrColorModel::XYZ: return "XYZ";
        case GrColorModel::HSV: return "HSV";
        case GrColorModel::L_a_b: return "L*a*b";
        case GrColorModel::Bayer: return "Bayer Pattern";
        default: return "Undefined";
    }
}



/*
 *  Color Space
 *
 ********************************************************************************/


const char *Gr::colorSpaceName(GrColorSpace colorSpace) noexcept {
    
    switch (colorSpace) {
        case GrColorSpace::sRGB: return "sRGB";
        case GrColorSpace::AdobeRGB_1998: return "AdobeRGB 1998";
        case GrColorSpace::CIE: return "CIE";
        case GrColorSpace::Apple: return "Apple";
        case GrColorSpace::ProPhoto: return "ProPhoto";
        default: return "Undefined";
    }
}



/*
 *  Color Calibration Reference
 *
 ********************************************************************************/


const char *Gr::colorCalibrationReferenceName(GrColorCalibrationReference colorCalibrationReference) noexcept {
    
    switch (colorCalibrationReference) {
        case GrColorCalibrationReference::D50: return "D50";
        case GrColorCalibrationReference::D65: return "D65";
        default: return "Undefined";
    }
}



/*
 *  Color Combination Modes
 *
 ********************************************************************************/


const char *Gr::colorCombinationModeName(GrColorCombine colorCombination) noexcept {
    
    switch (colorCombination) {
        case GrColorCombine::Normal: return "Normal";
        case GrColorCombine::Add: return "Add";
        case GrColorCombine::Subtract: return "Subtract";
        case GrColorCombine::Multiply: return "Multiply";
        case GrColorCombine::Screen: return "Screen";
        case GrColorCombine::Overlay: return "Overlay";
        case GrColorCombine::SoftLight: return "Soft light";
        case GrColorCombine::HardLight: return "Hard light";
        case GrColorCombine::Hue: return "Hue";
        case GrColorCombine::Color: return "Color";
        case GrColorCombine::Luminosity: return "Luminosity";
        default: return "Unknown";
    }
}



/*
 *
 *
 ********************************************************************************/


const char *Gr::pixelLayoutName(GrPixelLayout pixelLayout) noexcept {
    
    switch (pixelLayout) {
        case GrPixelLayout::YUV420P8: return "YUV 420, planar 8 bit";
        case GrPixelLayout::YUV420Biplanar8: return "YUV 420, biplanar 8 bit";
        case GrPixelLayout::YUV422P10_16: return "YUV 422, planar 10 bit as 16 bit values";
        case GrPixelLayout::ARGB32: return "ARGB 32 bit";
        case GrPixelLayout::ARGB64: return "ARGB 64 bit";
        case GrPixelLayout::YUV422S8: return "YUV 422, packed 8 bit";
        case GrPixelLayout::YUV422S10: return "YUV 422, packed 10 bit";
        case GrPixelLayout::YUV422S16: return "YUV 422, packed 16 bit";
        case GrPixelLayout::YUV4444S16: return "YUV 4444, packed 16 bit";
        default: return "Unknown";
    }
}

