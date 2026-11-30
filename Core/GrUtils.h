//
//  GrUtils.h
//  GrLib
//
//  Created by Roald Christesen on 11.07.12.
//

#ifndef __GrUtils_h__
#define __GrUtils_h__



template <typename T> T Gr_Min(T a, T b, T c);
template <typename T> T Gr_Max(T a, T b, T c);
template <typename T> T Gr_Limit(T value, T min, T max);
template <typename T> void Gr_Swap(T& a, T& b);

template <typename T> void Gr_Sort4(T *values);
template <typename T> void Gr_Sort6(T *values);
template <typename T> void Gr_Sort8(T *values);



template <typename T> T Gr_Min(T a, T b, T c) {
	return a < b ? (a < c ? a : c) : ( b < c ? b : c);
}

template <typename T> T Gr_Max(T a, T b, T c) {
	return a > b ? (a > c ? a : c) : ( b > c ? b : c);
}

template <typename T> T Gr_Limit(T value, T min, T max) {
	return value < min ? min : (value > max ? max : value);
}

template <typename T> void Gr_Swap(T& a, T& b) {
	T temp = a; a = b; b = temp;
}

template <typename T> T Gr_Even(T a) {
	return (a % 2) ? a - 1 : a;
}

template <typename T> T Gr_Odd(T a) {
	return (a % 2) ? a : a - 1;
}



template <typename T> void Gr_Sort4(T *values) {

	T temp;
	
	if (values[0] > values[1]) { temp = values[0]; values[0] = values[1]; values[1] = temp; }
	if (values[2] > values[3]) { temp = values[2]; values[2] = values[3]; values[3] = temp; }
	if (values[0] > values[2]) { temp = values[0]; values[0] = values[2]; values[2] = temp; }
	if (values[1] > values[3]) { temp = values[1]; values[1] = values[3]; values[3] = temp; }
	if (values[1] > values[2]) { temp = values[1]; values[1] = values[2]; values[2] = temp; }
}



template <typename T> void Gr_Sort6(T *values) {
	
	T temp;
	
	if (values[1] > values[2]) { temp = values[1]; values[1] = values[2]; values[2] = temp; }
	if (values[4] > values[5]) { temp = values[4]; values[4] = values[5]; values[5] = temp; }
	if (values[0] > values[2]) { temp = values[0]; values[0] = values[2]; values[2] = temp; }
	if (values[3] > values[5]) { temp = values[3]; values[3] = values[5]; values[5] = temp; }
	if (values[0] > values[1]) { temp = values[0]; values[0] = values[1]; values[1] = temp; }
	if (values[3] > values[4]) { temp = values[3]; values[3] = values[4]; values[4] = temp; }
	if (values[1] > values[4]) { temp = values[1]; values[1] = values[4]; values[4] = temp; }
	if (values[0] > values[3]) { temp = values[0]; values[0] = values[3]; values[3] = temp; }
	if (values[2] > values[5]) { temp = values[2]; values[2] = values[5]; values[5] = temp; }
	if (values[1] > values[3]) { temp = values[1]; values[1] = values[3]; values[3] = temp; }
	if (values[2] > values[4]) { temp = values[2]; values[2] = values[4]; values[4] = temp; }
	if (values[2] > values[3]) { temp = values[2]; values[2] = values[3]; values[3] = temp; }
}



template <typename T> void Gr_Sort8(T *values) {

	T temp;
	
	if (values[0] > values[1]) { temp = values[0]; values[0] = values[1]; values[1] = temp; }
	if (values[2] > values[3]) { temp = values[2]; values[2] = values[3]; values[3] = temp; }
	if (values[4] > values[5]) { temp = values[4]; values[4] = values[5]; values[5] = temp; }
	if (values[6] > values[7]) { temp = values[6]; values[6] = values[7]; values[7] = temp; }
	if (values[0] > values[2]) { temp = values[0]; values[0] = values[2]; values[2] = temp; }
	if (values[1] > values[3]) { temp = values[1]; values[1] = values[3]; values[3] = temp; }
	if (values[4] > values[6]) { temp = values[4]; values[4] = values[6]; values[6] = temp; }
	if (values[5] > values[7]) { temp = values[5]; values[5] = values[7]; values[7] = temp; }
	if (values[1] > values[2]) { temp = values[1]; values[1] = values[2]; values[2] = temp; }
	if (values[5] > values[6]) { temp = values[5]; values[5] = values[6]; values[6] = temp; }
	if (values[0] > values[4]) { temp = values[0]; values[0] = values[4]; values[4] = temp; }
	if (values[1] > values[5]) { temp = values[1]; values[1] = values[5]; values[5] = temp; }
	if (values[2] > values[6]) { temp = values[2]; values[2] = values[6]; values[6] = temp; }
	if (values[3] > values[7]) { temp = values[3]; values[3] = values[7]; values[7] = temp; }
	if (values[2] > values[4]) { temp = values[2]; values[2] = values[4]; values[4] = temp; }
	if (values[3] > values[5]) { temp = values[3]; values[3] = values[5]; values[5] = temp; }
	if (values[1] > values[2]) { temp = values[1]; values[1] = values[2]; values[2] = temp; }
	if (values[3] > values[4]) { temp = values[3]; values[3] = values[4]; values[4] = temp; }
	if (values[5] > values[6]) { temp = values[5]; values[5] = values[6]; values[6] = temp; }
}



#endif  /* __GrUtils_h__ */
