//
//  GrBezierPath.mm
//  GrLib
//
//  Created by Roald Christesen on 30.04.14.
//

// TODO: Check!

#include "GrBezierPath.h"
#include "GrVec2.h"
#include "GrNSView.h"



GrBezierPath::GrBezierPath(i32_t *data) {
    
	mDataSize = 0;
	mData = nullptr;
	
	if (!data)
		return;
	
	mDataSize = data[0] + 1;
	mData = (i32_t *)malloc((size_t)mDataSize * sizeof(i32_t));
	for (i32_t i = 0; i < mDataSize; i++)
		mData[i] = data[i];
}



GrBezierPath::GrBezierPath(GrBezierPath *bezierPath) {

    mDataSize = bezierPath->mDataSize;
	mData = (i32_t *)malloc((size_t)mDataSize * sizeof(i32_t));
	for (i32_t i = 0; i < mDataSize; i++)
		mData[i] = bezierPath->mData[i];
}



GrBezierPath::GrBezierPath(i32_t preset) {

    i32_t appleLogo[] = {
		112,
		0x7fffffff, 339345, 170295,
		0x7ffffffd, 329991, 158637, 316865, 151892, 304480, 151892,
		0x7ffffffd, 288089, 151892, 281165, 159674, 269793, 159674,
		0x7ffffffd, 258074, 159674, 249164, 151904, 234987, 151904,
		0x7ffffffd, 221064, 151904, 206259, 160360, 196873, 174810,
		0x7ffffffd, 183666, 195141, 185904, 233390, 207318, 265982,
		0x7ffffffd, 214978, 277633, 225207, 290739, 238581, 290859,
		0x7ffffffd, 250467, 290968, 253834, 283275, 269962, 283186,
		0x7ffffffd, 286091, 283097, 289140, 290943, 301029, 290834,
		0x7ffffffd, 314400, 290705, 325193, 276197, 332848, 264539,
		0x7ffffffd, 338337, 256192, 340377, 251976, 344641, 242529,
		0x7ffffffd, 313679, 230833, 308699, 187084, 339345, 170295,
		0x7fffffff, 292047, 138869,
		0x7ffffffd, 298000, 131228, 302523, 120440, 300880, 109411,
		0x7ffffffd, 291153, 110083, 279777, 116270, 273135, 124335,
		0x7ffffffd, 267108, 131657, 262129, 142514, 264067, 153071,
		0x7ffffffd, 274683, 153396, 285671, 147056, 292047, 138869,
		0x7ffffffb
	};
	
    i32_t knob[] = {
		145,
		0x7fffffff, 348705, 190376,
		0x7ffffffd, 343683, 189084, 339161, 185860, 336363, 181014,
		0x7ffffffd, 333568, 176175, 333035, 170655, 334421, 165664,
		0x7ffffffd, 328346, 159778, 320844, 155364, 312481, 152983,
		0x7ffffffd, 308852, 156684, 303801, 158985, 298207, 158985,
		0x7ffffffd, 292614, 158985, 287563, 156683, 283934, 152983,
		0x7ffffffd, 275571, 155363, 268069, 159777, 261994, 165664,
		0x7ffffffd, 263381, 170654, 262847, 176175, 260052, 181016,
		0x7ffffffd, 257254, 185863, 252732, 189087, 247708, 190378,
		0x7ffffffd, 246694, 194434, 246149, 198675, 246149, 203045,
		0x7ffffffd, 246149, 207415, 246694, 211656, 247709, 215712,
		0x7ffffffd, 252731, 217004, 257255, 220228, 260053, 225074,
		0x7ffffffd, 262849, 229914, 263383, 235435, 261995, 240426,
		0x7ffffffd, 268070, 246312, 275572, 250725, 283935, 253106,
		0x7ffffffd, 287566, 249405, 292617, 247104, 298210, 247104,
		0x7ffffffd, 303803, 247104, 308852, 249405, 312482, 253106,
		0x7ffffffd, 320844, 250726, 328347, 246312, 334421, 240425,
		0x7ffffffd, 333034, 235434, 333570, 229914, 336364, 225073,
		0x7ffffffd, 339162, 220227, 343683, 217004, 348705, 215712,
		0x7ffffffd, 349719, 211656, 350265, 207415, 350265, 203045,
		0x7ffffffd, 350266, 198674, 349720, 194433, 348705, 190376,
		0x7ffffffc,
		0x7ffffffb
	};
	
    i32_t camera[] = {
		225,
		0x7fffffff, 278914, 230028,
		0x7ffffffe, 249355, 230028,
		0x7ffffffd, 249405, 229852, 249440, 229672, 249440, 229480,
		0x7ffffffe, 249440, 226507,
		0x7ffffffd, 249440, 225403, 248544, 224507, 247440, 224507,
		0x7ffffffe, 239529, 224507,
		0x7ffffffd, 238424, 224507, 237529, 225403, 237529, 226507,
		0x7ffffffe, 237529, 229480,
		0x7ffffffd, 237529, 229671, 237565, 229852, 237614, 230028,
		0x7ffffffe, 236912, 230028,
		0x7ffffffd, 234150, 230028, 231912, 232266, 231912, 235028,
		0x7ffffffe, 231912, 260276,
		0x7ffffffd, 231912, 263038, 234150, 265276, 236912, 265276,
		0x7ffffffe, 278913, 265276,
		0x7ffffffd, 281675, 265276, 283913, 263038, 283913, 260276,
		0x7ffffffe, 283913, 235028,
		0x7ffffffd, 283914, 232267, 281675, 230028, 278914, 230028,
		0x7ffffffc,
		0x7fffffff, 268936, 234417,
		0x7ffffffe, 277039, 234417,
		0x7ffffffd, 278145, 234417, 279039, 235313, 279039, 236417,
		0x7ffffffe, 279039, 238905,
		0x7ffffffd, 279039, 240009, 279145, 239905, 278039, 239905,
		0x7ffffffe, 269936, 239905,
		0x7ffffffd, 268832, 239905, 267936, 239009, 267936, 237905,
		0x7ffffffe, 267936, 235417,
		0x7ffffffd, 267936, 234313, 267831, 234417, 268936, 234417,
		0x7ffffffc,
		0x7fffffff, 250941, 234095,
		0x7ffffffd, 252305, 234095, 253410, 235200, 253410, 236564,
		0x7ffffffd, 253410, 237928, 252305, 239033, 250941, 239033,
		0x7ffffffd, 249577, 239033, 248472, 237928, 248472, 236564,
		0x7ffffffd, 248472, 235200, 249577, 234095, 250941, 234095,
		0x7ffffffc,
		0x7fffffff, 269873, 250993,
		0x7ffffffd, 269873, 257117, 264909, 262081, 258784, 262081,
		0x7ffffffd, 252660, 262081, 247696, 257117, 247696, 250993,
		0x7ffffffd, 247696, 244869, 252660, 239905, 258784, 239905,
		0x7ffffffd, 264909, 239905, 269873, 244870, 269873, 250993,
		0x7ffffffc,
		0x7fffffff, 258688, 243488,
		0x7ffffffd, 262885, 243488, 266289, 246891, 266289, 251090,
		0x7ffffffd, 266289, 255288, 262886, 258692, 258688, 258692,
		0x7ffffffd, 254489, 258692, 251085, 255289, 251085, 251090,
		0x7ffffffd, 251086, 246892, 254490, 243488, 258688, 243488,
		0x7ffffffc,
		0x7ffffffb
	};
	
	
    i32_t tag[] = {
		93,
		0x7fffffff, 240984, 224783,
		0x7ffffffe, 245993, 220369,
		0x7ffffffd, 247165, 219198, 264169, 220589, 265340, 221760,
		0x7ffffffe, 286996, 243416,
		0x7ffffffd, 288167, 244588, 288167, 246487, 286996, 247659,
		0x7ffffffe, 268472, 266183,
		0x7ffffffd, 267301, 267354, 265401, 267354, 264229, 266183,
		0x7ffffffe, 241778, 243732,
		0x7ffffffd, 240608, 242561, 239813, 225955, 240984, 224783,
		0x7ffffffc,
		0x7fffffff, 262375, 229793,
		0x7ffffffe, 278871, 245493,
		0x7ffffffe, 266549, 257418,
		0x7ffffffe, 250053, 241916,
		0x7ffffffe, 262375, 229793,
		0x7ffffffc,
		0x7fffffff, 251146, 227209,
		0x7ffffffd, 253066, 227209, 254624, 228766, 254624, 230687,
		0x7ffffffd, 254624, 232608, 253067, 234165, 251146, 234165,
		0x7ffffffd, 249224, 234165, 247667, 232608, 247667, 230687,
		0x7ffffffd, 247667, 228766, 249226, 227209, 251146, 227209,
		0x7ffffffc,
		0x7ffffffb
	};
	
	
    i32_t speaker[] = {
		273,
		0x7fffffff, 206313, 169623,
		0x7ffffffd, 205426, 169215, 204379, 169364, 203637, 170006,
		0x7ffffffe, 181470, 189180,
		0x7ffffffe, 160755, 189180,
		0x7ffffffd, 159374, 189180, 158255, 190299, 158255, 191680,
		0x7ffffffe, 158255, 217137,
		0x7ffffffd, 158255, 218518, 159374, 219637, 160755, 219637,
		0x7ffffffe, 181143, 219637,
		0x7ffffffe, 203638, 239096,
		0x7ffffffd, 204102, 239497, 204685, 239705, 205274, 239705,
		0x7ffffffd, 205628, 239705, 205981, 239631, 206313, 239478,
		0x7ffffffd, 207204, 239072, 207774, 238183, 207774, 237205,
		0x7ffffffe, 207774, 171896,
		0x7ffffffd, 207774, 170918, 207204, 170030, 206313, 169623,
		0x7ffffffc,
		0x7fffffff, 215474, 188197,
		0x7ffffffd, 214308, 188937, 213962, 190481, 214702, 191647,
		0x7ffffffd, 217193, 195573, 218510, 200090, 218510, 204708,
		0x7ffffffd, 218510, 209244, 217228, 213699, 214804, 217590,
		0x7ffffffd, 214075, 218763, 214432, 220304, 215605, 221034,
		0x7ffffffd, 216017, 221290, 216472, 221411, 216924, 221411,
		0x7ffffffd, 217759, 221411, 218575, 220993, 219048, 220233,
		0x7ffffffd, 221966, 215547, 223510, 210178, 223510, 204707,
		0x7ffffffd, 223510, 199140, 221923, 193698, 218924, 188969,
		0x7ffffffd, 218184, 187803, 216639, 187458, 215474, 188197,
		0x7ffffffc,
		0x7fffffff, 228207, 179432,
		0x7ffffffd, 227382, 178322, 225817, 178089, 224709, 178911,
		0x7ffffffd, 223600, 179733, 223367, 181299, 224189, 182409,
		0x7ffffffd, 229001, 188899, 231543, 196611, 231543, 204706,
		0x7ffffffd, 231543, 212722, 229042, 220372, 224309, 226826,
		0x7ffffffd, 223493, 227939, 223734, 229505, 224847, 230321,
		0x7ffffffd, 225292, 230647, 225811, 230804, 226324, 230804,
		0x7ffffffd, 227094, 230804, 227852, 230450, 228343, 229783,
		0x7ffffffd, 233708, 222465, 236544, 213794, 236544, 204706,
		0x7ffffffd, 236544, 195531, 233661, 186792, 228207, 179432,
		0x7ffffffc,
		0x7fffffff, 236856, 170660,
		0x7ffffffd, 235995, 169579, 234422, 169401, 233343, 170263,
		0x7ffffffd, 232262, 171123, 232084, 172696, 232946, 173776,
		0x7ffffffd, 240020, 182656, 243759, 193353, 243759, 204710,
		0x7ffffffd, 243759, 215985, 240064, 226623, 233072, 235471,
		0x7ffffffd, 232218, 236554, 232402, 238126, 233484, 238983,
		0x7ffffffd, 233944, 239345, 234491, 239521, 235033, 239521,
		0x7ffffffd, 235772, 239521, 236504, 239195, 236997, 238571,
		0x7ffffffd, 244690, 228832, 248759, 217123, 248759, 204711,
		0x7ffffffd, 248760, 192208, 244643, 180434, 236856, 170660,
		0x7ffffffc,
		0x7ffffffb
	};
	
	
    i32_t *presetPtr[PRESET_COUNT] = {
		appleLogo, knob, camera, tag, speaker
	};
	
	if (preset < PRESET_FIRST || preset > PRESET_LAST) {
		mDataSize = 0;
		mData = nullptr;
		return;
	}
	
	mDataSize = presetPtr[preset][0] + 1;
	mData = (i32_t *)malloc((size_t)mDataSize * sizeof(i32_t));
	for (i32_t i = 0; i < mDataSize; i++)
		mData[i] = presetPtr[preset][i];
}




GrBezierPath::~GrBezierPath() {

    free(mData);
}



bool GrBezierPath::usable() {

    return mData != nullptr && mDataSize > 6;		// No usable data with less than 7 values
}



void GrBezierPath::getMinMax(r64_t *minX, r64_t *minY, r64_t *maxX, r64_t *maxY) {

    if (!usable())
		return;
	
    i32_t _minX = INT32_MAX;
    i32_t _minY = INT32_MAX;
    i32_t _maxX = INT32_MIN;
    i32_t _maxY = INT32_MIN;
	
    for (i32_t i = 2; i < mDataSize; i++) {		// First coordinate value starts at 2

        i32_t value = mData[i];
		if (!isRawCommand(value)) {
			// Coordinate values are always x, y
			if (value < _minX) _minX = value;
			if (value > _maxX) _maxX = value;
			i++;
			value = mData[i];
			if (value < _minY) _minY = value;
			if (value > _maxY) _maxY = value;
		}
	}
	
	if (minX != nullptr) *minX = (r64_t)_minX / 1000;
	if (minY != nullptr) *minY = (r64_t)_minY / 1000;
	if (maxX != nullptr) *maxX = (r64_t)_maxX / 1000;
	if (maxY != nullptr) *maxY = (r64_t)_maxY / 1000;
}



void GrBezierPath::fit(r64_t width, r64_t height, bool centering, bool flipX, bool flipY) {

    r64_t minX, minY, maxX, maxY;
	getMinMax(&minX, &minY, &maxX, &maxY);
	
    r64_t currWidth = maxX - minX;
    r64_t currHeight = maxY - minY;
	
    r64_t sx = currWidth > 0.0 ? width / currWidth : 1.0;
    r64_t sy = currHeight > 0.0 ? height / currHeight : 1.0;
    r64_t scale = GR_MIN(sx, sy);
	sx = flipX ? -scale : scale;
	sy = flipY ? -scale : scale;
	
    r64_t cx = 0.0, cy = 0.0;
	if (centering) {
		cx = (minX + 0.5 * (maxX - minX)) * 1000.0;
		cy = (minY + 0.5 * (maxY - minY)) * 1000.0;
	}
	
    for (i32_t i = 2; i < mDataSize; i++) {     // First coordinate value starts at 2
        i32_t value = mData[i];
		if (!isRawCommand(value)) {
			mData[i] = (i32_t)std::round(((r64_t)mData[i] - cx) * sx);
			i++;
			mData[i] = (i32_t)std::round(((r64_t)mData[i] - cy) * sy);
		}
	}
}



NSBezierPath *GrBezierPath::getNSBezierPath() {

    NSBezierPath *path = [[NSBezierPath alloc] init];
	if (!usable())
		return path;
	
	NSBezierPath *temp = path;
    i32_t pathCount = 0;
	
    i32_t pos = 1;
	
	bool run = true;
	while (pos < mDataSize && run) {

        switch (mData[pos]) {

            case PATH_MOVE:
				if (pathCount > 0)
					temp = [[NSBezierPath alloc] init];
				[temp moveToPoint:NSMakePoint((r64_t)mData[pos + 1] / 1000, (r64_t)mData[pos + 2] / 1000)];
				pos += 3;
				break;
				
			case PATH_LINE:
				[temp lineToPoint:NSMakePoint((r64_t)mData[pos + 1] / 1000, (r64_t)mData[pos + 2] / 1000)];
				pos += 3;
				break;
				
			case PATH_CURVE:
				[temp curveToPoint:NSMakePoint((r64_t)mData[pos + 5] / 1000, (r64_t)mData[pos + 6] / 1000)
					 controlPoint1:NSMakePoint((r64_t)mData[pos + 1] / 1000, (r64_t)mData[pos + 2] / 1000)
					 controlPoint2:NSMakePoint((r64_t)mData[pos + 3] / 1000, (r64_t)mData[pos + 4] / 1000)];
				pos += 7;
				break;
				
			case PATH_CLOSE:
				[temp closePath];
				pos += 1;
				if (pathCount > 0) {
					[path appendBezierPath:temp];
					// [path appendBezierPath:[temp bezierPathByReversingPath]];
					[temp release];
					temp = nil;
				}
				pathCount++;
				break;
				
			case PATH_END:
			default:
				run = false;
				break;
		}
	}
	
	if (temp != nil && temp != path)
		[temp release];
	
	return path;
}

