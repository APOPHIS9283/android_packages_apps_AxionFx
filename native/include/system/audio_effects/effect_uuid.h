#ifndef ANDROID_EFFECT_UUID_H
#define ANDROID_EFFECT_UUID_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct effect_uuid_s {
    uint32_t timeLow;
    uint16_t timeMid;
    uint16_t timeHiAndVersion;
    uint16_t clockSeq;
    uint8_t node[6];
} effect_uuid_t;

#define EFFECT_UUID_INITIALIZER { 0xec7178ec, 0xe5e1, 0x4432, 0xa3f4, \
                                  { 0x46, 0x57, 0xe6, 0x79, 0x52, 0x10 } }
static const effect_uuid_t EFFECT_UUID_NULL_ = EFFECT_UUID_INITIALIZER;
#define EFFECT_UUID_NULL (&EFFECT_UUID_NULL_)

#ifdef __cplusplus
}
#endif

#endif // ANDROID_EFFECT_UUID_H
