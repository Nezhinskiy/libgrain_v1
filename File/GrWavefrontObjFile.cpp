//
//  GrWavefrontObjFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 08.08.23.
//

#include "GrWavefrontObjFile.h"



GrWavefrontObjFace *GrWavefrontObj::faceAtIndex(i32_t index) noexcept {

    return mFile ? mFile->facePtrAtIndex(mId, mFaceOffset + index) : nullptr;
}



GrWavefrontObjFile::GrWavefrontObjFile(const GrString &filePath) : GrFile(filePath) {
    
    mObjs.reserve(128);
    mVertices.reserve(1024);
    mTextureUVs.reserve(1024);
    mNormals.reserve(1024);
    mFaces.reserve(1024);
}



GrWavefrontObjFile::~GrWavefrontObjFile() noexcept {
    
}



void GrWavefrontObjFile::print(FILE *stream) const {

    fprintf(stream, "%s\n",  className());
    fprintf(stream, "  objCount: %d\n", objCount());

    for (auto &obj : mObjs) {
        fprintf(stream, "  %d: %s, faceOffset: %d, faceCount: %d\n", obj.mId, obj.mName.utf8(), obj.mFaceOffset, obj.mFaceCount);
    }

    fprintf(stream, "  vertexCount: %d\n", vertexCount());
    fprintf(stream, "  normalCount: %d\n", normalCount());
    fprintf(stream, "  textureCount: %d\n", textureCount());
    fprintf(stream, "  faceCount: %d\n", faceCount());
}



void GrWavefrontObjFile::readAll() noexcept {
    
    gr_err_t errCode = Gr::ERR_NONE;
    

    enum class Mode { Undefined = -1, Object, Vertex, Normal, Texture, Smooth, Face };
    
    Mode mode = Mode::Undefined;

    GrString valueStrings[MAX_VALUES_PER_LINE];
    
    i32_t objId = 0;

    GrWavefrontObj currObj;
    // Prepare for collecting a new object
    currObj.init();
    currObj.mId = objId++;
    currObj.mFile = this;
    currObj.mName = "";
    currObj.mFaceOffset = 0;
    currObj.mFaceCount = 0;

    bool objFound = false;
    bool objMustStore = true;

    i32_t totalVertexN = 0;

    try {
        checkBeforeReading();

        while (true) {

            if (isPosAtEnd())
                Gr::exc(Gr::SUCCESS);  // Nothing more to read!

            mode = Mode::Undefined;
            readLine(MAX_LINE_LENGTH, mLine);

            GrStringSplitter lineParts(mLine, GrString::SplitMode::SpaceSeparated, GrString::Trim::All);
            
            // Interpret all information of a line of file
            i32_t linePartIndex = 0;
            i32_t lineValueIndex = 0;

            i32_t valuesRequired = 0;
            i32_t faceIndex = 0;

            while (lineParts.next()) {
                if (lineParts.partIndex() == 0) {
                    if (lineParts.part() == "o") {
                        mode = Mode::Object;
                        valuesRequired = 1;
                    }
                    else if (lineParts.part() == "v") {
                        mode = Mode::Vertex;
                        valuesRequired = 3;
                    }
                    else if (lineParts.part() == "vn") {
                        mode = Mode::Normal;
                        valuesRequired = 3;
                    }
                    else if (lineParts.part() == "vt") {
                        mode = Mode::Texture;
                        valuesRequired = 2;
                   }
                    else if (lineParts.part() == "s") {
                        mode = Mode::Smooth;
                        valuesRequired = 1;
                    }
                    else if (lineParts.part() == "f") {
                        mode = Mode::Face;
                        valuesRequired = 3;
                    }
                }
                else {
                    Gr::exc(lineValueIndex >= MAX_VALUES_PER_LINE, ERR_TO_MANY_VALUES_IN_LINE);

                    valueStrings[lineValueIndex] = lineParts.part();
                    lineValueIndex++;
                }
                
                linePartIndex++;
            }
            

            i32_t lineValueN = lineValueIndex;
            // printf("lineValueN: %d, valuesRequired: %d, line: %s\n", lineValueN, valuesRequired, mLine.utf8());
            Gr::exc(lineValueN < valuesRequired, ERR_MISSING_VALUE_IN_LINE);

            switch (mode) {
                case Mode::Object:
                    if (objFound) {
                        if (objMustStore) {
                            // Previous collected object must be stored
                            mObjs.push_back(currObj);
                        }
                        // Prepare for collecting a new object
                        currObj.init();
                        currObj.mId = objId++;
                        currObj.mFile = this;
                        currObj.mName = valueStrings[0];
                        currObj.mFaceOffset = faceIndex;
                        currObj.mFaceCount = 0;
                        objMustStore = true;
                    }
                    else {
                        objFound = true;
                    }
                    break;

                case Mode::Vertex:
                    {
                        GrVec3d vertex;
                        vertex.mX = valueStrings[0].real64();
                        vertex.mY = valueStrings[1].real64();
                        vertex.mZ = valueStrings[2].real64();
                        mVertices.push_back(vertex);
                        totalVertexN++;
                    }
                    break;
                    
                case Mode::Normal:
                    mNormals.push_back(GrVec3d(valueStrings[0].real64(), valueStrings[1].real64(), valueStrings[2].real64()));
                    break;
                    
                case Mode::Texture:
                    mTextureUVs.push_back(GrVec2d(valueStrings[0].real64(), valueStrings[1].real64()));
                    break;
                    
                case Mode::Smooth:
                    // TODO:!!!!
                    // printf("Smooth: %s\n", valueStrings[0].utf8()); // TODO:!!!!
                    break;
                    
                case Mode::Face:
                    {
                        // Face values must be splitted at '/'
                        
                        i32_t faceVertexN = lineValueN;
                        Gr::exc(faceVertexN < 3 || faceVertexN > 4, ERR_UNKNOWN_VERTEX_COUNT_IN_FACE);

                        GrWavefrontObjFace face;
                        face.mVertexN = faceVertexN;
                        for (i32_t vertexIndex = 0; vertexIndex < faceVertexN; vertexIndex++) {
                            GrStringSplitter faceParts(valueStrings[vertexIndex], "/", GrString::Trim::All);
                            while (faceParts.next()) {
                                i32_t faceInfoIndex = faceParts.partIndex();
                                face.mData[vertexIndex][faceInfoIndex] = faceParts.part().int32() - 1;
                            }
                        }
                        // TODO: Check for errors!
                        mFaces.push_back(face);
                        currObj.mFaceCount++;
                        faceIndex++;
                    }
                    break;
                    
                default:
                    break;
            }
        }
    }
    catch (gr_err_t excValue) {

        if (objMustStore) {
            // Previous collected object must be stored
            mObjs.push_back(currObj);
        }

        if (excValue) {
            std::cerr << "GrWavefrontObjFile::readAll excValue: " << excValue << std::endl;
        }

        errCode = excValue;
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        std::cerr << "GrWavefrontObjFile::readAll std::exception caught: " << e.what() << std::endl;
    }
    catch (...) {
        errCode = Gr::ERR_UNKNOWN;
        std::cerr << "GrWavefrontObjFile::readAll unknown exception" << std::endl;
    }
}



GrWavefrontObj *GrWavefrontObjFile::objPtrAtIndex(i32_t index) noexcept {

    return index >= 0 && index < mObjs.size() ? &mObjs[index] : nullptr;
}



GrWavefrontObjFace *GrWavefrontObjFile::facePtrAtIndex(i32_t objIndex, i32_t faceIndex) noexcept {

    if (auto obj = objPtrAtIndex(objIndex)) {
        faceIndex += obj->mFaceOffset;
        return faceIndex >= 0 && faceIndex < mFaces.size() ? &mFaces[faceIndex] : nullptr;
    }
    else {
        return nullptr;
    }
}



gr_err_t GrWavefrontObjFile::collectFaceData(i32_t objIndex, i32_t faceIndex, GrWavefrontObjFaceData &outFace) noexcept {

    gr_err_t result = Gr::SUCCESS;

    i32_t errCount = 0;
    
    try {

        auto obj = objPtrAtIndex(objIndex);
        Gr::exc(!obj, Gr::ERR_SPECIFIC);
            
        auto face = facePtrAtIndex(objIndex, faceIndex);
        Gr::exc(!obj, Gr::ERR_SPECIFIC + 1);

        outFace.mVertexN = face->mVertexN;
        outFace.mObjId = obj->mId;
        for (i32_t i = 0; i < face->mVertexN; i++) {
            vertexAtIndex(face->mData[i][GrWavefrontObjFace::VERTEX], outFace.mVertex[i]);
            textureAtIndex(face->mData[i][GrWavefrontObjFace::TEXTURE], outFace.mTexture[i]);
            normalAtIndex(face->mData[i][GrWavefrontObjFace::NORMAL], outFace.mNormal[i]);
            outFace.mMaterialIndex = 0; // TODO:!!!!
        }
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }

    return result;
}
