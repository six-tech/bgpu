// Zero-unsafe OpenGL / GLES / EGL / WGL dynamic dispatch shim for bgpu-gl.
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
#else
#include <dlfcn.h>
#endif

uint64_t bgpu_gl_at(const void *p) {
    return (uint64_t)(uintptr_t)p;
}

uint64_t bgpu_gl_load_library_a(const uint8_t *name, uint64_t file, uint32_t flags) {
#ifdef _WIN32
    if (name == NULL) return 0;
    return (uint64_t)(uintptr_t)LoadLibraryExA((LPCSTR)name, (HANDLE)(uintptr_t)file, (DWORD)flags);
#else
    (void)name; (void)file; (void)flags;
    return 0;
#endif
}

uint64_t bgpu_gl_get_module_handle_a(uint64_t name) {
#ifdef _WIN32
    return (uint64_t)(uintptr_t)GetModuleHandleA((LPCSTR)(uintptr_t)name);
#else
    (void)name;
    return 0;
#endif
}

uint64_t bgpu_gl_get_proc_address(uint64_t library, uint64_t name) {
#ifdef _WIN32
    if (library == 0 || name == 0) return 0;
    return (uint64_t)(uintptr_t)GetProcAddress((HMODULE)(uintptr_t)library, (LPCSTR)(uintptr_t)name);
#else
    (void)library; (void)name;
    return 0;
#endif
}

int32_t bgpu_gl_free_library(uint64_t library) {
#ifdef _WIN32
    if (library == 0) return 0;
    return (int32_t)FreeLibrary((HMODULE)(uintptr_t)library);
#else
    (void)library;
    return 0;
#endif
}

uint64_t bgpu_gl_dlopen(const uint8_t *name, int32_t flags) {
#if !defined(_WIN32)
    if (name == NULL) return 0;
    return (uint64_t)(uintptr_t)dlopen((const char *)name, flags);
#else
    (void)name; (void)flags;
    return 0;
#endif
}

uint64_t bgpu_gl_dlsym(uint64_t library, uint64_t name) {
#if !defined(_WIN32)
    if (name == 0) return 0;
    return (uint64_t)(uintptr_t)dlsym((void *)(uintptr_t)library, (const char *)(uintptr_t)name);
#else
    (void)library; (void)name;
    return 0;
#endif
}

int32_t bgpu_gl_dlclose(uint64_t library) {
#if !defined(_WIN32)
    if (library == 0) return 0;
    return (int32_t)dlclose((void *)(uintptr_t)library);
#else
    (void)library;
    return 0;
#endif
}

uint64_t bgpu_gl_strlen(uint64_t s) {
    if (s == 0) return 0;
    return (uint64_t)strlen((const char *)(uintptr_t)s);
}

uint64_t bgpu_gl_copy_from_addr(void *dst, uint64_t src_addr, uint64_t bytes) {
    if (dst == NULL || src_addr == 0 || bytes == 0) return (uint64_t)(uintptr_t)dst;
    memcpy(dst, (const void *)(uintptr_t)src_addr, (size_t)bytes);
    return (uint64_t)(uintptr_t)dst;
}

int32_t bgpu_gl_c_i32(uint64_t fp) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void);
    return ((fn_t)(uintptr_t)fp)();
}

int32_t bgpu_gl_c_i32__i32(uint64_t fp, int32_t a0) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(int32_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

int32_t bgpu_gl_c_i32__p_u64_u32_u32(uint64_t fp, void * a0, uint64_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *, uint64_t, uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_gl_c_i32__u32_u32_u64(uint64_t fp, uint32_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint32_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_gl_c_i32__u32_u64(uint64_t fp, uint32_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_gl_c_i32__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

int32_t bgpu_gl_c_i32__u64_i32_i32(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_gl_c_i32__u64_i32_i32_i32_p(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, int32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_gl_c_i32__u64_i32_i32_u32_p_p(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, uint32_t a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_gl_c_i32__u64_i32_i32_u32_u64(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, uint32_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_gl_c_i32__u64_i32_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_gl_c_i32__u64_i32_u32_p(uint64_t fp, uint64_t a0, int32_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_gl_c_i32__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_gl_c_i32__u64_p_p_u32_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2, uint32_t a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_gl_c_i32__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_gl_c_i32__u64_u32_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_gl_c_i32__u64_u32_u32_u32_f32_f32_i32_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, float a4, float a5, int32_t a6, uint64_t a7) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, float, float, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

int32_t bgpu_gl_c_i32__u64_u32_u64_i64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, int64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint64_t, int64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_gl_c_i32__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_gl_c_i32__u64_u64_i32_u64(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_gl_c_i32__u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_gl_c_i32__u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int64_t bgpu_gl_c_i64__p(uint64_t fp, void * a0) {
    if (fp == 0) abort();
    typedef int64_t (*fn_t)(void *);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint16_t bgpu_gl_c_u16__p(uint64_t fp, void * a0) {
    if (fp == 0) abort();
    typedef uint16_t (*fn_t)(void *);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint32_t bgpu_gl_c_u32(uint64_t fp) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(void);
    return ((fn_t)(uintptr_t)fp)();
}

uint32_t bgpu_gl_c_u32__i32(uint64_t fp, int32_t a0) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(int32_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint32_t bgpu_gl_c_u32__u32(uint64_t fp, uint32_t a0) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint32_t bgpu_gl_c_u32__u32_i32_p(uint64_t fp, uint32_t a0, int32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint32_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint32_t bgpu_gl_c_u32__u32_i32_p_p_p_p_p_p(uint64_t fp, uint32_t a0, int32_t a1, void * a2, void * a3, void * a4, void * a5, void * a6, void * a7) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint32_t, int32_t, void *, void *, void *, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

uint32_t bgpu_gl_c_u32__u32_u32(uint64_t fp, uint32_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_gl_c_u32__u32_u32_u64(uint64_t fp, uint32_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint32_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint32_t bgpu_gl_c_u32__u32_u64(uint64_t fp, uint32_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_gl_c_u32__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint32_t bgpu_gl_c_u32__u64_i32(uint64_t fp, uint64_t a0, int32_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_gl_c_u32__u64_p_i32_p(uint64_t fp, uint64_t a0, void * a1, int32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, void *, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint32_t bgpu_gl_c_u32__u64_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint32_t bgpu_gl_c_u32__u64_p_p_i32_p(uint64_t fp, uint64_t a0, void * a1, void * a2, int32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, void *, void *, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

uint32_t bgpu_gl_c_u32__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_gl_c_u32__u64_u32_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint32_t bgpu_gl_c_u32__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_gl_c_u32__u64_u64_i32(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint64_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint32_t bgpu_gl_c_u32__u64_u64_i32_i32(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint64_t, int32_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint32_t bgpu_gl_c_u32__u64_u64_i32_p(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint64_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint32_t bgpu_gl_c_u32__u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint32_t bgpu_gl_c_u32__u64_u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint64_t bgpu_gl_c_u64(uint64_t fp) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(void);
    return ((fn_t)(uintptr_t)fp)();
}

uint64_t bgpu_gl_c_u64__i32(uint64_t fp, int32_t a0) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(int32_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint64_t bgpu_gl_c_u64__u32(uint64_t fp, uint32_t a0) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint64_t bgpu_gl_c_u64__u32_i64_i64_u32(uint64_t fp, uint32_t a0, int64_t a1, int64_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint32_t, int64_t, int64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint64_t bgpu_gl_c_u64__u32_u32(uint64_t fp, uint32_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_gl_c_u64__u32_u64_p(uint64_t fp, uint32_t a0, uint64_t a1, void * a2) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint64_t bgpu_gl_c_u64__u32_u64_u64_u32_i32_i32_i32_i32_u64_u64_u64_u64(uint64_t fp, uint32_t a0, uint64_t a1, uint64_t a2, uint32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, uint64_t a8, uint64_t a9, uint64_t a10, uint64_t a11) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint32_t, uint64_t, uint64_t, uint32_t, int32_t, int32_t, int32_t, int32_t, uint64_t, uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}

uint64_t bgpu_gl_c_u64__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint64_t bgpu_gl_c_u64__u64_i32(uint64_t fp, uint64_t a0, int32_t a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_gl_c_u64__u64_i32_i32_i32_p(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, int32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, int32_t, int32_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

uint64_t bgpu_gl_c_u64__u64_i32_i32_u64(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, int32_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint64_t bgpu_gl_c_u64__u64_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint64_t bgpu_gl_c_u64__u64_u32_u64_u64_p(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint32_t, uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

uint64_t bgpu_gl_c_u64__u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint64_t bgpu_gl_c_u64__u64_u64_u32_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t, uint32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

uint64_t bgpu_gl_c_u64__u64_u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint64_t bgpu_gl_c_u64__u64_u64_u64_u64_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint32_t a4, void * a5) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

uint8_t bgpu_gl_c_u8__u32(uint64_t fp, uint32_t a0) {
    if (fp == 0) abort();
    typedef uint8_t (*fn_t)(uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint8_t bgpu_gl_c_u8__u32_u32(uint64_t fp, uint32_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef uint8_t (*fn_t)(uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint8_t bgpu_gl_c_u8__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef uint8_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_gl_c_v(uint64_t fp) {
    if (fp == 0) abort();
    typedef void (*fn_t)(void);
    ((fn_t)(uintptr_t)fp)();
}

void bgpu_gl_c_v__f32(uint64_t fp, float a0) {
    if (fp == 0) abort();
    typedef void (*fn_t)(float);
    ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_gl_c_v__f32_f32(uint64_t fp, float a0, float a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__f32_f32_f32(uint64_t fp, float a0, float a1, float a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(float, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__f32_f32_f32_f32(uint64_t fp, float a0, float a1, float a2, float a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(float, float, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__f32_f32_f32_f32_f32_f32_f32_f32(uint64_t fp, float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(float, float, float, float, float, float, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_gl_c_v__f32_u8(uint64_t fp, float a0, uint8_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(float, uint8_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__f64(uint64_t fp, double a0) {
    if (fp == 0) abort();
    typedef void (*fn_t)(double);
    ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_gl_c_v__f64_f64(uint64_t fp, double a0, double a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(double, double);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__i32(uint64_t fp, int32_t a0) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t);
    ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_gl_c_v__i32_f32(uint64_t fp, int32_t a0, float a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, float);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__i32_f32_f32(uint64_t fp, int32_t a0, float a1, float a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__i32_f32_f32_f32(uint64_t fp, int32_t a0, float a1, float a2, float a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, float, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__i32_f32_f32_f32_f32(uint64_t fp, int32_t a0, float a1, float a2, float a3, float a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, float, float, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__i32_f64(uint64_t fp, int32_t a0, double a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, double);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__i32_f64_f64(uint64_t fp, int32_t a0, double a1, double a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, double, double);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__i32_f64_f64_f64(uint64_t fp, int32_t a0, double a1, double a2, double a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, double, double, double);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__i32_f64_f64_f64_f64(uint64_t fp, int32_t a0, double a1, double a2, double a3, double a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, double, double, double, double);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__i32_i32(uint64_t fp, int32_t a0, int32_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__i32_i32_i32(uint64_t fp, int32_t a0, int32_t a1, int32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__i32_i32_i32_i32(uint64_t fp, int32_t a0, int32_t a1, int32_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__i32_i32_i32_i32_i32(uint64_t fp, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__i32_i32_i32_i32_i32_i32_i32_i32_u32_u32(uint64_t fp, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, uint32_t a8, uint32_t a9) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

void bgpu_gl_c_v__i32_i32_i32_i32_u32_u32_i32_u64(uint64_t fp, int32_t a0, int32_t a1, int32_t a2, int32_t a3, uint32_t a4, uint32_t a5, int32_t a6, uint64_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_gl_c_v__i32_i32_i32_i32_u32_u32_u64(uint64_t fp, int32_t a0, int32_t a1, int32_t a2, int32_t a3, uint32_t a4, uint32_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__i32_i32_p(uint64_t fp, int32_t a0, int32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__i32_i32_u8_p(uint64_t fp, int32_t a0, int32_t a1, uint8_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, int32_t, uint8_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__i32_p(uint64_t fp, int32_t a0, void * a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__i32_p_u32_u64_i32(uint64_t fp, int32_t a0, void * a1, uint32_t a2, uint64_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, void *, uint32_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__i32_u32(uint64_t fp, int32_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__i32_u32_u32(uint64_t fp, int32_t a0, uint32_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__i32_u32_u32_u32(uint64_t fp, int32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__i32_u32_u32_u32_u32(uint64_t fp, int32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__i64(uint64_t fp, int64_t a0) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int64_t);
    ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_gl_c_v__u32(uint64_t fp, uint32_t a0) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t);
    ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_gl_c_v__u32_f32(uint64_t fp, uint32_t a0, float a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, float);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__u32_f32_f32(uint64_t fp, uint32_t a0, float a1, float a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_f32_f32_f32(uint64_t fp, uint32_t a0, float a1, float a2, float a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, float, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_f32_f32_f32_f32(uint64_t fp, uint32_t a0, float a1, float a2, float a3, float a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, float, float, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_f64(uint64_t fp, uint32_t a0, double a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, double);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__u32_f64_f64(uint64_t fp, uint32_t a0, double a1, double a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, double, double);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_f64_f64_f64(uint64_t fp, uint32_t a0, double a1, double a2, double a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, double, double, double);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_f64_f64_f64_f64(uint64_t fp, uint32_t a0, double a1, double a2, double a3, double a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, double, double, double, double);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i16(uint64_t fp, uint32_t a0, int16_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int16_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__u32_i16_i16(uint64_t fp, uint32_t a0, int16_t a1, int16_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int16_t, int16_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_i16_i16_i16(uint64_t fp, uint32_t a0, int16_t a1, int16_t a2, int16_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int16_t, int16_t, int16_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i16_i16_i16_i16(uint64_t fp, uint32_t a0, int16_t a1, int16_t a2, int16_t a3, int16_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int16_t, int16_t, int16_t, int16_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32(uint64_t fp, uint32_t a0, int32_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__u32_i32_f32(uint64_t fp, uint32_t a0, int32_t a1, float a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_i32_f32_f32(uint64_t fp, uint32_t a0, int32_t a1, float a2, float a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_f32_f32_f32(uint64_t fp, uint32_t a0, int32_t a1, float a2, float a3, float a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, float, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_f32_f32_f32_f32(uint64_t fp, uint32_t a0, int32_t a1, float a2, float a3, float a4, float a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, float, float, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_i32_f32_i32(uint64_t fp, uint32_t a0, int32_t a1, float a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, float, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_f64(uint64_t fp, uint32_t a0, int32_t a1, double a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, double);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_i32_f64_f64(uint64_t fp, uint32_t a0, int32_t a1, double a2, double a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, double, double);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_f64_f64_f64(uint64_t fp, uint32_t a0, int32_t a1, double a2, double a3, double a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, double, double, double);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_f64_f64_f64_f64(uint64_t fp, uint32_t a0, int32_t a1, double a2, double a3, double a4, double a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, double, double, double, double);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_i32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_i32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_i32_i32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_i32_i32_i32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, uint64_t a9) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_i32_i32_i32_u32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, uint32_t a8, int32_t a9, uint64_t a10) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_i32_i32_i32_u32_u32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, uint32_t a8, uint32_t a9, int32_t a10, uint64_t a11) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_i32_i32_i32_u32_u32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, uint32_t a8, uint32_t a9, uint64_t a10) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_i32_i32_u32_u32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, uint32_t a7, uint32_t a8, uint64_t a9) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_i32_u32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, uint32_t a6, int32_t a7, uint64_t a8) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_i32_u32_u32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, uint32_t a6, uint32_t a7, uint64_t a8) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

void bgpu_gl_c_v__u32_i32_i32_i32_i32_u32_u32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, uint32_t a5, uint32_t a6, uint64_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_gl_c_v__u32_i32_i32_i32_u32(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_i32_i32_u32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, uint32_t a4, int32_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, uint32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_i32_i32_i32_u32_u32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, int32_t a3, uint32_t a4, uint32_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_i32_i32_p(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_i32_u8_p(uint64_t fp, uint32_t a0, int32_t a1, int32_t a2, uint8_t a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, int32_t, uint8_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_p(uint64_t fp, uint32_t a0, int32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_i32_p_i32_i32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, void * a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, void *, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_i32_p_p(uint64_t fp, uint32_t a0, int32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_p_p_p(uint64_t fp, uint32_t a0, int32_t a1, void * a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, void *, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_p_p_u64(uint64_t fp, uint32_t a0, int32_t a1, void * a2, void * a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, void *, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_p_u32(uint64_t fp, uint32_t a0, int32_t a1, void * a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, void *, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_p_u32_p(uint64_t fp, uint32_t a0, int32_t a1, void * a2, uint32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, void *, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_u32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_i32_u32_i32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_u32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_u32_i32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, int32_t a4, int32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_i32_u32_i32_i32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_i32_u32_i32_i32_i32_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_gl_c_v__u32_i32_u32_i32_i32_i32_i32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, uint64_t a8) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

void bgpu_gl_c_v__u32_i32_u32_i32_i32_i32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, uint64_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t, int32_t, int32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_gl_c_v__u32_i32_u32_i32_i32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, int32_t a4, int32_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t, int32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_i32_u32_i32_i32_i32_u8(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, int32_t a4, int32_t a5, uint8_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t, int32_t, int32_t, uint8_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_i32_u32_i32_i32_u8(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, int32_t a4, uint8_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t, int32_t, uint8_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_i32_u32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_u32_p(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_u32_u32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_u32_u32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint32_t a3, int32_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_i32_u32_u32_u32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_u32_u32_u32_u32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_i32_u32_u32_u64(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint32_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_u32_u64(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i32_u32_u64_i32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint64_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_u32_u64_i32_i32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint64_t a3, int32_t a4, int32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint64_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_i32_u32_u64_i32_i32_u32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint64_t a3, int32_t a4, int32_t a5, uint32_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint64_t, int32_t, int32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_i32_u32_u64_i32_u32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint64_t a3, int32_t a4, uint32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint64_t, int32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_i32_u32_u8_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint8_t a3, int32_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint8_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_i32_u32_u8_u32(uint64_t fp, uint32_t a0, int32_t a1, uint32_t a2, uint8_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint32_t, uint8_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_i32_u64(uint64_t fp, uint32_t a0, int32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_i64_i64(uint64_t fp, uint32_t a0, int64_t a1, int64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int64_t, int64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_i64_i64_u64(uint64_t fp, uint32_t a0, int64_t a1, int64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int64_t, int64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_i64_u64_u32(uint64_t fp, uint32_t a0, int64_t a1, uint64_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, int64_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_p(uint64_t fp, uint32_t a0, void * a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__u32_p_p_i32(uint64_t fp, uint32_t a0, void * a1, void * a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, void *, void *, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_p_u32_p_i32(uint64_t fp, uint32_t a0, void * a1, uint32_t a2, void * a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, void *, uint32_t, void *, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_p_u32_p_i32_p(uint64_t fp, uint32_t a0, void * a1, uint32_t a2, void * a3, int32_t a4, void * a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, void *, uint32_t, void *, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_u32(uint64_t fp, uint32_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__u32_u32_f32(uint64_t fp, uint32_t a0, uint32_t a1, float a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_u32_i32(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_u32_i32_f32_i32(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, float a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, float, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_i32_i32(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_i32_i32_i32_i32_i32_i32_i32_i32_u32_u32(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, uint32_t a10, uint32_t a11) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}

void bgpu_gl_c_v__u32_u32_i32_i32_i32_i32_u32_u32_i32_i32_i32_i32_i32_i32_i32(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, uint32_t a6, uint32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11, int32_t a12, int32_t a13, int32_t a14) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14);
}

void bgpu_gl_c_v__u32_u32_i32_p(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_i32_p_p(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_i32_p_p_p(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, void * a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, void *, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_u32_i32_p_p_p_p(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, void * a3, void * a4, void * a5, void * a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, void *, void *, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_u32_i32_u32(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_i32_u32_u32(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, uint32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_i32_u32_u8_u32(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, uint32_t a3, uint8_t a4, uint32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, uint32_t, uint8_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_u32_i32_u8_i32_u32_u32(uint64_t fp, uint32_t a0, uint32_t a1, int32_t a2, uint8_t a3, int32_t a4, uint32_t a5, uint32_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int32_t, uint8_t, int32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_u32_i64_i32(uint64_t fp, uint32_t a0, uint32_t a1, int64_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_i64_i64_i64(uint64_t fp, uint32_t a0, uint32_t a1, int64_t a2, int64_t a3, int64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int64_t, int64_t, int64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_i64_i64_u32_u32_u64(uint64_t fp, uint32_t a0, uint32_t a1, int64_t a2, int64_t a3, uint32_t a4, uint32_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, int64_t, int64_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_u32_p(uint64_t fp, uint32_t a0, uint32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_u32_p_p(uint64_t fp, uint32_t a0, uint32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_u32(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_u32_u32_i32(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_u32_i32_i32(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int32_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_u32_i32_p(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_u32_i32_p_i32_p_p(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int32_t a3, void * a4, int32_t a5, void * a6, void * a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int32_t, void *, int32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_gl_c_v__u32_u32_u32_i32_p_p(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int32_t a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_u32_u32_i32_p_u8(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int32_t a3, void * a4, uint8_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int32_t, void *, uint8_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_u32_u32_i32_u32_u64(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int32_t a3, uint32_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_u32_u32_i32_u32_u64_i32(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int32_t a3, uint32_t a4, uint64_t a5, int32_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int32_t, uint32_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_gl_c_v__u32_u32_u32_i64(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_u32_i64_i32(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int64_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_u32_i64_i64(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, int64_t a3, int64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, int64_t, int64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_u32_p(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_u32_u32(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_u32_u32_i32(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, uint32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_u32_u32_i32_i32(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, int32_t a4, int32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, uint32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_u32_u32_u32_i32_p(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, int32_t a4, void * a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, uint32_t, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_u32_u32_u32_p(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_u32_u32_u32(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_u32_u32_u32_u32_u32_u32(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_gl_c_v__u32_u32_u32_u32_u64(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_u32_u64(uint64_t fp, uint32_t a0, uint32_t a1, uint32_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_u64(uint64_t fp, uint32_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u32_u32_u64_i32(uint64_t fp, uint32_t a0, uint32_t a1, uint64_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_u64_i32_i32(uint64_t fp, uint32_t a0, uint32_t a1, uint64_t a2, int32_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint64_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u32_u64_i64_i32_i32(uint64_t fp, uint32_t a0, uint32_t a1, uint64_t a2, int64_t a3, int32_t a4, int32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint64_t, int64_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_gl_c_v__u32_u32_u8_p(uint64_t fp, uint32_t a0, uint32_t a1, uint8_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint8_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u32_u8_u32(uint64_t fp, uint32_t a0, uint32_t a1, uint8_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint8_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u64(uint64_t fp, uint32_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__u32_u64_i32_i32(uint64_t fp, uint32_t a0, uint64_t a1, int32_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint64_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u32_u64_i64_i32_i32(uint64_t fp, uint32_t a0, uint64_t a1, int64_t a2, int32_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint64_t, int64_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u64_u32_p_p(uint64_t fp, uint32_t a0, uint64_t a1, uint32_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint64_t, uint32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u32_u8_u8_u8_u8(uint64_t fp, uint32_t a0, uint8_t a1, uint8_t a2, uint8_t a3, uint8_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint8_t, uint8_t, uint8_t, uint8_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t);
    ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_gl_c_v__u64_i32_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u64_i32_p_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_gl_c_v__u64_u32_i32_p_p(uint64_t fp, uint64_t a0, uint32_t a1, int32_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, int32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_gl_c_v__u64_u32_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_gl_c_v__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_gl_c_v__u8(uint64_t fp, uint8_t a0) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint8_t);
    ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_gl_c_v__u8_u8_u8_u8(uint64_t fp, uint8_t a0, uint8_t a1, uint8_t a2, uint8_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint8_t, uint8_t, uint8_t, uint8_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}
