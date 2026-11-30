//
//  GrSVGFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 11.06.21.
//

#include "GrSVGFile.h"
#include "GrGraphicCompoundPath.h"
#include "GrGraphicPathPoint.h"
#include "GrGraphicContext.h"
#include "GrImage.h"
#include "GrApp.h"



using namespace tinyxml2;



GrSVGFile::GrSVGFile(const GrString &filePath) noexcept : GrFile(filePath) {


}



GrSVGFile::~GrSVGFile() noexcept {
	
}



void GrSVGFile::start(i32_t flags) {
    
    gr_err_t result = Gr::SUCCESS;

    try {
        
        GrFile::start(flags);

        mXMLError = mXMLDoc.LoadFile(mFilePath.utf8());
        Gr::exc(mXMLError != XML_SUCCESS, Gr::ERR_SPECIFIC);
        

        mImage = GrImage::createRGBA(1000, 1000);
        mImage->beginDrawing();
        GrGraphicContext gc(mImage);
        mImageGC = &gc;
        // gc.scale(10);
        

        for (i32_t i = 0; i < 100; i++) {
            GrRectd rect = mImage->rect().randomRect(10, 20, 10, 20);
            gc.setFillColor(GrRGBA(Gr::random(), Gr::random(), Gr::random(), Gr::random(0.1, 1.0)));
            gc.fillRect(rect);
        }

        
        XMLNode *pRoot = mXMLDoc.RootElement();
            
        printf("pRoot = %ld\n", (long)pRoot);
        if (pRoot != nullptr) {
            traversingXML(pRoot);
        }

        mImage->endDrawing();
        mImage->writeJpg(GrApp::desktopDirPath() + "/pathimage.jpg");
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    catch (...) {
        result = Gr::ERR_UNKNOWN;
    }


    Gr::exc(result != Gr::SUCCESS, result);
}



void GrSVGFile::traversingXML(XMLNode *node, i32_t depth) noexcept {
    
    if (node == nullptr)
        return;
    
    if (node->ToDeclaration()) {
        auto declaration = dynamic_cast<XMLDeclaration*>(node);
        std::cout << "XML " << depth;
        std::cout << ", value: " << declaration->Value() << std::endl;
    }

    if (node->ToElement()) {
        auto element = dynamic_cast<XMLElement*>(node);
        if (strcmp(element->Value(), "path") == 0) {
            printf("Path found, depth: %d\n", depth);
        }
        else if (strcmp(element->Value(), "g") == 0) {
            printf("Group found, depth: %d\n", depth);
        }
        else if (strcmp(element->Value(), "rect") == 0) {
            printf("Rect found, depth: %d\n", depth);
        }
        std::cout << "XML " << depth;
        std::cout << "，name: " << element->Name() << ", value: " << element->Value() << std::endl;
        
        auto  attribute = element->FirstAttribute();
        while (attribute != nullptr) {
            if (strcmp(attribute->Name(), "d") == 0) {
                printf("  d found, depth: %d\n", depth);
                
                buildCompoundGraphicPath(attribute->Value());
                mImageGC->setFillColor(GrRGBA(0, 0, 0));
                mGraphicCompoundPath->fill(*mImageGC);
            }
            std::cout << "  " << attribute->Name() << ": " << attribute->Value() << std::endl;
            attribute = attribute->Next();
        }
    }

    if (node->ToText()) {
        auto text = dynamic_cast<XMLText*>(node);
        std::cout << "XML " << depth;
        std::cout << ", text, " << text->Value() << std::endl;
    }

    if (node->ToComment()) {
        auto comment = dynamic_cast<XMLComment*>(node);
        std::cout << "XML " << depth;
        std::cout << ", comment: " << comment->Value() << std::endl;
    }

    if (node->ToUnknown()) {
        auto unknown = dynamic_cast<XMLUnknown*>(node);
        std::cout << "XML " << depth;
        std::cout << ", unknown: " << unknown->Value() << std::endl;
    }

    if (node->ToDocument()) {
        auto document = dynamic_cast<XMLDocument*>(node);
        std::cout << "XML " << depth;
        std::cout << ", document: " << document->ErrorName() << std::endl;
    }

    if (node->NoChildren()) {
        return;
    }


    auto child = node->FirstChild();
    while (child != nullptr) {
        traversingXML(child, depth + 1);
        child = child->NextSibling();
    }
}



/**
 *  @brief Build a graphic compound path from data.
 *
 *  @param data A stream of SVG path data.
 *  @return Gr::SUCCESS or an error code, signaling what error happened.
 */
gr_err_t GrSVGFile::buildCompoundGraphicPath(const char *data) noexcept {

    gr_err_t result = Gr::SUCCESS;

    
    try {
        Gr::exc(data == nullptr, Gr::ERR_NULL_DATA);
        
        mPathCommand = 0;
        mNextPathCommand = 0;
        mPathRelativeMode = false;
        mValueMode = false;
        mValueStrIndex = 0;

        mValues.clear();
        mPathCommands.clear();
        mPositions.clear();
        
        mGraphicCompoundPath = new GrGraphicCompoundPath();
        Gr::exc(mGraphicCompoundPath == nullptr, Gr::ERR_CLASS_INSTANTIATION_FAILED);

        const char *p = data;
        mValueMode = false;
        
        while (*p != 0) {   // Loop until char is EOS (end of string).

            auto c = *p;

            switch (c) {
                case ',':
                case ' ':
                    _buildCompoundGraphicPath_addValue();
                    break;

                case 'M':   // moveto
                case 'm':
                case 'L':   // lineto
                case 'l':
                case 'H':   // horizontal lineto
                case 'h':
                case 'V':   // vertical lineto
                case 'v':
                case 'A':   // elliptical arc
                case 'a':
                case 'Q':   // quadratic curveto, Quadratic Bezier curve
                case 'q':
                case 'T':   // smooth quadratic curveto, Quadratic Bezier curve
                case 't':
                case 'C':   // curveto, Cubic Bezier curve
                case 'c':
                case 'S':   // smooth curveto, Cubic Bezier curve
                case 's':
                case 'R':   // Catmull-Rom
                case 'r':
                case 'B':   // bearing
                case 'b':
                case 'Z':   // closepath
                case 'z':
                    mNextPathCommand = c;
                    break;
                    
                case '0':
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                case 'e':
                case '-':
                case '.':
                    mValueMode = true;
                    mValueStr[mValueStrIndex++] = c;
                    mValueStr[mValueStrIndex] = 0;
                    Gr::exc(mValueStrIndex >= MAX_VALUE_STR_LENGTH, Gr::ERR_SPECIFIC);
                    break;

                default:
                    break;
            }
            
            if (mNextPathCommand != 0) {

                printf("mNextPathCommand: %c, mValueMode: %d\n", mNextPathCommand, mValueMode);
 
                _buildCompoundGraphicPath_addValue();

                mPathRelativeMode = islower(mNextPathCommand) == true;
                printf("mPathRelativeMode: %d\n", mPathRelativeMode);
                mPathCommand = tolower(mNextPathCommand);
                printf("mPathCommand: %c\n", mPathCommand);
                mNextPathCommand = 0;
            }
            
            p++;
        }
        
        _buildCompoundGraphicPath_addValue();
        _buildCompoundGraphicPath_finalizePath();
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    catch (const std::exception &e) {
        result = Gr::ERR_STD_EXCEPTION;
    }

    // Todo: Message to app
    printf(".... result: %d\n", result);

    return result;
}



void GrSVGFile::_buildCompoundGraphicPath_addValue() {

    if (mValueMode) {
        mValues.push_back(atof(mValueStr));
        printf("mValueStr: %s ... %lu\n", mValueStr, mValues.size());
        
        if (mPathCommand == 'm' || mPathCommand == 'l') {
            if (mValues.size() == 2) {
                _buildCompoundGraphicPath_pushSegment(mPathCommand, 1);
                mValues.clear();
            }
        }
        else if (mPathCommand == 'q') {
            if (mValues.size() == 4) {
                _buildCompoundGraphicPath_pushSegment(mPathCommand, 2);
                mValues.clear();
            }
        }
        else if (mPathCommand == 'c') {
            if (mValues.size() == 6) {
                _buildCompoundGraphicPath_pushSegment(mPathCommand, 3);
                mValues.clear();
            }
        }
        
        mValueStr[0] = 0;
        mValueStrIndex = 0;
        mValueMode = false;
    }
}



GrVec2d GrSVGFile::_buildCompoundGraphicPath_pos(i32_t pointIndex) {
    
    GrVec2d pos(mValues[pointIndex * 2], mValues[pointIndex * 2 + 1]);
    if (mPathRelativeMode) {
        pos += mLastPos;
    }
    
    return pos;
}



void GrSVGFile::_buildCompoundGraphicPath_pushSegment(char pathCommand, i32_t n) {
    
    mPathCommands.push_back(pathCommand);
    
    for (i32_t i = 0; i < n; i++) {
        mPositions.push_back(_buildCompoundGraphicPath_pos(i));
    }
    
    mLastPos = _buildCompoundGraphicPath_pos(n - 1);
}



void GrSVGFile::_buildCompoundGraphicPath_finalizePath() {
    
    i32_t posIndex = 0;

    gr_err_t errCode = Gr::SUCCESS;
    GrGraphicPath *path = nullptr;
    GrGraphicPathPoint *point = nullptr;

    i32_t index = 0;
    for (auto &command : mPathCommands) {
        printf("%d: %c\n", index++, command);
    }

    
    for (auto &command : mPathCommands) {

        switch (command) {
            case 'm':
                errCode = mGraphicCompoundPath->addEmptyPath();
                Gr::excOnError(errCode);
                path = mGraphicCompoundPath->lastPathPtr();
            case 'l':
                Gr::exc(path == nullptr, Gr::ERR_FATAL);
                path->addPoint(mPositions[posIndex]);
                posIndex++;
                break;

            case 'h':   // Todo: Implement
                break;
            case 'v':   // Todo: Implement
                break;
            case 'a':   // Todo: Implement
                break;

            case 'q':   // Todo: Implement
                Gr::exc(path == nullptr, Gr::ERR_FATAL);
                {
                    GrBezier bezier(mPositions[posIndex - 1], mPositions[posIndex], mPositions[posIndex + 1]);
                    mImageGC->setStrokeColor(GrRGB(0, 0, 0));
                    mImageGC->setStrokeWidth(2);
                    mImageGC->strokeBezier(bezier);
                    
                    point = path->lastPointPtr();
                    Gr::exc(point == nullptr, Gr::ERR_FATAL);
                    point->setRight(bezier.pointAtIndex(1));
                    path->addPointLeft(bezier.pointAtIndex(3), bezier.pointAtIndex(2));
                    posIndex += 2;
                    bezier.print();
                }
                break;

            case 't':   // Todo: Implement
                break;

            case 'c':
                Gr::exc(path == nullptr, Gr::ERR_FATAL);
                point = path->lastPointPtr();
                Gr::exc(point == nullptr, Gr::ERR_FATAL);
                point->setRight(mPositions[posIndex]);
                path->addPointLeft(mPositions[posIndex + 2], mPositions[posIndex + 1]);
                posIndex += 3;
                break;

            case 's':   // Todo: Implement
                break;

            case 'r':   // Todo: Implement
                break;
            case 'b':   // Todo: Implement
                break;

            case 'z':
                Gr::exc(path == nullptr, Gr::ERR_FATAL);
                path->close();
                break;
        }
    }
}

