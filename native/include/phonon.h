#pragma once
#include <cstddef>
#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint8_t IPLbyte;
typedef bool IPLbool;
typedef int32_t IPLint32;
typedef uint32_t IPLuint32;
typedef int64_t IPLint64;
typedef uint64_t IPLuint64;
typedef float IPLfloat32;
typedef double IPLfloat64;
typedef const char* IPLstring;
typedef size_t IPLsize;

#define IPL_TRUE true
#define IPL_FALSE false
#define STEAMAUDIO_VERSION_MAJOR 4
#define STEAMAUDIO_VERSION_MINOR 5
#define STEAMAUDIO_VERSION_PATCH 2
#define STEAMAUDIO_VERSION ((STEAMAUDIO_VERSION_MAJOR << 16) | (STEAMAUDIO_VERSION_MINOR << 8) | STEAMAUDIO_VERSION_PATCH)

typedef enum {
    IPL_STATUS_SUCCESS = 0,
    IPL_STATUS_FAILURE,
    IPL_STATUS_OUTOFMEMORY,
    IPL_STATUS_INITIALIZATION
} IPLerror;

typedef enum {
    IPL_LOGLEVEL_INFO = 0,
    IPL_LOGLEVEL_WARNING,
    IPL_LOGLEVEL_ERROR,
    IPL_LOGLEVEL_DEBUG
} IPLLogLevel;

typedef enum {
    IPL_SIMDLEVEL_SSE2 = 0,
    IPL_SIMDLEVEL_SSE4,
    IPL_SIMDLEVEL_AVX,
    IPL_SIMDLEVEL_AVX2,
    IPL_SIMDLEVEL_AVX512,
    IPL_SIMDLEVEL_NEON = 0
} IPLSIMDLevel;

typedef enum {
    IPL_HRTFTYPE_DEFAULT = 0,
    IPL_HRTFTYPE_SOFA
} IPLHRTFType;

typedef enum {
    IPL_HRTFNORMTYPE_NONE = 0,
    IPL_HRTFNORMTYPE_RMS
} IPLHRTFNormType;

typedef enum {
    IPL_HRTFINTERPOLATION_NEAREST = 0,
    IPL_HRTFINTERPOLATION_BILINEAR
} IPLHRTFInterpolation;

typedef struct _IPLContext_t* IPLContext;
typedef struct _IPLHRTF_t* IPLHRTF;
typedef struct _IPLBinauralEffect_t* IPLBinauralEffect;
typedef struct _IPLVirtualSurroundEffect_t* IPLVirtualSurroundEffect;
typedef struct _IPLAmbisonicsEncodeEffect_t* IPLAmbisonicsEncodeEffect;
typedef struct _IPLAmbisonicsDecodeEffect_t* IPLAmbisonicsDecodeEffect;

typedef struct {
    IPLfloat32 x;
    IPLfloat32 y;
    IPLfloat32 z;
} IPLVector3;

typedef struct {
    IPLuint32 version;
    void (*logCallback)(IPLLogLevel, const char*);
    void* (*allocateCallback)(IPLsize, IPLsize);
    void (*freeCallback)(void*);
    IPLSIMDLevel simdLevel;
} IPLContextSettings;

typedef struct {
    IPLint32 samplingRate;
    IPLint32 frameSize;
} IPLAudioSettings;

typedef struct {
    IPLint32 numChannels;
    IPLint32 numSamples;
    IPLfloat32** data;
} IPLAudioBuffer;

typedef struct {
    IPLHRTFType type;
    IPLstring sofaFileName;
    const IPLbyte* sofaData;
    IPLint32 sofaDataSize;
    float volume;
    IPLHRTFNormType normType;
} IPLHRTFSettings;

typedef struct {
    IPLHRTF hrtf;
} IPLBinauralEffectSettings;

typedef struct {
    IPLVector3 direction;
    IPLHRTFInterpolation interpolation;
    IPLfloat32 spatialBlend;
    IPLHRTF hrtf;
    IPLfloat32 peakDelays[2];
} IPLBinauralEffectParams;

static inline IPLerror iplContextCreate(IPLContextSettings*, IPLContext* context) {
    if (context) *context = nullptr;
    return IPL_STATUS_FAILURE;
}
static inline void iplContextRelease(IPLContext*) {}

static inline IPLerror iplHRTFCreate(IPLContext, IPLAudioSettings*, IPLHRTFSettings*, IPLHRTF* hrtf) {
    if (hrtf) *hrtf = nullptr;
    return IPL_STATUS_FAILURE;
}
static inline void iplHRTFRelease(IPLHRTF*) {}

static inline IPLerror iplBinauralEffectCreate(IPLContext, IPLAudioSettings*, IPLBinauralEffectSettings*, IPLBinauralEffect* effect) {
    if (effect) *effect = nullptr;
    return IPL_STATUS_FAILURE;
}
static inline void iplBinauralEffectRelease(IPLBinauralEffect*) {}
static inline void iplBinauralEffectReset(IPLBinauralEffect) {}
static inline IPLint32 iplBinauralEffectApply(IPLBinauralEffect, IPLBinauralEffectParams*, IPLAudioBuffer*, IPLAudioBuffer*) {
    return 0;
}

#ifdef __cplusplus
}
#endif
