/**
 * @file defs.h
 * @brief DECKFLOW2D - Core Definitions
 * 
 * A complete 2D game engine built from scratch.
 * Inspired by Godot Engine.
 */

#ifndef DECKFLOW2D_DEFS_H
#define DECKFLOW2D_DEFS_H

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <stdarg.h>

// ============================================
// VERSION
// ============================================
#define DECKFLOW_VERSION_MAJOR 1
#define DECKFLOW_VERSION_MINOR 0
#define DECKFLOW_VERSION_PATCH 0

// ============================================
// COMPILER
// ============================================
#ifdef _MSC_VER
    #define DF_COMPILER_MSVC 1
    #define DF_PRETTY_FUNCTION __FUNCSIG__
#elif defined(__GNUC__)
    #define DF_COMPILER_GCC 1
    #define DF_PRETTY_FUNCTION __PRETTY_FUNCTION__
#elif defined(__clang__)
    #define DF_COMPILER_CLANG 1
    #define DF_PRETTY_FUNCTION __PRETTY_FUNCTION__
#else
    #define DF_COMPILER_UNKNOWN 1
    #define DF_PRETTY_FUNCTION __func__
#endif

// ============================================
// PLATFORM
// ============================================
#if defined(_WIN32) || defined(_WIN64)
    #define DF_PLATFORM_WINDOWS 1
    #define DF_PLATFORM_NAME "Windows"
#elif defined(__ANDROID__)
    #define DF_PLATFORM_ANDROID 1
    #define DF_PLATFORM_NAME "Android"
#elif defined(__linux__)
    #define DF_PLATFORM_LINUX 1
    #define DF_PLATFORM_NAME "Linux"
#elif defined(__APPLE__)
    #include <TargetConditionals.h>
    #if TARGET_OS_IPHONE
        #define DF_PLATFORM_IOS 1
        #define DF_PLATFORM_NAME "iOS"
    #else
        #define DF_PLATFORM_MACOS 1
        #define DF_PLATFORM_NAME "macOS"
    #endif
#elif defined(__EMSCRIPTEN__)
    #define DF_PLATFORM_WEB 1
    #define DF_PLATFORM_NAME "Web"
#else
    #define DF_PLATFORM_UNKNOWN 1
    #define DF_PLATFORM_NAME "Unknown"
#endif

// ============================================
// FEATURES
// ============================================
#define DF_FEATURE_SCRIPTING 1
#define DF_FEATURE_PHYSICS 1
#define DF_FEATURE_AUDIO 1
#define DF_FEATURE_NETWORK 0
#define DF_FEATURE_3D 0  // NO 3D!

// ============================================
// MEMORY
// ============================================
#define DF_MEMALLOC(size) malloc(size)
#define DF_MEMFREE(ptr) free(ptr)
#define DF_MEMREALLOC(ptr, size) realloc(ptr, size)

// ============================================
// MATH CONSTANTS
// ============================================
#define DF_PI 3.14159265358979323846
#define DF_TAU (DF_PI * 2.0)
#define DF_DEG2RAD (DF_PI / 180.0)
#define DF_RAD2DEG (180.0 / DF_PI)
#define DF_NAN 0.0/0.0
#define DF_INF 1.0/0.0

// ============================================
// CONTAINERS
// ============================================
#define DF_ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

// ============================================
// DISALLOW COPY AND ASSIGN
// ============================================
#define DF_DISALLOW_COPY(classname) \
    classname(const classname&) = delete;

#define DF_DISALLOW_ASSIGN(classname) \
    classname& operator=(const classname&) = delete;

#define DF_DISALLOW_COPY_AND_ASSIGN(classname) \
    DF_DISALLOW_COPY(classname) \
    DF_DISALLOW_ASSIGN(classname)

// ============================================
// FUNCTION EXPORT
// ============================================
#ifdef __cplusplus
    #define DF_EXTERN extern "C"
#else
    #define DF_EXTERN extern
#endif

// ============================================
// DEPRECATED
// ============================================
#ifdef __GNUC__
    #define DF_DEPRECATED __attribute__((deprecated))
#elif defined(_MSC_VER)
    #define DF_DEPRECATED __declspec(deprecated)
#else
    #define DF_DEPRECATED
#endif

#endif // DECKFLOW2D_DEFS_H
