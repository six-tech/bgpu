// Non-Apple target stub shim for bgpu-metal (Linux, Android, Windows).
// Compiled with `-std=c23 -Wall -Wextra`.
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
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

uint64_t bgpu_metal_dlopen(const char *name, int32_t flags) { (void)name; (void)flags; return 0; }
uint64_t bgpu_metal_dlsym(int64_t library, const char *name) { (void)library; (void)name; return 0; }
uint64_t bgpu_metal_look_up(uint64_t fp, const char *name) { (void)fp; (void)name; return 0; }
uint64_t bgpu_metal_call(uint64_t fp) { (void)fp; return 0; }
uint64_t bgpu_metal_call_with(uint64_t fp, uint64_t x) { (void)fp; (void)x; return 0; }
uint64_t bgpu_metal_call_with_two(uint64_t fp, uint64_t x, uint64_t y) { (void)fp; (void)x; (void)y; return 0; }
void bgpu_metal_drop_one(uint64_t fp, uint64_t x) { (void)fp; (void)x; }
int32_t bgpu_metal_time_base(uint64_t fp, uint32_t *parts) { (void)fp; (void)parts; return -1; }
uint64_t bgpu_metal_make_data(uint64_t fp, const uint8_t *bytes, uint64_t n, uint64_t queue, uint64_t destructor) { (void)fp; (void)bytes; (void)n; (void)queue; (void)destructor; return 0; }
uint64_t bgpu_metal_strlen(uint64_t text) { if (text == 0) return 0; return (uint64_t)strlen((const char *)(uintptr_t)text); }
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

void bgpu_metal_send(uint64_t fp, uint64_t a0, uint64_t a1) { (void)fp; (void)a0; (void)a1; }

void bgpu_metal_send_b(uint64_t fp, uint64_t a0, uint64_t a1, bool a2) { (void)fp; (void)a0; (void)a1; (void)a2; }

void bgpu_metal_send_d(uint64_t fp, uint64_t a0, uint64_t a1, double a2) { (void)fp; (void)a0; (void)a1; (void)a2; }

void bgpu_metal_send_dd(uint64_t fp, uint64_t a0, uint64_t a1, double a2, double a3) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; }

void bgpu_metal_send_dddd(uint64_t fp, uint64_t a0, uint64_t a1, double a2, double a3, double a4, double a5) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }

void bgpu_metal_send_f(uint64_t fp, uint64_t a0, uint64_t a1, float a2) { (void)fp; (void)a0; (void)a1; (void)a2; }

void bgpu_metal_send_fff(uint64_t fp, uint64_t a0, uint64_t a1, float a2, float a3, float a4) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }

void bgpu_metal_send_ffff(uint64_t fp, uint64_t a0, uint64_t a1, float a2, float a3, float a4, float a5) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }

void bgpu_metal_send_i(uint64_t fp, uint64_t a0, uint64_t a1, int64_t a2) { (void)fp; (void)a0; (void)a1; (void)a2; }

bool bgpu_metal_send_i_to_b(uint64_t fp, uint64_t a0, uint64_t a1, int64_t a2) { (void)fp; (void)a0; (void)a1; (void)a2; return (bool)0; }

void bgpu_metal_send_mMTLScissorRect(uint64_t fp, uint64_t a0, uint64_t a1, BgpuMTLScissorRect * a2) { (void)fp; (void)a0; (void)a1; (void)a2; }

void bgpu_metal_send_mMTLSize_mMTLSize(uint64_t fp, uint64_t a0, uint64_t a1, BgpuMTLSize * a2, BgpuMTLSize * a3) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; }

void bgpu_metal_send_mMTLSize_mMTLSize_mMTLSize(uint64_t fp, uint64_t a0, uint64_t a1, BgpuMTLSize * a2, BgpuMTLSize * a3, BgpuMTLSize * a4) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }

void bgpu_metal_send_mMTLViewport(uint64_t fp, uint64_t a0, uint64_t a1, BgpuMTLViewport * a2) { (void)fp; (void)a0; (void)a1; (void)a2; }

void bgpu_metal_send_su32_u_u(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3, uint64_t a4) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }

uint64_t bgpu_metal_send_su32_u_u_to_u(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3, uint64_t a4) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return (uint64_t)0; }

uint64_t bgpu_metal_send_su64_u_to_u(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; return (uint64_t)0; }

uint64_t bgpu_metal_send_su8_u_u_to_u(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3, uint64_t a4) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return (uint64_t)0; }

BgpuCGRect bgpu_metal_send_to_CGRect(uint64_t fp, uint64_t a0, uint64_t a1) { (void)fp; (void)a0; (void)a1; BgpuCGRect z = {0}; return z; }

BgpuNSOperatingSystemVersion bgpu_metal_send_to_NSOperatingSystemVersion(uint64_t fp, uint64_t a0, uint64_t a1) { (void)fp; (void)a0; (void)a1; BgpuNSOperatingSystemVersion z = {0}; return z; }

bool bgpu_metal_send_to_b(uint64_t fp, uint64_t a0, uint64_t a1) { (void)fp; (void)a0; (void)a1; return (bool)0; }

double bgpu_metal_send_to_d(uint64_t fp, uint64_t a0, uint64_t a1) { (void)fp; (void)a0; (void)a1; return (double)0; }

uint64_t bgpu_metal_send_to_u(uint64_t fp, uint64_t a0, uint64_t a1) { (void)fp; (void)a0; (void)a1; return (uint64_t)0; }

void bgpu_metal_send_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) { (void)fp; (void)a0; (void)a1; (void)a2; }

uint64_t bgpu_metal_send_u_mNSError_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; return (uint64_t)0; }

void bgpu_metal_send_u_sMTLVertexAmplificationViewMapping(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; }

BgpuMTLAccelerationStructureSizes bgpu_metal_send_u_to_MTLAccelerationStructureSizes(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) { (void)fp; (void)a0; (void)a1; (void)a2; BgpuMTLAccelerationStructureSizes z = {0}; return z; }

bool bgpu_metal_send_u_to_b(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) { (void)fp; (void)a0; (void)a1; (void)a2; return (bool)0; }

uint64_t bgpu_metal_send_u_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) { (void)fp; (void)a0; (void)a1; (void)a2; return (uint64_t)0; }

void bgpu_metal_send_u_u_mMTLSize(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, BgpuMTLSize * a4) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }

void bgpu_metal_send_u_u_mMTLSize_mMTLSize(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, BgpuMTLSize * a4, BgpuMTLSize * a5) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }

uint64_t bgpu_metal_send_u_u_mNSError_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, void * a4) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return (uint64_t)0; }

void bgpu_metal_send_u_u_u_mMTLOrigin_mMTLSize_u_u_u_mMTLOrigin(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, BgpuMTLOrigin * a5, BgpuMTLSize * a6, uint64_t a7, uint64_t a8, uint64_t a9, BgpuMTLOrigin * a10) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9; (void)a10; }

void bgpu_metal_send_u_u_u_mMTLOrigin_mMTLSize_u_u_u_u_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, BgpuMTLOrigin * a5, BgpuMTLSize * a6, uint64_t a7, uint64_t a8, uint64_t a9, uint64_t a10, uint64_t a11) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9; (void)a10; (void)a11; }

uint64_t bgpu_metal_send_u_u_u_mNSError_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, void * a5) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; return (uint64_t)0; }

void bgpu_metal_send_u_u_u_u_mMTLSize_u_u_u_mMTLOrigin_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, BgpuMTLSize * a6, uint64_t a7, uint64_t a8, uint64_t a9, BgpuMTLOrigin * a10, uint64_t a11) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9; (void)a10; (void)a11; }

void bgpu_metal_send_uu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; }

bool bgpu_metal_send_uu_to_b(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; return (bool)0; }

uint64_t bgpu_metal_send_uu_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; return (uint64_t)0; }

void bgpu_metal_send_uub(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, bool a4) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }

void bgpu_metal_send_uuu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }

uint64_t bgpu_metal_send_uuu_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return (uint64_t)0; }

void bgpu_metal_send_uuuc(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint8_t a5) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }

void bgpu_metal_send_uuuu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }

void bgpu_metal_send_uuuuu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; }

void bgpu_metal_send_uuuuuu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; }

uint64_t bgpu_metal_send_uuuuuu_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; return (uint64_t)0; }

void bgpu_metal_send_uuuuuuiu(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, int64_t a8, uint64_t a9) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9; }

uint64_t bgpu_metal_send_uuuuuuw_to_u(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, uint32_t a8) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; return (uint64_t)0; }

void bgpu_metal_send_w(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2) { (void)fp; (void)a0; (void)a1; (void)a2; }

void bgpu_metal_send_ww(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3) { (void)fp; (void)a0; (void)a1; (void)a2; (void)a3; }
