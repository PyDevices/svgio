// svgio's binding with tables initialized when the native module loads, plus
// the few libc and x64 single-precision math helpers NanoSVG uses that the
// shared natmod kit doesn't include.
// SPDX-License-Identifier: MIT

#include "../src/mod_svgio.c"
#define mpy_init svgio_init_tables
#include "natmod_init.c"
#undef mpy_init

mp_obj_t mpy_init(mp_obj_fun_bc_t *self, size_t n_args, size_t n_kw, mp_obj_t *args) {
    // Validate the object representation before probing the float ABI.
    mp_obj_t result = svgio_init_tables(self, n_args, n_kw, args);
    #if defined(__ARM_PCS_VFP) && defined(__ARM_FP) && (__ARM_FP & 0x4)
    const mp_float_t expected = 37.0f;
    mp_obj_t probe = mp_obj_new_float(expected);
    // Check the boxed value in firmware too. A softfp callee can leave s0
    // holding the original argument, making a round trip alone look correct.
    if (mp_obj_get_type(probe) != &mp_type_float
        || mp_binary_op(MP_BINARY_OP_EQUAL, probe, MP_OBJ_NEW_SMALL_INT(37)) != mp_const_true
        || mp_obj_get_float(probe) != expected) {
        mp_raise_msg(&mp_type_ImportError, "svgio.mpy armv7emsp needs hard-float MicroPython firmware");
    }
    #endif
    return result;
}

int strcmp(const char *a, const char *b) {
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return (unsigned char)*a - (unsigned char)*b;
}

int strncmp(const char *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (a[i] != b[i] || a[i] == '\0') {
            return (unsigned char)a[i] - (unsigned char)b[i];
        }
    }
    return 0;
}

char *strncpy(char *dst, const char *src, size_t n) {
    size_t i = 0;
    for (; i < n && src[i] != '\0'; i++) {
        dst[i] = src[i];
    }
    for (; i < n; i++) {
        dst[i] = '\0';
    }
    return dst;
}

char *strchr(const char *s, int c) {
    unsigned char want = (unsigned char)c;
    for (;;) {
        if ((unsigned char)*s == want) {
            return (char *)s;
        }
        if (*s == '\0') {
            return NULL;
        }
        s++;
    }
}

char *strstr(const char *haystack, const char *needle) {
    if (*needle == '\0') {
        return (char *)haystack;
    }
    for (; *haystack != '\0'; haystack++) {
        const char *h = haystack;
        const char *n = needle;
        while (*h != '\0' && *n != '\0' && *h == *n) {
            h++;
            n++;
        }
        if (*n == '\0') {
            return (char *)haystack;
        }
    }
    return NULL;
}

#if defined(__x86_64__)
double acos(double), atan2(double, double), round(double), trunc(double);
double sin(double), cos(double);

float acosf(float x) {
    return (float)acos(x);
}

float atan2f(float y, float x) {
    return (float)atan2(y, x);
}

float roundf(float x) {
    double dx = (double)x;
    __asm__ volatile("" : "+m"(dx));
    return (float)round(dx);
}

float truncf(float x) {
    double dx = (double)x;
    __asm__ volatile("" : "+m"(dx));
    return (float)trunc(dx);
}

int __fpclassifyf(float x) {
    uint32_t u;
    memcpy(&u, &x, sizeof(u));
    uint32_t exp = (u >> 23) & 0xFFu;
    uint32_t mant = u & 0x7FFFFFu;
    if (exp == 0) {
        return mant == 0 ? FP_ZERO : FP_SUBNORMAL;
    }
    if (exp == 0xFFu) {
        return mant == 0 ? FP_INFINITE : FP_NAN;
    }
    return FP_NORMAL;
}

void sincosf(float x, float *s, float *c) {
    double dx = (double)x;
    double sv = sin(dx);
    __asm__ volatile("" : "+m"(dx));
    double cv = cos(dx);
    *s = (float)sv;
    *c = (float)cv;
}
#endif
