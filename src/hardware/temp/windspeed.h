#pragma once

#include <defines.h>

// Wind speed unit definitions
#define WIND_KMH   1
#define WIND_MS    2
#define WIND_KNOTS 3
#define WIND_MPH   4

// Ensure WATCHFACE_WIND_SPEED_TYPE is defined
#ifndef WATCHFACE_WIND_SPEED_TYPE
#define WATCHFACE_WIND_SPEED_TYPE WIND_KMH
#endif

// ==============================================================================
// WIND SPEED CONVERSION FUNCTIONS (input always km/h from Open-Meteo)
// ==============================================================================

inline float kmhToMph(float kmh) {
    return kmh * 0.621371f;
}

inline float kmhToMs(float kmh) {
    return kmh / 3.6f;
}

inline float kmhToKnots(float kmh) {
    return kmh * 0.539957f;
}

// ==============================================================================
// WIND SPEED SUFFIXES AND DISPLAY CONVERSION
// ==============================================================================

#if WATCHFACE_WIND_SPEED_TYPE == WIND_KMH
    #define WF_WIND_SUFFIX       "km/h"
    #define WF_WIND_CHART_SUFFIX "/km/h"

    inline float getDisplayWindSpeed(float kmh) {
        return kmh;
    }

#elif WATCHFACE_WIND_SPEED_TYPE == WIND_MS
    #define WF_WIND_SUFFIX       "m/s"
    #define WF_WIND_CHART_SUFFIX "/m/s"

    inline float getDisplayWindSpeed(float kmh) {
        return kmhToMs(kmh);
    }

#elif WATCHFACE_WIND_SPEED_TYPE == WIND_KNOTS
    #define WF_WIND_SUFFIX       "kn"
    #define WF_WIND_CHART_SUFFIX "/kn"

    inline float getDisplayWindSpeed(float kmh) {
        return kmhToKnots(kmh);
    }

#elif WATCHFACE_WIND_SPEED_TYPE == WIND_MPH
    #define WF_WIND_SUFFIX       "mph"
    #define WF_WIND_CHART_SUFFIX "/mph"

    inline float getDisplayWindSpeed(float kmh) {
        return kmhToMph(kmh);
    }

#else
    // Default to km/h
    #define WF_WIND_SUFFIX       "km/h"
    #define WF_WIND_CHART_SUFFIX "/km/h"

    inline float getDisplayWindSpeed(float kmh) {
        return kmh;
    }
#endif

// ==============================================================================
// HELPER FUNCTIONS
// ==============================================================================

inline String formatWindSpeed(float kmh) {
    return String(int(round(getDisplayWindSpeed(kmh)))) + WF_WIND_SUFFIX;
}
