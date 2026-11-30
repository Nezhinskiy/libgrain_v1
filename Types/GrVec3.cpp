//
//  GrVec3.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.09.19.
//

#include "GrVec3.h"



// Template specialization for assigning from GrVec2 of type U to GrVec2 of type T

template <typename T>
template <typename U>
GrVec3<T>& GrVec3<T>::operator = (const GrVec3<U> &v) {
    
    mX = static_cast<T>(v.mX);
    mY = static_cast<T>(v.mY);
    mZ = static_cast<T>(v.mZ);

    return *this;
}


// Specialized methods

template <>
void GrVec3<i32_t>::setCSV(const char *csv) {
	std::cout << "dummy i32_t\n";   // TODO: Implement!
}


template <>
void GrVec3<i64_t>::setCSV(const char *csv) {
	std::cout << "dummy i64_t\n";   // TODO: Implement!
}


template <>
void GrVec3<r32_t>::setCSV(const char *csv) {
	std::cout << "dummy r32_t\n";   // TODO: Implement!
}


template <>
void GrVec3<r64_t>::setCSV(const char *csv) {
	std::cout << "dummy r64_t\n";   // TODO: Implement!
}



template <>
void GrRay3f::print(FILE *stream) const {
    printf("GrRay3f origin: %f, %f, %f, direction: %f, %f, %f\n",
           mOrigin.mX, mOrigin.mY, mOrigin.mZ, mDirection.mX, mDirection.mY, mDirection.mZ);
}


template <>
void GrRay3d::print(FILE *stream) const {
    printf("GrRay3d origin: %f, %f, %f, direction: %f, %f, %f\n",
           mOrigin.mX, mOrigin.mY, mOrigin.mZ, mDirection.mX, mDirection.mY, mDirection.mZ);
}
