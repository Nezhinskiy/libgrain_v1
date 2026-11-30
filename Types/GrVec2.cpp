//
//  GrVec2.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.09.19.
//

#include "GrVec2.h"



// Template specialization for assigning from GrVec2 of type U to GrVec2 of type T

template <typename T>
template <typename U>
GrVec2<T>& GrVec2<T>::operator = (const GrVec2<U> &v) {
    
    mX = static_cast<T>(v.mX);
    mY = static_cast<T>(v.mY);
    
    return *this;
}



// Specialized methods


template <>
void GrVec2i::setCSV(const char *csv) noexcept {
	std::cout << "dummy i32_t\n";	// TODO: implement!
}


template <>
void GrVec2l::setCSV(const char *csv) noexcept {
	std::cout << "dummy i64_t\n";	// TODO: implement!
}


template <>
void GrVec2f::setCSV(const char *csv) noexcept {
	std::cout << "dummy r32_t\n";	// TODO: implement!
}


template <>
void GrVec2d::setCSV(const char *csv) noexcept {
    std::cout << "dummy r64_t\n";    // TODO: implement!
}
