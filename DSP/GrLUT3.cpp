//
//  GrLUT3.mm
//	GrLib
//
//  Created by Roald Christesen on 13.06.12.
//

#include "GrLUT3.h"
#include "GrGradient.h"
#include "GrImage.h"
#include "GrSHA256.h"
#include "GrFile.h"

#import <OpenGL/gl3.h>



GrLUT3::GrLUT3() noexcept {

	_init(GrLUT3::DEFAULT_RESOLUTION);
}



GrLUT3::GrLUT3(i32_t resolution) noexcept {
	
	_init(resolution);
}



GrLUT3::GrLUT3(GrLUT3 *lut) noexcept {
	
	if (lut) {
		_init(lut->mResolution);
		combine(lut);
	}
	else
		_init(GrLUT3::DEFAULT_RESOLUTION);
}



GrLUT3::~GrLUT3() noexcept {
	
	free(mTitle);
	for (i32_t i = 0; i < COMMENT_COUNT; i++)
		free(mComments[i]);

	free(mData);
}



void GrLUT3::_init(i32_t resolution) noexcept {
	
	for (i32_t i = 0; i < COMMENT_COUNT; i++)
		mComments[i] = nullptr;
	
	mResolution = resolution;

	_allocateData();
	reset();
}



void GrLUT3::_allocateData() noexcept {

	free(mData);
	mData = nullptr;

	mCellCount = mResolution * mResolution * mResolution;
	mCellInPlaneCount = mResolution * mResolution;
	mTotalComponentCount = mCellCount * 3;
	mLastCellIndex = mCellCount - 1;
	
	if (mTotalComponentCount > 0)
		mData = (r32_t *)malloc(sizeof(r32_t) * mTotalComponentCount);
}



void GrLUT3::setTitle(const char *title) noexcept {

	free(mTitle);
	mTitle = title ? strdup(title) : nullptr;
}



void GrLUT3::setComment(i32_t index, const char *comment) noexcept {
	
	if (index >= 0 && index < COMMENT_COUNT) {
		free(mComments[index]);
		mComments[index] = comment ? strdup(comment) : nullptr;
	}
}



void GrLUT3::reset() noexcept {
	
	r32_t step = mResolution > 2 ? 1.0f / (mResolution - 1) : 1.0f;
	r32_t *d = getDataPtr();

	if (d) {
		r32_t r = 0.0f;
		for (i32_t ri = 0; ri < mResolution; ri++) {
			r32_t g = 0.0f;
			for (i32_t gi = 0; gi < mResolution; gi++) {
				r32_t b = 0.0f;
				for (i32_t bi = 0; bi < mResolution; bi++) {
					*d++ = r;
					*d++ = g;
					*d++ = b;
					b += step;
				}
				g += step;
			}
			r += step;
		}
	}
}



void GrLUT3::set(GrLUT3 *lut) noexcept {

	if (lut) {
		mResolution = lut->mResolution;
		_allocateData();
		if (mData) {
			if (lut->mData)
				memcpy(mData, lut->mData, lut->getDataSize());
			else
				reset();
		}
	}
}



void GrLUT3::getComponentIndices(i32_t index, i32_t &outRIndex, i32_t &outGIndex, i32_t &outBIndex) const noexcept {

	i32_t v = Gr::clampInt32(index, 0, mLastCellIndex);
	i32_t bi = (i32_t)(v / mCellInPlaneCount);
	v -= (bi * mCellInPlaneCount);
	i32_t gi = (i32_t)(v / mResolution);
	i32_t ri = (i32_t)(v - (gi * mResolution));

	outRIndex = ri;
	outGIndex = gi;
	outBIndex = bi;
}



void GrLUT3::getDefaultColor(i32_t index, GrRGB &outColor) const noexcept {

	i32_t rIndex, gIndex, bIndex;
	getComponentIndices(index, rIndex, gIndex, bIndex);
	r32_t f = 1.0f / (mResolution - 1);
	outColor.mData[0] = (r32_t)rIndex * f;
	outColor.mData[1] = (r32_t)gIndex * f;
	outColor.mData[2] = (r32_t)bIndex * f;
}



void GrLUT3::getDefaultColor(i32_t rIndex, i32_t gIndex, i32_t bIndex, GrRGB &outColor) const noexcept {

	r32_t f = 1.0f / (mResolution - 1);
	outColor.mData[0] = (r32_t)rIndex * f;
	outColor.mData[1] = (r32_t)gIndex * f;
	outColor.mData[2] = (r32_t)bIndex * f;
}



r32_t GrLUT3::getDefaultGrey(i32_t index) const noexcept {

	GrRGB color;
	getDefaultColor(index, color);
	return color.lumina();
}



void GrLUT3::getColor(i32_t index, GrRGB &outColor) const noexcept {

	outColor.readFromMem(getDataPtr(index));
}



void GrLUT3::getColor(i32_t rIndex, i32_t gIndex, i32_t bIndex, GrRGB &outColor) const noexcept {

	outColor.readFromMem(getDataPtr(rIndex, gIndex, bIndex));
}



void GrLUT3::setColor(i32_t index, const GrRGB &color) noexcept {

	r32_t *d = getDataPtr(index);
	d[0] = color.mData[0];
	d[1] = color.mData[1];
	d[2] = color.mData[2];
}



void GrLUT3::setColor(i32_t rIndex, i32_t gIndex, i32_t bIndex, const GrRGB &color) noexcept {

	r32_t *d = getDataPtr(rIndex, gIndex, bIndex);
	d[0] = color.mData[0];
	d[1] = color.mData[1];
	d[2] = color.mData[2];
}



void GrLUT3::lookUp(GrRGB &color) const noexcept {

	//	Todo
	//	Possible optimization through look ups?
	
	i32_t maxIndex = mResolution - 1;


	// Clamping input signal
	
	r32_t r = Gr::clampReal32(color.mData[0]);
	r32_t g = Gr::clampReal32(color.mData[1]);
	r32_t b = Gr::clampReal32(color.mData[2]);


	// Compute weights
	
	r32_t rp = r * maxIndex;
	i32_t rIndex = (i32_t)rp;
	r32_t rw1 = rp - rIndex;
	r32_t rw0 = 1.0f - rw1;
	
	r32_t gp = g * maxIndex;
	i32_t gIndex = (i32_t)gp;
	r32_t gw1 = gp - gIndex;
	r32_t gw0 = 1.0f - gw1;
	
	r32_t bp = b * maxIndex;
	i32_t bIndex = (i32_t)bp;
	r32_t bw1 = bp - bIndex;
	r32_t bw0 = 1.0f - bw1;
	
	
	r32_t rw0_gw0 = rw0 * gw0;
	r32_t rw1_gw0 = rw1 * gw0;
	r32_t rw0_gw1 = rw0 * gw1;
	r32_t rw1_gw1 = rw1 * gw1;
	r32_t w000 = rw0_gw0 * bw0;
	r32_t w100 = rw1_gw0 * bw0;
	r32_t w010 = rw0_gw1 * bw0;
	r32_t w110 = rw1_gw1 * bw0;
	r32_t w001 = rw0_gw0 * bw1;
	r32_t w101 = rw1_gw0 * bw1;
	r32_t w011 = rw0_gw1 * bw1;
	r32_t w111 = rw1_gw1 * bw1;
	
	
	i32_t rIndexNext = rIndex + 1;
	i32_t gIndexNext = gIndex + 1;
	i32_t bIndexNext = bIndex + 1;
	
	
	// Clamp indices

	GR_CLAMP(rIndex, 0, maxIndex);
	GR_CLAMP(gIndex, 0, maxIndex);
	GR_CLAMP(bIndex, 0, maxIndex);
	GR_CLAMP(rIndexNext, 0, maxIndex);
	GR_CLAMP(gIndexNext, 0, maxIndex);
	GR_CLAMP(bIndexNext, 0, maxIndex);


	// Pointers to cells
	
	i32_t m1 = mResolution * 3;
	i32_t m2 = mCellInPlaneCount * 3;
	i32_t ri1 = rIndex * m2;
	i32_t ri2 = rIndexNext * m2;
	i32_t gi1 = gIndex * m1;
	i32_t gi2 = gIndexNext * m1;
	i32_t bi1 = bIndex * 3;
	i32_t bi2 = bIndexNext * 3;
	
	r32_t *p000 = &mData[ri1 + gi1 + bi1];
	r32_t *p100 = &mData[ri2 + gi1 + bi1];
	r32_t *p010 = &mData[ri1 + gi2 + bi1];
	r32_t *p110 = &mData[ri2 + gi2 + bi1];
	r32_t *p001 = &mData[ri1 + gi1 + bi2];
	r32_t *p101 = &mData[ri2 + gi1 + bi2];
	r32_t *p011 = &mData[ri1 + gi2 + bi2];
	r32_t *p111 = &mData[ri2 + gi2 + bi2];
		
	color.mData[0] = p000[0] * w000 + p100[0] * w100 + p010[0] * w010 + p110[0] * w110 + p001[0] * w001 + p101[0] * w101 + p011[0] * w011 + p111[0] * w111;
	color.mData[1] = p000[1] * w000 + p100[1] * w100 + p010[1] * w010 + p110[1] * w110 + p001[1] * w001 + p101[1] * w101 + p011[1] * w011 + p111[1] * w111;
	color.mData[2] = p000[2] * w000 + p100[2] * w100 + p010[2] * w010 + p110[2] * w110 + p001[2] * w001 + p101[2] * w101 + p011[2] * w011 + p111[2] * w111;
}



r32_t *GrLUT3::getDataPtr(i32_t rIndex, i32_t gIndex, i32_t bIndex) const noexcept {

	i32_t maxIndex = mResolution - 1;
	GR_CLAMP(rIndex, 0, maxIndex);
	GR_CLAMP(gIndex, 0, maxIndex);
	GR_CLAMP(bIndex, 0, maxIndex);

	return &mData[(rIndex * mCellInPlaneCount + gIndex * mResolution + bIndex) * 3];
}



r32_t *GrLUT3::getDataPtr(i32_t index) const noexcept {

	i32_t rIndex, gIndex, bIndex;
	getComponentIndices(index, rIndex, gIndex, bIndex);
	
	return getDataPtr(rIndex, gIndex, bIndex);
}



size_t GrLUT3::getDataSize() const noexcept {

	return (size_t)getCellCount() * sizeof(r32_t) * 3;
}



size_t GrLUT3::suggestedDataSizeForResolution(i32_t resolution) const noexcept {

	return (size_t)(resolution * resolution * resolution) * sizeof(r32_t) * 3;
}



void GrLUT3::combine(GrLUT3 *lut) noexcept {

	if (lut) {
		GrRGB *p = (GrRGB *)mData;
		i32_t n = getCellCount();
		while (n--) {
			lut->lookUp(*p);
			p++;
		}
	}
}



void GrLUT3::invert() noexcept {
	r32_t *s = mData;
	i32_t n = getTotalComponentCount();
	while (n--) {
		*s = 1.0f - *s;
		s++;
	}
}



void GrLUT3::applyGradient(GrGradient *gradient, GrColorCombine combineMode, r32_t amount) noexcept {

	if (!isUsable() || !gradient)
		return;

	if (gradient->stopCount() < 1)
		return;

	GrRGB colorA, colorB, gradientColor;
	r32_t *p = getDataPtr();
	
	GrRGBCombineFunction rgbCombineFunction = GrRGB::rgbCombineFunction(combineMode);

	i32_t n = getCellCount();
	for (i32_t cellIndex = 0; cellIndex < n; cellIndex++) {

		r32_t grey = getDefaultGrey(cellIndex);

		colorA.readFromMem(p);
		colorB = colorA;

		gradient->lookUpColor(grey, gradientColor);
		rgbCombineFunction(colorB, gradientColor);
		colorA.setBlend(colorB, amount);
		
		colorA.writeToMem(p);
		p += 3;
	}
}



gr_err_t GrLUT3::readFromCubeFile(const GrString &filePath) noexcept {

	//	TODO:
	//	Return error code

	char *buffer = nullptr;
//	size_t bufferSize = 0;
//	gr_err_t errCode = Gr::readText(filePath, &buffer, bufferSize); TODO!!!!
	if (!buffer)
		return Gr::ERR_SPECIFIC;	// TODO: Error code

	
	const char delimiters[] = " \n";
	char *token;

	i32_t rIndex = 0;
	i32_t gIndex = 0;
	i32_t bIndex = 0;
	i32_t lut3DSize = 0;
	i32_t lutElementIndex = -1;
	i32_t lutComponentIndex = -1;
	char *running = buffer;
	r32_t color[3];

	while (running) {
		token = strsep(&running, delimiters);

		if (lutComponentIndex >= 0 && lutComponentIndex < 3) {
			color[lutComponentIndex] = (r32_t)atof(token);
			lutComponentIndex++;
		}
		
		if (lutComponentIndex == 3) {
			r32_t *d = getDataPtr(rIndex, gIndex, bIndex);
			d[0] = color[0];
			d[1] = color[1];
			d[2] = color[2];

			lutElementIndex++;
			lutComponentIndex = 0;
			rIndex++;
			if (rIndex == lut3DSize) {
				rIndex = 0;
				gIndex++;
				if (gIndex == lut3DSize) {
					gIndex = 0;
					bIndex++;
					if (bIndex == lut3DSize)
						break;
				}
			}
		}
		
		if (strncmp(token, "#", 1) == 0) {
			token = strsep(&running, "\n");
		}
		else if (strcmp(token, "LUT_3D_SIZE") == 0) {
			token = strsep(&running, delimiters);
			if (running) {
				lut3DSize = (i16_t)atoi(token);
				mResolution = lut3DSize;
				_allocateData();
			}
			
			lutElementIndex = 0;
			lutComponentIndex = 0;
		}
		else if (strcmp(token, "TITLE") == 0) {
			setTitle(strsep(&running, "\n"));
		}
		else if (strcmp(token, "DOMAIN_MIN") == 0) {
			token = strsep(&running, "\n");
			// TODO: ....
		}
		else if (strcmp(token, "DOMAIN_MAX") == 0) {
			token = strsep(&running, "\n");
			// TODO: ....
		}
	}

	free(buffer);
	
	return Gr::SUCCESS;
}



gr_err_t GrLUT3::readFromImage(const GrString &filePath) noexcept {

	//	Todo
	//	Other resolutions

	NSImage *image = [[NSImage alloc] initWithContentsOfFile:[NSString stringWithUTF8String:filePath.utf8()]];
	if (image == nil)
		return Gr::ERR_SPECIFIC;	// TODO: Code
	
	NSData *data = [[NSData alloc] initWithData:[image TIFFRepresentation]];
	NSBitmapImageRep *imageRep = [[NSBitmapImageRep alloc] initWithData:data];

	if ([imageRep pixelsHigh] != 32 || [imageRep pixelsWide] != 32 * 32)
		return Gr::ERR_SPECIFIC;	// TODO: Code

//	printf("%d x %d\n", (i32_t)[imageRep pixelsWide], (int)[imageRep pixelsHigh]);	TODO:!!!!

	mResolution = 32;	// Todo!! kontrollieren
	_allocateData();

	for (i32_t rIndex = 0; rIndex < mResolution; rIndex++) {
		for (i32_t gIndex = 0; gIndex < mResolution; gIndex++) {
			for (i32_t bIndex = 0; bIndex < mResolution; bIndex++) {
				NSColor *color = [imageRep colorAtX:rIndex + gIndex * mResolution y:bIndex];
				r32_t *d = getDataPtr(rIndex, gIndex, bIndex);
				*d++ = (r32_t)[color redComponent];
				*d++ = (r32_t)[color greenComponent];
				*d =   (r32_t)[color blueComponent];
			}
		}
	}
	
	[image release];
	[data release];
	[imageRep release];	// Todo: Speicher freigeben durch release?
	
	return Gr::SUCCESS;
}



gr_err_t GrLUT3::setByImage(NSImage *image) noexcept {

	NSData *data = [[NSData alloc] initWithData:[image TIFFRepresentation]];
	NSBitmapImageRep *imageRep = [[NSBitmapImageRep alloc] initWithData:data];

	mResolution = (i32_t)[imageRep size].height;
	if (mResolution < 8 && mResolution > 256)
		return Gr::ERR_SPECIFIC;
	
	if ([imageRep size].width != mCellInPlaneCount)
		return Gr::ERR_SPECIFIC + 1;
	
	_allocateData();
	
	for (i32_t rIndex = 0; rIndex < mResolution; rIndex++) {
		for (i32_t gIndex = 0; gIndex < mResolution; gIndex++) {
			for (i32_t bIndex = 0; bIndex < mResolution; bIndex++) {
				NSColor *color = [imageRep colorAtX:rIndex + gIndex * mResolution y:bIndex];
				r32_t *d = getDataPtr(rIndex, gIndex, bIndex);
				*d++ = (r32_t)[color redComponent];
				*d++ = (r32_t)[color greenComponent];
				*d =   (r32_t)[color blueComponent];
			}
		}
	}
	
	[data release];
	[imageRep release];	// Todo: Speicher freigeben durch release?
	
	return Gr::SUCCESS;
}



gr_err_t GrLUT3::saveCubeFile(const GrString &filePath, bool canOverwrite) const noexcept {

	if (!isUsable())
		return Gr::ERR_SPECIFIC;

	
    GrFile *file = nullptr;
	gr_err_t errCode = Gr::SUCCESS;

	try {
        /* TODO:!!!!
         file = GrFile::createWriteableFile(filePath, canOverwrite);
		
		for (i32_t i = 0; i < COMMENT_COUNT; i++) {
			if (mComments[i]) {
         file->writeStr("# ");
         file->writeLineStr(mComments[i]);
			}
		}

         file->writeNewLine();
		if (mTitle) {
         file->writeStr("TITLE ");
         file->writeLineStr(mTitle);
		}
         file->writeStr("LUT_3D_SIZE ");
         file->writeTextInt32(mResolution);
         file->writeNewLine();

		//	file->writeTextStr("DOMAIN_MIN 0.0 0.0 0.0");
		//	file->writeNewLine();
		//	file->writeTextStr("DOMAIN_MAX 1.0 1.0 1.0");
		//	file->writeNewLine();
		//	file->writeNewLine();
		
		GrRGB color;
		
		for (i32_t bi = 0; bi < mResolution; bi++) {
			for (i32_t gi = 0; gi < mResolution; gi++) {
				for (i32_t ri = 0; ri < mResolution; ri++) {
					getColor(ri, gi, bi, color);
         file->writeTextRGB(color, ' ', '\n');
				}
			}
		}
		
         file->writeNewLine();
         */
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	
	delete file;
	
	return errCode;
}




gr_err_t GrLUT3::readDataFile(const GrString &filePath) noexcept {	// TODO:!!!!!

	/* TODO: ....
	gr_err_t errCode = Gr::ERR_NONE;

	bool resolutionOK = false;
	bool dataSizeOK = false;
	bool checksumOK = false;
	 i32_t fileResolution = 0;
	 i32_t fileDataSize = 0;
	GrMD5 fileDataChecksum;
	 r32_t *newData = nullptr;
	

     GrFile *file = new GrFile(path);
	
	try
	{
		if (!file->openForReading())
            Gr::exc(Gr::ERR_FILE_CANT_OPEN);

		if (!file->checkFileType("#GrainFile", "3DLUT", nullptr))
            Gr::exc(Gr::ERR_FILE_BAD_CONTENT);
		
		while (file->readLine())
		{
			char *key = file->getKey();

			if (!strcmp(key, "Resolution"))
			{
     file->getInt32(&fileResolution);
				if (fileResolution < 16 || fileResolution > 256)
                    Gr::exc(Gr::ERR_FILE_BAD_CONTENT);
				resolutionOK = true;
			}
			else if (!strcmp(key, "DataSize"))
			{
     file->getInt32(&fileDataSize);
				dataSizeOK = true;
			}
			else if (!strcmp(key, "Checksum"))
			{
     file->getMD5(&fileDataChecksum);
				checksumOK = true;
			}

			if (resolutionOK && dataSizeOK && checksumOK)
			{
				size_t newDataSize = suggestedDataSizeForResolution(fileResolution);
				if ((size_t)fileDataSize != newDataSize)
                    Gr::exc(Gr::ERR_FILE_BAD_CONTENT);

				newData = (r32_t *)malloc(newDataSize);
				if (!file->readData((char *)newData, newDataSize))
                    Gr::exc(Gr::ERR_FILE_CANT_READ);

				GrMD5 newDataChecksum((u8_t *)newData, newDataSize);
				
				if (!fileDataChecksum.same(&newDataChecksum))
                    Gr::exc(Gr::ERR_FILE_CANT_READ);

					
				this->resolution = fileResolution;
				free(this->data);
				this->data = newData;
			}
		}
	}
	catch (gr_err_t excValue)
	{
		errCode = excValue;

		if (newData)
			free(newData);
	}
	
	delete file;
	return errCode;
	 */
	
	return Gr::ERR_FILE_CANT_READ;
}



gr_err_t GrLUT3::saveDataFile(const GrString &filePath, bool canOverwrite) const noexcept {

	gr_err_t result = Gr::SUCCESS;
    GrFile *file = nullptr;

	try {
        /* TODO:!!!!!
         file = GrFile::createWriteableFile(filePath, canOverwrite);

		GrSHA256 checksum(mData, getDataSize());
	
         file->writeLine("#GrainFile", "3DLUT");
         file->writeLineInt32("Resolution", mResolution);
         file->writeLine("Checksum", checksum.hexStr());
         file->writeLineInt32("DataSize", (i32_t)getDataSize());
         file->write((u8_t *)mData, getDataSize());
*/
	}
	catch (gr_err_t excValue) {
		result = excValue;
	}
	
	delete file;
	
	return result;
}



GrImage *GrLUT3::buildImage() const noexcept {

	i32_t width = mCellInPlaneCount;
	i32_t height = mResolution;
	GrImage *image = new GrImage(GrColorModel::RGB, width, height, GrDataType::Real32);

	if (image) {
		
        r32_t pixelComponents[4] = { 0, 0, 0, 1 };
		GrImageAccess imageAccess(image, pixelComponents);
		imageAccess.setPos(0, 0);

		i32_t x = 0, y = 0;
		for (i32_t bi = 0; bi < mResolution; bi++) {
			for (i32_t gi = 0; gi < mResolution; gi++) {
				for (i32_t ri = 0; ri < mResolution; ri++) {
					r32_t *s = getDataPtr(ri, gi, bi);
					pixelComponents[0] = s[0];
					pixelComponents[1] = s[1];
					pixelComponents[2] = s[2];
					imageAccess.setPos(x, y);
					imageAccess.write();
					x++;
				}
			}
			y++;
			x = 0;
		}
	}
	
	return image;
}



GrLUT3 *GrLUT3::fromImageResource(char *name) noexcept {

	// TODO: Which Resource, App, Framework ...

	NSString *imageName = nil;
	NSImage *image = nil;
	GrLUT3 *lut = nullptr;
	
	try {

		NSString *filmStockName = [[NSString alloc] initWithUTF8String:name];
		NSString *imageName = [[NSBundle mainBundle] pathForResource:filmStockName ofType:@"tiff"];
		[filmStockName release];
        Gr::exc(!imageName, 1);     // Todo: Error code
		
		NSImage *image = [[NSImage alloc] initByReferencingFile:imageName];
        Gr::exc(!image, 2);	        // Todo: Error code
		
		lut = new GrLUT3();
        Gr::exc(!lut, 3);	        // Todo: Error code
		
		lut->setByImage(image);
	}
	catch (gr_err_t excValue) {
	}
	catch (...) {
		
	}

	if (image != nil)
		[image release];
	
	if (imageName != nil)
		[imageName release];
	
	return lut;
}



bool GrLUT3::glTexture(GLuint textureName) const noexcept {

	if (!mData)
		return false;
/* TODO:!!!!
	glBindTexture(GL_TEXTURE_3D, textureName);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);	// GL_REPEAT
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);		// GL_LINEAR, GL_NEAREST
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	
	glTexImage3D(GL_TEXTURE_3D, 0, GL_RGB, mResolution, mResolution, mResolution, 0, GL_RGB, GL_FLOAT, (const GLvoid *)mData);
*/
	return true;
}


