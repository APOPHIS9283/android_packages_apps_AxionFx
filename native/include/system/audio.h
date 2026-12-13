#ifndef ANDROID_AUDIO_H
#define ANDROID_AUDIO_H

#include <stdint.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int32_t audio_io_handle_t;
typedef int32_t audio_session_t;
typedef uint32_t audio_port_handle_t;

typedef enum {
    AUDIO_FORMAT_INVALID             = 0xFFFFFFFFu,
    AUDIO_FORMAT_DEFAULT             = 0,
    AUDIO_FORMAT_PCM                 = 0x00000000u,
    AUDIO_FORMAT_MAIN_MASK           = 0xFF000000u,
    AUDIO_FORMAT_SUB_MASK            = 0x00FFFFFFu,

    AUDIO_FORMAT_PCM_SUB_16_BIT      = 0x1u,
    AUDIO_FORMAT_PCM_SUB_8_BIT       = 0x2u,
    AUDIO_FORMAT_PCM_SUB_32_BIT      = 0x3u,
    AUDIO_FORMAT_PCM_SUB_8_24_BIT    = 0x4u,
    AUDIO_FORMAT_PCM_SUB_FLOAT       = 0x5u,
    AUDIO_FORMAT_PCM_SUB_24_BIT_PACKED = 0x6u,

    AUDIO_FORMAT_PCM_16_BIT          = (AUDIO_FORMAT_PCM | AUDIO_FORMAT_PCM_SUB_16_BIT),
    AUDIO_FORMAT_PCM_8_BIT           = (AUDIO_FORMAT_PCM | AUDIO_FORMAT_PCM_SUB_8_BIT),
    AUDIO_FORMAT_PCM_32_BIT          = (AUDIO_FORMAT_PCM | AUDIO_FORMAT_PCM_SUB_32_BIT),
    AUDIO_FORMAT_PCM_8_24_BIT        = (AUDIO_FORMAT_PCM | AUDIO_FORMAT_PCM_SUB_8_24_BIT),
    AUDIO_FORMAT_PCM_FLOAT           = (AUDIO_FORMAT_PCM | AUDIO_FORMAT_PCM_SUB_FLOAT),
    AUDIO_FORMAT_PCM_24_BIT_PACKED   = (AUDIO_FORMAT_PCM | AUDIO_FORMAT_PCM_SUB_24_BIT_PACKED),
} audio_format_t;

typedef uint32_t audio_channel_mask_t;

enum {
    AUDIO_CHANNEL_REPRESENTATION_POSITION   = 0x0u,
    AUDIO_CHANNEL_REPRESENTATION_INDEX      = 0x2u,
    AUDIO_CHANNEL_NONE                      = 0x0u,
    AUDIO_CHANNEL_INVALID                   = 0xC0000000u,

    AUDIO_CHANNEL_OUT_FRONT_LEFT            = 0x1u,
    AUDIO_CHANNEL_OUT_FRONT_RIGHT           = 0x2u,
    AUDIO_CHANNEL_OUT_FRONT_CENTER          = 0x4u,
    AUDIO_CHANNEL_OUT_LOW_FREQUENCY         = 0x8u,
    AUDIO_CHANNEL_OUT_BACK_LEFT             = 0x10u,
    AUDIO_CHANNEL_OUT_BACK_RIGHT            = 0x20u,
    AUDIO_CHANNEL_OUT_MONO                  = AUDIO_CHANNEL_OUT_FRONT_LEFT,
    AUDIO_CHANNEL_OUT_STEREO                = (AUDIO_CHANNEL_OUT_FRONT_LEFT | AUDIO_CHANNEL_OUT_FRONT_RIGHT),
    AUDIO_CHANNEL_OUT_5POINT1               = (AUDIO_CHANNEL_OUT_FRONT_LEFT | AUDIO_CHANNEL_OUT_FRONT_RIGHT |
                                               AUDIO_CHANNEL_OUT_FRONT_CENTER | AUDIO_CHANNEL_OUT_LOW_FREQUENCY |
                                               AUDIO_CHANNEL_OUT_BACK_LEFT | AUDIO_CHANNEL_OUT_BACK_RIGHT),

    AUDIO_CHANNEL_IN_LEFT                   = 0x4u,
    AUDIO_CHANNEL_IN_RIGHT                  = 0x8u,
    AUDIO_CHANNEL_IN_FRONT                  = 0x10u,
    AUDIO_CHANNEL_IN_BACK                   = 0x20u,
    AUDIO_CHANNEL_IN_MONO                   = AUDIO_CHANNEL_IN_FRONT,
    AUDIO_CHANNEL_IN_STEREO                 = (AUDIO_CHANNEL_IN_LEFT | AUDIO_CHANNEL_IN_RIGHT),
};

static inline uint32_t audio_channel_count_from_out_mask(audio_channel_mask_t channel) {
    uint32_t bits = channel & 0x3FFFFFFFu;
    return (uint32_t)__builtin_popcount(bits);
}

static inline uint32_t audio_channel_count_from_in_mask(audio_channel_mask_t channel) {
    uint32_t bits = channel & 0x3FFFFFFFu;
    return (uint32_t)__builtin_popcount(bits);
}

typedef uint32_t audio_devices_t;

enum {
    AUDIO_DEVICE_NONE                       = 0x0u,
    AUDIO_DEVICE_BIT_IN                     = 0x80000000u,
    AUDIO_DEVICE_BIT_DEFAULT                = 0x40000000u,

    AUDIO_DEVICE_OUT_EARPIECE               = 0x1u,
    AUDIO_DEVICE_OUT_SPEAKER                = 0x2u,
    AUDIO_DEVICE_OUT_WIRED_HEADSET          = 0x4u,
    AUDIO_DEVICE_OUT_WIRED_HEADPHONE        = 0x8u,
    AUDIO_DEVICE_OUT_BLUETOOTH_SCO          = 0x10u,
    AUDIO_DEVICE_OUT_BLUETOOTH_SCO_HEADSET  = 0x20u,
    AUDIO_DEVICE_OUT_BLUETOOTH_SCO_CARKIT   = 0x40u,
    AUDIO_DEVICE_OUT_BLUETOOTH_A2DP         = 0x80u,
    AUDIO_DEVICE_OUT_BLUETOOTH_A2DP_HEADPHONES = 0x100u,
    AUDIO_DEVICE_OUT_BLUETOOTH_A2DP_SPEAKER = 0x200u,
    AUDIO_DEVICE_OUT_AUX_DIGITAL            = 0x400u,
    AUDIO_DEVICE_OUT_HDMI                   = AUDIO_DEVICE_OUT_AUX_DIGITAL,
    AUDIO_DEVICE_OUT_ANLG_DOCK_HEADSET      = 0x800u,
    AUDIO_DEVICE_OUT_DGTL_DOCK_HEADSET      = 0x1000u,
    AUDIO_DEVICE_OUT_USB_ACCESSORY          = 0x2000u,
    AUDIO_DEVICE_OUT_USB_DEVICE             = 0x4000u,
    AUDIO_DEVICE_OUT_USB_HEADSET            = 0x4000000u,
    AUDIO_DEVICE_OUT_DEFAULT                = AUDIO_DEVICE_BIT_DEFAULT,
};

typedef enum {
    AUDIO_MODE_INVALID          = -2,
    AUDIO_MODE_CURRENT          = -1,
    AUDIO_MODE_NORMAL           = 0,
    AUDIO_MODE_RINGTONE         = 1,
    AUDIO_MODE_IN_CALL          = 2,
    AUDIO_MODE_IN_COMMUNICATION = 3,
} audio_mode_t;

typedef enum {
    AUDIO_STREAM_DEFAULT        = -1,
    AUDIO_STREAM_VOICE_CALL     = 0,
    AUDIO_STREAM_SYSTEM         = 1,
    AUDIO_STREAM_RING           = 2,
    AUDIO_STREAM_MUSIC          = 3,
    AUDIO_STREAM_ALARM          = 4,
    AUDIO_STREAM_NOTIFICATION   = 5,
} audio_stream_type_t;

#ifdef __cplusplus
}
#endif

#endif // ANDROID_AUDIO_H
