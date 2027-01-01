// Zero-unsafe Apple Metal / Objective-C runtime shim for bgpu-metal (macOS & iOS).
// Compiled with `-std=c23 -fobjc-arc -Wall -Wextra`.
#if !__has_feature(objc_arc)
#error "bgpu_metal_shim.m requires -fobjc-arc"
#endif

#include <dlfcn.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint64_t x, y, z; } BgpuMTLOrigin;
typedef struct { uint64_t width, height, depth; } BgpuMTLSize;
typedef struct { uint64_t x, y, width, height; } BgpuMTLScissorRect;
typedef struct { double origin_x, origin_y, width, height, znear, zfar; } BgpuMTLViewport;
typedef struct { double x, y; } BgpuCGPoint;
typedef struct { double width, height; } BgpuCGSize;
typedef struct { BgpuCGPoint origin; BgpuCGSize size; } BgpuCGRect;
typedef struct { int64_t major_version, minor_version, patch_version; } BgpuNSOperatingSystemVersion;
typedef struct { uint64_t acceleration_structure_size, build_scratch_buffer_size, refit_scratch_buffer_size; } BgpuMTLAccelerationStructureSizes;

_Static_assert(sizeof(BgpuMTLOrigin) == 24, "BgpuMTLOrigin size");
_Static_assert(sizeof(BgpuMTLSize) == 24, "BgpuMTLSize size");
_Static_assert(sizeof(BgpuMTLScissorRect) == 32, "BgpuMTLScissorRect size");
_Static_assert(sizeof(BgpuMTLViewport) == 48, "BgpuMTLViewport size");
_Static_assert(sizeof(BgpuCGRect) == 32, "BgpuCGRect size");
_Static_assert(sizeof(BgpuNSOperatingSystemVersion) == 24, "BgpuNSOperatingSystemVersion size");
_Static_assert(sizeof(BgpuMTLAccelerationStructureSizes) == 24, "BgpuMTLAccelerationStructureSizes size");

uint64_t bgpu_metal_dlopen(const char *name, int32_t flags) {
    if (name == NULL) return 0;
    return (uint64_t)(uintptr_t)dlopen(name, flags);
}

uint64_t bgpu_metal_dlsym(int64_t library, const char *name) {
    if (name == NULL) return 0;
    void *handle = (library == -2) ? RTLD_DEFAULT : (void *)(intptr_t)library;
    return (uint64_t)(uintptr_t)dlsym(handle, name);
}

uint64_t bgpu_metal_look_up(uint64_t fp, const char *name) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(const char *);
    return ((fn_t)(uintptr_t)fp)(name);
}

uint64_t bgpu_metal_call(uint64_t fp) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void);
    return ((fn_t)(uintptr_t)fp)();
}

uint64_t bgpu_metal_call_with(uint64_t fp, uint64_t x) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(x);
}

uint64_t bgpu_metal_call_with_two(uint64_t fp, uint64_t x, uint64_t y) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(x, y);
}

void bgpu_metal_drop_one(uint64_t fp, uint64_t x) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t);
    ((fn_t)(uintptr_t)fp)(x);
}

int32_t bgpu_metal_time_base(uint64_t fp, uint32_t *parts) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint32_t *);
    return ((fn_t)(uintptr_t)fp)(parts);
}

uint64_t bgpu_metal_make_data(uint64_t fp, const uint8_t *bytes, uint64_t n, uint64_t queue, uint64_t destructor) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(const uint8_t *, uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(bytes, n, queue, destructor);
}

uint64_t bgpu_metal_strlen(uint64_t text) {
    if (text == 0) return 0;
    return (uint64_t)strlen((const char *)(uintptr_t)text);
}

uint64_t bgpu_metal_copy_from_addr(void *dst, uint64_t src_addr, uint64_t bytes) {
    if (dst == NULL || src_addr == 0 || bytes == 0) return (uint64_t)(uintptr_t)dst;
    memcpy(dst, (const void *)(uintptr_t)src_addr, (size_t)bytes);
    return (uint64_t)(uintptr_t)dst;
}

uint64_t bgpu_metal_copy_to_addr(uint64_t dst_addr, const void *src, uint64_t bytes) {
    if (dst_addr == 0 || src == NULL || bytes == 0) return dst_addr;
    memcpy((void *)(uintptr_t)dst_addr, src, (size_t)bytes);
    return dst_addr;
}

void bgpu_metal_send(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1);
}

void bgpu_metal_send_b(uint64_t fp, uint64_t a0, uint64_t a1, bool a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, bool);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
}

void bgpu_metal_send_d(uint64_t fp, uint64_t a0, uint64_t a1, double a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, double);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
}

void bgpu_metal_send_dd(uint64_t fp, uint64_t a0, uint64_t a1, double a2, double a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, double, double);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3);
}

void bgpu_metal_send_dddd(uint64_t fp, uint64_t a0, uint64_t a1, double a2, double a3, double a4, double a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, double, double, double, double);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5);
}

void bgpu_metal_send_f(uint64_t fp, uint64_t a0, uint64_t a1, float a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, float);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
}

void bgpu_metal_send_fff(uint64_t fp, uint64_t a0, uint64_t a1, float a2, float a3, float a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, float, float, float);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4);
}

void bgpu_metal_send_ffff(uint64_t fp, uint64_t a0, uint64_t a1, float a2, float a3, float a4, float a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, float, float, float, float);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5);
}

void bgpu_metal_send_i(uint64_t fp, uint64_t a0, uint64_t a1, int64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, int64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
}

bool bgpu_metal_send_i_to_b(uint64_t fp, uint64_t a0, uint64_t a1, int64_t a2) {
    if (fp == 0) abort();
    typedef bool (*fn_t)(void *, void *, int64_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
}

void bgpu_metal_send_mMTLScissorRect(uint64_t fp, uint64_t a0, uint64_t a1, BgpuMTLScissorRect * a2) {
    if (fp == 0 || a2 == NULL) abort();
    typedef void (*fn_t)(void *, void *, BgpuMTLScissorRect);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, *a2);
}

void bgpu_metal_send_mMTLSize_mMTLSize(uint64_t fp, uint64_t a0, uint64_t a1, BgpuMTLSize * a2, BgpuMTLSize * a3) {
    if (fp == 0 || a2 == NULL || a3 == NULL) abort();
    typedef void (*fn_t)(void *, void *, BgpuMTLSize, BgpuMTLSize);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, *a2, *a3);
}

void bgpu_metal_send_mMTLSize_mMTLSize_mMTLSize(uint64_t fp, uint64_t a0, uint64_t a1, BgpuMTLSize * a2, BgpuMTLSize * a3, BgpuMTLSize * a4) {
    if (fp == 0 || a2 == NULL || a3 == NULL || a4 == NULL) abort();
    typedef void (*fn_t)(void *, void *, BgpuMTLSize, BgpuMTLSize, BgpuMTLSize);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, *a2, *a3, *a4);
}

void bgpu_metal_send_mMTLViewport(uint64_t fp, uint64_t a0, uint64_t a1, BgpuMTLViewport * a2) {
    if (fp == 0 || a2 == NULL) abort();
    typedef void (*fn_t)(void *, void *, BgpuMTLViewport);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, *a2);
}

void bgpu_metal_send_su32_u_u(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, void *, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4);
}

uint64_t bgpu_metal_send_su32_u_u_to_u(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, void *, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4);
}

uint64_t bgpu_metal_send_su64_u_to_u(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3);
}

uint64_t bgpu_metal_send_su8_u_u_to_u(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, void *, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4);
}

BgpuCGRect bgpu_metal_send_to_CGRect(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef BgpuCGRect (*fn_t)(void *, void *);
#if defined(__x86_64__) && defined(__APPLE__)
    void *stret = dlsym(RTLD_DEFAULT, "objc_msgSend_stret");
    if (stret != NULL) return ((fn_t)stret)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1);
#endif
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1);
}

BgpuNSOperatingSystemVersion bgpu_metal_send_to_NSOperatingSystemVersion(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef BgpuNSOperatingSystemVersion (*fn_t)(void *, void *);
#if defined(__x86_64__) && defined(__APPLE__)
    void *stret = dlsym(RTLD_DEFAULT, "objc_msgSend_stret");
    if (stret != NULL) return ((fn_t)stret)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1);
#endif
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1);
}

bool bgpu_metal_send_to_b(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef bool (*fn_t)(void *, void *);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1);
}

double bgpu_metal_send_to_d(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef double (*fn_t)(void *, void *);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1);
}

uint64_t bgpu_metal_send_to_u(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1);
}

void bgpu_metal_send_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
}

uint64_t bgpu_metal_send_u_mNSError_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3);
}

void bgpu_metal_send_u_sMTLVertexAmplificationViewMapping(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, void *);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3);
}

BgpuMTLAccelerationStructureSizes bgpu_metal_send_u_to_MTLAccelerationStructureSizes(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef BgpuMTLAccelerationStructureSizes (*fn_t)(void *, void *, uint64_t);
#if defined(__x86_64__) && defined(__APPLE__)
    void *stret = dlsym(RTLD_DEFAULT, "objc_msgSend_stret");
    if (stret != NULL) return ((fn_t)stret)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
#endif
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
}

bool bgpu_metal_send_u_to_b(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef bool (*fn_t)(void *, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
}

uint64_t bgpu_metal_send_u_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
}

void bgpu_metal_send_u_u_mMTLSize(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, BgpuMTLSize * a4) {
    if (fp == 0 || a4 == NULL) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, BgpuMTLSize);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, *a4);
}

void bgpu_metal_send_u_u_mMTLSize_mMTLSize(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, BgpuMTLSize * a4, BgpuMTLSize * a5) {
    if (fp == 0 || a4 == NULL || a5 == NULL) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, BgpuMTLSize, BgpuMTLSize);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, *a4, *a5);
}

uint64_t bgpu_metal_send_u_u_mNSError_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4);
}

void bgpu_metal_send_u_u_u_mMTLOrigin_mMTLSize_u_u_u_mMTLOrigin(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, BgpuMTLOrigin * a5, BgpuMTLSize * a6, uint64_t a7, uint64_t a8, uint64_t a9, BgpuMTLOrigin * a10) {
    if (fp == 0 || a5 == NULL || a6 == NULL || a10 == NULL) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, BgpuMTLOrigin, BgpuMTLSize, uint64_t, uint64_t, uint64_t, BgpuMTLOrigin);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, *a5, *a6, a7, a8, a9, *a10);
}

void bgpu_metal_send_u_u_u_mMTLOrigin_mMTLSize_u_u_u_u_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, BgpuMTLOrigin * a5, BgpuMTLSize * a6, uint64_t a7, uint64_t a8, uint64_t a9, uint64_t a10, uint64_t a11) {
    if (fp == 0 || a5 == NULL || a6 == NULL) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, BgpuMTLOrigin, BgpuMTLSize, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, *a5, *a6, a7, a8, a9, a10, a11);
}

uint64_t bgpu_metal_send_u_u_u_mNSError_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, void * a5) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5);
}

void bgpu_metal_send_u_u_u_u_mMTLSize_u_u_u_mMTLOrigin_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, BgpuMTLSize * a6, uint64_t a7, uint64_t a8, uint64_t a9, BgpuMTLOrigin * a10, uint64_t a11) {
    if (fp == 0 || a6 == NULL || a10 == NULL) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, uint64_t, BgpuMTLSize, uint64_t, uint64_t, uint64_t, BgpuMTLOrigin, uint64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5, *a6, a7, a8, a9, *a10, a11);
}

void bgpu_metal_send_uu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3);
}

bool bgpu_metal_send_uu_to_b(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef bool (*fn_t)(void *, void *, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3);
}

uint64_t bgpu_metal_send_uu_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3);
}

void bgpu_metal_send_uub(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, bool a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, bool);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4);
}

void bgpu_metal_send_uuu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4);
}

uint64_t bgpu_metal_send_uuu_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4);
}

void bgpu_metal_send_uuuc(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint8_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, uint8_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5);
}

void bgpu_metal_send_uuuu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5);
}

void bgpu_metal_send_uuuuu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5, a6);
}

void bgpu_metal_send_uuuuuu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5, a6, a7);
}

uint64_t bgpu_metal_send_uuuuuu_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_metal_send_uuuuuuiu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, int64_t a8, uint64_t a9) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, int64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

uint64_t bgpu_metal_send_uuuuuuw_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, uint32_t a8) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *, void *, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3, a4, a5, a6, a7, a8);
}

void bgpu_metal_send_w(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint32_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2);
}

void bgpu_metal_send_ww(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void *, void *, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2, a3);
}
