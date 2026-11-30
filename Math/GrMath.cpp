//
//  GrMath.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.10.17.
//

#include "GrMath.h"
#include <math.h>
#include <numeric>



i64_t GrMath::greatestCommonDivisor(i64_t a, i64_t b) noexcept {

    /*
        Returns the greatest common divisor (GCD) for values a and b

        The greatest common divisor (GCD) of two nonzero integers a and b is the largest positive integer that divides both a and b without leaving a remainder. In other words, it is the highest number that can divide both a and b evenly.
     */
    
	return b == 0 ? a : greatestCommonDivisor(b, a % b);
}



i64_t GrMath::factorial(i32_t n) noexcept {
    
    /*
        Returns the factorial if n or -1, if the result would exceed the capacity of a 64-bit signed integer.
        
        The factorial of a non-negative integer n, denoted as n!, is the product of all positive integers from 1 to n. In other words, it is calculated by multiplying the number with all the positive integers smaller than it.
     */
	
	static const i64_t results[] = {
		1,
		1,
		2,
		6,
		24,
		120,
		720,
		5040,
		40320,
		362880,
		3628800,
		39916800,
		479001600,
		6227020800,
		87178291200,
		1307674368000,
		20922789888000,
		355687428096000,
		6402373705728000,
		121645100408832000,
		2432902008176640000
    };
	
	return n >= 0 && n <= 20 ? results[n] : -1;
}



i64_t GrMath::sumN(i32_t n) noexcept {

    /*
        Returns the sum of all integers from 1 up to n
     */

    if (n == 0)
        return 0;
    if (n < 0)
        n = -n;
    return ((n + 1) * n) / 2;
}



// Helper functions

inline void _gr_pushRoot(r64_t root, r64_t *outValues, i32_t &index) {

    if (root >= 0.0 && root <= 1.0) {
		outValues[index++] = root;
	}
}



i32_t GrMath::solveQuadratic(r64_t a, r64_t b, r64_t c, r64_t (&outValues)[2]) noexcept {
	
	r64_t discr = b * b - 4.0 * a * c;
	if (discr < 0)
		return false;

	if (discr == 0.0) {
		outValues[0] = -0.5f * b / a;
		return 1;
	}
	else {
		r64_t q = (b > 0) ? -0.5f * (b + std::sqrt(discr)) : -0.5f * (b - std::sqrt(discr));
		outValues[0] = q / a;
		outValues[1] = c / q;
		if (outValues[0] > outValues[1]) {
			r64_t temp = outValues[0];
			outValues[0] = outValues[1];
			outValues[1] = temp;
		}
		return 2;
	}
		
	return 0;
}



i32_t GrMath::solveCubic(r64_t a, r64_t b, r64_t c, r64_t d, r64_t (&outValues)[3]) noexcept {

	if (a == 0.0) {
		r64_t quadratic[2];
		i32_t n = GrMath::solveQuadratic(b, c, d, quadratic);
		outValues[0] = quadratic[0];
		outValues[1] = quadratic[1];
		return n;
	}

    b /= a;
    c /= a;
    d /= a;

	r64_t p = (3.0 * c - b * b) / 3.0;
	r64_t q = (2.0 * b * b * b - 9.0 * b * c + 27.0 * d) / 27.0;

	i32_t index = 0;

	if (p == 0.0) {
		_gr_pushRoot(std::pow(-q, 1.0 / 3.0), outValues, index);
	} else if (q == 0.0) {
		_gr_pushRoot(std::sqrt(-p), outValues, index);
		_gr_pushRoot(-std::sqrt(-p), outValues, index);
		return index;
    } else {

		r64_t discriminant = std::pow(q / 2.0, 2.0) + std::pow(p / 3.0, 3.0);

        if (discriminant == 0) {
			_gr_pushRoot(std::pow(q / 2.0, 1.0 / 3.0) - b / 3.0, outValues, index);
			return index;
        } else if (discriminant > 0) {
			_gr_pushRoot(std::pow(-(q / 2.0) + std::sqrt(discriminant), 1.0 / 3.0) - std::pow((q / 2.0) + std::sqrt(discriminant), 1.0 / 3.0) - b / 3.0, outValues, index);
			return index;
        } else {

			r64_t r = std::sqrt( std::pow(-(p / 3.0), 3.0));
			r64_t phi = std::acos(-(q / (2.0 * std::sqrt(std::pow(-(p / 3.0), 3.0)))));
			r64_t s = 2.0 * std::pow(r, 1.0 / 3.0);

			_gr_pushRoot(s * std::cos(phi / 3.0) - b / 3.0, outValues, index);
			_gr_pushRoot(s * std::cos((phi + 2 * M_PI) / 3.0) - b / 3.0, outValues, index);
			_gr_pushRoot(s * std::cos((phi + 4 * M_PI) / 3.0) - b / 3.0, outValues, index);
			return index;
        }
    }

	return 0;
}



i32_t GrMath::solveCubicBezier(r64_t p0, r64_t p1, r64_t p2, r64_t p3, r64_t p, r64_t (&outValues)[3]) noexcept {

    p0 -= p;
    p1 -= p;
    p2 -= p;
    p3 -= p;

	r64_t a = p3 - 3.0 * p2 + 3.0 * p1 - p0;
	r64_t b = 3.0 * p2 - 6.0 * p1 + 3.0 * p0;
	r64_t c = 3.0 * p1 - 3.0 * p0;
	r64_t d = p0;

	r64_t cubicRoots[3];
	i32_t cubicRootsN = GrMath::solveCubic(a, b, c, d, cubicRoots);

	i32_t index = 0;

	for (i32_t i = 0; i < cubicRootsN; i++) {
        if (cubicRoots[i] >= 0 && cubicRoots[i] <= 1)
			_gr_pushRoot(cubicRoots[i] , outValues, index);
    }

    return index;
}



/*
    cubicInterpolate
    bicubicInterpolate
    tricubicInterpolate
    nInterpolate
  
    Based on code from Paul Breeuwsma: https://www.paulinternet.nl/?page=bicubic
 */


r64_t GrMath::cubicInterpolate(r64_t p[4], r64_t x) noexcept {
    
    return p[1] + 0.5 * x * (p[2] - p[0] + x * (2.0 * p[0] - 5.0 * p[1] + 4.0 * p[2] - p[3] + x * (3.0 * (p[1] - p[2]) + p[3] - p[0])));
}



r64_t GrMath::bicubicInterpolate(r64_t p[4][4], r64_t x, r64_t y) noexcept {

    r64_t arr[4];

    arr[0] = cubicInterpolate(p[0], y);
    arr[1] = cubicInterpolate(p[1], y);
    arr[2] = cubicInterpolate(p[2], y);
    arr[3] = cubicInterpolate(p[3], y);

    return cubicInterpolate(arr, x);
}



r64_t GrMath::tricubicInterpolate(r64_t p[4][4][4], r64_t x, r64_t y, r64_t z) noexcept {

    r64_t arr[4];

    arr[0] = bicubicInterpolate(p[0], y, z);
    arr[1] = bicubicInterpolate(p[1], y, z);
    arr[2] = bicubicInterpolate(p[2], y, z);
    arr[3] = bicubicInterpolate(p[3], y, z);

    return cubicInterpolate(arr, x);
}



r64_t GrMath::nCubicInterpolate(i32_t n, r64_t *p, r64_t coordinates[]) noexcept {

    if (n == 1) {
        return cubicInterpolate(p, *coordinates);
    }
    else if (n > 1) {
        r64_t arr[4];
        i32_t skip = 1 << (n - 1) * 2;

        arr[0] = nCubicInterpolate(n - 1, p, coordinates + 1);
        arr[1] = nCubicInterpolate(n - 1, p + skip, coordinates + 1);
        arr[2] = nCubicInterpolate(n - 1, p + 2*skip, coordinates + 1);
        arr[3] = nCubicInterpolate(n - 1, p + 3*skip, coordinates + 1);

        return cubicInterpolate(arr, *coordinates);
    }
    
    return NAN;
}



/**
 *  @brief Distance between two given points on a sphere.
 *
 *  Haversine formula.
 *
 *  @param radius The Radius of the given sphere.
 *  @param lat1 Lattitude of point 1.
 *  @param lon1 Longitude of point 1.
 *  @param lat2 Lattitude of point 2.
 *  @param lon2 Longitude of point 2.
 *
 *  @return The distance between two points on a sphere.
 */
r64_t GrMath::distanceOnSphere(r64_t radius, r64_t lat1, r64_t lon1, r64_t lat2, r64_t lon2) noexcept {

    lon1 -= lon2;
    lon1 *= M_PI / 180.0;
    lat1 *= M_PI / 180.0;
    lat2 *= M_PI / 180.0;

    r64_t dz = std::sin(lat1) - std::sin(lat2);
    r64_t dx = std::cos(lon1) * std::cos(lat1) - std::cos(lat2);
    r64_t dy = std::sin(lon1) * std::cos(lat1);

    
    return std::asin(std::sqrt(dx * dx + dy * dy + dz * dz) / 2.0) * 2.0 * radius;
}



/**
 *  @brief Distance between two given points on earth.
 *
 *  @notice Assumes the earth to be a perfect sphere, which is not the case but give reasonable results for som uses. The radius of earth is approximately 6371000 m.
 *
 *  @param lat1 Lattitude of point 1.
 *  @param lon1 Longitude of point 1.
 *  @param lat2 Lattitude of point 2.
 *  @param lon2 Longitude of point 2.
 *
 *  @return The distance in meter between two points on earth.
 */
r64_t GrMath::distanceOnEarth(r64_t lat1, r64_t lon1, r64_t lat2, r64_t lon2) noexcept {
	
	return GrMath::distanceOnSphere(6371000.0, lat1, lon1, lat2, lon2);
}
