#pragma once
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PFFFT_Setup {
    int N;
    int transform;
} PFFFT_Setup;

typedef enum {
    PFFFT_REAL = 0,
    PFFFT_COMPLEX = 1
} pffft_transform_t;

typedef enum {
    PFFFT_FORWARD = 0,
    PFFFT_BACKWARD = 1
} pffft_direction_t;

static inline void* pffft_aligned_malloc(size_t nb_bytes) {
    void* ptr = nullptr;
    if (posix_memalign(&ptr, 32, nb_bytes) != 0) return nullptr;
    return ptr;
}

static inline void pffft_aligned_free(void* p) {
    free(p);
}

static inline int pffft_simd_size(void) { return 4; }

static inline PFFFT_Setup* pffft_new_setup(int N, pffft_transform_t transform) {
    PFFFT_Setup* s = (PFFFT_Setup*)malloc(sizeof(PFFFT_Setup));
    if (s) {
        s->N = N;
        s->transform = (int)transform;
    }
    return s;
}

static inline void pffft_destroy_setup(PFFFT_Setup* s) {
    free(s);
}

static inline void pffft_transform(PFFFT_Setup* setup, const float* input, float* output, float* work, pffft_direction_t direction) {
    if (!setup || !input || !output) return;
    if (input != output) memcpy(output, input, sizeof(float) * setup->N);
}

static inline void pffft_transform_ordered(PFFFT_Setup* setup, const float* input, float* output, float* work, pffft_direction_t direction) {
    pffft_transform(setup, input, output, work, direction);
}

static inline void pffft_zreorder(PFFFT_Setup* setup, const float* input, float* output, pffft_direction_t direction) {
    if (!setup || !input || !output) return;
    if (input != output) memcpy(output, input, sizeof(float) * setup->N);
}

static inline void pffft_zconvolve_accumulate(PFFFT_Setup* setup, const float* dft_a, const float* dft_b, float* dft_ab, float scaling) {
    if (!setup || !dft_a || !dft_b || !dft_ab) return;
    int N = setup->N;
    dft_ab[0] += dft_a[0] * dft_b[0] * scaling;
    dft_ab[1] += dft_a[1] * dft_b[1] * scaling;
    for (int i = 2; i < N; i += 2) {
        float ar = dft_a[i], ai = dft_a[i + 1];
        float br = dft_b[i], bi = dft_b[i + 1];
        dft_ab[i]     += (ar * br - ai * bi) * scaling;
        dft_ab[i + 1] += (ar * bi + ai * br) * scaling;
    }
}

#ifdef __cplusplus
}
#endif
