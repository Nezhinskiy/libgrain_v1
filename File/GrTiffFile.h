//
//  GrTiffFile.hpp
//  GrLib
//
//  Created by Roald Christesen on 18.11.23.
//

// Limitations:
// Does not support compressed data.
// Does not support BigTiff.
// Uses one strip only for image data.
// Supports u8_t, u16_t, u32_t and r32_t samples.

// Features:
// Can write GeoTiff tags.

// Information on TIFF and BigTIFF:
// https://www.awaresystems.be/imaging/tiff.html
// https://www.awaresystems.be/imaging/tiff/bigtiff.html

// Information on GeoTIFF:
// https://github.com/opengeospatial/geotiff
// http://geotiff.maptools.org/spec/geotiff6.html
// https://www.geospatialworld.net/article/geotiff-a-standard-image-file-format-for-gis-applications/
// https://www.ogc.org/standard/geotiff/
// https://geotiffjs.github.io
// https://www.cogeo.org/
// https://openlayers.org/en/latest/examples/?q=GeoTIFF
// https://www.ogc.org/standard/geotiff/
// https://github.com/opengeospatial
// https://docs.geotools.org/latest/javadocs/org/geotools/coverage/grid/io/imageio/geotiff/codes/GeoTiffGCSCodes.html


#ifndef __GrTiffFile_h__
#define __GrTiffFile_h__

#include "Gr.h"
#include "GrFile.h"



enum class GrTiffTag : u16_t {
    ImageWidth = 256,
    ImageHeight = 257,
    BitsPerSample = 258,
    Compression = 259,
    PhotometricInterpretation = 262,
    FillOrder = 266,
    StripOffsets = 273,
    SamplesPerPixel = 277,
    RowsPerStrip = 278,
    StripByteCounts = 279,
    MinSampleValue = 280,
    MaxSampleValue = 281,
    XResolution = 282,
    YResolution = 283,
    PlanarConfig = 284,
    ResolutionUnit = 296,
    SampleFormat = 339,
    SMinSampleValue = 340,
    SMaxSampleValue = 341,
    
    GeoModelPixelScale = 33550,
    GeoModelTiepoint = 33922,
    GeoModelTransformation = 34264,
    GeoDirectory = 34735,
    GeoDoubleParams = 34736,
    GeoAsciiParams = 34737,
    
    GDAL_NoData = 42113
};

enum class GrGeoTiffKey : u16_t {
    Ignore = 0,
    GTModelTypeGeoKey = 1024,
    GTRasterTypeGeoKey = 1025,
    GTCitationGeoKey = 1026,
    GeographicTypeGeoKey = 2048,
    GeogCitationGeoKey = 2049,
    GeogGeodeticDatumGeoKey = 2050,
    GeogPrimeMeridianGeoKey = 2051,
    GeogLinearUnitsGeoKey = 2052,
    GeogLinearUnitSizeGeoKey = 2053,
    GeogAngularUnitsGeoKey = 2054,
    GeogAngularUnitSizeGeoKey = 2055,
    GeogEllipsoidGeoKey = 2056,
    GeogSemiMajorAxisGeoKey = 2057,
    GeogSemiMinorAxisGeoKey = 2058,
    GeogInvFlatteningGeoKey = 2059,
    GeogAzimuthUnitsGeoKey = 2060,
    GeogPrimeMeridianLongGeoKey = 2061,
    ProjectedCSTypeGeoKey = 3072,
    PCSCitationGeoKey = 3073,
    ProjectionGeoKey = 3074,
    ProjCoordTransGeoKey = 3075,
    ProjLinearUnitsGeoKey = 3076,
    ProjLinearUnitSizeGeoKey = 3077,
    ProjStdParallel1GeoKey = 3078,
    ProjStdParallel2GeoKey = 3079,
    ProjNatOriginLongGeoKey = 3080,
    ProjNatOriginLatGeoKey = 3081,
    ProjFalseEastingGeoKey = 3082,
    ProjFalseNorthingGeoKey = 3083,
    ProjFalseOriginLongGeoKey = 3084,
    ProjFalseOriginLatGeoKey = 3085,
    ProjFalseOriginEastingGeoKey = 3086,
    ProjFalseOriginNorthingGeoKey = 3087,
    ProjCenterLongGeoKey = 3088,
    ProjCenterLatGeoKey = 3089,
    ProjCenterEastingGeoKey = 3090,
    ProjCenterNorthingGeoKey = 3091,
    ProjScaleAtNatOriginGeoKey = 3092,
    ProjScaleAtCenterGeoKey = 3093,
    ProjAzimuthAngleGeoKey = 3094,
    ProjStraightVertPoleLongGeoKey = 3095,
    VerticalCSTypeGeoKey = 4096,
    VerticalCitationGeoKey = 4097,
    VerticalDatumGeoKey = 4098,
    VerticalUnitsGeoKey = 4099,
    CoordinateEpochGeoKey = 5120
};


enum class GrTiffType : u16_t {
    Byte = 1,       // 8-bit unsigned integer.
    Ascii = 2,      // 8-bit, NULL-terminated string.
    Short = 3,      // 16-bit unsigned integer.
    Long = 4,       // 32-bit unsigned integer.
    Rational = 5,   // Two 32-bit unsigned integers.
    SByte = 6,      // 8-bit signed integer
    Undefine = 7,   // 8-bit byte
    SShort = 8,     // 16-bit signed integer
    SLong = 9,      // 32-bit signed integer
    SRational = 10, // Two 32-bit signed integers
    Float = 11,     // 4-byte single-precision IEEE floating-point value
    Double = 12,    // 8-byte double-precision IEEE floating-point value
    
    Long8 = 16,     // BigTiff 8-byte unsigned integer.
    SLong8 = 17,    // BigTiff 8-byte usigned integer.
    IFD8 = 18       // BigTiff 8-byte unsigned IFD offset.
};


struct GrTiffEntry {
    GrTiffTag mTag;
    GrTiffType mType;
    u32_t mCount;
    u32_t mOffset;
};


struct GrGeoTiffEntry {
    GrGeoTiffKey mKey;
    u16_t mLocation;
    u16_t mCount;
    u16_t mOffset;
};



struct GrTiffEntryPreparation {
    GrTiffEntry mEntry;
    i64_t mPosInFile;
    i64_t mDataSize;
    i64_t mTempFilePos;
    
    static bool tagComparator(const GrTiffEntryPreparation &ep1, const GrTiffEntryPreparation &ep2) {
        return ep1.mEntry.mTag < ep2.mEntry.mTag;
    }
    
    void print(FILE *stream = stdout) {
        fprintf(stream, "mEntry: mTag: %hu, mType: %hu, mCount: %d, mOffset: %d, mPosInFile: %lld, mDataSize: %lld, mTempFilePos: %lld\n", mEntry.mTag, mEntry.mType, mEntry.mCount, mEntry.mOffset, mPosInFile, mDataSize, mTempFilePos);
    }
};

struct GrGeoTiffEntryPreparation {
    GrGeoTiffEntry mEntry;
    i64_t mPosInFile;
    i64_t mDataSize;
    i64_t mTempFilePos;

    static bool tagComparator(const GrGeoTiffEntryPreparation &ep1, const GrGeoTiffEntryPreparation &ep2) {
        return ep1.mEntry.mKey < ep2.mEntry.mKey;
    }

    void print(FILE *stream = stdout) {
        fprintf(stream, "mGeoEntry: mKey: %hu, mLocation: %hu, mCount: %hu, mOffset: %hu, mPosInFile: %lld, mDataSize: %lld, mTempFilePos: %lld\n", mEntry.mKey, mEntry.mLocation, mEntry.mCount, mEntry.mOffset, mPosInFile, mDataSize, mTempFilePos);
    }
};



struct GrGeoTiffTiePoint {
    GrVec3d mRasterPos;
    GrVec3d mModelPos;
};



class GrImage;



class GrTiffFile : public GrFile {
    
public:
    enum {
        SampleFormat_Undefined = 0,
        SampleFormat_UInt = 1,
        SampleFormat_Int = 2,
        SampleFormat_IEEEFP = 3,
        SampleFormat_VOID = 4,
        SampleFormat_ComplexInt = 5,
        SampleFormat_ComplexIEEEFP = 6,
        
        Photometric_MinIsWhite = 0,
        Photometric_MinIsBlack = 1,
        Photometric_RGB = 2,
        Photometric_Palette = 3,
        Photometric_Mask = 4,
        Photometric_Separated = 5,
        Photometric_YCbCr = 6,
        Photometric_CIELAB = 8,
        Photometric_ICCLAB = 9,
        Photometric_ITULAB = 10,
        Photometric_LOGL = 32844,
        Photometric_LOGLUV = 32845,
        Photometric_CFA = 32803,
        Photometric_LinearRaw = 34892,
        Photometric_Depth = 51177,
        
        PlanarConfig_Contig = 1,
        PlanarConfig_Separate = 2,
        
        HeaderSize = 8,
        IFDEntryCountSize = 2,
        IFDEntrySize = 12,
        NextIFDPosSize = 4,
        GeoHeaderSize = 4 * 2,
        GeoEntrySize =  4 * 2,


        // GeoTIFF
        
        GeoModelTypeProjected = 1,      // Projection Coordinate System
        GeoModelTypeGeographic = 2,     // Geographic latitude-longitude System
        GeoModelTypeGeocentric = 3,     // Geocentric (X, Y, Z) Coordinate System
        
        GeoRasterPixelIsArea  = 1,
        GeoRasterPixelIsPoint = 2,
                
        // Angular Units
        GeoAngular_Radian = 9101,
        GeoAngular_Degree = 9102,
        GeoAngular_Arc_Minute = 9103,
        GeoAngular_Arc_Second = 9104,
        GeoAngular_Grad = 9105,
        GeoAngular_Gon = 9106,
        GeoAngular_DMS = 9107,
        GeoAngular_DMS_Hemisphere = 9108,
    };
    

    using GrFile::createVerboseFile;    
    
protected:
    bool mDropAlpha = false;

    bool mBigEndian = true;
    u16_t mEndian = 0x4d4d;     // 0x4949 (little endian) or 0x4d4d (big endian).
    u16_t mMagic = 0x002a;
    u32_t mIFDOffset = -1;      // Undefined

    GrString mTempDataFilePath;
    GrFile *mTempDataFile = nullptr;
    i64_t mDataSize = 0;

    GrString mTempGeoDataFilePath;
    GrFile *mTempGeoDataFile = nullptr;
    i64_t mGeoDataSize = 0;

    
    std::vector<GrTiffEntryPreparation> mEntryPreparations;
    std::vector<i64_t> mStripOffsets;
    // i64_t mDataSize = 0; Todo:!!!!
    i64_t mEntryDataPos = 0;
    i64_t mEntryDataWritePos = -1;
    i64_t mPixelDataPos = -1;

    std::vector<GrGeoTiffEntryPreparation> mGeoEntryPreparations;
    std::vector<GrGeoTiffTiePoint> mGeoTiePoints;
    GrString mGeoAsciiString;
    GrVec3d mGeoPixelScale = { 1, 1, 0 };
    i64_t mGeoDirectoryPos = -1;
    i32_t mGeoDoubleParamCount = 0;
    i32_t mGeoAsciiParamCount = 0;
    u16_t mGeoKeyDirectoryVersion = 1;
    u16_t mGeoKeyRevision = 1;
    u16_t mGeoMinorRevision = 1;
    
    i32_t mComponentCount = 0;
    i32_t mUsedComponentCount = 0;
    r64_t mMinSampleValues[4];
    r64_t mMaxSampleValues[4];
    
public:
    GrTiffFile(const GrString &filePath) noexcept;
    ~GrTiffFile() noexcept;
    
    virtual const char *className() const noexcept override { return "GrTiffFile"; }
    
    static const char *typeName(GrTiffType type) noexcept {
        static const GrKeyValue items[] = {
            { "Byte", 1 },
            { "Ascii", 2 },
            { "Short", 3 },
            { "Long", 4 },
            { "Rational", 5 },
            { "SByte", 6 },
            { "Undefine", 7 },
            { "SShort", 8 },
            { "SLong", 9 },
            { "SRational", 10 },
            { "Float", 11 },
            { "Double", 12 },
            { "Long8", 16 },
            { "SLong8", 17 },
            { "IFD8", 18 },
            { "Unkown type!", GR_MIN_I32 },
        };

        return Gr::keyForValue((i32_t)type, items);
    }

    static const char *tagName(GrTiffTag tag) noexcept {
        static const GrKeyValue items[] = {
            { "ImageWidth", 256 },
            { "ImageHeight", 257 },
            { "BitsPerSample", 258 },
            { "Compression", 259 },
            { "PhotometricInterpretation", 262 },
            { "FillOrder", 266 },
            { "StripOffsets", 273 },
            { "SamplesPerPixel", 277 },
            { "RowsPerStrip", 278 },
            { "StripByteCounts", 279 },
            { "MinSampleValue", 280 },
            { "MaxSampleValue", 281 },
            { "XResolution", 282 },
            { "YResolution", 283 },
            { "PlanarConfig", 284 },
            { "ResolutionUnit", 296 },
            { "SampleFormat", 339 },
            { "SMinSampleValue", 340 },
            { "SMaxSampleValue", 341 },
            { "GeoModelPixelScale", 33550 },
            { "GeoModelTiepoint", 33922 },
            { "GeoModelTransformation", 34264 },
            { "GeoDirectory", 34735 },
            { "GeoDoubleParams", 34736 },
            { "GeoAsciiParams", 34737 },
            { "GDAL_NoData", 42113 },
            { "No name in list!", GR_MIN_I32 }
        };
        
        return Gr::keyForValue((i32_t)tag, items);
    }
    
    static const char *geoKeyName(u16_t key) noexcept {
        static const GrKeyValue items[] = {
            { "GTModelTypeGeoKey", 1024 },
            { "GTRasterTypeGeoKey", 1025 },
            { "GTCitationGeoKey", 1026 },
            { "GeographicTypeGeoKey", 2048 },
            { "GeogCitationGeoKey", 2049 },
            { "GeogGeodeticDatumGeoKey", 2050 },
            { "GeogPrimeMeridianGeoKey", 2051 },
            { "GeogLinearUnitsGeoKey", 2052 },
            { "GeogLinearUnitSizeGeoKey", 2053 },
            { "GeogAngularUnitsGeoKey", 2054 },
            { "GeogAngularUnitSizeGeoKey", 2055 },
            { "GeogEllipsoidGeoKey", 2056 },
            { "GeogSemiMajorAxisGeoKey", 2057 },
            { "GeogSemiMinorAxisGeoKey", 2058 },
            { "GeogInvFlatteningGeoKey", 2059 },
            { "GeogAzimuthUnitsGeoKey", 2060 },
            { "GeogPrimeMeridianLongGeoKey", 2061 },
            { "ProjectedCSTypeGeoKey", 3072 },
            { "PCSCitationGeoKey", 3073 },
            { "ProjectionGeoKey", 3074 },
            { "ProjCoordTransGeoKey", 3075 },
            { "ProjLinearUnitsGeoKey", 3076 },
            { "ProjLinearUnitSizeGeoKey", 3077 },
            { "ProjStdParallel1GeoKey", 3078 },
            { "ProjStdParallel2GeoKey", 3079 },
            { "ProjNatOriginLongGeoKey", 3080 },
            { "ProjNatOriginLatGeoKey", 3081 },
            { "ProjFalseEastingGeoKey", 3082 },
            { "ProjFalseNorthingGeoKey", 3083 },
            { "ProjFalseOriginLongGeoKey", 3084 },
            { "ProjFalseOriginLatGeoKey", 3085 },
            { "ProjFalseOriginEastingGeoKey", 3086 },
            { "ProjFalseOriginNorthingGeoKey", 3087 },
            { "ProjCenterLongGeoKey", 3088 },
            { "ProjCenterLatGeoKey", 3089 },
            { "ProjCenterEastingGeoKey", 3090 },
            { "ProjCenterNorthingGeoKey", 3091 },
            { "ProjScaleAtNatOriginGeoKey", 3092 },
            { "ProjScaleAtCenterGeoKey", 3093 },
            { "ProjAzimuthAngleGeoKey", 3094 },
            { "ProjStraightVertPoleLongGeoKey", 3095 },
            { "VerticalCSTypeGeoKey", 4096 },
            { "VerticalCitationGeoKey", 4097 },
            { "VerticalDatumGeoKey", 4098 },
            { "VerticalUnitsGeoKey", 4099 },
            { "CoordinateEpochGeoKey", 5120 },
            { "No key name in list!", GR_MIN_I32 }
        };
  
        return Gr::keyForValue((i32_t)key, items);
    }
    
    static i32_t geoKeyBytes(GrGeoTiffKey key) noexcept {
        struct KeyValue { GrGeoTiffKey key; i32_t value; };
        static const KeyValue table[] = {
            { GrGeoTiffKey::GTModelTypeGeoKey, 2 },
            { GrGeoTiffKey::GTRasterTypeGeoKey, 2 },
            { GrGeoTiffKey::GTCitationGeoKey, 0 },
            { GrGeoTiffKey::GeographicTypeGeoKey, 2 },
            { GrGeoTiffKey::GeogCitationGeoKey, 2 },
            { GrGeoTiffKey::GeogGeodeticDatumGeoKey, 2 },
            { GrGeoTiffKey::GeogPrimeMeridianGeoKey, 2 },
            { GrGeoTiffKey::GeogLinearUnitsGeoKey, 2 },
            { GrGeoTiffKey::GeogLinearUnitSizeGeoKey, 0 },
            { GrGeoTiffKey::GeogAngularUnitsGeoKey, 2 },
            { GrGeoTiffKey::GeogAngularUnitSizeGeoKey, 0 },
            { GrGeoTiffKey::GeogEllipsoidGeoKey, 2 },
            { GrGeoTiffKey::GeogSemiMajorAxisGeoKey, 0 },
            { GrGeoTiffKey::GeogSemiMinorAxisGeoKey, 0 },
            { GrGeoTiffKey::GeogInvFlatteningGeoKey, 0 },
            { GrGeoTiffKey::GeogAzimuthUnitsGeoKey, 2 },
            { GrGeoTiffKey::GeogPrimeMeridianLongGeoKey, 0 },
            { GrGeoTiffKey::ProjectedCSTypeGeoKey, 2 },
            { GrGeoTiffKey::PCSCitationGeoKey, 0 },
            { GrGeoTiffKey::ProjectionGeoKey, 2 },
            { GrGeoTiffKey::ProjCoordTransGeoKey, 2 },
            { GrGeoTiffKey::ProjLinearUnitsGeoKey, 2 },
            { GrGeoTiffKey::ProjLinearUnitSizeGeoKey, 2 },      // Todo: Check!
            { GrGeoTiffKey::ProjStdParallel1GeoKey, 2 },        // Todo: Check!
            { GrGeoTiffKey::ProjStdParallel2GeoKey, 2 },        // Todo: Check!
            { GrGeoTiffKey::ProjNatOriginLongGeoKey, 2 },       // Todo: Check!
            { GrGeoTiffKey::ProjNatOriginLatGeoKey, 2 },        // Todo: Check!
            { GrGeoTiffKey::ProjFalseEastingGeoKey, 2 },        // Todo: Check!
            { GrGeoTiffKey::ProjFalseNorthingGeoKey, 2 },       // Todo: Check!
            { GrGeoTiffKey::ProjFalseOriginLongGeoKey, 2 },     // Todo: Check!
            { GrGeoTiffKey::ProjFalseOriginLatGeoKey, 2 },      // Todo: Check!
            { GrGeoTiffKey::ProjFalseOriginEastingGeoKey, 2 },  // Todo: Check!
            { GrGeoTiffKey::ProjFalseOriginNorthingGeoKey, 2 }, // Todo: Check!
            { GrGeoTiffKey::ProjCenterLongGeoKey, 2 },          // Todo: Check!
            { GrGeoTiffKey::ProjCenterLatGeoKey, 2 },           // Todo: Check!
            { GrGeoTiffKey::ProjCenterEastingGeoKey, 2 },       // Todo: Check!
            { GrGeoTiffKey::ProjCenterNorthingGeoKey, 2 },      // Todo: Check!
            { GrGeoTiffKey::ProjScaleAtNatOriginGeoKey, 2 },    // Todo: Check!
            { GrGeoTiffKey::ProjScaleAtCenterGeoKey, 2 },       // Todo: Check!
            { GrGeoTiffKey::ProjAzimuthAngleGeoKey, 2 },        // Todo: Check!
            { GrGeoTiffKey::ProjStraightVertPoleLongGeoKey, 2 },    // Todo: Check!
            { GrGeoTiffKey::VerticalCSTypeGeoKey, 2 },          // Todo: Check!
            { GrGeoTiffKey::VerticalCitationGeoKey, 2 },        // Todo: Check!
            { GrGeoTiffKey::VerticalDatumGeoKey, 2 },           // Todo: Check!
            { GrGeoTiffKey::VerticalUnitsGeoKey, 2 },           // Todo: Check!
            { GrGeoTiffKey::CoordinateEpochGeoKey, 2 },         // Todo: Check!
            { (GrGeoTiffKey)0, -1 }
        };
        
        i32_t index = 0;
        while ((i32_t)table[index].key > 0) {
            if (key == table[index].key) {
                break;
            }
            index++;
        }
        return table[index].value;
    }
    
    bool dropAlpha() const noexcept { return mDropAlpha; }
    void setDropAlpha(bool dropAlpha) noexcept { mDropAlpha = dropAlpha; }

    void setLittleEndian() noexcept { mBigEndian = false; mEndian = 0x4949; mMagic = 0x2a00; }
    void setBigEndian() noexcept { mBigEndian = true; mEndian = 0x4d4d; mMagic = 0x002a; }
    
    static i32_t bytesForType(GrTiffType type) noexcept;
    
    gr_err_t writeImage(const GrImage *image, GrDataType dataType = GrDataType::Undefined) noexcept;

    void writeTag(GrTiffTag tag);
    void writeEntry(GrTiffEntryPreparation &entryPreparation);
    void writeGeoEntry(GrGeoTiffEntry &entry);

    void prepareEntry(GrTiffTag tag, GrTiffType type, u32_t count, u32_t value, i64_t tempFilePos = -1);
    void prepareGeoEntry(GrGeoTiffKey key, u16_t location, u16_t count, u16_t offset, i64_t tempFilePos = -1);
    void sortPreparedEntries();
    void sortPreparedGeoEntries();
    void writePreparedEntries();
    void writePreparedGeoEntries();
    void updateEntryData();
    void writeImageData(const GrImage *image, GrDataType dataType);
    void writeEntryData(GrTiffTag tag, const void *data, i32_t length);
    void writeTiffDoubles(i32_t n, const r64_t *data);
    
    void addGeoTiePoint(const GrVec3d &rasterPos, const GrVec3d &modelPos);
    void addGeoAscii(const char *str);
};



class GrTiffFileValidator : GrFile {

protected:
    i32_t mIFDCount = 0;
    i64_t mGeoDirectoryPos = 0;

public:
    GrTiffFileValidator(const GrString &filePath) noexcept;
    ~GrTiffFileValidator() noexcept;
    
    void validate() noexcept;
    i64_t validateIFD(i64_t filePos);
    i64_t validateGeo(i64_t filePos);
};



#endif  /* __GrTiffFile_h__ */
