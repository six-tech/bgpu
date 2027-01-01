// Zero-unsafe Vulkan loader, pNext chain, mapped memory & dispatch shim for bgpu-vk.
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
#include <io.h>
#include <fcntl.h>
#else
#include <dlfcn.h>
#include <fcntl.h>
#include <unistd.h>
#endif

typedef struct {
    int32_t s_type;
    uint32_t _pad;
    uint64_t p_next;
} BgpuVkBaseOut;

_Static_assert(sizeof(BgpuVkBaseOut) == 16, "BgpuVkBaseOut size");
_Static_assert(offsetof(BgpuVkBaseOut, p_next) == 8, "BgpuVkBaseOut p_next offset");

uint64_t bgpu_vk_at(const void *p) {
    return (uint64_t)(uintptr_t)p;
}

uint64_t bgpu_vk_strlen(uint64_t s) {
    if (s == 0) return 0;
    return (uint64_t)strlen((const char *)(uintptr_t)s);
}

uint64_t bgpu_vk_splice_chain(uint64_t chain, uint64_t existing) {
    if (chain == 0) return existing;
    uint64_t cur = chain;
    for (;;) {
        BgpuVkBaseOut link;
        memcpy(&link, (const void *)(uintptr_t)cur, sizeof(link));
        if (link.p_next == 0) {
            link.p_next = existing;
            memcpy((void *)(uintptr_t)cur, &link, sizeof(link));
            break;
        }
        cur = link.p_next;
    }
    return chain;
}

uint64_t bgpu_vk_find_in_chain(uint64_t chain, int32_t s_type) {
    uint64_t cur = chain;
    while (cur != 0) {
        BgpuVkBaseOut link;
        memcpy(&link, (const void *)(uintptr_t)cur, sizeof(link));
        if (link.s_type == s_type) return cur;
        cur = link.p_next;
    }
    return 0;
}

uint64_t bgpu_vk_load_library_a(const uint8_t *name, uint64_t file, uint32_t flags) {
#ifdef _WIN32
    if (name == NULL) return 0;
    return (uint64_t)(uintptr_t)LoadLibraryExA((LPCSTR)name, (HANDLE)(uintptr_t)file, (DWORD)flags);
#else
    (void)name; (void)file; (void)flags;
    return 0;
#endif
}

uint64_t bgpu_vk_get_proc_address(uint64_t library, uint64_t name) {
#ifdef _WIN32
    if (library == 0 || name == 0) return 0;
    return (uint64_t)(uintptr_t)GetProcAddress((HMODULE)(uintptr_t)library, (LPCSTR)(uintptr_t)name);
#else
    (void)library; (void)name;
    return 0;
#endif
}

int32_t bgpu_vk_free_library(uint64_t library) {
#ifdef _WIN32
    if (library == 0) return 0;
    return (int32_t)FreeLibrary((HMODULE)(uintptr_t)library);
#else
    (void)library;
    return 0;
#endif
}

uint64_t bgpu_vk_dlopen(const uint8_t *name, int32_t flags) {
#if !defined(_WIN32)
    if (name == NULL) return 0;
    return (uint64_t)(uintptr_t)dlopen((const char *)name, flags);
#else
    (void)name; (void)flags;
    return 0;
#endif
}

uint64_t bgpu_vk_dlsym(uint64_t library, uint64_t name) {
#if !defined(_WIN32)
    if (name == 0) return 0;
    return (uint64_t)(uintptr_t)dlsym((void *)(uintptr_t)library, (const char *)(uintptr_t)name);
#else
    (void)library; (void)name;
    return 0;
#endif
}

int32_t bgpu_vk_dlclose(uint64_t library) {
#if !defined(_WIN32)
    if (library == 0) return 0;
    return (int32_t)dlclose((void *)(uintptr_t)library);
#else
    (void)library;
    return 0;
#endif
}

int32_t bgpu_vk_write_crt(int32_t fd, const uint8_t *text, uint32_t n) {
#ifdef _WIN32
    return (int32_t)_write(fd, text, (unsigned int)n);
#else
    (void)fd; (void)text; (void)n;
    return -1;
#endif
}

int64_t bgpu_vk_write_posix(int32_t fd, const uint8_t *text, uint64_t n) {
#if !defined(_WIN32)
    return (int64_t)write(fd, text, (size_t)n);
#else
    (void)fd; (void)text; (void)n;
    return -1;
#endif
}

int32_t bgpu_vk_create_crt(const uint16_t *path, int32_t mode) {
#ifdef _WIN32
    if (path == NULL) return -1;
    return (int32_t)_wcreat((const wchar_t *)path, mode);
#else
    (void)path; (void)mode;
    return -1;
#endif
}

int32_t bgpu_vk_set_mode_crt(int32_t fd, int32_t mode) {
#ifdef _WIN32
    return (int32_t)_setmode(fd, mode);
#else
    (void)fd; (void)mode;
    return -1;
#endif
}

int32_t bgpu_vk_close_crt(int32_t fd) {
#ifdef _WIN32
    return (int32_t)_close(fd);
#else
    (void)fd;
    return -1;
#endif
}

int32_t bgpu_vk_create_posix(const uint8_t *path, uint32_t mode) {
#if !defined(_WIN32)
    if (path == NULL) return -1;
    return (int32_t)creat((const char *)path, (mode_t)mode);
#else
    (void)path; (void)mode;
    return -1;
#endif
}

int32_t bgpu_vk_close_posix(int32_t fd) {
#if !defined(_WIN32)
    return (int32_t)close(fd);
#else
    (void)fd;
    return -1;
#endif
}

uint64_t bgpu_vk_copy_to_addr(uint64_t dst_addr, const void *src, uint64_t bytes) {
    if (dst_addr == 0 || src == NULL || bytes == 0) return dst_addr;
    memcpy((void *)(uintptr_t)dst_addr, src, (size_t)bytes);
    return dst_addr;
}

uint64_t bgpu_vk_copy_from_addr(void *dst, uint64_t src_addr, uint64_t bytes) {
    if (dst == NULL || src_addr == 0 || bytes == 0) return (uint64_t)(uintptr_t)dst;
    memcpy(dst, (const void *)(uintptr_t)src_addr, (size_t)bytes);
    return (uint64_t)(uintptr_t)dst;
}

uint64_t bgpu_vk_memmove(uint64_t dst_addr, uint64_t src_addr, uint64_t bytes) {
    if (dst_addr == 0 || src_addr == 0 || bytes == 0) return dst_addr;
    memmove((void *)(uintptr_t)dst_addr, (const void *)(uintptr_t)src_addr, (size_t)bytes);
    return dst_addr;
}

uint64_t bgpu_vk_memset(uint64_t dst_addr, int32_t value, uint64_t bytes) {
    if (dst_addr == 0 || bytes == 0) return dst_addr;
    memset((void *)(uintptr_t)dst_addr, (int)value, (size_t)bytes);
    return dst_addr;
}

uint64_t bgpu_vk_calloc(uint64_t count, uint64_t size) {
    return (uint64_t)(uintptr_t)calloc((size_t)count, (size_t)size);
}

void bgpu_vk_free(uint64_t p) {
    if (p != 0) free((void *)(uintptr_t)p);
}

int32_t bgpu_vk_c_i32__p(uint64_t fp, void * a0) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *);
    return ((fn_t)(uintptr_t)fp)(a0);
}

int32_t bgpu_vk_c_i32__p_p(uint64_t fp, void * a0, void * a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_vk_c_i32__p_u64(uint64_t fp, void * a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_vk_c_i32__p_u64_p(uint64_t fp, void * a0, uint64_t a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_vk_c_i32__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

int32_t bgpu_vk_c_i32__u64_i32_i32_i32_u32_u32_p(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, int32_t a3, uint32_t a4, uint32_t a5, void * a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_vk_c_i32__u64_i32_i32_i32_u32_u32_u32_p(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, int32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, void * a7) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, int32_t, int32_t, uint32_t, uint32_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

int32_t bgpu_vk_c_i32__u64_i32_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_vk_c_i32__u64_i32_u32_p(uint64_t fp, uint64_t a0, int32_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_i32_u32_u32_p_p(uint64_t fp, uint64_t a0, int32_t a1, uint32_t a2, uint32_t a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, uint32_t, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_vk_c_i32__u64_i32_u64(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_vk_c_i32__u64_i32_u64_u64_u64(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_vk_c_i32__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_vk_c_i32__u64_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_vk_c_i32__u64_p_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_p_p_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_vk_c_i32__u64_p_p_p_u64(uint64_t fp, uint64_t a0, void * a1, void * a2, void * a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_vk_c_i32__u64_p_p_u64(uint64_t fp, uint64_t a0, void * a1, void * a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_p_u64(uint64_t fp, uint64_t a0, void * a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_vk_c_i32__u64_p_u64_p(uint64_t fp, uint64_t a0, void * a1, uint64_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_vk_c_i32__u64_u32_i32_p(uint64_t fp, uint64_t a0, uint32_t a1, int32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_vk_c_i32__u64_u32_p_i32_u64_u64_u64(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, int32_t a3, uint64_t a4, uint64_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, int32_t, uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_vk_c_i32__u64_u32_p_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u32_p_p_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_vk_c_i32__u64_u32_p_u32_u64(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint32_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_vk_c_i32__u64_u32_p_u64(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u32_p_u64_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_vk_c_i32__u64_u32_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u32_u64_p(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_vk_c_i32__u64_u64_i32_u64_i32(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, uint64_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t, uint64_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_vk_c_i32__u64_u64_i32_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_vk_c_i32__u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_vk_c_i32__u64_u64_p_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u64_p_u64(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u64_p_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_vk_c_i32__u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_vk_c_i32__u64_u64_u32_i32_p_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, int32_t a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, int32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_vk_c_i32__u64_u64_u32_i32_p_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, int32_t a3, void * a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, int32_t, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_vk_c_i32__u64_u64_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u64_u32_p_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_vk_c_i32__u64_u64_u32_p_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, void * a3, uint64_t a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_vk_c_i32__u64_u64_u32_u32_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3, uint64_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_vk_c_i32__u64_u64_u32_u32_u64_u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint32_t a7) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

int32_t bgpu_vk_c_i32__u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_vk_c_i32__u64_u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u64_u64_u32_p_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3, void * a4, uint64_t a5, void * a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint32_t, void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_vk_c_i32__u64_u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_vk_c_i32__u64_u64_u64_u64_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint32_t a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_vk_c_i32__u64_u64_u64_u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

uint32_t bgpu_vk_c_u32__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_vk_c_u32__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_vk_c_u32__u64_u32_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint32_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint32_t bgpu_vk_c_u32__u64_u32_u64_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint32_t, uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint32_t bgpu_vk_c_u32__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_vk_c_u64__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_vk_c_u64__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_vk_c_u64__u64_u64_u32_i32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t, uint32_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t);
    ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_vk_c_v__u64_f32(uint64_t fp, uint64_t a0, float a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, float);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_vk_c_v__u64_f32_f32(uint64_t fp, uint64_t a0, float a1, float a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_f32_f32_f32(uint64_t fp, uint64_t a0, float a1, float a2, float a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, float, float, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_i32(uint64_t fp, uint64_t a0, int32_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_vk_c_v__u64_i32_i32_u32_u32_i32_p_p(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, uint32_t a3, uint32_t a4, int32_t a5, void * a6, void * a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, int32_t, uint32_t, uint32_t, int32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_vk_c_v__u64_i32_i32_u32_u32_i32_p_u64(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, uint32_t a3, uint32_t a4, int32_t a5, void * a6, uint64_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, int32_t, uint32_t, uint32_t, int32_t, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_vk_c_v__u64_i32_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_i32_p_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_i32_p_p_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, void *, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_i32_u32_p(uint64_t fp, uint64_t a0, int32_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_i32_u64(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_i32_u64_u32(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_i32_u64_u32_u32_p(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2, uint32_t a3, uint32_t a4, void * a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, uint64_t, uint32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_i32_u64_u32_u32_p_p(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2, uint32_t a3, uint32_t a4, void * a5, void * a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, uint64_t, uint32_t, uint32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_vk_c_v__u64_i32_u64_u32_u32_p_u32_p(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2, uint32_t a3, uint32_t a4, void * a5, uint32_t a6, void * a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, uint64_t, uint32_t, uint32_t, void *, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_vk_c_v__u64_i32_u64_u64_p(uint64_t fp, uint64_t a0, int32_t a1, uint64_t a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, uint64_t, uint64_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_vk_c_v__u64_p_i32(uint64_t fp, uint64_t a0, void * a1, int32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_p_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_p_p_p_p_u32_u32_u32(uint64_t fp, uint64_t a0, void * a1, void * a2, void * a3, void * a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, void *, void *, void *, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_vk_c_v__u64_p_p_p_p_u64(uint64_t fp, uint64_t a0, void * a1, void * a2, void * a3, void * a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, void *, void *, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_p_p_u64(uint64_t fp, uint64_t a0, void * a1, void * a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_p_u64(uint64_t fp, uint64_t a0, void * a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_p_u64_u64(uint64_t fp, uint64_t a0, void * a1, uint64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_p_u64_u64_u32_u64_u64_u64_u64(uint64_t fp, uint64_t a0, void * a1, uint64_t a2, uint64_t a3, uint32_t a4, uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, void *, uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

void bgpu_vk_c_v__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_vk_c_v__u64_u32_i32_i32_i32_i32(uint64_t fp, uint64_t a0, uint32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_u32_i32_u64_u64_i32_u64_u64(uint64_t fp, uint64_t a0, uint32_t a1, int32_t a2, uint64_t a3, uint64_t a4, int32_t a5, uint64_t a6, uint64_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, int32_t, uint64_t, uint64_t, int32_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_vk_c_v__u64_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_u32_p_i32_u64_u32(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, int32_t a3, uint64_t a4, uint32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *, int32_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_u32_p_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u32_p_p_p_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, void * a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *, void *, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_u32_p_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u32_p_u32_u32_u32_p_u32_p_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint32_t a3, uint32_t a4, uint32_t a5, void * a6, uint32_t a7, void * a8, uint32_t a9, void * a10) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *, uint32_t, uint32_t, uint32_t, void *, uint32_t, void *, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

void bgpu_vk_c_v__u64_u32_p_u64(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u32_u16(uint64_t fp, uint64_t a0, uint32_t a1, uint16_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint16_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_u32_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u32_u32_p_p(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u32_u32_p_p_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, void * a3, void * a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, void *, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_u32_u32_p_p_u64_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, void * a3, void * a4, uint64_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, void *, void *, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_vk_c_v__u64_u32_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u32_u32_u32_i32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, int32_t a4, uint32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, int32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_u32_u32_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u32_u32_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u32_u32_u32_u32_p_u32_p_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, void * a5, uint32_t a6, void * a7, uint32_t a8, void * a9) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t, void *, uint32_t, void *, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

void bgpu_vk_c_v__u64_u32_u32_u32_u32_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_vk_c_v__u64_u32_u32_u64_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u32_u32_u64_u64_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint64_t a3, uint64_t a4, uint32_t a5, uint32_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint64_t, uint64_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_vk_c_v__u64_u32_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_u32_u64_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u32_u64_u32_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_u32_u64_u32_u32_u32_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint64_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t, uint32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_vk_c_v__u64_u32_u64_u64_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, uint64_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_vk_c_v__u64_u64_f32(uint64_t fp, uint64_t a0, uint64_t a1, float a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, float);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_u64_i32(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_u64_i32_p_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, void * a3, uint32_t a4, void * a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, int32_t, void *, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_u64_i32_u64_i32_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, uint64_t a3, int32_t a4, uint32_t a5, void * a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, int32_t, uint64_t, int32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_vk_c_v__u64_u64_i32_u64_i32_u32_p_i32(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, uint64_t a3, int32_t a4, uint32_t a5, void * a6, int32_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, int32_t, uint64_t, int32_t, uint32_t, void *, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_vk_c_v__u64_u64_i32_u64_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, uint64_t a3, uint32_t a4, void * a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, int32_t, uint64_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_u64_p_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, void *, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u64_p_u64(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, void *, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_u64_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u64_u32_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u64_u32_u32_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u64_u32_u32_u32_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_u64_u32_u32_u64_i32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3, uint64_t a4, int32_t a5, void * a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_vk_c_v__u64_u64_u32_u32_u64_u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint32_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint32_t a7) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7);
}

void bgpu_vk_c_v__u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_vk_c_v__u64_u64_u64_i32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, int32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u64_u64_i32_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, int32_t a3, uint32_t a4, void * a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, int32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_vk_c_v__u64_u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u64_u64_u32_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u64_u64_u32_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u64_u64_u32_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_vk_c_v__u64_u64_u64_u64_i32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u64_u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u64_u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_vk_c_v__u64_u64_u64_u64_u64_u32_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint32_t a5, uint32_t a6) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

void bgpu_vk_c_v__u64_u64_u64_u64_u64_u64_u64_u64_u64_u64_u64_u64_u32_u32_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8, uint64_t a9, uint64_t a10, uint64_t a11, uint32_t a12, uint32_t a13, uint32_t a14) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14);
}
