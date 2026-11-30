//
//  GrMath.h
//	GrLib
//
//  Created by Roald Christesen on 02.10.17.
//

#ifndef __GrMath_h__
#define __GrMath_h__

#include "Gr.h"


class GrMath {

public:
    enum EaseMode {
        InSine = 0, OutSine, InOutSine,
        InQuad, OutQuad, InOutQuad,
        InCubic, OutCubic, InOutCubic,
        InQuart, OutQuart, InOutQuart,
        InQuint, OutQuint, InOutQuint,
        InExpo, OutExpo, InOutExpo,
        InCirc, OutCirc, InOutCirc,
        InBack, OutBack, InOutBack,
        InElastic, OutElastic, InOutElastic,
        InBounce, OutBounce, InOutBounce
    };

public:
    static i64_t greatestCommonDivisor(i64_t a, i64_t b) noexcept;
    static i64_t factorial(i32_t n) noexcept;
    static i64_t sumN(i32_t n) noexcept;
    
    static r32_t sinc(r32_t x) { return x == 0.0f ? 1.0f : std::sin(M_PI * x) / (M_PI * x); }
    
    static i32_t solveQuadratic(r64_t a, r64_t b, r64_t c, r64_t (&outValues)[2])  noexcept;
    static i32_t solveCubic(r64_t a, r64_t b, r64_t c, r64_t d, r64_t (&outValues)[3]) noexcept;
    static i32_t solveCubicBezier(r64_t p0, r64_t p1, r64_t p2, r64_t p3, r64_t p, r64_t (&outValues)[3]) noexcept;
    
    static r64_t cubicInterpolate(r64_t p[4], r64_t x) noexcept;
    static r64_t bicubicInterpolate(r64_t p[4][4], r64_t x, r64_t y) noexcept;
    static r64_t tricubicInterpolate(r64_t p[4][4][4], r64_t x, r64_t y, r64_t z) noexcept;
    static r64_t nCubicInterpolate(i32_t n, r64_t *p, r64_t coordinates[]) noexcept;
    
    
    // Circle
    
    static r64_t circleArea(r64_t radius) { return M_PI * radius * radius; }
    static r64_t circumference(r64_t radius) { return M_PI * 2.0 * radius; }
    
    
    // Sphere
    
    static r64_t sphereArea(r64_t radius) { return 4.0 * M_PI * radius * radius; }
    
    static r64_t partialSphereArea(r64_t angle, r64_t radius) {
        r64_t angleRadians = angle * M_PI / 180.0;
        return 2.0 * M_PI * radius * radius * (1.0 - std::cos(angleRadians));
    }
    
    static r64_t distanceOnSphere(r64_t radius, r64_t lat1, r64_t lon1, r64_t lat2, r64_t lon2) noexcept;
    static r64_t distanceOnEarth(r64_t lat1, r64_t lon1, r64_t lat2, r64_t lon2) noexcept;
    
    
    // Optics
    
    static r64_t angleOfView(r64_t sensorSize, r64_t focalLength) {
        return 2.0 * std::atan(sensorSize / (2.0 * focalLength)) * 180.0 / M_PI;
    }
    
    
    // Bit
    
    static inline r64_t bitReduction(r64_t value, r64_t bitDepth) {
        r64_t f = std::pow(2, bitDepth - 1);
        return (float)((int)std::round(value * f)) / f;
    }
    
    
    // Easing, see https://easings.net
    
    static r64_t ease(EaseMode mode, r64_t t) {
        switch (mode) {
            case EaseMode::InSine: return easeInSine(t);
            case EaseMode::OutSine: return easeOutSine(t);
            case EaseMode::InOutSine: return easeInOutSine(t);
            case EaseMode::InQuad: return easeInQuad(t);
            case EaseMode::OutQuad: return easeOutQuad(t);
            case EaseMode::InOutQuad: return easeInOutQuad(t);
            case EaseMode::InCubic: return easeInCubic(t);
            case EaseMode::OutCubic: return easeOutCubic(t);
            case EaseMode::InOutCubic: return easeInOutCubic(t);
            case EaseMode::InQuart: return easeInQuart(t);
            case EaseMode::OutQuart: return easeOutQuart(t);
            case EaseMode::InOutQuart: return easeInOutQuart(t);
            case EaseMode::InQuint: return easeInQuint(t);
            case EaseMode::OutQuint: return easeOutQuint(t);
            case EaseMode::InOutQuint: return easeInOutQuint(t);
            case EaseMode::InExpo: return easeInExpo(t);
            case EaseMode::OutExpo: return easeOutExpo(t);
            case EaseMode::InOutExpo: return easeInOutExpo(t);
            case EaseMode::InCirc: return easeInCirc(t);
            case EaseMode::OutCirc: return easeOutCirc(t);
                
            case EaseMode::InOutCirc: return easeInOutCirc(t);
            case EaseMode::InBack: return easeInBack(t);
            case EaseMode::OutBack: return easeOutBack(t);
            case EaseMode::InOutBack: return easeInOutBack(t);
            case EaseMode::InElastic: return easeInElastic(t);
            case EaseMode::OutElastic: return easeOutElastic(t);
            case EaseMode::InOutElastic: return easeInOutElastic(t);
            case EaseMode::InBounce: return easeInBounce(t);
            case EaseMode::OutBounce: return easeOutBounce(t);
            case EaseMode::InOutBounce: return easeInOutBounce(t);
            default: return t;
        }
    }

    
    static r64_t easeInSine(r64_t t) { return 1.0 - std::cos((t * M_PI) * 0.5); }
    static r64_t easeOutSine(r64_t t) { return std::sin((t * M_PI) * 0.5); }
    static r64_t easeInOutSine(r64_t t) { return -(std::cos(M_PI * t) - 1.0) * 0.5; }

    static r64_t easeInQuad(r64_t t) { return t * t; }
    static r64_t easeOutQuad(r64_t t) { return 1.0 - (1.0 - t) * (1.0 - t); }
    static r64_t easeInOutQuad(r64_t t) { return t < 0.5 ? 2.0 * t * t : 1.0 - std::pow(-2.0 * t + 2.0, 2.0) * 0.5; }

    static r64_t easeInCubic(r64_t t) { return t * t * t; }
    static r64_t easeOutCubic(r64_t t) { return 1.0 - std::pow(1.0 - t, 3); }
    static r64_t easeInOutCubic(r64_t t) { return t < 0.5 ? 4.0 * t * t * t : 1.0 - std::pow(-2.0 * t + 2.0, 3.0) * 0.5; }

    static r64_t easeInQuart(r64_t t) { return t * t * t * t; }
    static r64_t easeOutQuart(r64_t t) { return 1.0 - std::pow(1.0 - t, 4.0); }
    static r64_t easeInOutQuart(r64_t t) { return t < 0.5 ? 8.0 * t * t * t * t : 1.0 - std::pow(-2.0 * t + 2.0, 4.0) * 0.5; }

    static r64_t easeInQuint(r64_t t) { return t * t * t * t * t; }
    static r64_t easeOutQuint(r64_t t) { return 1.0 - std::pow(1.0 - t, 5.0); }
    static r64_t easeInOutQuint(r64_t t) { return t < 0.5 ? 16.0 * t * t * t * t * t : 1.0 - std::pow(-2.0 * t + 2.0, 5.0) * 0.5; }
    
    static r64_t easeInExpo(r64_t t) { return std::fabs(t) < FLT_EPSILON ? 0.0 : std::pow(2.0, 10.0 * t - 10); }
    static r64_t easeOutExpo(r64_t t) { return std::fabs(1.0 - t) < FLT_EPSILON ? 1.0 : 1.0 - std::pow(2.0, -10.0 * t); }
    static r64_t easeInOutExpo(r64_t t) {
        return std::fabs(t) < FLT_EPSILON
            ? 0.0
            : std::abs(1.0 - t) < FLT_EPSILON
            ? 1.0
            : t < 0.5 ? std::pow(2.0, 20.0 * t - 10.0) * 0.5
            : (2.0 - std::pow(2.0, -20.0 * t + 10.0)) * 0.5;
    }
    
    static r64_t easeInCirc(r64_t t) { return 1.0 - std::sqrt(1.0 - std::pow(t, 2.0)); }
    static r64_t easeOutCirc(r64_t t) { return std::sqrt(1 - std::pow(t - 1.0, 2.0)); }
    static r64_t easeInOutCirc(r64_t t) {
        return t < 0.5
          ? (1.0 - std::sqrt(1.0 - std::pow(2.0 * t, 2.0))) * 0.5
          : (std::sqrt(1.0 - std::pow(-2.0 * t + 2.0, 2.0)) + 1.0) * 0.5;
    }
        
    static r64_t easeInBack(r64_t t) { return 2.70158 * t * t * t - 1.70158 * t * t; }
    static r64_t easeOutBack(r64_t t) { return 1.0 + 2.70158 * std::pow(t - 1.0, 3.0) + 1.70158 * std::pow(t - 1.0, 2.0); }
    static r64_t easeInOutBack(r64_t t) {
        return t < 0.5
          ? (std::pow(2.0 * t, 2.0) * (3.5949095 * 2.0 * t - 2.5949095)) * 0.5
          : (std::pow(2.0 * t - 2.0, 2.0) * (3.5949095 * (t * 2.0 - 2.0) + 2.5949095) + 2.0) * 0.5;
    }

    static r64_t easeInElastic(r64_t t) {
        return std::fabs(t) < FLT_EPSILON
          ? 0.0
          : std::fabs(1.0 - t) < FLT_EPSILON
          ? 1.0
          : -std::pow(2.0, 10.0 * t - 10.0) * std::sin((t * 10.0 - 10.75) * ((2.0 * M_PI) / 3.0));
    }
    static r64_t easeOutElastic(r64_t t) {
        return std::fabs(t) < FLT_EPSILON
          ? 0.0
          : std::fabs(1.0 - t) < FLT_EPSILON
          ? 1.0
          : std::pow(2.0, -10.0 * t) * std::sin((t * 10.0 - 0.75) * ((2.0 * M_PI) / 3.0)) + 1.0;
    }
    static r64_t easeInOutElastic(r64_t t) {
        return std::fabs(t) < FLT_EPSILON
          ? 0.0
          : std::fabs(1.0 - t) < FLT_EPSILON
          ? 1.0
          : t < 0.5
          ? -(std::pow(2.0, 20.0 * t - 10.0) * std::sin((20.0 * t - 11.125) * ((2.0 * M_PI) / 4.5))) * 0.5
          : (std::pow(2.0, -20.0 * t + 10.0) * std::sin((20.0 * t - 11.125) * ((2.0 * M_PI) / 4.5))) * 0.5 + 1.0;
        }
        
    static r64_t easeInBounce(r64_t t) { return 1 - easeOutBounce(1.0 - t); }
    static r64_t easeOutBounce(r64_t t) {
        static const r64_t n1 = 7.5625;
        static const r64_t d1 = 2.75;
        if (t < 1.0 / d1) {
            return n1 * t * t;
        } else if (t < 2.0 / d1) {
            t -= 1.5;
            return n1 * (t / d1) * t + 0.75;
        } else if (t < 2.5 / d1) {
            t -= 2.25;
            return n1 * (t / d1) * t + 0.9375;
        } else {
            t -= 2.625;
            return n1 * (t / d1) * t + 0.984375;
        }
    }
    static r64_t easeInOutBounce(r64_t t) {
        return t < 0.5
          ? (1.0 - easeOutBounce(1.0 - 2.0 * t)) * 0.5
          : (1.0 + easeOutBounce(2.0 * t - 1.0)) * 0.5;
    }
};



#endif  /* __GrMath_h__ */
