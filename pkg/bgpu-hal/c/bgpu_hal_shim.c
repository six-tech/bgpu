// Zero-unsafe HAL mapped memory, OS helpers & dynamic dispatch shim for bgpu-hal.
// Compiled with `-std=c23 -Wall -Wextra`.
#if !defined(_WIN32)
#define _POSIX_C_SOURCE 200809L
#endif

#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#if defined(__linux__)
#include <sys/ioctl.h>
#endif
#endif

void bgpu_hal_mapped_write(uint64_t base, uint64_t offset, const uint8_t *bytes, size_t len) {
    if (base == 0 || bytes == NULL || len == 0) return;
    memcpy((uint8_t *)(uintptr_t)(base + offset), bytes, len);
}

void bgpu_hal_mapped_read(uint64_t base, uint64_t offset, uint8_t *bytes, size_t len) {
    if (base == 0 || bytes == NULL || len == 0) return;
    memcpy(bytes, (const uint8_t *)(uintptr_t)(base + offset), len);
}

uint64_t bgpu_hal_copy_to_addr(uint64_t dst_addr, const void *src, uint64_t bytes) {
    if (dst_addr == 0 || src == NULL || bytes == 0) return dst_addr;
    memcpy((void *)(uintptr_t)dst_addr, src, (size_t)bytes);
    return dst_addr;
}

uint64_t bgpu_hal_copy_from_addr(void *dst, uint64_t src_addr, uint64_t bytes) {
    if (dst == NULL || src_addr == 0 || bytes == 0) return (uint64_t)(uintptr_t)dst;
    memcpy(dst, (const void *)(uintptr_t)src_addr, (size_t)bytes);
    return (uint64_t)(uintptr_t)dst;
}

int32_t bgpu_hal_clock_gettime(int32_t clock_id, int64_t *out_time) {
#if !defined(_WIN32)
    struct timespec ts = {0, 0};
    int r = clock_gettime((clockid_t)clock_id, &ts);
    if (r == 0 && out_time != NULL) {
        out_time[0] = (int64_t)ts.tv_sec;
        out_time[1] = (int64_t)ts.tv_nsec;
    }
    return (int32_t)r;
#else
    (void)clock_id; (void)out_time;
    return -1;
#endif
}

int32_t bgpu_hal_close_fd(int32_t fd) {
#if !defined(_WIN32)
    return (int32_t)close(fd);
#else
    (void)fd;
    return -1;
#endif
}

int32_t bgpu_hal_ioctl(int32_t fd, uint64_t request, uint32_t *words) {
#if defined(__linux__)
    return (int32_t)ioctl(fd, (unsigned long)request, (void *)words);
#else
    (void)fd; (void)request; (void)words;
    return -1;
#endif
}

int32_t bgpu_hal_mutex_init(uint64_t mutex_addr, uint64_t attr_addr) {
#if !defined(_WIN32)
    if (mutex_addr == 0) return -1;
    return (int32_t)pthread_mutex_init((pthread_mutex_t *)(uintptr_t)mutex_addr, (const pthread_mutexattr_t *)(uintptr_t)attr_addr);
#else
    (void)mutex_addr; (void)attr_addr;
    return -1;
#endif
}

int32_t bgpu_hal_mutex_lock(uint64_t mutex_addr) {
#if !defined(_WIN32)
    if (mutex_addr == 0) return -1;
    return (int32_t)pthread_mutex_lock((pthread_mutex_t *)(uintptr_t)mutex_addr);
#else
    (void)mutex_addr;
    return -1;
#endif
}

int32_t bgpu_hal_mutex_unlock(uint64_t mutex_addr) {
#if !defined(_WIN32)
    if (mutex_addr == 0) return -1;
    return (int32_t)pthread_mutex_unlock((pthread_mutex_t *)(uintptr_t)mutex_addr);
#else
    (void)mutex_addr;
    return -1;
#endif
}

int32_t bgpu_hal_mutex_destroy(uint64_t mutex_addr) {
#if !defined(_WIN32)
    if (mutex_addr == 0) return -1;
    return (int32_t)pthread_mutex_destroy((pthread_mutex_t *)(uintptr_t)mutex_addr);
#else
    (void)mutex_addr;
    return -1;
#endif
}

int32_t bgpu_hal_getpid(void) {
#if !defined(_WIN32)
    return (int32_t)getpid();
#else
    return 0;
#endif
}

uint64_t bgpu_hal_win_create_event(uint64_t attributes, int32_t manual_reset, int32_t initial_state, uint64_t name) {
#ifdef _WIN32
    return (uint64_t)(uintptr_t)CreateEventW((LPSECURITY_ATTRIBUTES)(uintptr_t)attributes, (BOOL)manual_reset, (BOOL)initial_state, (LPCWSTR)(uintptr_t)name);
#else
    (void)attributes; (void)manual_reset; (void)initial_state; (void)name;
    return 0;
#endif
}

uint32_t bgpu_hal_win_wait_for_object(uint64_t handle, uint32_t milliseconds) {
#ifdef _WIN32
    return (uint32_t)WaitForSingleObject((HANDLE)(uintptr_t)handle, (DWORD)milliseconds);
#else
    (void)handle; (void)milliseconds;
    return 0xFFFFFFFFu;
#endif
}

int32_t bgpu_hal_win_close_handle(uint64_t handle) {
#ifdef _WIN32
    return (int32_t)CloseHandle((HANDLE)(uintptr_t)handle);
#else
    (void)handle;
    return 0;
#endif
}

int32_t bgpu_hal_c_i32__i32_p(uint64_t fp, int32_t a0, void * a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_hal_c_i32__i32_u64_i32_u32_p(uint64_t fp, int32_t a0, uint64_t a1, int32_t a2, uint32_t a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(int32_t, uint64_t, int32_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_hal_c_i32__p(uint64_t fp, void * a0) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *);
    return ((fn_t)(uintptr_t)fp)(a0);
}

int32_t bgpu_hal_c_i32__p_p(uint64_t fp, void * a0, void * a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_hal_c_i32__p_p_p(uint64_t fp, void * a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_hal_c_i32__u32_p_p(uint64_t fp, uint32_t a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_hal_c_i32__u32_p_p_p_p_u64(uint64_t fp, uint32_t a0, void * a1, void * a2, void * a3, void * a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint32_t, void *, void *, void *, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_hal_c_i32__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

int32_t bgpu_hal_c_i32__u64_i32_p_p(uint64_t fp, uint64_t a0, int32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_hal_c_i32__u64_i32_p_u32(uint64_t fp, uint64_t a0, int32_t a1, void * a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, int32_t, void *, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_hal_c_i32__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_hal_c_i32__u64_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_hal_c_i32__u64_p_p_p(uint64_t fp, uint64_t a0, void * a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, void *, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_hal_c_i32__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_hal_c_i32__u64_u32_i32_u64_u64_p_p(uint64_t fp, uint64_t a0, uint32_t a1, int32_t a2, uint64_t a3, uint64_t a4, void * a5, void * a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, int32_t, uint64_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_hal_c_i32__u64_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_hal_c_i32__u64_u32_p_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_hal_c_i32__u64_u32_p_u64_p_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, uint64_t a3, void * a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, void *, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

int32_t bgpu_hal_c_i32__u64_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_hal_c_i32__u64_u32_u64_p_p(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint32_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_hal_c_i32__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

int32_t bgpu_hal_c_i32__u64_u64_i32_p(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_hal_c_i32__u64_u64_i32_p_p(uint64_t fp, uint64_t a0, uint64_t a1, int32_t a2, void * a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, int32_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_hal_c_i32__u64_u64_p_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, void * a3) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

int32_t bgpu_hal_c_i32__u64_u64_p_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, void *, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

int32_t bgpu_hal_c_i32__u64_u64_u32(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_hal_c_i32__u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

int32_t bgpu_hal_c_i32__u64_u64_u64_p_u64_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, void * a3, uint64_t a4, uint64_t a5, void * a6) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, void *, uint64_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5, a6);
}

int32_t bgpu_hal_c_i32__u64_u64_u64_u32_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3, uint64_t a4, void * a5) {
    if (fp == 0) abort();
    typedef int32_t (*fn_t)(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

uint32_t bgpu_hal_c_u32__u32_p_p_p_p_u64(uint64_t fp, uint32_t a0, void * a1, void * a2, void * a3, void * a4, uint64_t a5) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint32_t, void *, void *, void *, void *, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

uint32_t bgpu_hal_c_u32__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint32_t bgpu_hal_c_u32__u64_i32(uint64_t fp, uint64_t a0, int32_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_hal_c_u32__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint32_t bgpu_hal_c_u32__u64_u64_p_i32(uint64_t fp, uint64_t a0, uint64_t a1, void * a2, int32_t a3) {
    if (fp == 0) abort();
    typedef uint32_t (*fn_t)(uint64_t, uint64_t, void *, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint64_t bgpu_hal_c_u64__u32_u64_p(uint64_t fp, uint32_t a0, uint64_t a1, void * a2) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint64_t bgpu_hal_c_u64__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0);
}

uint64_t bgpu_hal_c_u64__u64_i32_i32(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, int32_t, int32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

uint64_t bgpu_hal_c_u64__u64_i32_u32_u32(uint64_t fp, uint64_t a0, int32_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, int32_t, uint32_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

uint64_t bgpu_hal_c_u64__u64_p(uint64_t fp, uint64_t a0, void * a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_hal_c_u64__u64_u32(uint64_t fp, uint64_t a0, uint32_t a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint32_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_hal_c_u64__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t);
    return ((fn_t)(uintptr_t)fp)(a0, a1);
}

uint64_t bgpu_hal_c_u64__u64_u64_u32_u64_p(uint64_t fp, uint64_t a0, uint64_t a1, uint32_t a2, uint64_t a3, void * a4) {
    if (fp == 0) abort();
    typedef uint64_t (*fn_t)(uint64_t, uint64_t, uint32_t, uint64_t, void *);
    return ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_hal_c_v__i32_i32_p(uint64_t fp, int32_t a0, int32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(int32_t, int32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_hal_c_v__u32_u32_u64(uint64_t fp, uint32_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_hal_c_v__u32_u64(uint64_t fp, uint32_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_hal_c_v__u64(uint64_t fp, uint64_t a0) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t);
    ((fn_t)(uintptr_t)fp)(a0);
}

void bgpu_hal_c_v__u64_i32(uint64_t fp, uint64_t a0, int32_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_hal_c_v__u64_i32_i32_i32_i32(uint64_t fp, uint64_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, int32_t, int32_t, int32_t, int32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_hal_c_v__u64_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, void * a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_hal_c_v__u64_u32_p_i32_u64(uint64_t fp, uint64_t a0, uint32_t a1, void * a2, int32_t a3, uint64_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, void *, int32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_hal_c_v__u64_u32_u32_p(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, void * a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, void *);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_hal_c_v__u64_u32_u32_p_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, void * a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, void *, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_hal_c_v__u64_u32_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

void bgpu_hal_c_v__u64_u32_u32_u32_i32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, int32_t a4, uint32_t a5) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, int32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4, a5);
}

void bgpu_hal_c_v__u64_u32_u32_u32_u32(uint64_t fp, uint64_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3, a4);
}

void bgpu_hal_c_v__u64_u32_u64(uint64_t fp, uint64_t a0, uint32_t a1, uint64_t a2) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint32_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2);
}

void bgpu_hal_c_v__u64_u64(uint64_t fp, uint64_t a0, uint64_t a1) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1);
}

void bgpu_hal_c_v__u64_u64_u64_u64(uint64_t fp, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    if (fp == 0) abort();
    typedef void (*fn_t)(uint64_t, uint64_t, uint64_t, uint64_t);
    ((fn_t)(uintptr_t)fp)(a0, a1, a2, a3);
}

// ---------------------------------------------------------------------------
// Driver callbacks (executed on arbitrary GPU/OS threads without Blood re-entry)
// ---------------------------------------------------------------------------

typedef struct {
    int32_t s_type;
    const void *p_next;
    const char *p_label_name;
    float color[4];
} BgpuHalVkLabel;

typedef struct {
    int32_t s_type;
    const void *p_next;
    int32_t object_type;
    uint64_t object_handle;
    const char *p_object_name;
} BgpuHalVkObjectName;

typedef struct {
    int32_t s_type;
    const void *p_next;
    uint32_t flags;
    const char *p_message_id_name;
    int32_t message_id_number;
    const char *p_message;
    uint32_t queue_label_count;
    const BgpuHalVkLabel *p_queue_labels;
    uint32_t cmd_buf_label_count;
    const BgpuHalVkLabel *p_cmd_buf_labels;
    uint32_t object_count;
    const BgpuHalVkObjectName *p_objects;
} BgpuHalVkCallbackData;

_Static_assert(sizeof(BgpuHalVkLabel) == 40, "VkDebugUtilsLabelEXT size");
_Static_assert(sizeof(BgpuHalVkObjectName) == 40, "VkDebugUtilsObjectNameInfoEXT size");
_Static_assert(sizeof(BgpuHalVkCallbackData) == 96, "VkDebugUtilsMessengerCallbackDataEXT size");

static bool bgpu_hal_vk_is_ignored(uint32_t id, uint64_t user_data) {
    switch (id) {
        case 0x56146426u: return (user_data & 2u) != 0;
        case 0x4c8929c1u: return true;
        case 0x45125641u: return (user_data & 1u) != 0;
        case 0x45ef177cu: return true;
        case 0xb210f7c2u: return true;
        default: return false;
    }
}

static const char *bgpu_hal_vk_severity(uint32_t severity) {
    switch (severity) {
        case 0x1u: return "TRACE ";
        case 0x10u: return "DEBUG ";
        case 0x100u: return "WARN ";
        case 0x1000u: return "ERROR ";
        default: return "WARN ";
    }
}

static const char *bgpu_hal_vk_type(uint32_t ty) {
    switch (ty) {
        case 1u: return "GENERAL";
        case 2u: return "VALIDATION";
        case 4u: return "PERFORMANCE";
        default: return "MESSAGE";
    }
}

static uint32_t bgpu_hal_vk_debug_cb(uint32_t severity, uint32_t message_type, const BgpuHalVkCallbackData *d, void *user_data_ptr) {
    if (d == NULL) return 0;
    uint32_t id = (uint32_t)d->message_id_number;
    uint64_t user_data = (uint64_t)(uintptr_t)user_data_ptr;
    if (bgpu_hal_vk_is_ignored(id, user_data)) return 0;
    const char *msg = d->p_message != NULL ? d->p_message : "";
    if (id == 0x4fe1fef9u) {
        fprintf(stderr, "[shader debugPrintf] %s\n", msg);
        return 0;
    }
    const char *name = d->p_message_id_name != NULL ? d->p_message_id_name : "";
    fprintf(stderr, "%s%s [%s (0x%x)]\n\t%s\n", bgpu_hal_vk_severity(severity), bgpu_hal_vk_type(message_type), name, id, msg);
    if (d->queue_label_count > 0 && d->p_queue_labels != NULL) {
        fprintf(stderr, "\tqueues: ");
        for (uint32_t i = 0; i < d->queue_label_count; i++) {
            if (i > 0) fprintf(stderr, ", ");
            fprintf(stderr, "%s", d->p_queue_labels[i].p_label_name != NULL ? d->p_queue_labels[i].p_label_name : "");
        }
        fprintf(stderr, "\n");
    }
    if (d->cmd_buf_label_count > 0 && d->p_cmd_buf_labels != NULL) {
        fprintf(stderr, "\tcommand buffers: ");
        for (uint32_t i = 0; i < d->cmd_buf_label_count; i++) {
            if (i > 0) fprintf(stderr, ", ");
            fprintf(stderr, "%s", d->p_cmd_buf_labels[i].p_label_name != NULL ? d->p_cmd_buf_labels[i].p_label_name : "");
        }
        fprintf(stderr, "\n");
    }
    if (d->object_count > 0 && d->p_objects != NULL) {
        fprintf(stderr, "\tobjects: ");
        for (uint32_t i = 0; i < d->object_count; i++) {
            if (i > 0) fprintf(stderr, ", ");
            const char *oname = d->p_objects[i].p_object_name != NULL ? d->p_objects[i].p_object_name : "?";
            fprintf(stderr, "(type: %d, hndl: 0x%" PRIx64 ", name: %s)", d->p_objects[i].object_type, d->p_objects[i].object_handle, oname);
        }
        fprintf(stderr, "\n");
    }
    return 0;
}

uint64_t bgpu_hal_debug_callback_ptr(void) {
    return (uint64_t)(uintptr_t)&bgpu_hal_vk_debug_cb;
}

static void bgpu_hal_metal_log_cb(const uint64_t *block, uint64_t subsystem, uint64_t category, int64_t level, uint64_t message) {
    (void)subsystem; (void)category; (void)level;
    if (block == NULL || message == 0) return;
    uint64_t send_fp = block[4];
    uint64_t utf8_sel = block[5];
    if (send_fp == 0 || utf8_sel == 0) return;
    typedef const char *(*utf8_fn_t)(void *, void *);
    const char *text = ((utf8_fn_t)(uintptr_t)send_fp)((void *)(uintptr_t)message, (void *)(uintptr_t)utf8_sel);
    fprintf(stderr, "[shader debugPrintf] %s\n", text != NULL ? text : "");
}

uint64_t bgpu_hal_metal_log_ptr(void) {
    return (uint64_t)(uintptr_t)&bgpu_hal_metal_log_cb;
}

static const char *bgpu_hal_gl_severity(uint32_t severity) {
    switch (severity) {
        case 0x9146u: return "ERROR";
        case 0x9147u: return "WARN";
        case 0x9148u: return "DEBUG";
        default: return "TRACE";
    }
}

static const char *bgpu_hal_gl_source(uint32_t source) {
    switch (source) {
        case 0x8246u: return "API";
        case 0x8247u: return "Window System";
        case 0x8248u: return "ShaderCompiler";
        case 0x8249u: return "Third Party";
        case 0x824Au: return "Application";
        default: return "Other";
    }
}

static const char *bgpu_hal_gl_type(uint32_t kind) {
    switch (kind) {
        case 0x824Du: return "Deprecated Behavior";
        case 0x824Cu: return "Error";
        case 0x8268u: return "Marker";
        case 0x8250u: return "Performance";
        case 0x826Au: return "Pop Group";
        case 0x824Fu: return "Portability";
        case 0x8269u: return "Push Group";
        case 0x824Eu: return "Undefined Behavior";
        default: return "Other";
    }
}

static void bgpu_hal_gl_debug_cb(uint32_t source, uint32_t kind, uint32_t id, uint32_t severity, int32_t length, const char *message, const void *user_data) {
    (void)user_data;
    if (severity != 0x9146u && severity != 0x9147u) return;
    if (message == NULL) message = "";
    if (length >= 0) {
        fprintf(stderr, "%s GLES: [%s/%s] ID %u : %.*s\n", bgpu_hal_gl_severity(severity), bgpu_hal_gl_source(source), bgpu_hal_gl_type(kind), id, (int)length, message);
    } else {
        fprintf(stderr, "%s GLES: [%s/%s] ID %u : %s\n", bgpu_hal_gl_severity(severity), bgpu_hal_gl_source(source), bgpu_hal_gl_type(kind), id, message);
    }
}

uint64_t bgpu_hal_gl_debug_callback_ptr(void) {
    return (uint64_t)(uintptr_t)&bgpu_hal_gl_debug_cb;
}

static void bgpu_hal_egl_debug_cb(uint32_t error, const char *command, uint32_t kind, const void *thread, const void *object, const char *message) {
    (void)thread; (void)object;
    const char *severity = NULL;
    if (kind == 0x33B9u || kind == 0x33BAu) severity = "ERROR";
    else if (kind == 0x33BBu) severity = "WARN";
    else return;
    fprintf(stderr, "%s EGL '%s' code 0x%x: %s\n", severity, command != NULL ? command : "", error, message != NULL ? message : "");
}

uint64_t bgpu_hal_egl_debug_callback_ptr(void) {
    return (uint64_t)(uintptr_t)&bgpu_hal_egl_debug_cb;
}

#ifdef _WIN32
static int32_t WINAPI bgpu_hal_dx12_exception_cb(PEXCEPTION_POINTERS info) {
    if (info == NULL || info->ExceptionRecord == NULL) return EXCEPTION_CONTINUE_SEARCH;
    PEXCEPTION_RECORD r = info->ExceptionRecord;
    if (r->NumberParameters != 2) return EXCEPTION_CONTINUE_SEARCH;
    char stack_buf[2048];
    const char *msg = NULL;
    size_t msg_len = 0;
    if (r->ExceptionCode == 0x40010006u) {
        size_t n = (size_t)r->ExceptionInformation[0];
        const char *src = (const char *)r->ExceptionInformation[1];
        if (src == NULL) return EXCEPTION_CONTINUE_SEARCH;
        if (n >= sizeof(stack_buf)) n = sizeof(stack_buf) - 1;
        memcpy(stack_buf, src, n);
        stack_buf[n] = '\0';
        msg = stack_buf;
        msg_len = n;
    } else if (r->ExceptionCode == 0x4001000Au) {
        size_t wlen = (size_t)r->ExceptionInformation[0];
        const wchar_t *wsrc = (const wchar_t *)r->ExceptionInformation[1];
        if (wsrc == NULL) return EXCEPTION_CONTINUE_SEARCH;
        int n = WideCharToMultiByte(CP_UTF8, 0, wsrc, (int)wlen, stack_buf, (int)(sizeof(stack_buf) - 1), NULL, NULL);
        if (n <= 0) return EXCEPTION_CONTINUE_SEARCH;
        stack_buf[n] = '\0';
        msg = stack_buf;
        msg_len = (size_t)n;
    } else {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    if (msg_len < 6 || memcmp(msg, "D3D12 ", 6) != 0) return EXCEPTION_CONTINUE_SEARCH;
    const char *s = msg + 6;
    size_t slen = msg_len - 6;
    while (slen > 0 && (s[slen - 1] == '\0' || s[slen - 1] == '\n')) slen--;
    const char *tail = "[ STATE_CREATION WARNING #0: UNKNOWN]";
    size_t tail_len = strlen(tail);
    if (slen >= tail_len && memcmp(s + slen - tail_len, tail, tail_len) == 0) slen -= tail_len;
    const char *kind = NULL;
    size_t prefix_len = 0;
    if (slen >= 10 && memcmp(s, "CORRUPTION", 10) == 0) { kind = "ERROR"; prefix_len = 10; }
    else if (slen >= 5 && memcmp(s, "ERROR", 5) == 0) { kind = "ERROR"; prefix_len = 5; }
    else if (slen >= 7 && memcmp(s, "WARNING", 7) == 0) { kind = "WARN"; prefix_len = 7; }
    else if (slen >= 4 && memcmp(s, "INFO", 4) == 0) { return EXCEPTION_CONTINUE_EXECUTION; }
    else if (slen >= 7 && memcmp(s, "MESSAGE", 7) == 0) { return EXCEPTION_CONTINUE_EXECUTION; }
    else { return EXCEPTION_CONTINUE_EXECUTION; }
    if (strcmp(kind, "WARN") == 0) {
        if (strstr(s, "#82") != NULL || strstr(s, "DRAW_EMPTY_SCISSOR_RECTANGLE") != NULL) {
            return EXCEPTION_CONTINUE_SEARCH;
        }
    }
    size_t skip = prefix_len + 2;
    if (skip > slen) skip = slen;
    fprintf(stderr, "%s [D3D12] %.*s\n", kind, (int)(slen - skip), s + skip);
    return EXCEPTION_CONTINUE_EXECUTION;
}

static uint32_t WINAPI bgpu_hal_wgl_thread_cb(void *shared_ptr) {
    if (shared_ptr == NULL) return 1;
    uint64_t *x = (uint64_t *)shared_ptr;
    HMODULE user32 = LoadLibraryExA("user32.dll", NULL, LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
    HMODULE gdi32 = LoadLibraryExA("gdi32.dll", NULL, LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
    if (user32 == NULL || gdi32 == NULL) {
        if (gdi32 != NULL) FreeLibrary(gdi32);
        if (user32 != NULL) FreeLibrary(user32);
        return 1;
    }
    typedef HWND (WINAPI *create_win_fn)(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID);
    typedef BOOL (WINAPI *destroy_win_fn)(HWND);
    typedef HDC (WINAPI *get_dc_fn)(HWND);
    typedef int (WINAPI *rel_dc_fn)(HWND, HDC);
    typedef BOOL (WINAPI *get_msg_fn)(LPMSG, HWND, UINT, UINT);
    typedef LRESULT (WINAPI *disp_msg_fn)(const MSG *);
    typedef int (WINAPI *choose_pf_fn)(HDC, const PIXELFORMATDESCRIPTOR *);
    typedef int (WINAPI *get_pf_fn)(HDC);
    typedef BOOL (WINAPI *set_pf_fn)(HDC, int, const PIXELFORMATDESCRIPTOR *);
    typedef int (WINAPI *desc_pf_fn)(HDC, int, UINT, LPPIXELFORMATDESCRIPTOR);
    create_win_fn pCreateWindowExA = (create_win_fn)(uintptr_t)GetProcAddress(user32, "CreateWindowExA");
    destroy_win_fn pDestroyWindow = (destroy_win_fn)(uintptr_t)GetProcAddress(user32, "DestroyWindow");
    get_dc_fn pGetDC = (get_dc_fn)(uintptr_t)GetProcAddress(user32, "GetDC");
    rel_dc_fn pReleaseDC = (rel_dc_fn)(uintptr_t)GetProcAddress(user32, "ReleaseDC");
    get_msg_fn pGetMessageA = (get_msg_fn)(uintptr_t)GetProcAddress(user32, "GetMessageA");
    disp_msg_fn pDispatchMessageA = (disp_msg_fn)(uintptr_t)GetProcAddress(user32, "DispatchMessageA");
    choose_pf_fn pChoosePixelFormat = (choose_pf_fn)(uintptr_t)GetProcAddress(gdi32, "ChoosePixelFormat");
    get_pf_fn pGetPixelFormat = (get_pf_fn)(uintptr_t)GetProcAddress(gdi32, "GetPixelFormat");
    set_pf_fn pSetPixelFormat = (set_pf_fn)(uintptr_t)GetProcAddress(gdi32, "SetPixelFormat");
    desc_pf_fn pDescribePixelFormat = (desc_pf_fn)(uintptr_t)GetProcAddress(gdi32, "DescribePixelFormat");
    const char *cls = (const char *)(uintptr_t)x[1];
    HWND win = pCreateWindowExA ? pCreateWindowExA(0, cls, cls, 0, 0, 0, 1, 1, NULL, NULL, GetModuleHandleA(NULL), NULL) : NULL;
    HDC dc = (win != NULL && pGetDC != NULL) ? pGetDC(win) : NULL;
    uint32_t failed = 0;
    if (win == NULL) failed = 1;
    else if (dc == NULL) failed = 2;
    else {
        PIXELFORMATDESCRIPTOR wanted;
        memset(&wanted, 0, sizeof(wanted));
        wanted.nSize = sizeof(PIXELFORMATDESCRIPTOR);
        wanted.nVersion = 1;
        wanted.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        wanted.iPixelType = PFD_TYPE_RGBA;
        wanted.cColorBits = 8;
        int idx = pChoosePixelFormat ? pChoosePixelFormat(dc, &wanted) : 0;
        if (idx == 0) failed = 3;
        else if (idx != (pGetPixelFormat ? pGetPixelFormat(dc) : 0) && (!pSetPixelFormat || !pSetPixelFormat(dc, idx, &wanted))) failed = 4;
        else {
            int got = pGetPixelFormat ? pGetPixelFormat(dc) : 0;
            PIXELFORMATDESCRIPTOR fmt;
            memset(&fmt, 0, sizeof(fmt));
            if (got == 0) failed = 5;
            else if (!pDescribePixelFormat || pDescribePixelFormat(dc, got, sizeof(fmt), &fmt) == 0) failed = 6;
            else if ((fmt.dwFlags & PFD_SUPPORT_OPENGL) == 0 || fmt.iPixelType != PFD_TYPE_RGBA) failed = 7;
        }
    }
    HANDLE ready = (HANDLE)(uintptr_t)x[0];
    x[2] = (uint64_t)(uintptr_t)win;
    x[3] = (uint64_t)(uintptr_t)dc;
    x[4] = (uint64_t)failed;
    x[5] = failed == 0 ? 0 : (uint64_t)GetLastError();
    SetEvent(ready);
    while (failed == 0 && pGetMessageA != NULL) {
        MSG msg;
        memset(&msg, 0, sizeof(msg));
        BOOL got = pGetMessageA(&msg, NULL, 0, 0);
        if (got == -1) fprintf(stderr, "ERROR The thread of the hidden window could not get a message\n");
        if (got <= 0) continue;
        if (msg.hwnd == win && msg.message == WM_APP) break;
        if (pDispatchMessageA != NULL) pDispatchMessageA(&msg);
    }
    if (dc != NULL && pReleaseDC != NULL) pReleaseDC(win, dc);
    if (win != NULL && pDestroyWindow != NULL) pDestroyWindow(win);
    FreeLibrary(gdi32);
    FreeLibrary(user32);
    return 0;
}
#else
static int32_t bgpu_hal_dx12_exception_cb(void *info) {
    (void)info;
    return 0;
}

static uint32_t bgpu_hal_wgl_thread_cb(void *shared_ptr) {
    (void)shared_ptr;
    return 1;
}
#endif

uint64_t bgpu_hal_dx12_exception_ptr(void) {
    return (uint64_t)(uintptr_t)&bgpu_hal_dx12_exception_cb;
}

uint64_t bgpu_hal_wgl_thread_ptr(void) {
    return (uint64_t)(uintptr_t)&bgpu_hal_wgl_thread_cb;
}
