// Zero-unsafe COM vtable & Direct3D 12 dynamic dispatch shim for bgpu-d3d12.
// Compiled with `-std=c23 -Wall -Wextra`.
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

uint64_t bgpu_d3d12_at(const void *p) {
    return (uint64_t)(uintptr_t)p;
}

uint64_t bgpu_d3d12_slot(uint64_t object, uint64_t index) {
    if (object == 0) abort();
    uint64_t vtable_addr = 0;
    memcpy(&vtable_addr, (const void *)(uintptr_t)object, sizeof(vtable_addr));
    if (vtable_addr == 0) abort();
    uint64_t fn = 0;
    memcpy(&fn, (const void *)(uintptr_t)(vtable_addr + index * sizeof(uint64_t)), sizeof(fn));
    return fn;
}

uint64_t bgpu_d3d12_load_library_w(uint64_t name, uint64_t file, uint32_t flags) {
#ifdef _WIN32
    if (name == 0) return 0;
    return (uint64_t)(uintptr_t)LoadLibraryExW((LPCWSTR)(uintptr_t)name, (HANDLE)(uintptr_t)file, (DWORD)flags);
#else
    (void)name; (void)file; (void)flags;
    return 0;
#endif
}

uint64_t bgpu_d3d12_get_proc_address(uint64_t library, uint64_t name) {
#ifdef _WIN32
    if (library == 0 || name == 0) return 0;
    return (uint64_t)(uintptr_t)GetProcAddress((HMODULE)(uintptr_t)library, (LPCSTR)(uintptr_t)name);
#else
    (void)library; (void)name;
    return 0;
#endif
}

int32_t bgpu_d3d12_free_library(uint64_t library) {
#ifdef _WIN32
    if (library == 0) return 0;
    return (int32_t)FreeLibrary((HMODULE)(uintptr_t)library);
#else
    (void)library;
    return 0;
#endif
}

uint64_t bgpu_d3d12_copy_to_addr(uint64_t dst_addr, const void *src, uint64_t bytes) {
    if (dst_addr == 0 || src == NULL || bytes == 0) return dst_addr;
    memcpy((void *)(uintptr_t)dst_addr, src, (size_t)bytes);
    return dst_addr;
}

uint64_t bgpu_d3d12_copy_from_addr(void *dst, uint64_t src_addr, uint64_t bytes) {
    if (dst == NULL || src_addr == 0 || bytes == 0) return (uint64_t)(uintptr_t)dst;
    memcpy(dst, (const void *)(uintptr_t)src_addr, (size_t)bytes);
    return (uint64_t)(uintptr_t)dst;
}

uint64_t bgpu_d3d12_memmove(uint64_t dst_addr, uint64_t src_addr, uint64_t bytes) {
    if (dst_addr == 0 || src_addr == 0 || bytes == 0) return dst_addr;
    memmove((void *)(uintptr_t)dst_addr, (const void *)(uintptr_t)src_addr, (size_t)bytes);
    return dst_addr;
}

uint64_t bgpu_d3d12_memset(uint64_t dst_addr, int32_t value, uint64_t bytes) {
    if (dst_addr == 0 || bytes == 0) return dst_addr;
    memset((void *)(uintptr_t)dst_addr, (int)value, (size_t)bytes);
    return dst_addr;
}

int32_t bgpu_d3d12_c_i32__p(uint64_t fp, void * a0) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *);
    return ((fn_t)(uintptr_t)fp)(a0);
}

int32_t bgpu_d3d12_c_i32__p_i32_p_p(uint64_t fp, void * a0, int32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *, int32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__p_p(uint64_t fp, void * a0, void * a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_d3d12_c_i32__p_p_p(uint64_t fp, void * a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__p_u64_u32_u32_u32(uint64_t fp, void * a0, uint64_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *, uint64_t, uint32_t, uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u32_p_p(uint64_t fp, uint32_t a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

int32_t bgpu_d3d12_c_i32__u64_f32(uint64_t fp, uint64_t a0, float a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, float);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_d3d12_c_i32__u64_f64_f32(uint64_t fp, uint64_t a0, double a1, float a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, double, float);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_f64_f32_f32_f32_f32(uint64_t fp, uint64_t a0, double a1, float a2, float a3, float a4, float a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, double, float, float, float, float);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_f64_f64(uint64_t fp, uint64_t a0, double a1, double a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, double, double);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_i32(uint64_t fp, uint64_t a0, int32_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_d3d12_c_i32__u64_i32_i32(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_i32_i32_f32(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, float a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t, float);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_i32_i32_i32_u64(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, int32_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_i32_i32_u64(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_i32_i32_u64_p(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_i32_i32_u64_u64(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_i32_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_i32_p_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_i32_p_p_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_i32_u32_p_u64(uint64_t fp, uint64_t a0, int32_t a1, uint32_t a2, void * a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, uint32_t, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_i32_u32_p_u64_u64(uint64_t fp, uint64_t a0, int32_t a1, uint32_t a2, void * a3, uint64_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, uint32_t, void *, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_i32_u64(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_i32_u64_p(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_i32_u64_u32(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_i64(uint64_t fp, uint64_t a0, int64_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_d3d12_c_i32__u64_i64_u32_u64(uint64_t fp, uint64_t a0, int64_t a1, uint32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int64_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_d3d12_c_i32__u64_p_i32(uint64_t fp, uint64_t a0, void * a1, int32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_p_i32_i32(uint64_t fp, uint64_t a0, void * a1, int32_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, int32_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_p_i32_i32_i32_u64(uint64_t fp, uint64_t a0, void * a1, int32_t a2, int32_t a3, int32_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, int32_t, int32_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_p_i32_p_i32_u64_p_p(uint64_t fp, uint64_t a0, void * a1, int32_t a2, void * a3, int32_t a4, uint64_t a5, void * a6, void * a7) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, int32_t, void *, int32_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

int32_t bgpu_d3d12_c_i32__u64_p_i32_p_i32_u64_u64_p_p(uint64_t fp, uint64_t a0, void * a1, int32_t a2, void * a3, int32_t a4, uint64_t a5, uint64_t a6, void * a7, void * a8) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, int32_t, void *, int32_t, uint64_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

int32_t bgpu_d3d12_c_i32__u64_p_i32_p_i32_u64_u64_u32_p_p_p(uint64_t fp, uint64_t a0, void * a1, int32_t a2, void * a3, int32_t a4, uint64_t a5, uint64_t a6, uint32_t a7, void * a8, void * a9, void * a10) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, int32_t, void *, int32_t, uint64_t, uint64_t, uint32_t, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

int32_t bgpu_d3d12_c_i32__u64_p_i32_u64_p_p(uint64_t fp, uint64_t a0, void * a1, int32_t a2, uint64_t a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, int32_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_p_i32_u64_p_u64(uint64_t fp, uint64_t a0, void * a1, int32_t a2, uint64_t a3, void * a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, int32_t, uint64_t, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_p_i32_u64_u64_p_p(uint64_t fp, uint64_t a0, void * a1, int32_t a2, uint64_t a3, uint64_t a4, void * a5, void * a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, int32_t, uint64_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_d3d12_c_i32__u64_p_i32_u64_u64_u32_p_p_p(uint64_t fp, uint64_t a0, void * a1, int32_t a2, uint64_t a3, uint64_t a4, uint32_t a5, void * a6, void * a7, void * a8) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, int32_t, uint64_t, uint64_t, uint32_t, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

int32_t bgpu_d3d12_c_i32__u64_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_p_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_p_p_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_p_p_u32(uint64_t fp, uint64_t a0, void * a1, void * a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_p_p_u32_i32_u64(uint64_t fp, uint64_t a0, void * a1, void * a2, uint32_t a3, int32_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, uint32_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_p_p_u32_u64_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2, uint32_t a3, uint64_t a4, void * a5, void * a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, uint32_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_d3d12_c_i32__u64_p_p_u64(uint64_t fp, uint64_t a0, void * a1, void * a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_p_u32(uint64_t fp, uint64_t a0, void * a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_p_u32_p(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_p_u32_p_p(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_p_u32_u32_u64_p(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, uint32_t a3, uint64_t a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint32_t, uint32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_p_u32_u64(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_p_u32_u64_u64_p_p(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, uint64_t a3, uint64_t a4, void * a5, void * a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint32_t, uint64_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_d3d12_c_i32__u64_p_u32_u64_u64_u32_u64(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, uint64_t a3, uint64_t a4, uint32_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint32_t, uint64_t, uint64_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_d3d12_c_i32__u64_p_u64(uint64_t fp, uint64_t a0, void * a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_p_u64_p(uint64_t fp, uint64_t a0, void * a1, uint64_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_p_u64_p_p(uint64_t fp, uint64_t a0, void * a1, uint64_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_p_u64_u64_p(uint64_t fp, uint64_t a0, void * a1, uint64_t a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_d3d12_c_i32__u64_u32_i32_i32_p_p(uint64_t fp, uint64_t a0, uint32_t a1, int32_t a2, int32_t a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, int32_t, int32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_u32_i32_p(uint64_t fp, uint64_t a0, uint32_t a1, int32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u32_i32_p_p(uint64_t fp, uint64_t a0, uint32_t a1, int32_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, int32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u32_i32_u64(uint64_t fp, uint64_t a0, uint32_t a1, int32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u32_i32_u64_u64_p_p(uint64_t fp, uint64_t a0, uint32_t a1, int32_t a2, uint64_t a3, uint64_t a4, void * a5, void * a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, int32_t, uint64_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_d3d12_c_i32__u64_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_u32_p_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u32_p_u64_p_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint64_t a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_u32_p_u64_u64(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_u32_u32_i32_i32_p(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, int32_t a3, int32_t a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint32_t, int32_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_u32_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u32_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u32_u32_u32_i32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, int32_t a4, uint32_t a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, int32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_u32_u32_u32_i32_u32_p_p(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, int32_t a4, uint32_t a5, void * a6, void * a7) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, int32_t, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

int32_t bgpu_d3d12_c_i32__u64_u32_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_u32_u64_p(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u32_u64_p_p(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u32_u64_u64_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, uint64_t a3, uint32_t a4, uint32_t a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_d3d12_c_i32__u64_u64_i32(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_u64_i32_i32_i32_i32_u32(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, uint32_t a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t, int32_t, int32_t, int32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_d3d12_c_i32__u64_u64_i32_p(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u64_i32_p_p(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u64_i32_u64(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u64_i32_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_u64_p_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u64_p_p_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u64_p_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u32_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u32_u32_p_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u32_u32_u32_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u32_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_i32_i32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, int32_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, int32_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_p_i32_u64_p_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3, int32_t a4, uint64_t a5, void * a6, void * a7) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, void *, int32_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_p_i32_u64_u32_p_p_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3, int32_t a4, uint64_t a5, uint32_t a6, void * a7, void * a8, void * a9) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, void *, int32_t, uint64_t, uint32_t, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_p_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3, uint64_t a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_p_u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3, uint64_t a4, uint64_t a5, void * a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, void *, uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_u32_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3, uint32_t a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_u32_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3, uint64_t a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_u64_p_u32_p_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, void * a4, uint32_t a5, void * a6, uint32_t a7, void * a8) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, void *, uint32_t, void *, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_d3d12_c_i32__u64_u64_u64_u64_u64_u64_u64_u32_u32_p_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint32_t a7, uint32_t a8, void * a9, void * a10) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

uint16_t bgpu_d3d12_c_u16__p(uint64_t fp, void * a0) {
    if (fp == 0) abort();
    typedef uint16_t (*fn_t)(void *);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint32_t bgpu_d3d12_c_u32(uint64_t fp) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(void);
    return ((fn_t)(uintptr_t)fp)();
}

uint32_t bgpu_d3d12_c_u32__u32_p_p(uint64_t fp, uint32_t a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint32_t bgpu_d3d12_c_u32__u32_p_p_p_p_u64(uint64_t fp, uint32_t a0, void * a1, void * a2, void * a3, void * a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint32_t, void *, void *, void *, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

uint32_t bgpu_d3d12_c_u32__u32_u64_u32_u32_u64_u32_u64(uint64_t fp, uint32_t a0, uint64_t a1, uint32_t a2, uint32_t a3, uint64_t a4, uint32_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint32_t, uint64_t, uint32_t, uint32_t, uint64_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

uint32_t bgpu_d3d12_c_u32__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint32_t bgpu_d3d12_c_u32__u64_i32(uint64_t fp, uint64_t a0, int32_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_d3d12_c_u32__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_d3d12_c_u32__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_d3d12_c_u64__p(uint64_t fp, void * a0) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void *);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint64_t bgpu_d3d12_c_u64__u32_u64(uint64_t fp, uint32_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_d3d12_c_u64__u32_u64_u64_u32_i32_i32_i32_i32_u64_u64_u64_u64(uint64_t fp, uint32_t a0, uint64_t a1, uint64_t a2, uint32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, uint64_t a8, uint64_t a9, uint64_t a10, uint64_t a11) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint32_t, uint64_t, uint64_t, uint32_t, int32_t, int32_t, int32_t, int32_t, uint64_t, uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}

uint64_t bgpu_d3d12_c_u64__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint64_t bgpu_d3d12_c_u64__u64_i32_i32_u64(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, int32_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint64_t bgpu_d3d12_c_u64__u64_i32_u32(uint64_t fp, uint64_t a0, int32_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, int32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint64_t bgpu_d3d12_c_u64__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_d3d12_c_u64__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_d3d12_c_u64__u64_u32_u64_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint32_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint64_t bgpu_d3d12_c_u64__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_d3d12_c_u64__u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint64_t bgpu_d3d12_c_u64__u64_u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_d3d12_c_v__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t);
    ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_d3d12_c_v__u64_f32_f32(uint64_t fp, uint64_t a0, float a1, float a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_d3d12_c_v__u64_i32(uint64_t fp, uint64_t a0, int32_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_d3d12_c_v__u64_i32_u64(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_d3d12_c_v__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_d3d12_c_v__u64_p_i32(uint64_t fp, uint64_t a0, void * a1, int32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_d3d12_c_v__u64_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_d3d12_c_v__u64_p_u32_i32(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_d3d12_c_v__u64_p_u32_p(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_d3d12_c_v__u64_p_u32_u32_p(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, uint32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_d3d12_c_v__u64_p_u32_u32_p_u64(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, uint32_t a3, void * a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint32_t, uint32_t, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_d3d12_c_v__u64_p_u32_u32_p_u64_u64_u64(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, uint32_t a3, void * a4, uint64_t a5, uint64_t a6, uint64_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint32_t, uint32_t, void *, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_d3d12_c_v__u64_p_u32_u32_u32_p_u64(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, uint32_t a3, uint32_t a4, void * a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint32_t, uint32_t, uint32_t, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_d3d12_c_v__u64_p_u32_u32_u64_u64_u64_u64_u64(uint64_t fp, uint64_t a0, void * a1, uint32_t a2, uint32_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

void bgpu_d3d12_c_v__u64_p_u64(uint64_t fp, uint64_t a0, void * a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_d3d12_c_v__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_d3d12_c_v__u64_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_d3d12_c_v__u64_u32_p_u64(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_d3d12_c_v__u64_u32_p_u64_i32(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint64_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_d3d12_c_v__u64_u32_p_u64_u32_p_u64_i32(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint64_t a3, uint32_t a4, void * a5, uint64_t a6, int32_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *, uint64_t, uint32_t, void *, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_d3d12_c_v__u64_u32_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_d3d12_c_v__u64_u32_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_d3d12_c_v__u64_u32_u32_u32_i32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, int32_t a4, uint32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, int32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_d3d12_c_v__u64_u32_u32_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_d3d12_c_v__u64_u32_u32_u64_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint64_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_d3d12_c_v__u64_u32_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_d3d12_c_v__u64_u32_u64_i32_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, int32_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_d3d12_c_v__u64_u32_u64_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_d3d12_c_v__u64_u32_u64_u64_i32(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, uint64_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_d3d12_c_v__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_d3d12_c_v__u64_u64_i32_f32_u8_u32_u64(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, float a3, uint8_t a4, uint32_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, int32_t, float, uint8_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_d3d12_c_v__u64_u64_i32_u32(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, int32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_d3d12_c_v__u64_u64_i32_u32_u32_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, uint32_t a3, uint32_t a4, uint64_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, int32_t, uint32_t, uint32_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_d3d12_c_v__u64_u64_p_p_u64_u64_i32(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, void * a3, uint64_t a4, uint64_t a5, int32_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, void *, void *, uint64_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_d3d12_c_v__u64_u64_p_u32_u64(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint32_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, void *, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_d3d12_c_v__u64_u64_p_u64_p_p_i32(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3, void * a4, void * a5, int32_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, void *, uint64_t, void *, void *, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_d3d12_c_v__u64_u64_u32_u32_u32_u64_u32_u64_i32_i32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint64_t a5, uint32_t a6, uint64_t a7, int32_t a8, int32_t a9) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t, uint64_t, uint32_t, uint64_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

void bgpu_d3d12_c_v__u64_u64_u32_u64_u32_i32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint64_t a3, uint32_t a4, int32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_d3d12_c_v__u64_u64_u32_u64_u64_u64_u32_u64_u64_u64_i32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint32_t a6, uint64_t a7, uint64_t a8, uint64_t a9, int32_t a10) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

void bgpu_d3d12_c_v__u64_u64_u32_u64_u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_d3d12_c_v__u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_d3d12_c_v__u64_u64_u64_i32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_d3d12_c_v__u64_u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_d3d12_c_v__u64_u64_u64_u64_p_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, void * a4, uint32_t a5, void * a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, void *, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_d3d12_c_v__u64_u64_u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_d3d12_c_v__u64_u64_u64_u64_u64_u32_p_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint32_t a5, void * a6, void * a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_d3d12_c_v__u64_u64_u64_u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_d3d12_c_v__u64_u64_u64_u64_u64_u64_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint32_t a6, void * a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}
