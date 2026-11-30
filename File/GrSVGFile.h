//
//  GrSVGFile.hpp
//  GrLib
//
//  Created by Roald Christesen on 11.06.21.
//

// Todo:
// Read line, rect, polyline, polygon, circle, ellipse
// Interpret arc, smooth bezier curves
// Transformations
// Groups
// Implement!


#ifndef __GrSVGFile_h__
#define __GrSVGFile_h__

#include "Gr.h"
#include "GrFile.h"

#include <tinyxml2.h>


class GrGraphicCompoundPath;
class GrGraphicPath;
class GrImage;
class GrGraphicContext;



class GrSVGFile : public GrFile {

public:
    enum {
        MAX_VALUE_STR_LENGTH = 256
    };
    
protected:
    char mPathCommand = 0;
    char mNextPathCommand = 0;
    bool mPathRelativeMode = false;
    bool mValueMode = false;
    char mValueStr[256];
    i32_t mValueStrIndex = 0;
    std::vector<r64_t> mValues;
    std::vector<char> mPathCommands;
    std::vector<GrVec2d> mPositions;
    GrVec2d mLastPos;
    GrGraphicCompoundPath *mGraphicCompoundPath = nullptr;
    GrGraphicPath *mGraphicPath = nullptr;
    GrImage *mImage = nullptr;
    GrGraphicContext *mImageGC = nullptr;
	
public:
	tinyxml2::XMLDocument mXMLDoc;
    tinyxml2::XMLError mXMLError = tinyxml2::XML_SUCCESS;
	
	GrSVGFile(const GrString &filePath) noexcept;
	~GrSVGFile() noexcept;

	virtual const char *className() const noexcept override { return "GrSVGFile"; }
    
    virtual void start(i32_t flags) override;

    
    void traversingXML(tinyxml2::XMLNode *node, i32_t depth = 0) noexcept;
    
    gr_err_t buildCompoundGraphicPath(const char *data) noexcept;
    void _buildCompoundGraphicPath_addValue();
    GrVec2d _buildCompoundGraphicPath_pos(i32_t pointIndex);
    void _buildCompoundGraphicPath_pushSegment(char pathCommand, i32_t n);
    void _buildCompoundGraphicPath_finalizePath();
};



#endif  /* __GrSVGFile_h__ */
