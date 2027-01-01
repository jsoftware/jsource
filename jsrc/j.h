/* Copyright (c) 1990-2026, Jsoftware Inc.  All rights reserved.           */
/* Licensed use only. Any other use is in violation of copyright.          */
/*                                                                         */
/* Global Definitions                                                      */

// paren regex \((?:[^()]++|(?R))*\)
#if defined(__clang_major__) && !defined(__clang__)
#error need workaround by define __clang__ in preprocessor macro
#endif

/* clang-cl */
#if defined(__clang__) && !defined(__GNUC__)
#define __GNUC__ 4
#undef __GNUC_MINOR__
#define __GNUC_MINOR__ 2
#undef __GNUC_PATCHLEVEL__
#define __GNUC_PATCHLEVEL__ 1
#endif

// ms vc++ defined _MSC_VER but clang-cl also defined _MSC_VER
// clang-cl doesn't emulate ms vc++ good enough
// and it breaks program logic previously guarded by _MSC_VER
// MMSC_VER means the real ms vc++ excluding clang-cl
// use MMSC_VER instead of _MSC_VER throughout JE source
#if defined(_MSC_VER) && !defined(__clang__)
#undef MMSC_VER
#define MMSC_VER
#else
#undef MMSC_VER
#endif
#if !defined(MMSC_VER)
#include <stddef.h>       // offsetof
#endif

/* msvc does not define __SSE2__ */
#if !defined(__SSE2__)
#if defined(MMSC_VER)
#if (defined(_M_AMD64) || defined(_M_X64))
#define __SSE2__ 1
#elif _M_IX86_FP==2
#define __SSE2__ 1
#endif
#endif
#endif
#if defined(__SSE2__)
#include <emmintrin.h>
#endif

#if defined(__EMSCRIPTEN__)
#if !defined(__clang__)
#define __clang__
#endif
#include <emscripten/emscripten.h>
#endif

// for debugging
#define NANTEST0        (fetestexcept(FE_INVALID))  // test but does not clear

#define dump_m128i(a,x)   {__m128i _b=x;fprintf(stderr,"%s %li %li %li %li\n", a, ((int*)(&_b))[0], ((int*)(&_b))[1], ((int*)(&_b))[2], ((int*)(&_b))[3]);}
#define dump_m128i8(a,x)  {__m128i _b=x;fprintf(stderr,"%s %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n", a, ((unsigned char*)(&_b))[0], ((unsigned char*)(&_b))[1], ((unsigned char*)(&_b))[2], ((unsigned char*)(&_b))[3], ((unsigned char*)(&_b))[4], ((unsigned char*)(&_b))[5], ((unsigned char*)(&_b))[6], ((unsigned char*)(&_b))[7],((unsigned char*)(&_b))[8], ((unsigned char*)(&_b))[9], ((unsigned char*)(&_b))[10], ((unsigned char*)(&_b))[11], ((unsigned char*)(&_b))[12], ((unsigned char*)(&_b))[13], ((unsigned char*)(&_b))[14], ((unsigned char*)(&_b))[15]);}
#define dump_m128i16(a,x) {__m128i _b=x;fprintf(stderr,"%s %04x %04x %04x %04x %04x %04x %04x %04x\n", a, ((unsigned short*)(&_b))[0], ((unsigned short*)(&_b))[1], ((unsigned short*)(&_b))[2], ((unsigned short*)(&_b))[3], ((unsigned short*)(&_b))[4], ((unsigned short*)(&_b))[5], ((unsigned short*)(&_b))[6], ((unsigned short*)(&_b))[7]);}
#define dump_m128i32(a,x) {__m128i _b=x;fprintf(stderr,"%s %08x %08x %08x %08x\n", a, ((unsigned int*)(&_b))[0], ((unsigned int*)(&_b))[1], ((unsigned int*)(&_b))[2], ((unsigned int*)(&_b))[3]);}
#define dump_m128i64(a,x) {__m128i _b=x;fprintf(stderr,"%s %016x %016x\n", a, ((unsigned long long*)(&_b))[0], ((unsigned long long*)(&_b))[1]);}
#define dump_m256i(a,x)   {__m256i _b=x;fprintf(stderr,"%s %lli %lli %lli %lli\n", a, ((long long*)(&_b))[0], ((long long*)(&_b))[1], ((long long*)(&_b))[2], ((long long*)(&_b))[3]);}
#define dump_m256i8(a,x)  {__m256i _b=x;fprintf(stderr,"%s %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n", a, ((unsigned char*)(&_b))[0], ((unsigned char*)(&_b))[1], ((unsigned char*)(&_b))[2], ((unsigned char*)(&_b))[3], ((unsigned char*)(&_b))[4], ((unsigned char*)(&_b))[5], ((unsigned char*)(&_b))[6], ((unsigned char*)(&_b))[7],((unsigned char*)(&_b))[8], ((unsigned char*)(&_b))[9], ((unsigned char*)(&_b))[10], ((unsigned char*)(&_b))[11], ((unsigned char*)(&_b))[12], ((unsigned char*)(&_b))[13], ((unsigned char*)(&_b))[14], ((unsigned char*)(&_b))[15], ((unsigned char*)(&_b))[16], ((unsigned char*)(&_b))[17], ((unsigned char*)(&_b))[18], ((unsigned char*)(&_b))[19], ((unsigned char*)(&_b))[20], ((unsigned char*)(&_b))[21], ((unsigned char*)(&_b))[22], ((unsigned char*)(&_b))[23],((unsigned char*)(&_b))[24], ((unsigned char*)(&_b))[25], ((unsigned char*)(&_b))[26], ((unsigned char*)(&_b))[27], ((unsigned char*)(&_b))[28], ((unsigned char*)(&_b))[29], ((unsigned char*)(&_b))[30], ((unsigned char*)(&_b))[31]) ;}
#define dump_m256i16(a,x) {__m256i _b=x;fprintf(stderr,"%s %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x\n", a, ((unsigned short*)(&_b))[0], ((unsigned short*)(&_b))[1], ((unsigned short*)(&_b))[2], ((unsigned short*)(&_b))[3], ((unsigned short*)(&_b))[4], ((unsigned short*)(&_b))[5], ((unsigned short*)(&_b))[6], ((unsigned short*)(&_b))[7],((unsigned short*)(&_b))[8], ((unsigned short*)(&_b))[9], ((unsigned short*)(&_b))[10], ((unsigned short*)(&_b))[11], ((unsigned short*)(&_b))[12], ((unsigned short*)(&_b))[13], ((unsigned short*)(&_b))[14], ((unsigned short*)(&_b))[15]);}
#define dump_m256i32(a,x) {__m256i _b=x;fprintf(stderr,"%s %08x %08x %08x %08x %08x %08x %08x %08x\n", a, ((unsigned int*)(&_b))[0], ((unsigned int*)(&_b))[1], ((unsigned int*)(&_b))[2], ((unsigned int*)(&_b))[3], ((unsigned int*)(&_b))[4], ((unsigned int*)(&_b))[5], ((unsigned int*)(&_b))[6], ((unsigned int*)(&_b))[7]);}
#define dump_m256i64(a,x) {__m256i _b=x;fprintf(stderr,"%s %016x %016x %016x %016x\n", a, ((unsigned long long*)(&_b))[0], ((unsigned long long*)(&_b))[1], ((unsigned long long*)(&_b))[2], ((unsigned long long*)(&_b))[3], ((unsigned long long*)(&_b))[4]);}
#define dump_m256d(a,x)   {__m256d _b=x;fprintf(stderr,"%s %f %f %f %f\n", a, ((double*)(&_b))[0], ((double*)(&_b))[1], ((double*)(&_b))[2], ((double*)(&_b))[3]);}
#define dump_m128d(a,x)   {__m128d _b=x;fprintf(stderr,"%s %f %f\n", a, ((double*)(&_b))[0], ((double*)(&_b))[1]);}
#define dump_ADheader(x)  {DO(NORMAH+1,fprintf(stderr,""FMTX" ", ((UI*)(x))[i]);) fprintf(stderr,"\n");}

#ifdef MMSC_VER
#define NOINLINE __declspec(noinline)
#define INLINE __forceinline
#else
#define NOINLINE __attribute__((noinline))
#define INLINE inline __attribute__((__always_inline__))
#endif
#ifdef __MINGW32__
// original definition
// #define INLINE extern __inline__ __attribute__((__always_inline__,__gnu_inline__))
#undef INLINE
#define INLINE __inline__ __attribute__((__always_inline__,__gnu_inline__))
#endif

#if !defined(_JDLL) && !defined(JAMALGAM)
#undef C_AVX512
#undef C_AVX2
#undef EMU_AVX2
#define C_AVX512 0
#define C_AVX2 0
#define EMU_AVX2 0
#endif

#if defined(_WIN64)||defined(__LP64__)
#ifndef C_AVX512
#define C_AVX512 0
#endif
#ifndef C_AVX2
#define C_AVX2 0
#endif
#if C_AVX512
#undef C_AVX2
#define C_AVX2 1
#endif
#else
#undef C_AVX512
#define C_AVX512 0
#undef C_AVX2
#define C_AVX2 0
#undef EMU_AVX2
#define EMU_AVX2 0
#endif

#ifdef _WIN32
#if C_AVX2 || EMU_AVX2
#ifndef _WIN64
#error not 64-bit compiler
#endif
#endif
#endif

#if C_AVX2
#if (defined(__GNUC__) || defined(__clang__)) && (defined(__i386__) || defined(__x86_64__))
#include <immintrin.h>
#endif
#endif

#if !(defined(__x86_64__) || defined(__wasm64__) || defined(__aarch64__) || defined(_M_ARM64))
#undef EMU_AVX2
#define EMU_AVX2 0
#endif

#if !defined(EMU_AVX2) && ((defined(__SSE2__) && defined(__x86_64__)) || defined(__aarch64__) || defined(_M_ARM64))
#undef EMU_AVX2
#define EMU_AVX2 1
#endif

#ifndef EMU_AVX2
#define EMU_AVX2 0
#endif

#if defined(__clang__) && !defined(__wasm__)
#define FILLREG(v)   __asm__ __volatile__("" : : "r"(v));   // clang inline assembler block that does nothing but put v into a register.
#else
#define FILLREG(v)
#endif


// no EMU_AVX512; avx512 is not widespread yet, and older chips still downclock (so not worth it for small arrays), so still maintain avx2-specific paths

#if C_AVX2
#undef EMU_AVX2
#define EMU_AVX2 0
#elif defined(__SSE2__) && (defined(__x86_64__)||defined(__wasm64__))
#if EMU_AVX2 && (defined(_JDLL) || defined(JAMALGAM))
#include <stdint.h>
#include <string.h>
#include "avxintrin-emu.h"
//#include "avx2intrin-emu.h"
// predicates above 7 are introduced in avx
#undef _CMP_EQ_OQ
#undef _CMP_GE_OQ
#undef _CMP_GT_OQ
#undef _CMP_LE_OQ
#undef _CMP_LT_OQ
#undef _CMP_NEQ_OQ
#define _CMP_EQ_OQ 0  // _CMP_EQ
#define _CMP_GE_OQ 5  // _CMP_NLT
#define _CMP_GT_OQ 6  // _CMP_NLE
#define _CMP_LE_OQ 2  // _CMP_LE
#define _CMP_LT_OQ 1  // _CMP_LT
#define _CMP_NEQ_OQ 4 // _CMP_NEQ
#else
#include <emmintrin.h>
#endif
#endif //__SSE2__

#if defined(__aarch64__)||defined(_M_ARM64)
#if EMU_AVX2 && (defined(_JDLL) || defined(JAMALGAM))
#undef SSE2NEON_SUPPRESS_WARNINGS
#define SSE2NEON_SUPPRESS_WARNINGS
#include <stdint.h>
#include <string.h>
#include "sse2neon.h"
#include "sse2neon2.h"
#include "avxintrin-neon.h"
#else
#include <arm_neon.h>
#endif
#endif

#if (EMU_AVX2 && defined(__aarch64__)) || !defined(_CMP_GT_OQ)
// predicates above 7 are introduced in avx
#undef _CMP_EQ_OQ
#undef _CMP_GE_OQ
#undef _CMP_GT_OQ
#undef _CMP_LE_OQ
#undef _CMP_LT_OQ
#undef _CMP_NEQ_OQ
#define _CMP_EQ_OQ 0  // _CMP_EQ
#define _CMP_GE_OQ 5  // _CMP_NLT
#define _CMP_GT_OQ 6  // _CMP_NLE
#define _CMP_LE_OQ 2  // _CMP_LE
#define _CMP_LT_OQ 1  // _CMP_LT
#define _CMP_NEQ_OQ 4 // _CMP_NEQ
#endif

#if SLEEF
#undef SLEEFQUAD
#define SLEEFQUAD 1
#endif

#if defined(__arm__)
#if defined(__ARM_NEON)
#include <arm_neon.h>
typedef double float64x2_t __attribute__ ((vector_size (16)));
#else
#include <stdint.h>
typedef int64_t int64x2_t __attribute__ ((vector_size (16)));
typedef double float64x2_t __attribute__ ((vector_size (16)));
#endif
#endif

#undef VOIDARG
#define VOIDARG

#if C_AVX512
#if (!defined(__clang__)) && defined(__GNUC__) && __GNUC__ < 10
static __inline __m512i
__attribute__ ((__gnu_inline__, __always_inline__, __artificial__))
_mm512_loadu_epi64 (void const *__P)
{
  struct __loadu_epi64 {
    __m512i_u __v;
  } __attribute__((__packed__, __may_alias__));
  return ((const struct __loadu_epi64*)__P)->__v;
}

static __inline void
__attribute__ ((__gnu_inline__, __always_inline__, __artificial__))
_mm512_storeu_epi64 (void *__P, __m512i __A)
{
  struct __storeu_epi64 {
    __m512i_u __v;
  } __attribute__((__packed__, __may_alias__));
  ((struct __storeu_epi64*)__P)->__v = __A;
}
#endif
#endif

#if defined(__AVX2__) || defined(__aarch64__)   // note can't do #if x defined(y)
#define HASFMA 1  // true if architecture has hardware FMA capacity with AVX2 instructions
#else
#define HASFMA 0
#endif

#if defined(_OPENMP)
#include <omp.h>
#else
typedef int omp_int_t;
static inline omp_int_t omp_get_thread_num() { return 0;}
static inline omp_int_t omp_get_max_threads() { return 1;}
static inline omp_int_t omp_get_num_threads() { return 1;}
#endif

#ifndef NO_UNDEFINED
#define NO_UNDEFINED 0
#endif

#ifndef SYS // include js.h only once - dtoa.c
#include "js.h"
#endif

// todo look into whether windows supports this or not; I have heard support is spotty?
#if C_AVX512 && (SY_FREEBSD || SY_LINUX)
#define C_FSGSBASE 1
#else
#define C_FSGSBASE 0
#endif

// If you are porting to a new compiler or architecture, see the bottom of this file
// for instructions on defining the CTTZ macros

#if SY_WINCE
#include "..\cesrc\cecompat.h"
#endif

#if (SYS & SYS_PCWIN)
#define HEAPCHECK  heapcheck()
#else
#define HEAPCHECK
#endif

#if (SYS & SYS_ATARIST)
#define __NO_INLINE__           1
#endif

#if (SYS & SYS_UNIX - SYS_SGI)
#include <unistd.h>
#include <memory.h>
#include <sys/types.h>
#endif

// likely/unlikely support
#if defined(__clang__) || defined(__GNUC__)
#ifndef likely
#define likely(x) __builtin_expect(!!(x),1)
#endif
#ifndef unlikely
#define unlikely(x) __builtin_expect(!!(x),0)
#endif
#if defined(_WIN32) || defined(__clang__) || __GNUC__ > 9
#if (defined(__has_builtin) && __has_builtin(__builtin_expect_with_probability)) || (!defined(__clang__) && __GNUC__ >= 9)
#define common(x) __builtin_expect_with_probability(!!(x),1,0.6)
#define uncommon(x) __builtin_expect_with_probability(!!(x),1,0.4)
#define withprob(x,p) __builtin_expect_with_probability(!!(x),1,(p))
#else
#define common(x) likely(x)
#define uncommon(x) unlikely(x)
#define withprob(x,p) (x)
#endif
#else
#define common(x) likely(x)
#define uncommon(x) unlikely(x)
#define withprob(x,p) (x)
#endif
#else
#define likely(x) (!!(x))
#define unlikely(x) (!!(x))
#define common(x) (!!(x))
#define uncommon(x) (!!(x))
#define withprob(x,p) (x)
#endif

#include <stdint.h>
#include <float.h>
#include <limits.h>
#define link unused_syscall_link
#define qdiv unused_netbsd_qdiv
#ifndef __USE_XOPEN2K
#define __USE_XOPEN2K  // for posix_memalign
#endif
#include <stdlib.h>
#undef link
#undef qdiv

#if ! SY_WINCE
#include <errno.h>
#include <stdio.h>
#endif

#include <math.h>
#include <string.h>

#ifdef ANDROID
#include <android/log.h>
#define logcat_d(msg) __android_log_write(ANDROID_LOG_DEBUG,(const char*)"libj",msg)
#endif

#if defined(__APPLE__)
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE||TARGET_OS_IOS||TARGET_OS_TV||TARGET_OS_WATCH||TARGET_OS_SIMULATOR||TARGET_OS_EMBEDDED||TARGET_IPHONE_SIMULATOR
#define TARGET_IOS 1
#endif
#endif

#if defined(__aarch32__)||defined(__arm__)||defined(_M_ARM)
// 32-bit arm only
#define ALIGNREQ 0b0110 // 2- and 4-byte loads must be aligned on a boundary of their size
#else
#define ALIGNREQ 0  // no alignment required
#endif

#if SY_WIN32
#if defined(_WIN32) && !defined(OLECOM)
#define OLECOM
#endif
#endif

/* IEEE 754 constants that are not defined in float.h */
// D_MANT_BITS_N is number of bits of mantissa in bit representation.
// Its value is DBL_MANT_DIG - 1, because the first digit does not occur in bit representation (always 1 for normalized numbers).
#define D_MANT_BITS_N   52
// D_EXP_BITS_N is number of bits of exponent in bit representation.
#define D_EXP_BITS_N    11
// 1 - D_EXP_MAX <= exponent <= D_EXP_MAX. In bit representation sum of exponent and D_EXP_MAX is stored which is positive. D_EXP_MAX = DBL_MAX_EXP - 1.
#define D_EXP_MAX       1023
// D_EXP_MIN = 1 - D_EXP_MAX
#define D_EXP_MIN       (-1022)
// Bit mask of exponent is (UI8)((1 << D_EXP_BITS_N) - 1) << D_MANT_BITS_N. This is also bit representation of +Inf.
#define D_EXP_MSK       0x7ff0000000000000LL
#define D_MANT_MSK      0x000fffffffffffffLL
// Bit mask of double 1 (mantissa is 0 and exponent is D_EXP_MAX).
#define D_ONE_MSK       0x3ff0000000000000LL


#if SY_64
#define IMAX            9223372036854775807LL
#define IMAXPRIME       9223372036854775783LL
#define IMIN            (~9223372036854775807LL)   /* ANSI C LONG_MIN is  -LONG_MAX */
#define FLIMIN          ((D)IMIN)  // smallest FL value that can be converted to I
#define FMTI            "%lli"
#define FMTUI           "%llu"
#define FMTI02          "%02lli"
#define FMTI04          "%04lli"
#define FMTI05          "%05lli"
#define FMTX            "%llx"
#define FMT0X           "%#018llx"
#define UIMAX           -1ull

#if defined(MMSC_VER)  // SY_WIN32
#define strtoI         _strtoi64
#else
#define strtoI          strtoll
#endif

#else
#define IMAX            2147483647L
#define IMAXPRIME       IMAX
#define IMIN            (~2147483647L)   /* ANSI C LONG_MIN is  -LONG_MAX */
#define FLIMIN          ((D)IMIN)  // smallest FL value that can be converted to I
#define FMTI            "%d"
#define FMTUI           "%u"
#define FMTI02          "%02d"
#define FMTI04          "%04d"
#define FMTI05          "%05d"
#define FMTX            "%x"
#define FMT0X           "%#010x"
#define UIMAX           -1ul
#define strtoI          strtol
#endif
#define I8MAX           9223372036854775807LL
#define FLIMAX          (-(D)IMIN)     // smallest FL value that cannot be converted to I

#define NEGATIVE0       (UIL)0x8000000000000000LL   // IEEE -0 (double precision)

#define C4MAX           0xffffffffUL
#define C4MIN           0L

#if (SYS & SYS_AMIGA)
#define XINF            "\177\377\000\000\000\000\000\000"
#define XNAN            "\177\361\000\000\000\000\000\000"
#endif

#if (SYS & SYS_ARCHIMEDES)
#define XINF            "\000\000\360\177\000\000\000\000"
#define XNAN            "\000\000\370\377\000\000\000\000"
#endif

#if (SYS & SYS_DEC5500) || SY_WINCE_SH
#define XINF            "\000\000\000\000\000\000\360\177"
#define XNAN            "\000\000\000\000\000\000\370\377"
#endif

#if (SYS & SYS_MACINTOSH)
/* for old versions of ThinkC */
/* #define XINF         "\177\377\000\000\000\000\000\000\000\000\000\000" */
/* #define XNAN         "\377\377\100\000\100\000\000\000\000\000\000\000" */
/* for ThinkC 7.0 or later */
#define XINF            "\177\377\177\377\000\000\000\000\000\000\000\000"
#define XNAN            "\377\377\377\377\100\000\000\000\000\000\000\000"
#endif

#if (SYS & SYS_SUN4+SYS_SUNSOL2)
#define XINF            "\177\360\000\000\000\000\000\000"
#define XNAN            "\177\377\377\377\377\377\377\377"
#endif

#if (SYS & SYS_VAX)
#define XINF            "\377\177\377\377\377\377\377\377"
#define XNAN            "\377\177\377\377\377\377\377\376" /* not right */
#endif

#if (SY_WINCE_MIPS || SY_WINCE_SH)
#if WIN32_PLATFORM_PSPC
#define XINF            "\000\000\000\000\000\000\360\177"
#define XNAN            "\377\377\377\377\377\377\367\177"
#else
#define XINF            "\000\000\000\000\000\000\360\177"
#define XNAN            "\001\000\000\000\000\000\360\177"
#endif
#endif

#if SY_WINCE_ARM
#define XINF            "\000\000\000\000\000\000\360\177"
#define XNAN            "\000\000\000\000\000\000\370\177"
#endif

#if SY_WASM
#define XINF            "\000\000\000\000\000\000\360\177"
#define XNAN            "\000\000\000\000\000\000\370\377"
#endif

#if C_LE
#ifndef XINF
#define XINF            "\000\000\000\000\000\000\360\177"
#define XNAN            "\000\000\000\000\000\000\370\377"
#endif
#endif

#ifndef XINF
#define XINF            "\177\360\000\000\000\000\000\000"
#define XNAN            "\177\370\000\000\000\000\000\000"
#endif


#ifndef PI
#define PI              ((D)3.14159265358979323846)
#endif
#define P2              ((D)6.28318530717958647693)
#ifndef OVERFLOW
#define OVERFLOW        ((D)8.988465674311578e307)
#endif
#ifndef UNDERFLOW
#define UNDERFLOW       ((D)4.450147717014403e-308)
#endif
// RESTRICT causes the compiler to generate better code by assuming no overlap of regions pointed to by pointers
// We use RESTRICT for routines that operate in-place on an argument.  This is strictly speaking a violation of the rule,
// but normally something like *z = *x + *y will not cause trouble because there is no reason to refetch an input after
// the result has been written.  On 32-bit machines, registers are so short that sometimes the compilers refetch an input
// after writing to *z, so we don't turn RESTRICT on for 32-bit
#if defined(MMSC_VER)
// RESTRICT is an attribute of a pointer, and indicates that no other pointer points to the same area
#define RESTRICT __restrict
// RESTRICTF is an attribute of a function, and indicates that the object returned by the function is not aliased with any other object
#define RESTRICTF __declspec(restrict)
#define PREFETCH(x) _mm_prefetch((x),_MM_HINT_T0)
#define PREFETCH2(x) _mm_prefetch((x),_MM_HINT_T1)   // prefetch into L2 cache but not L1
#define PREFETCHW(x) PREFETCH(x) 
#define PREFETCHNTA(x) _mm_prefetch((x),_MM_HINT_NTA)
#elif defined(__GNUC__)
#define RESTRICT __restrict
#define RESTRICTF __attribute__((malloc))
#define PREFETCH(x) __builtin_prefetch(x,0,3)
#define PREFETCH2(x) __builtin_prefetch((x),0,2)   // prefetch into L2 cache but not L1
#define PREFETCHW(x) __builtin_prefetch(x,1,3)   // przefetch for write
#define PREFETCHNTA(x) __builtin_prefetch(x,0,0)  // non-temporal prefetch
#else
#define RESTRICT
#define RESTRICTF
#define PREFETCH(x)
#define PREFETCH2(x)
#define PREFETCHW(x)
#define PREFETCHNTA(x)
#endif

#ifdef __MINGW32__
#ifndef _SW_INVALID
#define _SW_INVALID    0x00000010 /* invalid */
#endif
#ifndef _EM_ZERODIVIDE
#define _EM_ZERODIVIDE  0x00000008
#endif
#define EM_INVALID    _SW_INVALID
#define EM_ZERODIVIDE _EM_ZERODIVIDE
#if defined(__STRICT_ANSI__)
extern int __cdecl _isnan (double);
extern unsigned int __cdecl _clearfp (void);
#endif
#ifndef _MAX_PATH
#ifdef PATH_MAX
#define _MAX_PATH  PATH_MAX
#else
#define _MAX_PATH  (260)
#endif
#endif
#endif

#if SY_WIN32
struct jtimespec { long long tv_sec, tv_nsec; };
struct jtimeval { long long tv_sec, tv_usec; };
struct jtimezone { int tz_minuteswest, tz_dsttime; };
int jgettimeofday(struct jtimeval*, struct jtimezone*);
#else
#include <sys/time.h>
#include <time.h>
#define jtimespec timespec
#define jtimeval timeval
#define jtimezone timezone
#define jgettimeofday gettimeofday
#endif
struct jtimespec jmtclk(void); //monotonic clock.  Intended rel->abs conversions when sleeping; has poor granularity and slow on windows
struct jtimespec jmtfclk(void); //'fast clock'; maybe less inaccurate; intended for timed busywaiting

#if SY_64
#if defined(MMSC_VER)  // SY_WIN32
// RESTRICTI (for in-place) is used for things like *z++=*x++ - *y++;  Normally you wouldn't store to a z unless you were done reading
// the x and y, so it would be safe to get the faster loop that RESTRICT generates, even though strictly speaking if x or y is the
// same address as z the terms of the RESTRICT are violated.  But on 32-bit machines, registers are so tight that sometimes *z is used
// as a temp, which means we can't take the liberties there
#define RESTRICTI // __restrict don't take chances
#endif
#ifdef __GNUC__
#define RESTRICTI // __restrict  don't take chances
#endif
#endif  // SY_64

#ifndef RESTRICT
#define RESTRICT
#endif
#ifndef RESTRICTF
#define RESTRICTF
#endif
#ifndef RESTRICTI
#define RESTRICTI
#endif
// If PREFETCH is not defined, we won't generate prefetch instrs

// If the user switch C_NOMULTINTRINSIC is defined, suppress using it
#ifdef C_NOMULTINTRINSIC
#define C_USEMULTINTRINSIC 0
#else
#define C_USEMULTINTRINSIC 1
#endif

// disable C_USEMULTINTRINSIC if un-available
#if C_USEMULTINTRINSIC
#if !defined(MMSC_VER)
#if defined(__clang__)
#if !__has_builtin(__builtin_smul_overflow)
#undef C_USEMULTINTRINSIC
#define C_USEMULTINTRINSIC 0
#endif
#elif __GNUC__ < 5
#undef C_USEMULTINTRINSIC
#define C_USEMULTINTRINSIC 0
#endif
#endif
#endif

#if !SY_64 && defined(__GNUC__) && !defined(__clang__)
#if __GNUC__ < 5
#define __builtin_add_overflow(a,b,c) ({int64_t s=(int64_t)(a)+(int64_t)(b); *(c)=(long)s; (s<INT_MIN||s>INT_MAX);})
#define __builtin_sub_overflow(a,b,c) ({int64_t s=(int64_t)(a)-(int64_t)(b); *(c)=(long)s; (s<INT_MIN||s>INT_MAX);})
#define __builtin_mul_overflow(a,b,c) ({int64_t s=(int64_t)(a)*(int64_t)(b); *(c)=(long)s; (s<INT_MIN||s>INT_MAX);})
#endif
#endif

#if defined(__clang__) && ( (__clang_major__ > 3) || ((__clang_major__ == 3) && (__clang_minor__ > 5)))
/* needed by clang newer versions, no matter double_trick is inline asm or not */
#define NOOPTIMIZE __attribute__((optnone))
#elif __GNUC__ > 4 || (__GNUC__ == 4 && (__GNUC_MINOR__ > 3))
#define NOOPTIMIZE __attribute__((optimize("O0")))
#else
#define NOOPTIMIZE
#endif

#define NALP            256             /* size of alphabet                */
#define NETX            2000            /* size of error display buffer    */
#define NPP             40              /* max value for quad pp           */
#define NPATH           1024            /* max length for path names,      */
                                        /* including trailing 0 byte       */
// Now we are trying to watch the C stack directly

// The named-call stack is used only when there is a locative, EXCEPT that after a call to 18!:4 it is used until the function calling 18!:4 returns.
// Since startup calls 18!:4 without a name, we have to allow for the possibility of deep recursion in the name stack.  Normally only a little of the stack is used
#if defined(CSTACKSIZE)  // some builds explicitly override the stacksize
#if !defined(CSTACKRESERVE)
#error CSTACKSIZE and CSTACKRESERVE must be defined together
#endif
#else
#if defined(_WIN32)
#define CSTACKSIZE      (SY_64?12009472:1015808)  // size we allocate in the calling function, aligned to 16k system page size  9961472 for 10MB
#else
#if (defined(ANDROID) && !defined(__LP64__)) || (defined(__OpenBSD__) && defined(__aarch64__))
#define CSTACKSIZE      (SY_64?4194304:1015808)  // OS default stack size 4MB, aligned to 16k system page size
#else
#define CSTACKSIZE      (SY_64?7946240:1015808)  // OS default stack size 8MB, aligned to 16k system page size
#endif
#endif
#define CSTACKRESERVE   (SY_64?200000:10000)  // amount we allow for slop before we sample the stackpointer, and after the last check
#endif
#define CSTACKDEBUGRESERVE (CSTACKRESERVE>>1)   // minimum to allow for debugger
//The named-function stack is intelligent
// and stacks only when there is a locale change or deletion; it almost never limits unless locatives are used to an extreme degree.
// The depth of the C stack will normally limit stack use.
#define NFCALL          (1000L)      // call depth for named calls, not important.  Must fit into an S

// start and length for the stored vector of ascending integers
#define IOTAVECBEGIN (-20)
#define IOTAVECLEN 400   // must be >= 256 so all memsets can be sourced from here

// modes for indexofsub()
#define IIOPMSKX        5  // # bits of flags
#define IIOPMSK         (BIT(IIOPMSKX)-1)     // operation bits.  INTER also uses bit 3, which is included as a modifier in the switches
#define IIDOT           0x00        // IIDOT and IICO must be 0-1
#define IICO            0x01
#define INUBSV          0x02   // BIT arrays INUBSV-INUBI init to 1 to that out-of-bounds in LESS keeps the value
#define ILESS           0x03   // -.
#define INUB            0x04   // ~.    NUB must be paired with NUBI
#define INUBI           0x05   // I.@:~:
#define IEPS            0x06   // BIT arrays IEPS and above init to 0 so out-of-bounds means not included
// the I...EPS values below are wired into the function table at the end of vcompsc.c, where they are combined with a comparison
#define II0EPS          0x07  // i.&0@:e.   this must come first; others base on it
#define II1EPS          0x08  // i.&1@:e.
#define IJ0EPS          0x09  // i:&0@:e.
#define IJ1EPS          0x0a  // i:&1@:e.
#define ISUMEPS         0x0b  // +/@:e.
#define IANYEPS         0x0c  // +./@:e.
#define IALLEPS         0x0d  // *./@:e.
#define IIFBEPS         0x0e   // I.@e.
#define IFORKEY         0x0f  // special key support: like i.~, but add # values mapped to the index, and return #unique values in AM
#define IINTER          0x10  // ([ -. -.)   LSBs cause BIT arrays to init to 0 meaning 'don't keep'
#define INUBIP          0x14  // ~. inplace  LSBs cause BIT arrays to init to 1
#define IIMODFIELD      ((I)7<<IIOPMSKX)  // bits used to indicate processing options
#define IIMODPACKX      5  // must not exceed 5 since used in a shift
#define IIMODPACK       (((I)1)<<IIMODPACKX)  // modifier for type.  (small-range search except i./i:) In IIDOT/IICO, indicates reflexive application.  In others, indicates that the
                              // bitmask should be stored as packed bits rather than bytes
#define IIMODREFLEXX    5   // overlaps IIMODPACK; OK because reflexive i./i: needs to know where the match was & can't use bitmask
#define IIMODREFLEX     (((I)1)<<IIMODREFLEXX)  // (small-range i. and i:) this is i.~/i:~ (hashing) this is i.~/i:~/~./~:/I.@:~.
#define IIMODFULLX      6
#define IIMODFULL       (((I)1)<<IIMODFULLX)  // (small-range search) indicates that the min/max values cover the entire range of possible inputs, so no range checking is required.  Always set for hashing
#define IIMODBASE0X     7
#define IIMODBASE0      (((I)1)<<IIMODBASE0X)  // set in small-range i./i: (which never use BITS) to indicate that the hashtable starts at index 0 and has m in the place of unused indexes.  Set in hashing always, with same meaning
#define IIMODBITSX      8
#define IIMODBITS       (((I)1)<<IIMODBITSX)  // set if the hash field stores bits rather than indexes.  Used only for small-range and not i./i:.  IIMODPACK qualifies this, indicating that the bits are packed
#define IIMODFORCE0X    9
#define IIMODFORCE0     (((I)1)<<IIMODFORCE0X)  // set to REQUIRE a (non-bit) allocation to reset to offset 0 and clear
#define IPHCALCX        10
#define IPHCALC         (((I)1)<<IPHCALCX)   // set when we are calculating a prehashed table
#define IINOTALLOCATEDX  11
#define IINOTALLOCATED  (((I)1)<<IINOTALLOCATEDX)  // internal flag, set when the block has not been allocated
#define IIOREPSX        12
#define IIOREPS         (((I)1)<<IIOREPSX)  // internal flag, set if mode is i./i:/e./key, but not if prehashing
#define IREVERSEDX      13
#define IREVERSED       (((I)1)<<IREVERSEDX)   // set if we have decided to reverse the hash in a small-range situation
#define IPHOFFSETX      14
#define IPHOFFSET       (((I)1)<<IPHOFFSETX)              /* offset for prehashed versions - set when we are using a prehashed table   */
#define IPHIDOT         (IPHOFFSET+IIDOT)
#define IPHICO          (IPHOFFSET+IICO)
#define IPHEPS          (IPHOFFSET+IEPS)
#define IPHI0EPS        (IPHOFFSET+II0EPS)
#define IPHI1EPS        (IPHOFFSET+II1EPS)
#define IPHJ0EPS        (IPHOFFSET+IJ0EPS)
#define IPHJ1EPS        (IPHOFFSET+IJ1EPS)
#define IPHSUMEPS       (IPHOFFSET+ISUMEPS)
#define IPHANYEPS       (IPHOFFSET+IANYEPS)
#define IPHALLEPS       (IPHOFFSET+IALLEPS)
#define IPHIFBEPS       (IPHOFFSET+IIFBEPS)
#define IPHINTER        (IPHOFFSET+IINTER)
#define ISFUX           15
#define ISFU            (((I)1)<<ISFUX)  // i.!.1 - sequential file update

#if C_AVX2   // _mm_round_pd requires sse4.1, mm256 needs avx
#define jceil(x) _mm256_cvtsd_f64(_mm256_round_pd(_mm256_set1_pd(x),(_MM_FROUND_TO_POS_INF |_MM_FROUND_NO_EXC)))   // ugly but clang understands
#define jfloor(x) _mm256_cvtsd_f64(_mm256_round_pd(_mm256_set1_pd(x),(_MM_FROUND_TO_NEG_INF |_MM_FROUND_NO_EXC)))
#define jround(x) _mm256_cvtsd_f64(_mm256_round_pd(_mm256_set1_pd(x),(_MM_FROUND_TO_NEAREST_INT |_MM_FROUND_NO_EXC)))
#else
#define jceil(x) ceil(x)
#define jfloor(x) floor(x)
#define jround(x) floor(0.5+(x))  // for paranoid compatibility with earlier versions
#endif


#define BB              8      /* # bits in a byte */
#define LGBB 3    // lg(BB)
#if SY_64
#define BW              64     /* # bits in a word */
#define LGSZI 3    // lg(#bytes in an I)
#define LGSZE 4   // lg(#bytes in an E)
#else
#define BW              32
#define LGSZI 2
#endif
#define LGBW (LGSZI+LGBB)  // lg (# bits in a word)

// nominal cache sizes for current processors
#define L1CACHESIZE (((I)1)<<16) // 32k
#define L2CACHESIZE (((I)1)<<20) // 1m
#define L3CACHESIZE (((I)1)<<22) // 4m

#define TOOMANYATOMSX 47  // more atoms than this is considered overflow (64-bit).  i.-family can't handle more than 2G cells in array.

#define MINVIRTSIZE(t) ((t)&DIRECT?32:2)   // t is type; result min len that is enough to create a virtual block.  must have this many atoms to be virtual.  This is just a suggestion, and not honored everywhere
   // Whether we should use a virtual is a tricky question.  Surely, if the argument is big, since we may save a large indexed copy.
   // If the argument is small, the virtual is still better if it doesn't have to be realized; but it might be
   // realized in effect if it is unavailable for inplacing.  An indirect should usually be virtualized to save ra/fa on individual blocks
   // It would be good if we could know if the result is going to be assigned, perhaps jt->zombieval=1.  We could
   // suppress the virtual then.
   // The thresholds above suggest that a ra/fa of the backer takes as long as copying 32 atoms.

// Debugging options

// #undef MEMAUDIT
// #define MEMAUDIT 0x3e   // test = decimal 46
// Use MEMAUDIT to sniff out errant memory alloc/free
#ifndef MEMAUDIT
#define MEMAUDIT 0x00               // Bitmask for memory audits:
//        1:  make sure  headers match pool#
//        2:  full audit of tpush/tpop (ignored in J32)
//            detect double-frees before they happen,
//            at the time of the erroneous tpush
//            9!:57 enable/disable tstack auditing
//        4:  write garbage to memory before we free it (except reserved area)
//            4+1 is special, used for chasing down multithreading problems
//        8:  fill block with other garbage after we allocate it
//     0x10:  (or 16) audit freelist at every alloc/free
//            (starting after you have run 9!:_5 (1) to turn it on)
//     0x20:  audit freelist at end of every sentence regardless of 9!:_5
//     0x40:  enable guard blocks (libgmp mallocs only)
//
// Thus 1+4+8 (or 13 or 0xD) will verify that there are no blocks
// being used after they are freed, or freed prematurely. If you
// get a wild free, turn on bit 0x2. 2 will detect double-frees
// before they happen, at the time of the erroneous tpush
#endif
#define MEMAUDITPCALLENABLE 1     // expression for enabling stack auditing - enable auditing when true and enabled by MEMAUDIT&0x20 || jt->peekdata
#ifndef AUDITEXECRESULTS
#define AUDITEXECRESULTS 0    // When set, we go through all execution results to verify recursive and virtual bits are OK, and m nonzero if AC<0
   // Set to 2 to performs scheck on all sparse blocks.  This causes failures in tests that check memory usage
#endif
#ifndef FORCEVIRTUALINPUTS
#define FORCEVIRTUALINPUTS 0  // When 1 set, we make all non-inplaceable noun inputs to executions VIRTUAL.  Tests should still run
#endif
                           // When 2 set, make all outputs from RETF() virtual.  Tests for inplacing will fail; that's OK if nothing crashes
#ifndef NAMETRACK
#define NAMETRACK 0  // turn on to define trackinfo in unquote, xdefn, line.  This makes some tests fail because we use etx as a workarea.
#endif
// set FINDNULLRET to trap when a routine returns 0 without having set an error message
#ifndef FINDNULLRET
#define FINDNULLRET 0
#endif
#ifndef CRASHLOG
#define CRASHLOG 0     // set to allow writing to crashlog
#endif

#ifndef MEMHISTO
#define MEMHISTO 0       // set to create a histogram of memory requests, interrogated by 9!:54/9!:55
#endif

#define ANASARGEEMENT 0 // set to check whether or not AN() is equal to */AS()

#define MAXTHREADS 63    // maximum number of tasks running at once, including the master thread.   System lock polls every thread, allocated or not, which is the only real limit on size.  Unactivated
                       // threads will be paged out.
#define MAXTHREADSRND 64  // MAXTHREADS+1, rounded up to power-of-2 bdy to get the the JST block aligned on a multiple of its size.  The JTT blocks come after the JTT block, which has the same size
#if MAXTHREADS>255
#define WLOCKBIT 0x8000  // the LSB of the part of a 16-bit lock used for write locks.
#else
#define WLOCKBIT 0x100  // With <256 threads, we split the lock into 2 8-bit sections so we can use LOCK XADD instructions
#endif

#define MAXTHREADPOOLS 8  // max # thread pools supported
#define MAXTHREADSINPOOL 63  // Max threads in a single pool.  The low bits of the task pointer are used as a lock, so that code will have to be rewritten if MAXTHREADSINPOOL>63 (which is the allocation boundary for the
                       // task block).  As of now, this limit is immaterial, because every thread in the system might choose to start a job on a single threadpool, which limits the total number of threads to 63.  But
                       // we could force job/task/thread creators to serialize on a lock, which would limit the number of waits from outside the pool to 1, and then we could have more threads total as long as
                       // the number in a single pool is limited

// tpop stack is allocated in units of NTSTACK, but processed in units of NTSTACKBLOCK on an NTSTACKBLOCK boundary to reduce waste in each allocation.
// If we audit execution results, we use a huge allocation so that tpop pointers can be guaranteed never to need a second one, & will thus be ordered
#define NTSTACK         BIT(AUDITEXECRESULTS?24:14)          // number of BYTES in an allocated block of tstack - pointers to allocated blocks - allocation is bigger to leave this many bytes on boundary
#define NTSTACKBLOCK    2048            // boundary for beginning of stack block

// xdefn frees memory at the end of a sentence.  Well-written verbs (including anything that runs EPILOG) clean up their own mess.  The stack might contain only the result, or even be
// empty (most commonly after a final local assignment). To reduce
// tpop overhead, we allow a few blocks to stay unfreed before we force a tpop.  BUT if a public value or a global assigned from a private value is not tpopped it is ineligible for inplacing, so we pop all B blocks.
#define TPOPSLACKB 0  // number of stacked blocks to allow before we tpop them (in jtxdefn) - 0 means tpop unless stack empty - for B blocks
#define TPOPSLACKT 2  // number of stacked blocks to allow before we tpop them (in jtxdefn) - 0 means tpop unless stack empty - for T blocks

#define CWMAX 32766  // max # control words in an explicit defn.  Must fit in signed 15-bit value because we complement it in storage
#define SWMAX 32767   // max # words in a sentence
#define EXPWMAX 16777215  // max # words in an explicit defn

// flags for jteformat
#define EMSGE 0xff  // the error-code part
#define EMSGNOEVM 0x200  // set to suppress moving the terse message
#define EMSGLINEISA 0x400  // line contains A block for message (otherwise it points to string if any and info has the length of the string)
#define EMSGCXINFO 0x800  // info contains line#/col# of error
#define EMSGSPACEAFTEREVM 0x1000 // set if terse message should be followed by a space
#define EMSGLINEISTERSE 0x2000 // set if line has the text for the terse message (13!:8)
#define EMSGLINEISNAME 0x4000 // set if line has the name to use in place of jt->curname
#define EMSGFROMPYX 0x8000  // set if this error is being copied from a pyx (it can't be analyzed, and it should be marked specially
#define EMSGNOEFORMAT 0x10000  // set if this error should not be passed to eformat for processing
#define EMSGINVCHAR 0x20000  // set to append 'invalid char' to msg
#define EMSGINVINFL 0x40000  // set to append 'invalid inflection' to msg
#define EMSGNOMSGLINE 0x80000  // set to append 'invalid inflection' to msg

#ifndef PYXES
#if SY_64
#define PYXES 1
#else
#define PYXES 0
#endif
#endif

// if we are not multithreading, report the master thread only
#if !PYXES
#if !defined(__OpenBSD__)
#undef MAXTHREADS
#define MAXTHREADS 1  // override to no tasks if no pyxes
#endif
#endif
#if defined(ANDROID) && defined(__x86_64__)
#undef MAXTHREADS
#define MAXTHREADS 1  // workaround for android x86_64
#endif

#if PYXES
#define YIELD sched_yield();  // if we are spinning on other threads, give them a chance to run in case they might be on this core
#define REPATGCLIM 0x100000   // When this many bytes have been repatriated to a thread, call a GC in that thread
#define REPATOLIM (REPATGCLIM/32) // When an outgoing repatriation queue contains this many bytes, flush it
#else
// if we are not multithreading, we replace the atomic operations with non-atomic versions
#define YIELD ;   // if no other processes, no reason to delay
#define __atomic_store_n(aptr,val, memorder) (*aptr=val)
#define __atomic_load_n(aptr, memorder) *aptr
#if defined(__clang__) || __GNUC__ > 4 || (__GNUC__ == 4 && (__GNUC_MINOR__ > 8))
#define __atomic_compare_exchange_n(aptr, aexpected, desired, weak, success_memorder, failure_memorder) (*aptr=desired,1)
#define __atomic_exchange_n(aptr, val, memorder) ({__auto_type rrres=*aptr; *aptr =val; rrres;})
#define __atomic_fetch_or(aptr, val, memorder)   ({__auto_type rrres=*aptr; *aptr|=val; rrres;})
#define __atomic_fetch_sub(aptr, val, memorder)  ({__auto_type rrres=*aptr; *aptr-=val; rrres;})
#define __atomic_fetch_add(aptr, val, memorder)  ({__auto_type rrres=*aptr; *aptr+=val; rrres;})
#define __atomic_fetch_and(aptr, val, memorder)  ({__auto_type rrres=*aptr; *aptr&=val; rrres;})
#else
#define __atomic_compare_exchange_n(aptr, aexpected, desired, weak, success_memorder, failure_memorder) (*aptr=desired,1)
#define __atomic_exchange_n(aptr, val, memorder) ({I rrres=(intptr_t)*aptr; *aptr=val; rrres;})
#define __atomic_fetch_or(aptr, val, memorder) ({I rrres=(intptr_t)*aptr; *aptr|=val; rrres;})
#define __atomic_fetch_sub(aptr, val, memorder) ({I rrres=(intptr_t)*aptr; *aptr-=val; rrres;})
#define __atomic_fetch_add(aptr, val, memorder) ({I rrres=(intptr_t)*aptr; *aptr+=val; rrres;})
#define __atomic_fetch_and(aptr, val, memorder) ({I rrres=(intptr_t)*aptr; *aptr&=val; rrres;})
#endif
#define __atomic_add_fetch(aptr, val, memorder) (*aptr+=val)
#define __atomic_sub_fetch(aptr, val, memorder) (*aptr-=val)
#define __atomic_and_fetch(aptr, val, memorder) (*aptr&=val)
#define REPATGCLIM 0   // no repat
#endif
//convenient abbreviations
#define casa(p,e,d) __atomic_compare_exchange_n(p,e,d,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED)
#define cass(p,e,d) __atomic_compare_exchange_n(p,e,d,0,__ATOMIC_SEQ_CST,__ATOMIC_SEQ_CST)
#define aadd(p,v) __atomic_fetch_add(p,v,__ATOMIC_ACQ_REL)
#define adda(p,v) __atomic_add_fetch(p,v,__ATOMIC_ACQ_REL)
#define lda(p) __atomic_load_n(p,__ATOMIC_ACQUIRE)
#define lds(p) __atomic_load_n(p,__ATOMIC_SEQ_CST)
#define sta(p,v) __atomic_store_n(p,v,__ATOMIC_RELEASE) //technically not 'a'
#define sts(p,v) __atomic_store_n(p,v,__ATOMIC_SEQ_CST)
#define xchga(p,n) __atomic_exchange_n(p,n,__ATOMIC_ACQ_REL)

#ifndef SUPPORT_AFFINITY   // 1 iff the OS supports the pthreads call sched_setaffinity() and sched_getaffinity()
#if PYXES && !defined(__OpenBSD__) && !(defined(__linux__) && !defined(__GLIBC__) && !defined(ANDROID))  // not musl, which has no pthread_attr_setaffinity_np
#if (defined(_WIN32) && defined(PTHREADS4WSRC)) || !(defined(_WIN32) && defined(__MINGW32__))
#define SUPPORT_AFFINITY 1
#else
#define SUPPORT_AFFINITY 0
#endif
#else
#define SUPPORT_AFFINITY 0
#endif
#endif


// Tuning options for cip.c
// #define DCACHED_THRES  (64*64*64)    // when m*n*p less than this in a single thread use blocked; when higher, use cached
#if SY_64
// cachedmmult accuracy issue
#define DCACHED_THRES  (10*10*10)      // when m*n*p less than this, don't even look for multithreads; use blocked
#else
#define DCACHED_THRES  (24*24*24)      // when m*n*p less than this, don't even look for multithreads; use blocked
#endif
#if defined(_WIN32) && PYXES
#define IGEMM_THRES  (400*400*400)   // when m*n*p less than this use cached; when higher, use BLAS
#define DGEMM_THRES  (400*400*400)   // when m*n*p less than this use cached; when higher, use BLAS   _1 means 'never'
#define ZGEMM_THRES  (400*400*400)   // when m*n*p less than this use cached; when higher, use BLAS
#else
#define IGEMM_THRES  DCACHED_THRES     // when m*n*p less than this use cached; when higher, use BLAS
#define DGEMM_THRES  DCACHED_THRES     // when m*n*p less than this use cached; when higher, use BLAS   0 means 'always'
#define ZGEMM_THRES  DCACHED_THRES     // when m*n*p less than this use cached; when higher, use BLAS   0 means 'always'
#endif

// prompt strings for jtgets()
#define GETSPROMPT "   "   // 3 spaces
#define GETSSUSPEND "      "   // 6 spaces in suspension
#define GETSKBD "\000\000"  // 00 - 1!:1]1 prompt from keyboard, which does some edits
#define GETSXDEF "\000\001"  // 01 - m : 0 suppress edits

#ifdef __x86_64__
#define FAST_AADD 1
#else
#define FAST_AADD 0
#endif

#define ADDBYTESINI1(t) (t=(t&ALTBYTES)+SHMSK(t,8,ALTBYTES)) // sig in 01ff01ff01ff01ff, then xxxxxxxx03ff03ff, then xxxxxxxxxxxx07ff, then 00000000000007ff
#if BW==64
#define ALTBYTES 0x00ff00ff00ff00ffLL
#define ALTSHORTS 0x0000ffff0000ffffLL
// t has totals per byte-lane, result combines them into single total.  t must be an lvalue
#define ADDBYTESINIn(t) (t = (t>>32) + t, t = (t>>16) + t, t&=0xffff) // sig in 01ff01ff01ff01ff, then xxxxxxxx03ff03ff, then xxxxxxxxxxxx07ff, then 00000000000007ff
#define VALIDBOOLEAN 0x0101010101010101LL   // valid bits in a Boolean
#else
#define ALTBYTES 0x00ff00ffLL
#define ALTSHORTS 0x0000ffffLL
#define ADDBYTESINIn(t) (t = (t>>16) + t, t&=0xffff) // sig in 01ff01ff, then xxxx03ff, then 000003ff
#define VALIDBOOLEAN 0x01010101   // valid bits in a Boolean
#endif
#define VALIDBOOLEAN8 (UI8)0x0101010101010101LL   // valid bits in an 8-byte Boolean
#define ADDBYTESINI(t) (ADDBYTESINI1(t) , ADDBYTESINIn(t)) // sig in 01ff01ff, then xxxx03ff, then 000003ff
#define BOOLEANSIGN (VALIDBOOLEAN<<(BB-1))

// macros for bit testing
#define SGNIF(v,bitno) ((I)(v)<<(BW-1-(bitno)))  // Sets sign bit if the numbered bit is set
#define SGNIF4(v,bitno) ((I4)(v)<<(32-1-(bitno)))  // Sets sign bit if the numbered bit is set, in an I4
#define SGNONLYIF(v,bitno) (((v)>>(bitno))<<(BW-1))  // Sets sign bit if the numbered bit is set, clears all other bits
#define SGNIFNOT(v,bitno) (~SGNIF((v),(bitno)))  // Clears sign bit if the numbered bit is set
#define REPSGN(x) ((I)(x)>>(BW-1))  // replicate sign bit of x to entire word
#define REPSGN4(x) ((I4)(x)>>(32-1))  // replicate sign bit of x to entire I4 - x is forced to I4
#define REPSGNL(x) ((IL)(x)>>(64-1))  // replicate sign bit of x to entire IL
#define SGNTO0(x) ((UI)(x)>>(BW-1))  // move sign bit to bit 0, clear other bits
#define SGNTO0US(x) ((US)(x)>>(16-1))  // move sign bit to bit 0, clear other bits

#define A0              0   // a nonexistent A-block
#define ABS(a)          (0<=(a)?(a):-(a))  // use for FL or INT that cannot contain IMIN
#define ABSOFLO(a,o) (unlikely(a==IMIN)?(o):ABS(a))   // use to provide value when arg is IMIN
#define ABSUI(a) (((UI)(a)^REPSGN(a))-(UI)REPSGN(a))   // ABS(I), producing UI
#define ABSUI4(a) (((UI4)(a)^REPSGN4(a))-(UI4)REPSGN4(a))   // ABS(I), producing UI
#include "jr0.h" // moved to jr0.h: R0, ASSERT(b,e), ASSERTF(b,e,s...), ASSERTSUFF(b,e,suff), ASSERTGOTO(b,e,lbl), ASSERTTHREAD(b,e), ASSERTD(b,s), ASSERTMTV(w), ASSERTN(b,e,nm), ASSERTNGOTO(b,e,nm,lbl), ASSERTPYX(e,line), ASSERTSYSCOMMON(b,s,stmt),
// ASSERTSYS(b,s), ASSERTSYSGOTO(b,s,lbl), ASSERTSYSV(b,s,stmt), ASSERTW(b,e), ASSERTWR(c,e)

// Avoid call to memcmp to save registers
#if C_AVX2 || EMU_AVX2
// verify that shapes *x and *y match for l axes using AVX for rank<vector size, loop otherwise
// Strains to stay in 3 registers
#define TESTAGREE(x,y,l) \
 ({I *aaa=(x), *aab=(y); I aai=(l); __m256i aaaa,aaab,aaam; \
  if(likely(aai<=NPAR) || /* normal case of small rank */ \
   ({ aaam=_mm256_setone_epi64(); /* start testing all words */ \
   NOUNROLL do{ /* test larger ranks, aborting on error, which test we will repeat */ \
    aaaa=_mm256_loadu_si256((__m256i *)&aaa[aai-NPAR]); aaab=_mm256_loadu_si256((__m256i *)&aab[aai-NPAR]); \
    if(!_mm256_testz_si256(_mm256_xor_si256(aaaa,aaab),aaam))break; \
   }while((aai-=NPAR)>NPAR); \
   aai; \
  })<=NPAR){aaaa=_mm256_loadu_si256((__m256i *)(aaa+aai-NPAR)); aaab=_mm256_loadu_si256((__m256i *)(aab+aai-NPAR)); aaam=_mm256_loadu_si256((__m256i*)(validitymask+NPAR+aai));}  /* start of compare, under mask */ \
 \
  _mm256_testz_si256(_mm256_xor_si256(aaaa,aaab),aaam); /* test result is 1 if all match */ \
 })
// set r nonzero if a value in x shape is bigger than corresponding one in y shape
#define TESTXITEMSMALL(r,x,y,l) \
 {I *aaa=(x), *aab=(y); I aai=(l); \
  if(likely(aai<=NPAR)){ \
   r=!(_mm256_testz_si256(_mm256_cmpgt_epi64(_mm256_loadu_si256((__m256i *)(aaa+aai-NPAR)),_mm256_loadu_si256((__m256i *)(aab+aai-NPAR))),_mm256_loadu_si256((__m256i*)(validitymask+NPAR+aai)))); /* test result is 1 if all match */ \
  }else{NOUNROLL do{--aai; r=0; if(unlikely(aaa[aai]>aab[aai])){r=1; break;}}while(aai);} \
 }
#else
#define TESTAGREE(x,y,l) \
 ({I *aaa=(x), *aab=(y); I aai=(l); \
 NOUNROLL for(;aai>0;--aai)if(aaa[aai-1]!=aab[aai-1])break; \
 aai==0;  /* return 1 if all matched */ \
 })

#define TESTXITEMSMALL(r,x,y,l) \
 {I *aaa=(x), *aab=(y); I aai=(l); r=0; \
  DONOUNROLL(l, if(unlikely(aaa[i]>aab[i])){r=1;break;}) \
 }
#endif
#define ASSERTAGREECOMMON(x,y,l,ASTYPE) ASTYPE(TESTAGREE(x,y,l),EVLENGTH)
#define ASSERTAGREE(x,y,l) ASSERTAGREECOMMON(x,y,l,ASSERT)
#define ASSERTAGREESEGFAULT (x,y,l) {I *aaa=(x), *aab=(y), aai=(l)-1; do{aab=aai<0?aaa:aab; if(aaa[aai]!=aab[aai])SEGFAULT; --aai; aab=aai<0?aaa:aab; if(aaa[aai]!=aab[aai])SEGFAULT; --aai;}while(aai>=0); }
// BETWEENx requires that lo be <= hi
#define BETWEENC(x,lo,hi) ((UI)(((I)x)-(lo))<=(UI)((hi)-(lo)))   // x is in [lo,hi]
#define BETWEENO(x,lo,hi) ((UI)(((I)x)-(lo))<(UI)((hi)-(lo)))   // x is in [lo,hi)
#define BIT(n) ((I)1<<(n))    // I value with bit n set
#define BIT8(n) ((I8)1<<(n))    // I8 value with bit n set
// The Bloom filter is n bits per hashchain for a locale.  Because the locales have so many hashchains currently, we will use just 1 bit
// per chain.  These bits appear immediately after the chains themselves so that a few cachelines will suffice for any number of names in z that are to be skipped
#define BLOOMBASE(l) (C*)(SYMBAV0(l)+AN(l))   // start of the Bloom filter for locale l, 1 bit per chain including SYMLINFO
#define BLOOMLEN(l) ((((UI)AN(l)+sizeof(LX)*BB-1)/(sizeof(LX)*BB))*sizeof(LX))  // length of Bloom filter in bytes
#define BLOOMTEST(b,c) ((b)[(c)>>LGBB]&(1<<((c)&(BB-1))))   // is Bloom bit c set in b?  If so, name might be in the chain
#define BLOOMSET(b,c) ((BLOOMTEST(b,c)==0)?((b)[(c)>>LGBB]|=(1<<((c)&(BB-1)))):0)   // set Bloom bit c in b.  Requires write lock on the locale.  Don't write if set, to avoid thrashing the mask.  Questionable, since we are writing to an undefined name here
#define BLOOMCLEAR(l) mvc(BLOOMLEN(l),BLOOMBASE(l),MEMSET00LEN,MEMSET00) // reset Bloom filter to 0s
#define BLOOMFILL(l) {((LX*)BLOOMBASE(l))[0]=-1; if(unlikely((UI)AN(l)>sizeof(LX)*BB))memset(BLOOMBASE(l),0xff,BLOOMLEN(l));} // reset Bloom filter to 1s (for local table) - usually with 1 store (if <=32 chains)
// test for equality of 2 8-bit values simultaneously
#define BOTHASUS(x,y) (((US)(C)(x)<<8)+(US)(C)(y))
#define BOTHEQ8(x,y,X,Y) ( BOTHASUS(x,y) == BOTHASUS(X,Y) )
#define BOTHEQUS(x,y,us) ( BOTHASUS(x,y) == us )
#define CCOMMON(x,pref,err) ({A res=(x); pref if(unlikely((AT(res)&PYX+VERB)!=0)){if(unlikely((res=jtpyxgerval(jt,res))==0))err;} res; })   // extract & resolve contents; execute err if error in resolution  x may have side effects
     // since most uses of contents check the type first, it would be good to have the type loaded at any finish.  But the compiler doesn't do that.
#if PYXES
#define CCOMMONPYX(x,pref,err) ({A res=(x); pref if(unlikely((AT(res)&PYX)!=0)){if(unlikely((res=jtpyxgerval(jt,res))==0))err;} res; })   // extract & resolve contents; execute err if error in resolution  x may have side effects
#define READLOCK(lock) {S prev; if(unlikely(((prev=__atomic_fetch_add(&lock,1,__ATOMIC_ACQ_REL))&(S)-WLOCKBIT)!=0))readlock(&lock,prev);}
#define READUNLOCK(lock) __atomic_fetch_sub(&lock,1,__ATOMIC_ACQ_REL);  // decrement the read bits
#if WLOCKBIT==0x8000
#define WRITELOCK(lock)  {S prev; if(unlikely((prev=__atomic_fetch_or(&lock,(S)WLOCKBIT,__ATOMIC_ACQ_REL))!=0))writelock(&lock,prev);}
#else
#define WRITELOCK(lock)  {S prev; if(unlikely((prev=__atomic_fetch_add(&lock,WLOCKBIT,__ATOMIC_ACQ_REL))!=0))writelock(&lock,prev);}
#endif
#define WRITEUNLOCK(lock) __atomic_fetch_and(&lock,WLOCKBIT-1, __ATOMIC_ACQ_REL);  // clear all the write bits
#else
#define CCOMMONPYX(x,pref,err) (x)
#define READLOCK(lock) ;
#define WRITELOCK(lock) ;
#define READUNLOCK(lock) ;
#define WRITEUNLOCK(lock) ;
#endif
#define C(x) CCOMMON(x,,R 0)  // normal case: return on error
#define CERR(x) CCOMMON(x,,R jt->jerr)  // return error code on error
#define CNOERR(x) CCOMMON(x,,)  // value has been resolved before & there cannot be an error
#define CNULL(x) CCOMMON(x,if(likely(res!=0)),R 0)  // if x is 0, keep it 0; return 0 if resolves to error
#define CNULLNOERR(x) ({A res=(x); if(res&&(AT(res)&BOX+PYX)==BOX+PYX)res=jtpyxvalid(jt,res); res; })   // if x is 0, keep it 0; ignore error, don't resolve pyx but use it if resolved already
#define CPYX(x) CCOMMONPYX(x,,R 0)  // wait for a pyx, but do not convert a gerund (leave it as verb)
#define CPYXNULL(x) CCOMMONPYX(x,if(likely(res!=0)),R 0)  // if x is 0, keep it 0; return 0 if resolves to error
#define CPYXNOERR(x) CCOMMONPYX(x,,)  // value has been resolved before & there cannot be an error
// CALL[12] is an eformat point if we have a valid self.  AT is 0 in an invalid self
#define CALL1COMMON(f,w,fs,j,pop)   ({A carg1=(w), carg3=(A)(fs), cargz; cargz=(f)(j,carg1,carg3,carg3); pop if(unlikely(cargz==0)){if(AT(carg3)!=0)jteformat(j,carg3,carg1,0,0);} cargz;})
#define CALL1(f,w,fs)   CALL1COMMON(f,w,fs,jt,)
#define CALL1IP(f,w,fs)   CALL1COMMON(f,w,fs,jtfg,)
#define CALL2COMMON(f,a,w,fs,j,pop)   ({A carg1=(a), carg2=(w), carg3=(A)(fs), cargz; cargz=(f)(j,carg1,carg2,carg3); pop if(unlikely(cargz==0)){if(AT(carg3)!=0)jteformat(j,carg3,carg1,carg2,0);} cargz;})
#define CALL2(f,a,w,fs)   CALL2COMMON(f,a,w,fs,jt,)
#define CALL2IP(f,a,w,fs)   CALL2COMMON(f,a,w,fs,jtfg,)
// CALL12 executes (f a) or (a f w)
#define CALL12COMMON(dyad,f,a,w,fs,j,pop)   ({A carg1=(a), carg3=(A)(fs), carg2=(dyad)?(w):carg3, cargz; cargz=(f)(j,carg1,carg2,carg3); pop if(unlikely(cargz==0)){if(AT(carg3)!=0)jteformat(j,carg3,carg1,AT(carg2)&VERB?0:carg2,0);} cargz;})
#define CALL12(dyad,f,a,w,fs)   CALL12COMMON(dyad,f,a,w,fs,jt,)
#define CALL12IP(dyad,f,a,w,fs)   CALL12COMMON(dyad,f,a,w,fs,jtfg,)
// CALL21 executes ([a] f w)
#define CALL21COMMON(dyad,f,a,w,fs,j,pop)   ({A carg3=(A)(fs), carg1=(dyad)?(a):(w), carg2=(dyad)?(w):carg3, cargz; cargz=(f)(j,carg1,carg2,carg3); pop if(unlikely(cargz==0)){if(AT(carg3)!=0)jteformat(j,carg3,carg1,AT(carg2)&VERB?0:carg2,0);} cargz;})
#define CALL21(dyad,f,a,w,fs)   CALL21COMMON(dyad,f,a,w,fs,jt,)
#define CALL21IP(dyad,f,a,w,fs)   CALL21COMMON(dyad,f,a,w,fs,jtfg,)
#define RETARG(z)       (z)   // These places were ca(z) in the original JE
#define MODESRESET(jm)      {jm->xmode=XMEXACT;}  // anything that might get left in a bad state and should be reset on return to immediate mode
// see if a character matches one of many.  Example in ai.c
// create mask for the bit, if any, in word w for value.  Reverse order: 0=MSB
#define CCM(w,value) ((I)(((value)>>LGBW)==(w)?1LL<<(BW-1-((value)&BW-1)):0))
// user creates #define nm##values(w) CCM(w,value0)+CCM(w,value1)+...
// create 8 mask values, nm##0 to nm##7, for the given values.
#define CCMWD(nm,wd) I nm##wd=nm##values(wd);
#define CCMWDS(nm) CCMWD(nm,0); CCMWD(nm,1); CCMWD(nm,2); CCMWD(nm,3); CCMWD(nm,4); CCMWD(nm,5); CCMWD(nm,6); CCMWD(nm,7);
// Create the comparand for the test value, it the given cand name
#define  CCMCAND1(nm,cand,tval,w) cand=nm##w&&((UI)tval>>LGBW)==w?nm##w:cand;
#define CCMCAND(nm,cand,tval) I cand=0; CCMCAND1(nm,cand,tval,0); CCMCAND1(nm,cand,tval,1); CCMCAND1(nm,cand,tval,2); CCMCAND1(nm,cand,tval,3); CCMCAND1(nm,cand,tval,4); CCMCAND1(nm,cand,tval,5); CCMCAND1(nm,cand,tval,6); CCMCAND1(nm,cand,tval,7)
// set the sign bit to the selected bit of the mask
#define CCMSGN(cand,tval) (cand<<(tval&(BW-1)))   // set sign bit if value found
#define CCMTST(cand,tval) (cand&BIT(~tval&(BW-1)))  // test true is value found
#define CLRATTN __atomic_store_n(&JT(jt,adbreak)[0],0,__ATOMIC_RELEASE);  // remove any pending ATT/BREAK; at start of sentence or where error handled
#define DF1(f)          A f(JJ jtfg,    A w,A self)
#define DF2(f)          A f(JJ jtfg,A a,A w,A self)
// IRS verbs.  First the declaration
#define FI1(f) A f(JJ jtfg,A wfg)
#define FI2(f) A f(JJ jtfg,A afg,A wfg)
#define DFI1(f) A f(JJ jtfg,A wfg,A self)
#define DFI2(f) A f(JJ jtfg,A afg,A wfg,A self)
#define DFIA2(f) A f(JJ jtfgfg,A afg,A wfg,A self)  // when this function has linkage for ATOMIC, which has flags in upper jtfg
// receive args
#define IARG2C w=wfg; a=afg; wcr=(I)wfg; acr=(I)afg; if(unlikely((w=(A)((I)w&~(ABDY-1)))==0))R0 if(unlikely((a=(A)((I)a&~(ABDY-1)))==0))R0 wcr&=RMAX; acr&=RMAX;  // no decls here - multiuse
#define IARG2D AD * RESTRICT w; AD * RESTRICT a; I wcr, acr;
#define IARG1 AD * RESTRICT w=wfg; I wcr=(I)wfg; if(unlikely((w=(A)((I)w&~(ABDY-1)))==0))R0 wcr=~wcr; wcr&=RMAX;  // extracts encoded verb rank
#define IARG2 AD * RESTRICT w=wfg; AD * RESTRICT a=afg; I wcr=(I)wfg; I acr=(I)afg; if(unlikely((w=(A)((I)w&~(ABDY-1)))==0))R0 if(unlikely((a=(A)((I)a&~(ABDY-1)))==0))R0 wcr=~wcr; acr=~acr; wcr&=RMAX; acr&=RMAX;
// receive args & calc ?cr
#define IARG1R IARG1 I wr=AR(w);
#define IARG1CR IARG1R wcr=MIN(wcr,wr);
#define IARG2R IARG2 I ar=AR(a); I wr=AR(w);
#define IARG2CR IARG2R acr=MIN(acr,ar); wcr=MIN(wcr,wr);
// call IRS
#define IRS1(f,j,w,wcr,self) f(j,(A)(((I)(w)+RMAX)^(wcr)),self)  // wcr is rank for w
#define IRS2(f,j,a,acr,w,wcr,self) f(j,(A)(((I)(a)+RMAX)^(acr)),(A)(((I)(w)+RMAX)^(wcr)),self)  // wcr is rank for w.  Coded assuming w is ready before wcr
#if SY_64   // 64-bit linkage
#define ATOMIC2(jt,a,acr,w,wcr,self) jtatomic2((J)((I)jt+(((((I)(acr)<<RANKTX)+(I)(wcr))^R2MAX)<<48)),a,w,self)   // cxx is the function to execute, l/r ranks (nonnegative)
// if we are putting IRS on a call for the first time & we don't know from the names which linkage it needs.  cond evaluates to 1 to go ATOMIC
#define IRSorATOMIC2(cond,f,jt,a,acr,w,wcr,self) ((cond)?ATOMIC2(jt,a,acr,w,wcr,self):IRS2(f,jt,a,acr,w,wcr,self))   // cxx is the function to execute, l/r ranks (nonnegative)
// if we have to cross the boundary from (normal IRS linkage) to (ATOMIC2 linkage), run A2LINKIF
#define A2LINKIF(cond,jt,a,w) if(cond){jt=(J)((I)jt+(((I)a&RMAX)<<56)+(((I)w&RMAX)<<48)); a=(A)((I)a&~(ABDY-1)); w=(A)((I)w&~(ABDY-1));}
#else   // 32-bit linkage
#define ATOMIC2(jt,a,acr,w,wcr,self) IRS2(jtatomic2,jt,a,acr,w,wcr,self)   // cxx is the function to execute, l/r ranks (nonnegative)
#define IRSorATOMIC2(cond,f,jt,a,acr,w,wcr,self) IRS2(f,jt,a,acr,w,wcr,self)   // cxx is the function to execute, l/r ranks (nonnegative)
#define A2LINKIF(cond,jt,a,w)
#endif
#define DO(n,stm...)          {I _n=(n); I i=0; for(;i<_n;i++){stm}}  // i runs from 0 to n-1
#define DONOUNROLL(n,stm...)  {I _n=(n); I i=0; NOUNROLL for(;i<_n;i++){stm}}  // i runs from 0 to n-1
#define DP(n,stm...)          {I i=-(n);    for(;i<0;++i){stm}}   // i runs from -n to -1 (faster than DO)
#define DPNOUNROLL(n,stm...)  {I i=-(n);   NOUNROLL for(;i<0;++i){stm}}   // i runs from -n to -1 (faster than DO)
#define DQ(n,stm...)          {I i=(I)(n)-1;    for(;i>=0;--i){stm}}   // i runs from n-1 downto 0 (fastest when you don't need i)
#define DQNOUNROLL(n,stm...)  {UI i=(n); if((I)i>0){--i; NOUNROLL do{stm}while(i--);}}  // i runs from n-1 downto 0 (fastest when you don't need i).  i is UI
#define DOU(n,stm...)         {I _n=(n); I i=0; do{stm}while(++i<_n);}  // i runs from 0 to n-1, always at least once
#define DPU(n,stm...)         {I i=-(n);    do{stm}while(++i<0);}   // i runs from -n to -1 (faster than DO), always at least once
#define DQU(n,stm...)         {UI i=(I)(n);  do{stm}while(--i!=0);}  // i runs from n downto 01 always at least once
#define DQUI(n,stm...)         {I i=(I)((n)-1);  do{stm}while(--i>=0);}  // i runs from n-1 downto 0, always at least once
#define DOSTEP(n,step,stm...) {I _n=(n); I i=0; for(;_n;i++,_n-=(step)){stm}}  // i runs from 0 to n-1, but _n counts down

// C suffix indicates that the count n is the one's complement of the actual count n'
#define DOC(n,stm...)    {I i=0,_n=~(n); for(;i<_n;i++){stm}}  // i runs from 0 to n'-1
#define DPC(n,stm...)    {I i=(n)+1;    for(;i<0;++i){stm}}   // i runs from -n' to -1 (faster than DO)
#define DQC(n,stm...)    {I i=-2-(I)(n);    for(;i>=0;--i){stm}}  // i runs from n'-1 downto 0 (fastest when you don't need i)
#define DOUC(n,stm...)   {I i=0,_n=~(n); do{stm}while(++i<_n);}  // i runs from 0 to n'-1, always at least once
#define DPUC(n,stm...)   {I i=(n)+1;    do{stm}while(++i<0);}   // i runs from -n' to -1 (faster than DO), always at least once
#define DQUC(n,stm...)   {UI i=~(UI)(n);  do{stm}while(--i!=0);}  // i runs from n' downto 1, always at least once
#define ds(c)            (A)&primtab[(UC)(c)]
#define DUMMYSELF        ds(CDUMMY)  // harmless value to use for self in calls to rank loops
#define NOEMSGSELF       DUMMYSELF  // harmless value to use for self - no eformat
// see if value of x is the atom v.  Do INT/B01/FL here, subroutine for exotic cases
#define EQINTATOM(x,v)  ( (AR(x)==0) && ((AT(x)&(INT+B01)) ? (((*IAV0(x))&(((AT(x)&B01)<<8)-1))==(v)) : (AT(x)&FL) ? *DAV0(x)==(D)(v) : 0!=equ(num(v),x))  )
// define fs block used in every/every2.  It is the self for the f in f&.>, and contains only function pointers, an optional param in AK, and the flag field
#define EVERYFS(name,f0,f1,akparm,flg) PRIM name={{akparm,0,0,0,0,0,0},{.primvb={.valencefns={f0,f1},.flag=flg}}};

#define STACKPOS ({D stackpos; (uintptr_t)&stackpos;})
#ifdef NOSTACKCHK
#define STACKCHKOFL
#define STACKCHKOFLSUFF(suff)
#else
#define STACKCHKOFL {D stackpos; ASSERT(STACKPOS>=jt->cstackmin,EVSTACK);}
#define STACKCHKOFLSUFF(suff) {D stackpos; ASSERTSUFF(STACKPOS>=jt->cstackmin,EVSTACK,suff);}
#endif
#define EPDYAD (w!=self)  // for any call (i. e. verb or modifier), true if w is an operand
#define EPMONAD (w==self)  // for any call (i. e. verb or modifier), true if w is self, not an operand
#define FCONS(x)        fdef(0,CFCONS,VERB,jtnum1,jtnum2,0L,0L,(x),VIRS1+VNOLOCCHG+VNONAME+VNOSELF, RMAX,RMAX,RMAX)  // used for _9: to 9:
// fuzzy-equal is used for tolerant comparisons not related to jt->cct; for example testing whether x in x { y is an integer
#define FUZZ            0.000000000000056843418860808015   // tolerance
#define FUZZDS          0.0000152588  // for SP integer conversions
// FEQ/FIEQ are used in bcvt, where FUZZ may be set to 0 to ensure only exact values are demoted to lower precision
#define FEQ(u,v,fuzz)    (ABS((u)-(v))<=fuzz*MAX(ABS(u),ABS(v)))
#define FIEQ(u,v,fuzz)   (ABS((u)-(v))<=fuzz*ABS(v))  // used when v is known to be exact integer.  It's close enough, maybe ULP too small on the high end
// FFEQ/FFIEQ (fixed fuzz) are used where we know for sure the test should be tolerant
#define FFEQ(u,v)        (ABS((u)-(v))<=FUZZ*MAX(ABS(u),ABS(v)))
#define FFIEQ(u,v)       (ABS((u)-(v))<=FUZZ*ABS(v))  // used when v is known to be exact integer.  It's close enough, maybe ULP too small on the high end
// see if i is close enough to f that it can be used in place of f without loss of significance.  i is round(f).
#define ISFTOIOK(f,i)    (likely((f)<FLIMAX) && likely((f)>=FLIMIN) && (likely((f)==(i)) || FFIEQ(f,i)))  // a float of IMAX does not equal integer IMAX in 64-bit
#define ISFTOIOKFZ(f,i,fuzz) (likely((f)<FLIMAX) && likely((f)>=FLIMIN) && (likely((f)==(i)) || FIEQ(f,i,fuzz))) // same, but variable fuzz
#define F1(f)           A f(JJ jtfg,    A w)  // whether in an interface routine or not, these must use the internal parameter type
#define F2(f)           A f(JJ jtfg,A a,A w)
#define JTFROMJTFG(T) jt=(T)(intptr_t)((I)jtfg&~JTFLAGMSK)
#if SY_64
#define JTFGFROMJTFGFG jtfg=(J)(intptr_t)((I)jtfgfg&(BIT(48)-1))   // jt if flagged first in the low bits, and then in the top 16 bits.  This peels off the top flags, leaving jtfg with the bottom flags
#else
#define JTFGFROMJTFGFG jtfg=jtfgfg
#endif
#define F12IP JJ JTFROMJTFG(JJ)
#define F12JT JJ JTFROMJTFG(JJ)  // for documentation, when flags are not IP flags
#define DF12IP JJ JTFROMJTFG(JJ)
#define DF12JT JJ JTFROMJTFG(JJ)  // for documentation, when flags are not IP flags
#define FPREFIP(T)         T jtfg=jt; JTFROMJTFG(T)  // turn off all flag bits in jt, leave them in jtfg
#define F1PREFJT        FPREFIP(J)  // for doc purposes, use when the JT flags are not for inplacing
#define F2PREFJT        FPREFIP(J)
#define DF1RANK(m,f,self)    {if(AR(w)<=m)R f(jt,w,(A)self); if(m==0)R rank1ex0(w,(A)self,f);else R rank1ex(w,(A)self,(I)m,f);}  // if there is more than one cell, run rank1ex on them.  m=monad rank, f=function to call for monad cell.  Run suff only if rank was called.  Fall through otherwise
#define F1RANKSUFF(m,f,self,suff)    {ARGCHK1(w);A z; if(likely(m<AR(w))){if(m==0)z=rank1ex0(w,(A)self,f);else z=rank1ex(w,(A)self,(I)m,f); suff}}  // if there is more than one cell, run rank1ex on them.  m=monad rank, f=function to call for monad cell.  Run suff only if rank was called.  Fall through otherwise
#define F1RANK(m,f,self) F1RANKSUFF(m,f,self,R z;)
#define DF2RANK(l,r,f,self)  {if(likely((I)((l-AR(a))|(r-AR(w)))<0))R f(jt,a,w,(A)self); if((l|r)==0)R rank2ex0(a,w,(A)self,f);else{I lr=MIN((I)l,AR(a)); I rr=MIN((I)r,AR(w)); R rank2ex(a,w,(A)self,lr,rr,lr,rr,f);}}  // If there is more than one cell, run rank2ex on them.  l,r=dyad ranks, f=function to call for dyad cell
#define F2RANKcommon(l,r,f,self,extra)  {ARGCHK2(a,w); extra if(likely((I)((l-AR(a))|(r-AR(w)))<0))if((l|r)==0)R rank2ex0(a,w,(A)self,f);else{I lr=MIN((I)l,AR(a)); I rr=MIN((I)r,AR(w)); R rank2ex(a,w,(A)self,lr,rr,lr,rr,f);}}  // If there is more than one cell, run rank2ex on them.  l,r=dyad ranks, f=function to call for dyad cell
#define F2RANK(l,r,f,self)  F2RANKcommon(l,r,f,self,)
// same, but used when the function may pull an address from w.  In that case, we have to turn pristine off since there may be duplicates in the result
#define F2RANKW(l,r,f,self) F2RANKcommon(l,r,f,self,PRISTCLR(w))
#define F1RANKIP(m,f,self)    {RZ(   w); if(unlikely(m<AR(w)))R jtrank1ex(jtfg,  w,(A)self,(I)m,     f);}  // if there is more than one cell, run rank1ex on them.  m=monad rank, f=function to call for monad cell
#define F2RANKIP(l,r,f,self)  {ARGCHK2(a,w); if(unlikely((I)((l-AR(a))|(r-AR(w)))<0)){I lr=MIN((I)l,AR(a)); I rr=MIN((I)r,AR(w)); R jtrank2ex(jtfg,a,w,(A)self,REX2R(lr,rr,lr,rr),f);}}  // If there is more than one cell, run rank2ex on them.  l,r=dyad ranks, f=function to call for dyad cell
// fork, including simple variants and NVV
#define PTRSNE(a,b) ((((I)(a)^(I)(b))&~(JTINPLACEW|JTINPLACEA))!=0)  // pointers don't match, ignoring low 2 bits
#define PTR(a) ((A)((I)(a)&~(JTINPLACEW|JTINPLACEA)))  // base of a pointer that might have flag bits
#define PTROP(p,op,val) ((A)((I)(p) op (val)))
#define JPTROP(p,op,val) ((J)((I)(p) op (val)))

// opt is a bitmask of variants
// bit0=h is ][
// bit4=f is ][ bit5=NVV/@:/&: bit6=f not executed on x/y (maybe on result of g, for @:)
// bit8 is 1 when h is not given (@: &: hook)
// hook is 110
// @: &: is 160
#define RZEFCALL(resval,call,callself,calla,callw) {if(unlikely((resval=call)==0))RETF(jteformat(jt,callself,calla,callw,0))}  // resval=call, as a format point since we have self

// FORK1 and FORK2 are NOT bivalent
#define FORK1(name,opt) \
DF1(name){DF12IP;PROLOG(0000); PUSHZOMB; ARGCHK1D(w) \
AF fghfn; A fs, gs, hs; \
if(opt&0x100){ \
/* for testing chkmpool(jt,w); scaf */ \
 /* h is omitted.  Fetch from g and f, and ignore @][ for hs purposes.  hfn is dyad for @: only */ \
 hs=FAV(self)->fgh[1]; fghfn=FAVV(hs)->valencefns[0]; \
 gs=FAV(self)->fgh[0]; \
}else{ \
 /* h is given, fetch for fork. */ \
 hs=FAV(self)->fgh[2]; fghfn=FAVV(hs)->valencefns[0];  \
 gs=FAV(self)->fgh[1]; \
 if(!(opt&0x70)){fs=FAV(self)->fgh[0];} \
} \
A *tpopw=AZAPLOC(w); tpopw=(A*)((I)tpopw&REPSGN(SGNIF(jtfg,JTINPLACEWX)&AC(w)&((AFLAG(w)&(AFVIRTUAL|AFUNINCORPABLE))-1))); tpopw=tpopw?tpopw:ZAPLOC0;  /* point to pointer to w (if it is inplace) */ \
w=PTROP(w,+,(I)jtfg&JTINPLACEW); /* if w inplaceable, change the pointer to fail compares below */ \
/* the call to h is not inplaceable, but it may allow WILLOPEN and USESITEMCOUNT (from the apropriate valence of g).  Inplace h if f is x@] */ \
A hx; I willopen=0; \
if(opt&0x1){hx=w; \
}else{J jtf; \
 I wof=(FAV(gs)->flag2>>((opt&0x40?VF2WILLOPEN1X:VF2WILLOPEN2WX)-VF2WILLOPEN1X)) + ((((I)jtfg)>>1)&VF2WILLOPEN1PROP);  /* shift all g willopen flags into position, carry PROP into WILLOPEN if incoming WILLOPEN */ \
 jtf=JPTROP(jt,+,(((I)w&(opt>>5)&1) + (wof & ((I)jtfg&JTWILLBEOPENED?VF2WILLOPEN1+VF2USESITEMCOUNT1:VF2WILLOPEN1+VF2WILLREALIZE1+VF2USESITEMCOUNT1)))); willopen=(I)jtf;  /* if WILLBEOPENED into g, suppress WILLREALIZE from g */ \
 RZEFCALL(hx,(fghfn)(jtf,PTR(w),hs,hs),hs,PTR(w),0); \
 hx=PTROP(hx,+,(I)(hx!=w)*JTINPLACEW);  /* result is inplaceable unless it equals noninplaceable input */ \
 ARGCHK1D(hx) \
} \
/* the call to f is inplaceable if the caller allowed inplacing, and f is inplaceable; but not for an arg equal to hx (which is in use for g).  Both flags in jtfg are used */ \
A fx; \
if(!(opt&0x40)){  /* f produces a result */ \
 if(opt&0x20){fx=FAV(self)->fgh[0];  /* NVV - never inplaceable */ \
 }else if(opt&0x10){fx=PTR(w); hx=PTROP(hx,+,((I)w&JTINPLACEW)<<JTINPLACEAX); \
 }else{J jtf; \
  fghfn=FAVV(fs)->valencefns[0]; \
  I wof=(FAV(gs)->flag2>>(VF2WILLOPEN2AX-VF2WILLOPEN1X)) + ((((I)jtfg)>>1)&VF2WILLOPEN1PROP);  /* all g willopen flags, carry PROP into WILLOPEN if incoming WILLOPEN */ \
  jtf=JPTROP(jt,+,(((I)w&(JTINPLACEW*(I)PTRSNE(hx,w))) + (wof & ((I)jtfg&JTWILLBEOPENED?VF2WILLOPEN1+VF2USESITEMCOUNT1:VF2WILLOPEN1+VF2WILLREALIZE1+VF2USESITEMCOUNT1)))); willopen|=(I)jtf; /* install inplace & willopen flags */\
  RZEFCALL(fx,(fghfn)(jtf,PTR(w),fs,fs),fs,PTR(w),0); \
  hx=PTROP(hx,+,(I)(fx!=w)*JTINPLACEA);  /* result is inplaceable unless it equals noninplaceable input */ \
  ARGCHK2D(fx,hx) \
 } \
} \
if(opt&0x40)fghfn=FAVV(gs)->valencefns[0];else fghfn=FAVV(gs)->valencefns[1]; /* monad if no f result, else dyad */ \
/* Before executing g, free any now-unused input arguments */ \
if(!((opt&1)||((opt&0x10)&&!(opt&0x20)))) \
 /* free only if c<0.  Special case: PRISTINE blocks can generate AC=8..xx where xx is anything, if the block is abandoned & picked up multiple times. */ \
 /* Check AC and zap/free only if the block can be freed; zapping otherwise would leave no way to make the usecount positive in every().  If WILLBEOPENED, don't free because then blocks copied from w might not be protected by fx/hx */ \
/* obsoleteif(w=*tpopw){I c2=AC(w), c=(UI)c2>>!PTRSNE(w,hx); if(!(opt&0x40))c=(UI)c>>(w==fx); if((c&(-(AT(w)&DIRECT)|SGNIF(AFLAG(w),AFPRISTINEX)))<0){if(likely(c2==(ACINPLACE+ACUC1))){*tpopw=0; fanapop(w,AFLAG(w));}}} */  \
 if(w=*tpopw){I c2=AC(w), c=!PTRSNE(w,hx)?0:c2; if(!(opt&0x40))c=(w==fx)?0:c; c=(UI)c>>(willopen&JTWILLBEOPENED); if((c&(-(AT(w)&DIRECT)|SGNIF(AFLAG(w),AFPRISTINEX)))<0){if(likely(c2==(ACINPLACE+ACUC1))){*tpopw=0; fanapop(w,AFLAG(w));}}} \
/* The call to g is inplaceable if g allows it, UNLESS fx or hx is the same as disallowed y (passed in the hx value here).  Pass in WILLOPEN from the input */ \
/* If any result equals protw/prota, it must not be inplaced: if original w/a is inplaceable, protw/prota will not match anything */ \
/* pass flags from the next prim from the input flags */ \
 POPZOMB; A z; \
if(opt&0x40){ \
 RZEFCALL(z,(fghfn)(JPTROP(JPTROP(jtfg,&,(~(JTINPLACEW))),|,((I)hx&(JTINPLACEW))),PTR(hx),gs,gs),gs,PTR(hx),0); \
}else{ \
 RZEFCALL(z,(fghfn)(JPTROP(JPTROP(jtfg,&,(~(JTINPLACEA+JTINPLACEW))),|,((I)hx&(JTINPLACEW|JTINPLACEA))),fx,PTR(hx),gs),gs,fx,PTR(hx)); \
} \
/* EPILOG to free up oddments from f/g/h, but not if we may be returning a virtual block */ \
if(likely(!((I)jtfg&JTWILLBEOPENED)))z=EPILOGNORET(z); \
RETF(z); \
}

// FORK1 and FORK2 are NOT bivalent

// opt is a bitmask of variants
// bit0=h is [ bit1=h is ] bit2=h is @[ bit3=h is @]
// bit4=f is [ bit5=f is ] bit6=f is @[ bit7=f is @]  (bits 4-7=0011 for NVV, 1100 when f is absent)
// bit8 is 1 when h is not given (@: &: hook) - h flags may be 0 or 8
// bit12 is set to analyze all components fully (forks only - for reversion paths)
// hook is 118
// g@:h is 1c0
// &: is 148
#define FORK2(name,opt) \
DF2(name){DF12IP;PROLOG(0000); PUSHZOMB; ARGCHK2D(a,w) \
AF fghfn; A fs, gs, hs; \
if(opt&0x100){ \
 /* h is omitted.  Fetch from g and f, and ignore @][ for hs purposes.  hfn is dyad for @: only */ \
 fs=hs=FAV(self)->fgh[1]; fghfn=FAVV(hs)->valencefns[!(opt&0x8)]; \
 gs=FAV(self)->fgh[0]; \
}else{ \
 /* h is given, fetch for fork.  hfn is in localuse */ \
 if(!(opt&0x1000))fghfn=FAVV(self)->localuse.lu1.fork2hfn; \
 fs=FAV(self)->fgh[0]; if((opt&0x30)!=0x30){if(!(opt&0x1000&&AT(fs)&NOUN)){if(opt&0xc0){fs=FAV(fs)->fgh[0];}}} \
 hs=FAV(self)->fgh[2]; if(opt&0xc)hs=FAV(hs)->fgh[0]; /* honor h@][ for hs purposes */ \
 gs=FAV(self)->fgh[1]; \
 if(opt&0x1000)fghfn=FAVV(hs)->valencefns[1]; \
} \
A *tpopw=AZAPLOC(w); tpopw=(A*)((I)tpopw&REPSGN(SGNIF(jtfg,JTINPLACEWX)&AC(w)&((AFLAG(w)&(AFVIRTUAL|AFUNINCORPABLE))-1))); tpopw=tpopw?tpopw:ZAPLOC0;  /* point to pointer to w (if it is inplace) */ \
A *tpopa=AZAPLOC(a); tpopa=(A*)((I)tpopa&REPSGN(SGNIF(jtfg,JTINPLACEAX)&AC(a)&((AFLAG(a)&(AFVIRTUAL|AFUNINCORPABLE))-1))); tpopa=tpopa?tpopa:ZAPLOC0;  /* point to pointer to a (if it is inplace) */ \
w = PTROP(w,+,(I)jtfg&JTINPLACEW); a = PTROP(a,+,(I)jtfg&JTINPLACEA);  /* if arg inplaceable, change the pointer to fail compares below */\
/* the call to h is not inplaceable, but it may allow WILLOPEN and USESITEMCOUNT.  Inplace h if f is x@], but not if a==w  Actually we turn off all flags here if a==w, for comp ease */ \
A hx; I willopen=0; \
if(opt&0x2){hx=w; \
}else if(opt&0x1){hx=PTROP(a,-,PEXT0((I)a,JTINPLACEAX,JTINPLACEW)); \
}else{J jtf; \
 I wof = (FAV(gs)->flag2>>(((opt&0xc0)==0xc0?VF2WILLOPEN1X:VF2WILLOPEN2WX)-VF2WILLOPEN1X)) + ((((I)jtfg)>>1)&VF2WILLOPEN1PROP+VF2WILLREALIZE1PROP);  /* shift all willopen flags into position, propagate willopen */ \
 wof&=((I)jtfg&JTWILLBEOPENED?VF2WILLOPEN1+VF2USESITEMCOUNT1:VF2WILLOPEN1+VF2WILLREALIZE1+VF2USESITEMCOUNT1); /* if WILLBEOPENED into g, remove REALIZE out of g */ \
 if(opt&0xc){ \
  /* h@][.  Don't allow inplacing if a=w, because f will need the value for sure then.  Exception: NVV, where f needs nothing */ \
  /* bits 4-5=f is [] per se, 6-7=@[], so OR means 'f ignores RL'.  Bits 2-3=h is @[] so ~bits 2-3 10=@], 01=@[ (only choices) which mean 'h uses RL' - inplace if h uses an arg f ignores  */ \
  /* the flags in gh@][ are passed through from gh */ \
  jtf=JPTROP(jt,+,(-(((I)(PTRSNE(a,w)|((opt&0x30)==0x30))))) & (((((I)(opt&0x4?a:w))&(((opt>>4)|(opt>>6))&~(opt>>2)&3))!=0) + wof)); willopen=(I)jtf; \
  RZEFCALL(hx,(fghfn)(jtf,PTR(opt&0x4?a:w),hs,hs),hs,PTR(opt&0x4?a:w),0); \
  hx=PTROP(hx,+,(I)(hx!=(opt&0x4?a:w))*JTINPLACEW);  /* result is inplaceable unless it equals noninplaceable input */ \
 }else{ \
  jtf=JPTROP(jt,+,(-(((I)(PTRSNE(a,w)|((opt&0xc0)==0xc0))))) & ((((I)a|(I)w)&(((opt>>4)|(opt>>6))&3)) + wof)); willopen=(I)jtf; \
  RZEFCALL(hx,(fghfn)(jtf,PTR(a),PTR(w),hs),hs,PTR(a),PTR(w)); \
  hx=PTROP(hx,+,(I)((hx!=w)&(hx!=a))*JTINPLACEW);  /* result is inplaceable unless it equals noninplaceable input */ \
 } \
 ARGCHK1D(hx) \
} \
/* the call to f is inplaceable if the caller allowed inplacing, and f is inplaceable; but not for an arg equal to hx (which is in use for g).  Both flags in jtfg are used */ \
A fx; \
if((opt&0xc0)!=0xc0){ /* if we are running f */ \
 if((opt&0x30)==0x30){fx=fs;  /* NVV - never inplaceable */ \
 }else if(opt&0x1000&&AT(fs)&NOUN){fx=fs;  /* NVV detected from arguments */ \
 }else if(opt&0x20){fx=PTR(w); hx=PTROP(hx,+,((I)w&JTINPLACEW)<<JTINPLACEAX); \
 }else if(opt&0x10){fx=PTR(a); hx=PTROP(hx,+,((I)a&JTINPLACEA)); \
 }else{J jtf; \
  if(!(opt&0x100)){if(opt&0xc0){fghfn=FAVV(fs)->valencefns[0];}else{fghfn=FAVV(fs)->valencefns[1];}}  /* if not fork, leave f=h */ \
  I wof = (FAV(gs)->flag2>>(VF2WILLOPEN2AX-VF2WILLOPEN1X)) + ((((I)jtfg)>>1)&VF2WILLOPEN1PROP+VF2WILLREALIZE1PROP);  /* all willopen flags, propagate willopen */ \
  wof&=((I)jtfg&JTWILLBEOPENED?VF2WILLOPEN1+VF2USESITEMCOUNT1:VF2WILLOPEN1+VF2WILLREALIZE1+VF2USESITEMCOUNT1); /* if WILLBEOPENED into g, remove REALIZE out of g */ \
  if(opt&0xc0){ \
   /* f@][.  Before we execute, free the argument we don't need (unless it equals the other argument or hx, or we may have virtual blocks about) */ \
   /* free only if c<0.  Shift (UI)c>>1 to disable the free.  Special case: PRISTINE blocks can generate AC=8..xx where xx is anything, if the block is abandoned & picked up multiple times.  So check AC */ \
   /* Check AC and zap/free only if the block can be freed; zapping otherwise would leave no way to make the usecount positive in every() */ \
 /* obsolete  if(opt&0x40){if(w=*tpopw){I c2=AC(w), c=(UI)c2>>!PTRSNE(w,hx); c=(UI)c>>(tpopa==tpopw); if((c&(-(AT(w)&DIRECT)|SGNIF(AFLAG(w),AFPRISTINEX)))<0){if(likely(c==(ACINPLACE+ACUC1))){*tpopw=0; fanapop(w,AFLAG(w));}}}} */ \
 /* obsolete  else{if(a=*tpopa){I c2=AC(a), c=(UI)c2>>!PTRSNE(a,hx); c=(UI)c>>(tpopa==tpopw); if((c&(-(AT(a)&DIRECT)|SGNIF(AFLAG(a),AFPRISTINEX)))<0){if(likely(c==(ACINPLACE+ACUC1))){*tpopa=0; fanapop(a,AFLAG(a));}}}} */ \
   if(opt&0x40){if(w=*tpopw){I c2=AC(w), c=!PTRSNE(w,hx)?0:c2; c=(tpopa==tpopw)?0:c; c=(UI)c>>((I)jtfg&JTWILLBEOPENED); if((c&(-(AT(w)&DIRECT)|SGNIF(AFLAG(w),AFPRISTINEX)))<0){if(likely(c==(ACINPLACE+ACUC1))){*tpopw=0; fanapop(w,AFLAG(w));}}}} \
   else{if(a=*tpopa){I c2=AC(a), c=!PTRSNE(a,hx)?0:c2; c=(tpopa==tpopw)?0:c; c=(UI)c>>((I)jtfg&JTWILLBEOPENED); if((c&(-(AT(a)&DIRECT)|SGNIF(AFLAG(a),AFPRISTINEX)))<0){if(likely(c==(ACINPLACE+ACUC1))){*tpopa=0; fanapop(a,AFLAG(a));}}}} \
   jtf=JPTROP(jt,+,((opt&0x40?((I)a>>JTINPLACEAX)&(I)PTRSNE(hx,a):((I)w>>JTINPLACEWX)&(I)PTRSNE(hx,w)) + wof)); willopen|=(I)jtf; /* one arg is still valid */ \
   RZEFCALL(fx,(fghfn)(jtf,PTR(opt&0x40?a:w),fs,fs),fs,PTR(opt&0x40?a:w),0); \
   hx=PTROP(hx,+,((I)(fx!=(opt&0x40?a:w)))*JTINPLACEA);  /* result is inplaceable unless it equals noninplaceable input */ \
  }else{ \
   jtf=JPTROP(jt,+,((((I)a|(I)w)&(JTINPLACEA*(I)PTRSNE(hx,a)+JTINPLACEW*(I)PTRSNE(hx,w))) + wof)); willopen|=(I)jtf; \
   RZEFCALL(fx,(fghfn)(jtf,PTR(a),PTR(w),fs),fs,PTR(a),PTR(w)); \
   hx=PTROP(hx,+,((I)((fx!=w)&(fx!=a)))*JTINPLACEA);  /* result is inplaceable unless it equals noninplaceable input */ \
  } \
  ARGCHK2D(fx,hx) \
 } \
} \
if((opt&0xc0)==0xc0)fghfn=FAVV(gs)->valencefns[0];else fghfn=FAVV(gs)->valencefns[1];  /* dyad for g unless f is suppressed */  \
/* Before executing g, free any now-unused input arguments; but not if WILLBEOPENED since they might be protecting virtual blocks */ \
if(!((opt&2)||((opt&0x20)&&!(opt&0x10)))) \
/* obsolete if(w=*tpopw){I c2=AC(w), c=(UI)c2>>!PTRSNE(w,hx); if((opt&0xc0)!=0xc0&&(opt&0x30)!=0x30)c=(UI)c>>(w==fx); if((c&(-(AT(w)&DIRECT)|SGNIF(AFLAG(w),AFPRISTINEX)))<0){if(likely(c2==(ACINPLACE+ACUC1))){*tpopw=0; fanapop(w,AFLAG(w));}}} */ \
if(w=*tpopw){I c2=AC(w), c=!PTRSNE(w,hx)?0:c2; if((opt&0xc0)!=0xc0&&(opt&0x30)!=0x30)c=(w==fx)?0:c; c=(UI)c>>(willopen&JTWILLBEOPENED); if((c&(-(AT(w)&DIRECT)|SGNIF(AFLAG(w),AFPRISTINEX)))<0){if(likely(c2==(ACINPLACE+ACUC1))){*tpopw=0; fanapop(w,AFLAG(w));}}} \
if(!((opt&1)||((opt&0x10)&&!(opt&0x20)))) \
/* obsolete if(a=*tpopa){I c2=AC(a), c=(UI)c2>>!PTRSNE(a,hx); if((opt&0xc0)!=0xc0&&(opt&0x30)!=0x30)c=(UI)c>>(a==fx); if((c&(-(AT(a)&DIRECT)|SGNIF(AFLAG(a),AFPRISTINEX)))<0){if(likely(c2==(ACINPLACE+ACUC1))){*tpopa=0; fanapop(a,AFLAG(a));}}} */ \
if(a=*tpopa){I c2=AC(a), c=!PTRSNE(a,hx)?0:c2; if((opt&0xc0)!=0xc0&&(opt&0x30)!=0x30)c=(a==fx)?0:c; c=(UI)c>>(willopen&JTWILLBEOPENED); if((c&(-(AT(a)&DIRECT)|SGNIF(AFLAG(a),AFPRISTINEX)))<0){if(likely(c2==(ACINPLACE+ACUC1))){*tpopa=0; fanapop(a,AFLAG(a));}}} \
/* The call to g is inplaceable if g allows it, UNLESS fx or hx is the same as disallowed y (passed in the hx value here).  Pass in WILLOPEN from the input */ \
/* If any result equals protw/prota, it must not be inplaced: if original w/a is inplaceable, protw/prota will not match anything */ \
/* pass flags from the next prim from the input flags */ \
POPZOMB; A z; \
if((opt&0xc0)==0xc0){ \
 RZEFCALL(z,(fghfn)(JPTROP(JPTROP(jtfg,&,(~(JTINPLACEA+JTINPLACEW))),|,((I)hx&(JTINPLACEW))),PTR(hx),gs,gs),gs,PTR(hx),0); \
}else{ \
 RZEFCALL(z,(fghfn)(JPTROP(JPTROP(jtfg,&,(~(JTINPLACEA+JTINPLACEW))),|,((I)hx&(JTINPLACEW|JTINPLACEA))),fx,PTR(hx),gs),gs,fx,PTR(hx)); \
} \
/* EPILOG to free up oddments from f/g/h, but not if we may be returning a virtual block */ \
if(likely(!((I)jtfg&JTWILLBEOPENED)))z=EPILOGNORET(z); RETF(z); \
}

// get # of things of size s, rank r to allocate so as to have an odd number of them at least n, after discarding w items of waste.  Try to fill up a full buffer
#define FULLHASHSIZE(n,s,r,w) (((BIT(CTLZI((((n)|1)+(w))*(s) + AKXR(r) - 1)+1) - AKXR(r)) / (s) - 1) | (1&~(w)))
// Memory-allocation macros
#if MEMHISTO   // create histogram of allocation calls
#define HISTOCALL memhashadd(__LINE__,__FILE__);
#else
#define HISTOCALL
#endif
// Size-of-block calculations.  VSZ when size is constant or variable.  Byte counts are (total length including header)-1
// Because the Boolean dyads read beyond the end of the byte area (up to 1 extra word), we add one SZI-1 for islast (which includes B01), rather than adding 1
// NOTE: sizeof(NM) is rounded up to a word multiple; offsetof() would be better.  But since it overallocates only for names of >20 characters, we keep it as is
// NOTE: we overfetch from all blocks we allocate.  We assume that there is at least 32 bytes of fetchable data at the end of the block.
//  * for AVX loops, we use load/maskstore.  We do not modify anything past the valid area but we need them to be mapped to avoid microprogram check
//  * for boolean operations, we are entitled to fetch an I from the start of any valid atom.  When creating result blocks we may write as much as an I into the address of any valid atom
//  * for singleton operations, we fetch a D from the address of the argument; it must be mapped
// to guarantee validity we allocate a tail area for everything we allocate, and insist that mapped files do the same.
#define ALLOBYTESVSZ(atoms,rank,size,islast,isname)      ( (((rank)|(!SY_64))*SZI + (SY_64?0:islast?SZI:0) + (NORMAH*SZI+SZI-1) + ((atoms)-1)*(size) + (unlikely((I)(size)-(I)SZI>0)?(size)-SZI:0))  )  // # bytes to allocate allowing 1 I for string pad - include mem hdr - minus 1
#define ALLOBYTESVSZLG(atoms,rank,sizelg,islast,isname)      ( (((rank)|(!SY_64))*SZI + (SY_64?0:islast?SZI:0) + (NORMAH*SZI+SZI-1) + (((atoms)-1)<<(sizelg)) + (unlikely((sizelg)>LGSZI)?BIT(sizelg)-SZI:0))  )  // this version when we have power-of-2 size
// the len-1 is (NORMAH*SZI) + (atoms)*(size) + MAX(0,SZI-size) - 1 => (NORMAH*SZI+SZI-1) + (atoms-1)*(size) + MAX(size-SZI,0)
// here when size is constant.  The number of bytes, rounded up with overhead added, must not exceed 2^(PMINL+5)
// All NAMEs use ALLOBYTES & thus ALLOBYTESVSZ without executing bpnonnoun()
#define ALLOBYTES(atoms,rank,size,islast,isname)      ((size&(SZI-1))?ALLOBYTESVSZ(atoms,rank,size,islast,isname)+!!(isname)*sizeof(NM):(SZI*(((rank)|(!SY_64))+NORMAH+((size)>>LGSZI)*(atoms)+ (SY_64?0:islast?1:0))-1))  // # bytes to allocate-1
#define ALLOBLOCK(n) ((n)<2*PMIN?((n)<PMIN?PMINL-1:PMINL) : (n)<8*PMIN?((n)<4*PMIN?PMINL+1:PMINL+2) : (n)<32*PMIN?((n)<16*PMIN?PMINL+3:PMINL+4) : *(volatile I*)0)   // lg2(#bytes to allocate)-1.  n is #bytes-1
// gives errors in some versions #define ALLOBLOCK(n) MAX(PMINL-1,(31-__builtin_clzl((UI4)(n))))    // lg2(#bytes to allocate)-1.  n is #bytes-1
// value to put into name->bucketx for locale names: number if numeric, hash otherwise
#define BUCKETXLOC(len,s) ((*(s)<='9')?strtoI10s((len),(s)):(I)nmhash((len),(s)))
// the cache counter/lock is 48 bits of counter and 16 bits of lock (8 bits each read/write).  Write unlock increments the counter
#if PYXES
#define ACVCACHEREAD (__atomic_load_n(&JT(jt,fnasgnct),__ATOMIC_ACQUIRE))  // read the current cache counter
// obsolete #define ACVCACHEREADLOCK ({UI prev; if(unlikely(((prev=__atomic_fetch_add(&JT(jt,fnasgnct),1,__ATOMIC_ACQ_REL))&(US)-WLOCKBIT)!=0)){readlock((S*)&JT(jt,fnasgnct),(S)prev); prev=__atomic_load_n(&JT(jt,fnasgnct),__ATOMIC_ACQUIRE);} prev>>16;})
#define ACVCACHEREADLOCK ({READLOCK(JT(jt,asgnctlock)) __atomic_load_n(&JT(jt,fnasgnct),__ATOMIC_ACQUIRE);})
#define ACVCACHEREADUNLOCK READUNLOCK(JT(jt,asgnctlock))  // decrement the read bits
#define ACVCACHEWRITELOCK  WRITELOCK(JT(jt,asgnctlock))  // take the lock, ignoring data value
#define ACVCACHECLEAR __atomic_fetch_add(&JT(jt,fnasgnct),1, __ATOMIC_ACQ_REL);  // increment cache count - used when we aren't freeing the only reference to the acv
// obsolete #define ACVCACHEWRITEUNLOCK ACVCACHECLEAR __atomic_fetch_and(&JT(jt,fnasgnct),(UI)~(0xffff&-WLOCKBIT), __ATOMIC_ACQ_REL);  // decrement write lock and increment the upper bits
#define ACVCACHEWRITEUNLOCK {ACVCACHECLEAR WRITEUNLOCK(JT(jt,asgnctlock))}  // decrement write lock and increment the upper bits
#else
#define ACVCACHEREAD JT(jt,fnasgnct)  // read the current cache counter
#define ACVCACHEREADLOCK ACVCACHEREAD
#define ACVCACHEREADUNLOCK
#define ACVCACHEWRITELOCK
#define ACVCACHEWRITEUNLOCK ++JT(jt,fnasgnct);  // increment cache count
#define ACVCACHECLEAR ++JT(jt,fnasgnct);  // increment cache count - used when we aren't freeing the only reference to the acv
#endif
#if C_AVX2 || EMU_AVX2
// Support for int-to-float, in parallel.  Input is u, 64-bit int with a type of float; result is 64-bit floats.  Define DECLS first.
// we use initecho() to initialize zero and one because the compiler moves the initialization to inside the loop
#define CVTEPI64DECLS  __m256i magic_i_lo = _mm256_castpd_si256(_mm256_broadcast_sd(&two_52)); /* 2^52 */ \
      __m256i magic_i_hi32 = _mm256_castpd_si256(_mm256_broadcast_sd(&two_84_63)); /* 2^84+2^63 */  \
      __m256i magic_i_all  = _mm256_castpd_si256(_mm256_broadcast_sd(&two_84_63_52)); /* 2^84 + 2^63 + 2^52 */ \
      __m256d zero=_mm256_broadcast_sd(&zone.imag); __m256d oned=_mm256_broadcast_sd(&zone.real);  __m256d onei=_mm256_broadcast_sd((const double *)&oneone[0]);    \
      __m256i dts=_mm256_castpd_si256(_mm256_loadu_pd((D*)disttosign));
#if C_AVX512
#define CVTEPI64(z,u) z=_mm256_cvtepi64_pd(_mm256_castpd_si256(u));
#elif defined(__aarch64__)
#define  CVTEPI64(z,u)   z.vect_f64[0] = vcvtq_f64_s64(vreinterpretq_s64_f64(u.vect_f64[0])); \
                         z.vect_f64[1] = vcvtq_f64_s64(vreinterpretq_s64_f64(u.vect_f64[1]));
#else

#define  CVTEPI64(z,u) { __m256i u_lo = _mm256_castps_si256(_mm256_blend_ps(_mm256_castsi256_ps(magic_i_lo),_mm256_castpd_ps(u),0b01010101));         /* Blend the 32 lowest significant bits of u with magic_int_lo */ \
                        __m256i u_hi = _mm256_srli_epi64(_mm256_castpd_si256(u), 32);     /* Extract the 32 most significant bits of u */ \
                          u_hi = _mm256_xor_si256(u_hi, magic_i_hi32); /* Flip the msb of u_hi and blend with 0x45300000 */ \
                        __m256d u_hi_dbl = _mm256_sub_pd(_mm256_castsi256_pd(u_hi), _mm256_castsi256_pd(magic_i_all)); /* Compute in double precision:  */ \
                         z = _mm256_add_pd(u_hi_dbl, _mm256_castsi256_pd(u_lo));}  /* (u_hi - magic_d_all) + u_lo  Do not assume associativity of floating point addition !! */
#endif
#endif
// # turns through a Duff loop of m1+1 elements, with 1<<lgduff instances in the loop.  We assume we are handling [1,NPAR] elements at the end
#define DUFFLPCTV(m1,lgduff,lgeleperiter) ((((m1)+((BIT(lgduff)-1)<<(lgeleperiter)))>>((lgeleperiter)+(lgduff))))
#define DUFFLPCT(m1,lgduff) DUFFLPCTV(m1,lgduff,LGNPAR)
// calculate the (backoff-1) in elements for the first pass through the Duff loop.  This (negative) value+1 must be added to the initial addresses
#define DUFFBACKOFFV(m1,lgduff,lgeleperiter) ((((m1)>>(lgeleperiter))-1)|-BIT(lgduff))  // 0->-1, 7->-2, 1->-8
#define DUFFBACKOFF(m1,lgduff) DUFFBACKOFFV(m1,lgduff,LGNPAR) // 0->-1, 7->-2, 1->-8
// offset by n items
#define OFFSETBID(ad,n,commute,id,bi,bd) (D*)((I)ad+((I)(n)*(((commute)&((bi)|(bd)))?1:SZD)))  // using shift gives warning on clang can't left-shift a negative constant!
// increment address by n items
#define INCRBID(ad,n,commute,id,bi,bd) ad=OFFSETBID(ad,n,commute,id,bi,bd);
// load 4 atoms.  For boolean each lane looks at a different byte
#define LDBID(z,ad,commute,id,bi,bd) {if((commute)&((bi)|(bd))){z=_mm256_broadcast_sd(ad); \
                                      if((commute)&(bi))z=_mm256_castsi256_pd(_mm256_cvtepu8_epi64(_mm256_castsi256_si128(_mm256_castpd_si256(z))));} else z=_mm256_loadu_pd(ad); }
#define LDOBID(z,ad,n,commute,id,bi,bd) {if((commute)&((bi)|(bd))){z=_mm256_broadcast_sd(OFFSETBID(ad,n,commute,id,bi,bd))); \
                                      if((commute)&(bi))z=_mm256_castsi256_pd(_mm256_cvtepu8_epi64(_mm256_castsi256_si128(_mm256_castpd_si256(z))));} else z=_mm256_loadu_pd(OFFSETBID(ad,n,commute,id,bi,bd))); }
// load 4 atoms, masking.  For boolean each lane looks at a different byte
#define LDBIDM(z,ad,commute,id,bi,bd,endmask) {if((commute)&((bi)|(bd))){z=_mm256_broadcast_sd(ad); \
                                               if((commute)&(bi))z=_mm256_castsi256_pd(_mm256_cvtepu8_epi64(_mm256_castsi256_si128(_mm256_castpd_si256(z))));} else z=_mm256_maskload_pd(ad,endmask); }
// load 1 atom into all lanes
#define LDBID1(z,ad,commute,id,bi,bd) {z=_mm256_broadcast_sd(ad);}
// convert a LDBID/LDBIDM to D or I.  Only the LSB of each B can be set.  0x400 turns -1 to 1, for multiplication
#define CVTBID(z,u,commute,id,bi,bd) \
                        { if((commute)&(id)){ CVTEPI64(z,u) \
                          }else if((commute)&(bi)){ \
                            if((commute)&0x400){z=_mm256_castsi256_pd(_mm256_cmpeq_epi64(_mm256_castpd_si256(onei),_mm256_castpd_si256(u)));} \
                          }else if((commute)&(bd)){ \
                            if(C_AVX2)z=_mm256_castsi256_pd(_mm256_sllv_epi64(_mm256_castpd_si256(u),dts)); \
                            else z=_mm256_castsi256_pd(_mm256_cmpeq_epi64(dts,_mm256_and_si256(dts,_mm256_castpd_si256(u)))); \
                            z=_mm256_blendv_pd(zero,oned,z); \
                        } }
// convert a LDBID1 to D or I.  z is garbage except for low byte.  0x400 turns B1 to I-1, for multiplication
#define  CVTBID1(z,u,commute,id,bi,bd) \
                        { if((commute)&(id)){ CVTEPI64(z,u) \
                          }else if((commute)&(bi)){ \
                            z=_mm256_and_pd(u,onei); \
                            if((commute)&0x400){z=_mm256_castsi256_pd(_mm256_cmpeq_epi64(_mm256_castpd_si256(onei),_mm256_castpd_si256(z)));} \
                          }else if((commute)&(bd)){ \
                            z=_mm256_castsi256_pd(_mm256_slli_epi64(_mm256_castpd_si256(u),63)); \
                            z=_mm256_blendv_pd(zero,oned,z); \
                        } }

#define EXPLICITRUNNING (!((I)jt->locsyms&SZI))  // the null locale is put on an odd I boundary

// Memory-allocation macros
// NOTE: J's memory allocation is unlike C/C++ allocation in that you do not have to match each allocation with a free.
// In fact, you must not.  When a block is allocated by a GAxxx macro, its 'death warrant' is automatically put on a stack
// of blocks-to-be-freed; these death warrants are executed in tpop, which is also called by EPILOG.
// If you free the block yourself, the block will be double-freed.  Rather than freeing expired blocks, you must take explicit
// action if you DO NOT want a block to be freed: (1) if you store the address of the block in persistent memory,
// you must first issue ra() to protect the block; this ra() must be matched by a fa() when the block is no longer needed;
// (2) to protect the result of a function from being freed immediately after the function's return, you must protect it by issuing EPILOG(result)
// at the end of the function.  This frees blocks that were locally allocated, EXCEPT for the result; the death warrant for the result is moved
// up the stack, to be executed when the caller issues tpop.

// GA() is used when the type is unknown.  This routine is in m.c and documents the function of these macros.
// NEVER use GA() for NAME types - it doesn't honor it.
// SHAPER is used when shape is given and rank is SDT.  Usually 0/1 use COPYSHAPE0 but they can use this; it always copies from the shaape.  This works only up to rank 2 (but could be extended if needed)
#define GACOPYSHAPER(name,type,atoms,rank,shaape) if((rank)>0)AS(name)[0]=(shaape)[0]; if((rank)>1)AS(name)[1]=(shaape)[1]; if((rank)>2)AS(name)[2]=(shaape)[2];
// SHAPE0 is used when the shape is 0 - write shape only if rank==1
#define GACOPYSHAPE0(name,type,atoms,rank,shaape) if((rank)==1)AS(name)[0]=(atoms);
// Use when shape is known to be present but rank is not SDT.
#if SY_64
#define GACOPYSHAPE(name,type,atoms,rank,shaape) MCISH(AS(name),shaape,rank)
#else
// in this version one value is always written to shape
#define GACOPYSHAPE(name,type,atoms,rank,shaape)  {I *_s=(I*)(shaape); I *_d=AS(name); *_d=*_s; I _r=1-(rank); NOUNROLL do{_s+=SGNTO0(_r); _d+=SGNTO0(_r); *_d=*_s;}while(++_r<0);}
#endif
#define GACOPY1(name,type,atoms,rank,shaape) {UI _r=(rank); NOUNROLL do{AS(name)[_r-1]=1;}while(--_r);} // copy all 1s to shape - rank must not be 0

// GAE executes the given expression when there is an error
#define GAE0(v,t,n,r,erraction) {HISTOCALL if(unlikely(!(v=jtga0(jt,(I)(t),(I)(r),(I)(n)))))erraction; AN(v)=(n);}  // used when shape=0 and rank is never 1 or will always be filled in by user even if rank 1
#define GAE(v,t,n,r,s,erraction)   {GAE0(v,t,n,r,erraction) MCISH(AS(v),(I*)(s),(r))}  // error action
#define GA00(v,t,n,r) {GAE0(v,t,n,r,R 0)}  // used when shape will always be filled in by user.  Default error action is to exit
#define GA(v,t,n,r,s)   {GA00(v,t,n,r) MCISH(AS(v),(I*)(s),(r))}   // s points to shape
#define GA0(v,t,n,r) {GA00(v,t,n,r) *((r)==1?AS(v):jt->shapesink)=(n);}  // used when shape=0 but rank may be 1 and must fill in with AN if so - never for sparse blocks
#define GA10(v,t,n) {GA00(v,t,n,1) AS(v)[0]=(n);}  // used when rank is known to be 1

// GACV is like GA but the type comes from cv
#define GACVE0(v,cv,n,r,erraction) {HISTOCALL if(unlikely(!(v=jtga0cv(jt,(I)(cv),(I)(r),(I)(n)))))erraction; AN(v)=(n);}  // used when shape=0 and rank is never 1 or will always be filled in by user even if rank 1
#define GACV00(v,t,n,r) {GACVE0(v,t,n,r,R 0)}  // used when shape will always be filled in by user.  Default error action is to exit

// GAT[^V]*, used when the type and all rank/shape are known at compile time.  The compiler precalculates almost everything
// For best results declare name as: AD* RESTRICT name;  For GAT the number of bytes, rounded up with overhead added, must not exceed 2^(PMINL+4)
#define GATS(name,type,atoms,rank,shaape,size,shapecopier,erraction) \
{ ASSERT(!((rank)&~RMAX),EVLIMIT); \
 I bytes = ALLOBYTES(atoms,rank,size,(type)&C4T,(type)&NAME); \
 HISTOCALL \
 name = jtgaf(jt, ALLOBLOCK(bytes)); \
 if(likely(name!=0)){   \
 if((rank)!=0)AK(name)=AKXR(rank); if((type)!=FL)AT(name)=(type); if((atoms)!=1)AN(name)=atoms;  /* default is atomic FL */   \
 ARINIT(name,rank);     \
 if(!(((type)&DIRECT))>0){if(rank==0)AS(name)[0]=0; if((bytes-(offsetof(AD,s[1])-32))&-32)mvc((bytes-(offsetof(AD,s[1])-32))&-32,&AS(name)[1],MEMSET00LEN,MEMSET00);}  \
      /* bytes is known; the if((bytes is evaluated at compile time */ \
 shapecopier(name,type,atoms,rank,shaape)   \
    \
 }else{erraction;} \
}
#define GAT(name,type,atoms,rank,shaape)  GATS(name,type,atoms,rank,shaape,type##SIZE,GACOPYSHAPE,R 0)  // shape must not be 0
#define GATR(name,type,atoms,rank,shaape)  GATS(name,type,atoms,rank,shaape,type##SIZE,GACOPYSHAPER,R 0)  // rank should be SDT
#define GAT0(name,type,atoms,rank)  GATS(name,type,atoms,rank,0,type##SIZE,GACOPYSHAPE0,R 0)  // shape is 0 pointer (i. e. no shape), or #atoms if rank is 1
#define GAT0E(name,type,atoms,rank,erraction)  GATS(name,type,atoms,rank,0,type##SIZE,GACOPYSHAPE0,erraction)  // shape is 0, with error branch

// GATV*, used when type is known and something else is variable.  ##SIZE must be applied before type is substituted, so we have GATVS to use inside other macros.  Normally use GATV
// Note: assigns name before assigning the components of the array, so the components had better not depend on name, i. e. no GATV(z,BOX,AN(z),AR(z),AS(z))
// NAME allocations always go through GATV*
#define GATVS(name,type,atoms,rank,shaape,size,shapecopier,erraction) \
{ I bytes = ALLOBYTES(atoms,rank,size,(type)&C4T,(type)&NAME); \
 if(SY_64){ASSERT((((I)(atoms)>>(SY_64?(TOOMANYATOMSX-RANKTX):0))|(I)(rank))<=RMAX,EVLIMIT)} /* SY_64? to avoid 32-bit compile error */\
 else{ASSERT(((I)bytes>(I)(atoms)&&(I)(atoms)>=(I)0)&&!((rank)&~RMAX),EVLIMIT)} \
 HISTOCALL \
 name = jtgafv(jt, bytes);   \
 I akx=AKXR(rank);   \
 if(likely(name!=0)){   \
  AK(name)=akx; AT(name)=(type); AN(name)=atoms; ARINIT(name,rank);     \
  if(!(((type)&DIRECT)>0)){AS(name)[0]=0; mvc((bytes-(offsetof(AD,s[1])-32))&-32,&AS(name)[1],MEMSET00LEN,MEMSET00);}   /* overclears the data but never over buffer bdy */ \
  shapecopier(name,type,atoms,rank,shaape)   \
     \
 }else{erraction;} \
}

// see warnings above under GATVS
#define GATV(name,type,atoms,rank,shaape) GATVS(name,type,atoms,rank,shaape,type##SIZE,GACOPYSHAPE,R 0)  // shape must not be 0
#define GATVE(name,type,atoms,rank,shaape,erraction) GATVS(name,type,atoms,rank,shaape,type##SIZE,GACOPYSHAPE,erraction)  // shape must not be 0
#define GATVR(name,type,atoms,rank,shaape) GATVS(name,type,atoms,rank,shaape,type##SIZE,GACOPYSHAPER,R 0)  // rank should be SDT
#define GATV1(name,type,atoms,rank) GATVS(name,type,atoms,rank,0,type##SIZE,GACOPY1,R 0)  // this version copies 1 to the entire shape
#define GATV0(name,type,atoms,rank) GATVS(name,type,atoms,rank,0,type##SIZE,GACOPYSHAPE0,R 0)  // shape not written unless rank==1
#define GATV0E(name,type,atoms,rank,erraction) GATVS(name,type,atoms,rank,0,type##SIZE,GACOPYSHAPE0,erraction)  // shape not written unless rank==1, with error branch
// use this version when you are allocating a sparse matrix.  It handles the AS[0] field correctly.  ALL sparse allocations must come through here so that AC is set correctly
#define GASPARSE(n,t,a,r,s) {GA(n,BOX,(sizeof(P)/sizeof(A)),r,s); AN(n)=1; AT(n)=(t)|SPARSE; if((r)==1){if(s)AS(n)[0]=(s)[0];} ACINIT(n,ACUC1);}
#define GASPARSE0(n,t,a,r) {GATV0(n,BOX,(sizeof(P)/sizeof(A)),r); AN(n)=1; AT(n)=(t)|SPARSE; ACINIT(n,ACUC1);}

#define HN              4L  // number of boxes per valence to hold exp-def info (words, control words, original (opt.), symbol table)
#define SHAPEN(w,s,targ) (targ=AS(w)[s], targ=(s)<0?1:targ)  // s must not be very negative, and will be safe to fetch
// Item count
#define SETIC(w,targ)   (targ=AS(w)[0], targ=AR(w)?targ:1)  //   (AR(w) ? AS(w)[0] : 1L).  Always safe to fetch from AS()[0]
// Item count given frame and rank: AS(f) unless r is 0; then 1
#define SETICFR(w,f,r,targ) (targ=(I)(AS(w)+(f)), targ=(r)?targ:(I)I1mem, targ=*(I*)targ)
// Shape item s, but 1 if index is < 0
#define ICMP(z,w,n)     memcmpne((z),(w),(n)*SZI)
#define ICPY(z,w,n)     memcpy((z),(w),(n)*SZI)
// compare names.  We assume the names are usually short & avoid subroutine call, which ties up registers.  Names are overfetched, back to front
#define IFCMPNAME(name,string,len,hsh,stmt) if((name)->hash==(hsh))if(likely((name)->m==(len))){ \
         if(likely((len)<=5))goto match;  /*  len 5 or less, hash is enough */ \
         else{C*c0=(name)->s, *c1=(string); I lzz=(len); NOUNROLL do{lzz-=SZI; I t=*(I*)(c0+lzz)^*(I*)(c1+lzz); if((t>>(REPSGN(lzz)&(BW-(lzz<<LGBB))))!=0)goto nomatch;}while(lzz>0); \
          match: {stmt} \
          nomatch:; \
         } \
        }

// Mark a block as incorporated by removing its inplaceability.  The blocks that are tested for incorporation are ones that are allocated by partitioning, and they will always start out as inplaceable
// If a block is virtual, it must be realized before it can be incorporated.  realized blocks always start off inplaceable and non-pristine
// z is an lvalue
// Use INCORPNA if you need to tell the caller that the block e sent you has been incorporated.  If you created the block being incorporated,
// even by calling a function that returns it, you can be OK just using rifv() or rifvs().  This may leave an incorporated block marked inplaceable,
// but that's OK as long as you don't pass it to some place where it can become an argument to another function
// When a block is incorporated it becomes not pristine, because extractions from the parent may compromise it and we don't want to have to go through recursively to find them
#define INCORPNC(z) {if(unlikely((AFLAG(z)&AFVIRTUAL)!=0)){RZ((z)=realize(z))}else if(unlikely((AFLAG(z)&AFANCHORED)!=0)){RZ((z)=ca(z))} else{AFLAGPRISTNO(z)} }  // use if you are immediately going to change AC, as with ras()
#define INCORPNCUI(z) {if(unlikely((AFLAG(z)&AFUNINCORPABLE)!=0)){RZ((z)=realize(z))}else if(unlikely((AFLAG(z)&AFANCHORED)!=0)){RZ((z)=ca(z))}  else{AFLAGPRISTNO(z)} }  // use if OK to incorporate virtual (but never UNINCORPABLE)
#define INCORP(z) {INCORPNC(z) ACIPNO(z);}  // the normal one to use when inserting into a non-DIRECT non-recursive
#define INCORPNV(z) {AFLAGPRISTNO(z) ACIPNO(z);}  // use when z is known nonvirtual & nonaliased
// same, but for nonassignable argument.  Must remember to check the result for 0
#define INCORPNA(z) incorp(z)
// use to incorporate into a known-recursive box.  We raise the usecount of z
#define INCORPRA(z) RZ(z=jtincorpra(jt,z)); // {INCORPNC(z) ra(z);}  but with exit on error
// use to incorporate a newly-created zapped block of type t into a known-recursive box.  If t is recursible, raise the contents of z
#define INCORPRAZAPPED(z,t) {ACINIT(z,ACUC1) if((t)&RECURSIBLE){AFLAGINIT(z,t); z=jtra(z,(t),z);}}
// Tests for whether a result incorporates its argument.  The originator, who is going to check this, always marks the argument inplaceable,
// and we signal incorporation either by returning the argument itself or by marking it non-inplaceable (if we box it)
#define WASINCORP1(z,w)    ((z)==(w)||0<=AC(w))
#define WASINCORP2(z,a,w)  ((z)==(w)||(z)==(a)||0<=(AC(a)|AC(w)))
#define INF(x)          ((x)==inf||(x)==infm)
// true if a has recursive usecount
#define UCISRECUR(a)    (AFLAG(a)&RECURSIBLE)
// Install new value z into xv[k], where xv is AAV(x).  If x has recursive usecount, we must increment the usecount of z.
// This also guarantees that z has recursive usecount whenever x does, and that z is realized.  xv must be a valid final value, i. e. no 0s in INDIRECT types
#define INSTALLBOX(x,xv,k,z) rifv(z); if(likely((UCISRECUR(x))!=0)){A zzZ=xv[k]; ra(z); fa(zzZ);} xv[k]=z  // we could be reinstalling the same value, so must ra before fa
#define INSTALLBOXNF(x,xv,k,z) rifv(z); if(likely((UCISRECUR(x))!=0)){ra(z);} xv[k]=z   // Don't do the free - if we are installing into known 0 or known nonrecursive
#define INSTALLBOXNVRECUR(xv,k,z) {I zzK=(k); A zzZ=(xv)[zzK]; (xv)[zzK]=(z); ra(z); fa(zzZ);}  // z is known non-virtual.  Don't test - we know we are installing into a recursive block
#define INSTALLBOXRECUR(xv,k,z) rifv(z); INSTALLBOXNVRECUR(xv,k,z)  // Don't test - we know we are installing into a recursive block
// Same thing for RAT type.  z is a Q, xv[k] is a Q
#define INSTALLRAT(x,xv,k,z) if(likely((UCISRECUR(x))!=0)){Q zzZ=xv[k]; ra(z.n); ra(z.d);  xv[k]=z; fa(zzZ.n); fa(zzZ.d);} else xv[k]=z
#define INSTALLRATNF(x,xv,k,z) if(likely((UCISRECUR(x))!=0)){ra(z.n); ra(z.d);} xv[k]=z   // Don't do the free - if we are installing into known 0
#define INSTALLRATRECUR(xv,k,z) rifv(z.n); rifv(z.d); {I zzK=(k); {Q zzZ=xv[k]; ra(z.n); ra(z.d); xv[zzK]=z; fa(zzZ.n); fa(zzZ.d);}}  // Don't test - we know we are installing into a recursive block

// memory copy, for J blocks.  Like memcpy, but knows it can fetch outside the arg boundaries for LIT-type args.  l, the length in bytes, may be 0
// if bytelen is 1, the arg may be of any length; if 0, will be lengthened to be a multiple of Is; full words only are moved; if -1, aligned fullwords only (not implemented yet)
// address may be identical but otherwise should not overlap
// Normal use allowing overcopy: JMC(d,s,l,0)
// Normal use not allowing overcopy: JMC(d,s,l,1)
// For use in loop, allowing overcopy: JMCDECL(endmask) JMCSETMASK(endmask,l,0)   DO(...,  JMCR(d,s,l,0,endmask)    )
// For use in loop, not allowing overcopy: JMCDECL(endmask) JMCSETMASK(endmask,l,1)   DO(...,  JMCR(d,s,l,1,endmask)    )
//
// Unaligned stores seem to take 10 cycles to clear, so we try to have no more than 1 of them.  If the length exceeds one store,
// move 1 full store to begin with and align the store pointer and length to within that block
#if C_AVX2 || EMU_AVX2
#define JMCDECL(mskname) __m256i mskname;
#define JMCSETMASK(mskname,l,bytelen) mskname=_mm256_loadu_si256((__m256i*)(validitymask+((-(((l)+SZI*(1-(bytelen))-1)>>LGSZI))&(NPAR-1)))); /* 0->1111 1->1000 3->1110 */
#define JMCcommon(d,s,l,bytelen,mskname,mskdecl,mskset) \
{ \
 void *src=(s); \
 PREFETCH(src);  /* start bringing in the start of data */  \
 mskdecl \
 void *dst=(d); \
 I ll=(l);  /* len of valid data */ \
 /* if the operation is long and unaligned, move 1 block to align the store pointer */ \
 if(ll>3*NPAR*SZI){ /* TUNE should depend on repetition?  DO NOT look at output alignment for this test, because we may loop & we need to update mask either always or never */\
  _mm256_storeu_si256((__m256i*)dst,_mm256_loadu_si256((__m256i*)src)); \
  I overwr=(I)dst&(NPAR*SZI-1); dst=(C*)dst+NPAR*SZI-overwr; src=(C*)src+NPAR*SZI-overwr; ll-=NPAR*SZI-overwr; JMCSETMASK(mskname,ll,bytelen) \
 }else{mskset}  /* if short op, set mask if not set outside loop */ \
 if(likely(ll>0)){ /* an empty vector has no guaranteed pad */ \
  ll+=SZI*(1-(bytelen))-1; /* len-1 to move, rounded up if moving qwords */  \
  /* copy the remnants at the end - bytes and Is.  Do this early because they have address conflicts that will take 20 */ \
  /* cycles to sort out, and we can put that time into the switch and loop branch overhead  NO - see below */ \
  /* First, the odd bytes if any */ \
  /* if there is 1 byte to do low bits of ll are 0, which means protect 7 bytes, thus 0->7, 1->6, 7->0 */ \
  if((bytelen)!=0)STOREBYTES((C*)dst+(ll&(-SZI)),*(UI*)((C*)src+(ll&(-SZI))),~ll&(SZI-1));  /* copy remnant, 1-8 bytes. */ \
  /* copy up till last section */ \
  if(likely((ll-=SZI)>=0)||((bytelen)==0)){  /* reduce ll (=len-1) by # bytes processed above, 1-8 (if bytelen), 0 if !bytelen (discarding garbage length).  Any left? */ \
   /* copy 128-byte sections, first one being 0, 4, 8, or 12 Is. There could be 0 to do */ \
   UI n2=DUFFLPCT(ll>>LGSZI,2);  /* # turns through duff loop */ \
   if(n2>0){ \
    UI backoff=DUFFBACKOFF(ll>>LGSZI,2); \
    dst=(C*)dst+(backoff+1)*NPAR*SZI; src=(C*)src+(backoff+1)*NPAR*SZI; \
    switch(backoff){ \
    do{ \
    case -1: _mm256_storeu_si256((__m256i*)dst,_mm256_loadu_si256((__m256i*)src)); \
    case -2: _mm256_storeu_si256((__m256i*)((C*)dst+1*NPAR*SZI),_mm256_loadu_si256((__m256i*)((C*)src+1*NPAR*SZI))); \
    case -3: _mm256_storeu_si256((__m256i*)((C*)dst+2*NPAR*SZI),_mm256_loadu_si256((__m256i*)((C*)src+2*NPAR*SZI))); \
    case -4: _mm256_storeu_si256((__m256i*)((C*)dst+3*NPAR*SZI),_mm256_loadu_si256((__m256i*)((C*)src+3*NPAR*SZI))); \
    dst=(C*)dst+4*NPAR*SZI; src=(C*)src+4*NPAR*SZI; \
    }while(--n2>0); \
    } \
   } \
   /* copy last section, 1-4 Is. ll bits 00->4 Is, 01->3 Is, etc  Do last so that previous loop doesn't have back-to-back branches  */ \
   _mm256_maskstore_epi64((I*)dst,mskname,_mm256_maskload_epi64((I*)src,mskname)); \
  } \
 } \
}
#define JMC(d,s,l,bytelen) JMCcommon(d,s,l,bytelen,endmask,JMCDECL(endmask),JMCSETMASK(endmask,ll,bytelen))  //   0->1111 1->1000 3->1110 bytelen has already been applied here
#define JMCR(d,s,l,bytelen,maskname) JMCcommon(d,s,l,bytelen,maskname,,)
#else
#define JMC(d,s,l,bytelen) MC(d,s,(bytelen)?(l):(((l)+(SZI-1))&-SZI));   // it's better to round up the length than to require the byte store
#define JMCR(d,s,l,bytelen,maskname) JMC(d,s,l,bytelen)
#define JMCDECL(mskname)
#define JMCSETMASK(mskname,l,bytelen)
#endif

#define IX(n)           apv((n),0L,1L)
#define JATTN           {if(unlikely(JT(jt,adbreakr)[0]!=0)){jsignal(EVATTN); R 0;}}   // requests orderly termination at start of sentence
#define JBREAK0         {if(unlikely(2<=JT(jt,adbreakr)[0])){jsignal(EVBREAK); R 0;}}  // requests immediate stop
#define JNAN  (DAV0(ds(CUSDOT))[0])  // system-supplied NAN has trouble in Windows SDKs.  We wire one into _. and refer to it this way
#define JTIPA           ((J)((I)jt+JTINPLACEA))
#define JTIPAW          ((J)((I)jt+(JTINPLACEA+JTINPLACEW)))
#define JTIPW           ((J)((I)jt+JTINPLACEW))
#define JTIPAtoW        (J)((I)jt+PEXT0((I)jtfg,JTINPLACEAX,JTINPLACEW))  // jtfg, with a' inplaceability transferred to w
#define JTIPWonly       (J)((I)jtfg&~(JTINPLACEA+JTWILLBEOPENED+JTCOUNTITEMS))  // dyad jt converted to monad for w
#define JTIPEX1(name,arg) jt##name(JTIPW,arg)   // like name(arg) but inplace
#define JTIPEX1S(name,arg,self) jt##name(JTIPW,arg,self)   // like name(arg,self) but inplace
#define JTIPAEX2(name,arga,argw) jt##name(JTIPA,arga,argw)   // like name(arga,argw) but inplace on a
#define JTIPAEX2S(name,arga,argw,self) jt##name(JTIPA,arga,argw,self)   // like name(arga,argw,self) but inplace on a
// compensated accumulation with multiple accumulators.  Accumulators are acc##n, low part is c##n.
// We add in to accumulators n.  This is defined so that c is the amount that must be ADDED to the total to make it right
// uses temps y and t
#define KAHAN(in,n) {__m256d y, t; y=_mm256_add_pd(in,c##n); t=_mm256_add_pd(acc##n,y); c##n=_mm256_sub_pd(y,_mm256_sub_pd(t,acc##n)); acc##n=t;}
// similar, but acc and c are in an array.  Uses temp tt
#define KAHANA(in,n) {__m256d y, t, tt; y=_mm256_add_pd(in,accc[1][n]); tt=accc[0][n]; accc[0][n]=t=_mm256_add_pd(tt,y); accc[1][n]=_mm256_sub_pd(y,_mm256_sub_pd(t,tt));}
// given a unique num, define loop begin and end labels
#define LOOPBEGIN(num) lp##num
#define LOOPEND(num) lp##num##e
#define MAX(a,b)        ((a)>(b)?(a):(b))
#define MC              memcpy
#define MCL(dest,src,n) memcpy(dest,src,n)  // use when copy is expected to be long
#define MCI(dest,src,n) memcpy(dest,src,(n)*sizeof(*src))   // copy items of source
#define MCIL(dest,src,n) memcpy(dest,src,(n)*sizeof(*src))   // use when copy expected to be long
#define MCIS(dest,src,n) {I * RESTRICT _d=(dest); I * RESTRICT _s=(src); I _n=~(n); while((_n-=REPSGN(_n))<0)*_d++=*_s++;}  // use for short copies.  the tricky stuff is to confound the compiler so it doesn't produce memcpy
#define MCISd(dest,src,n) {I * RESTRICT _s=(src); I _n=~(n); while((_n-=REPSGN(_n))<0)*dest++=*_s++;}  // ... this version when d increments through the loop
#define MCISs(dest,src,n) {I * RESTRICT _d=(dest); I _n=~(n); while((_n-=REPSGN(_n))<0)*_d++=*src++;}  // ... this when s increments through the loop
#define MCISds(dest,src,n) {I _n=~(n); while((_n-=REPSGN(_n))<0)*dest++=*src++;}  // ...this when both
// Copy shapes.  Optimized for length <5 (<9 on avx512), subroutine for others
// For AVX, we can profitably use the MASKLOAD/STORE instruction to do all the testing
// len is # words in shape
#if C_AVX512 && !defined(__MINGW32__)
#define MCISH(dest,src,n) \
 {I *_d=(I*)(dest),*_s=(I*)(src); I _n=(I)(n);\
  if(unlikely(_n>8))do{_mm512_storeu_si512(_d,_mm512_loadu_si512(_s)); _d+=8; _s+=8;}while((_n-=8)>8); \
  __mmask8 mask=_bzhi_u32(0xff,_n); _mm512_mask_storeu_epi64(_d,mask,_mm512_maskz_loadu_epi64(mask,_s));\
  }
#elif C_AVX2 || EMU_AVX2
#define MCISH(dest,src,n) \
 {I *_d=(I*)(dest), *_s=(I*)(src); I _n=(I)(n); \
  if(unlikely(_n>NPAR))do{_mm256_storeu_si256((__m256i*)_d,_mm256_loadu_si256((__m256i*)_s)); _d+=NPAR; _s+=NPAR;}while((_n-=NPAR)>NPAR); \
  __m256i endmask=_mm256_loadu_si256((__m256i*)(validitymask+NPAR-_n)); _mm256_maskstore_epi64(_d,endmask,_mm256_loadu_si256((__m256i*)_s)); \
 }
#else
#define MCISH(dest,src,n) \
 {I *_d=(dest), *_s=(src); I _n=(I)(n); \
  if(likely(_n<=2)){ \
   _n-=1; _d=(_n<0)?jt->shapesink+1:_d; _s=(_n<0)?jt->shapesink+1:_s; \
   I _s0=_s[0],_sn=_s[_n]; _d[0]=_s0; _d[_n]=_sn;  \
  }else{memmove(_d,_s,_n<<LGSZI);} \
 }
#endif
#define MCISHd(dest,src,n) {MCISH(dest,src,n) dest+=(n);}  // ... this version when d increments through the loop
#define MCISHs(dest,src,n) {MCISH(dest,src,n) src+=(n);}
#define MCISHds(dest,src,n) {MCISH(dest,src,n) dest+=(n); src+=(n);}
// not used #define MCISU(dest,src,n) {I * RESTRICT _d=(I*)(dest); I * RESTRICT _s=(I*)(src); I _n=-(n); do{*_d++=*_s++;}while((_n-=(_n>>(BW-1)))<0);}  // always runs once
// not used #define MCISUds(dest,src,n) {I _n=-(n); do{*dest++=*src++;}while((_n-=(_n>>(BW-1)))<0);}  // always runs once

#define MIN(a,b)        ((a)<(b)?(a):(b))
#define MLEN            (SY_64?47:31)  // maximum memory-address size-1.  We assume that only 48 bits of address space are supported
// change the type of the inplaceable block z to t.  We know or assume that the type is being changed.  If the block is UNINCORPABLE (& therefore virtual), replace it with a clone first.  z is an lvalue
#define MODBLOCKTYPE(z,t)  {if(unlikely((AFLAG(z)&AFUNINCORPABLE)!=0)){RZ(z=clonevirtual(z));} AT(z)=(t);}
#define MODIFIABLE(x)   (x)   // indicates that we modify the result, and it had better not be read-only
// define multiply-add
#if C_AVX2 || EMU_AVX2
#if HASFMA
#define _MM256_FMADD_PD _mm256_fmadd_pd
#define MUL_ACC(addend,mplr1,mplr2) _mm256_fmadd_pd(mplr1,mplr2,addend)
#else
static __emu_inline __emu__m256d _MM256_FMADD_PD(__emu__m256d a, __emu__m256d b, __emu__m256d c)
{
    __emu__m256d A;
    A.__emu_m128[ 0 ] = _mm_add_pd(_mm_mul_pd(a.__emu_m128[ 0 ],b.__emu_m128[ 0 ]),c.__emu_m128[ 0 ]);
    A.__emu_m128[ 1 ] = _mm_add_pd(_mm_mul_pd(a.__emu_m128[ 1 ],b.__emu_m128[ 1 ]),c.__emu_m128[ 1 ]);
    return A;
}
#define MUL_ACC(addend,mplr1,mplr2) _MM256_FMADD_PD(mplr1,mplr2,addend)
#endif
#elif defined(__SSE2__)
#define MUL_ACC(addend,mplr1,mplr2) _mm_add_pd(addend , _mm_mul_pd(mplr1,mplr2))
#endif
#define NAN0            (jclearfp())
#if (defined(__MSYS__) || (defined(MMSC_VER) && _MSC_VER==1800)) && !SY_64 // bug in some versions of VS 2013
#define NAN1            {if(_SW_INVALID&_statusfp()){jclearfp();jsignal(EVNAN); R 0;}}
#define NAN1V           {if(_SW_INVALID&_statusfp()){jclearfp();jsignal(EVNAN); R  ;}}
#define NANTEST         (_SW_INVALID&_statusfp())
#else
#define NAN1            {if(unlikely(_SW_INVALID&jclearfp())){jsignal(EVNAN); R 0;}}
#define NAN1V           {if(unlikely(_SW_INVALID&jclearfp())){jsignal(EVNAN); R  ;}}
#define NANTEST         (_SW_INVALID&jclearfp())

// for debug only
#ifdef _NAN
#undef NAN1
#undef NAN1V
#define NAN1            {if(_SW_INVALID&jclearfp()){fprintf(stderr,"nan error: file %s line %d\n",__FILE__,__LINE__);jsignal(EVNAN); R 0;}}
#define NAN1V           {if(_SW_INVALID&jclearfp()){fprintf(stderr,"nan error: file %s line %d\n",__FILE__,__LINE__);jsignal(EVNAN); R  ;}}
#endif
#endif

// can't just emu vblendvb using vblendvps because different sizing => different behaviour; so use BLENDVI when the masks are guaranteed at least 32 bits.
// Use ps over pd for greater granularity and because old cpus don't have separate single/double domains; newer cpus will have the int blend so don't care
#if C_AVX2 || EMU_AVX2
#define BLENDVI _mm256_blendv_epi8
#endif

#define NOUNROLL _Pragma("clang loop unroll(disable)") _Pragma("clang loop vectorize(disable)")  // put this just before a loop to disable unroll

#if C_AVX2
#define ZEROUPPER _mm256_zeroupper()
#define EXTERNCALL(expr) ({ _mm256_zeroupper(); expr; })
#else
#define ZEROUPPER
#define EXTERNCALL(expr) (expr)
#endif

#if C_AVX2 || EMU_AVX2
// this is faster than reusing another register as the source anyway, because it's not a recognized idiom, so we would have a false dependency on the other register
#define _mm_setone_si128() _mm_cmpeq_epi32(_mm_setzero_si128(), _mm_setzero_si128()) // set to all ~0
#define _mm256_setone_epi64() _mm256_cmpeq_epi64(_mm256_setzero_si256(), _mm256_setzero_si256())
#define _mm256_setone_pd() _mm256_castsi256_pd(_mm256_setone_epi64())
static inline __m256i LOADV32I(void *x) { return _mm256_loadu_si256(x); }
static inline __m256d LOADV32D(void *x) { return _mm256_loadu_pd(x); }
#define NPAR ((I)(sizeof(__m256d)/sizeof(D))) // number of Ds processed in parallel
#define LGNPAR 2  // no good automatic way to do this
#define LGLGNPAR 1  // no good automatic way to do this
// loop for atomic parallel ops.  // fixed: n is #atoms (never 0), x->input (as D*), z->result (as D*), u=input atom4 and result
//                                                                                                  __SSE2__    atom2
// loop advances x and z to end +1 of region
// parms: bit0=suppress unrolling
// We always do the alignment step, 0-4 words (0 only if initial length=1)
#define AVAC(c,loopbody) case c: u=_mm256_loadu_pd((D*)((I)x+(I)z)+(-1-(c))*NPAR); loopbody _mm256_storeu_pd(z+(-1-(c))*NPAR, u);
#define AVXATOMLOOP(parms,preloop,loopbody,postloop) \
 __m256i endmask;  __m256d u;  \
 preloop \
 UI n0=n; \
 if(!((parms)&1)){ /* Duff loop called for */ \
  I alignreq=4-PEXT0((I)z,LGSZI,NPAR-1); /* alignment len, 1-4 */ \
  alignreq=alignreq>n-1?n-1:alignreq;  /* never more than len-1; leave remlen>0 */ \
  endmask = _mm256_loadu_si256((__m256i*)(validitymask+NPAR-alignreq));  /* mask for 00=1111, 01=1000, 10=1100, 11=1110 */ \
  u=_mm256_and_pd(_mm256_castsi256_pd(endmask),_mm256_loadu_pd(x));  /*  fetch 1st NPAR words.  >=1 must be valid, and the rest mapped  init invalid lanes, esp. for SLEEF */ \
  x=(D*)((I)x-(I)z);   /* convert x to offset from z */\
  loopbody _mm256_maskstore_pd(z, endmask, u); /* store aligning result */ \
  z+=alignreq; n0-=alignreq; /* step over aligned values */ \
  UI backoff=DUFFBACKOFF(n0-1,3); \
  UI n2=DUFFLPCT(n0-1,3);  /* # turns through duff loop */ \
  backoff=n2?backoff:n2;  /* bypass loop (but not switch) if duff=0 */ \
  z+=(backoff+1)*NPAR; /* cvrt z to offset, advance z to duff position */ \
  endmask = _mm256_loadu_si256((__m256i*)(validitymask+((-n0)&(NPAR-1)))); /* fetch mask for ending remnant */ \
  switch(backoff){ \
  case 0: z-=NPAR; if(0){ \
  do{ \
   AVAC(-1,loopbody) AVAC(-2,loopbody) AVAC(-3,loopbody) AVAC(-4,loopbody) AVAC(-5,loopbody) AVAC(-6,loopbody) AVAC(-7,loopbody) AVAC(-8,loopbody) \
   z+=8*NPAR; \
  }while(--n2!=0); \
  } \
  } \
  u=_mm256_and_pd(_mm256_castsi256_pd(endmask),_mm256_loadu_pd((D*)((I)x+(I)z)));  loopbody  _mm256_maskstore_pd(z, endmask, u); \
  z+=((n0-1)&(NPAR-1))+1; /* advance z over final remnant */  \
 }else{ /* Use single loop to minimize Icache footprint */ \
  x=(D*)((I)x-(I)z);  /* convert x to offset */ \
  UI thisl=4-PEXT0((I)z,LGSZI,NPAR-1);  /* align len 1-4, clamped at len */ \
  NOUNROLL do { \
   thisl=thisl>n0?n0:thisl; \
   u=_mm256_loadu_pd((D*)((I)x+(I)z));  /* overfetch the last word */ \
   /* no way to fetch mask early without a misbranch, and we only fetch twice */ \
   if(thisl!=NPAR){endmask = _mm256_loadu_si256((__m256i*)(validitymask+NPAR-thisl)); u=_mm256_and_pd(_mm256_castsi256_pd(endmask),u);}  /* clear out-of-bounds values, which are always mapped */ \
   loopbody \
   if(thisl==NPAR)_mm256_storeu_pd(z, u); else _mm256_maskstore_pd(z, endmask, u); \
   z+=thisl; n0-=thisl; thisl=NPAR;  /* advance ptrs, decr len */ \
  }while(n0); \
 } \
 x=(D*)((I)x+(I)z); /* convert x back to address */ \
 postloop

// this version to alternate between two code blocks.  block0 is always executed last; block 0 or 1 may be executed first
// block 0 may be executed once at the beginning to establish alignment
// the loop is never unrolled: there is one even and one odd block in the loop
#define AVXATOMLOOPEVENODD(parms,preloop,loopbody0,loopbody1,postloop) \
 __m256i endmask;  __m256d u; __m256d neut=_mm256_setzero_pd(); \
 preloop \
 I n0=n; \
 I alignreq=PEXT0(-(I)z,LGSZI,NPAR-1); \
 if((-alignreq&(NPAR-n0))<0){ \
  endmask = _mm256_loadu_si256((__m256i*)(validitymask+NPAR-alignreq));  /* mask for 00=1111, 01=1000, 10=1100, 11=1110 */ \
  u=_mm256_loadu_pd(x); if(((parms)&2))u=_mm256_blendv_pd(neut,u,_mm256_castsi256_pd(endmask)); \
  loopbody0 _mm256_maskstore_pd(z, endmask, u); x+=alignreq; z+=alignreq; n0-=alignreq;  /* leave remlen>0 */ \
 } \
 endmask = _mm256_loadu_si256((__m256i*)(validitymask+((-n0)&(NPAR-1)))); \
  UI n2=DUFFLPCT(n0-1,1);  /* # turns through duff loop */ \
  if(n2>0){ \
   UI backoff=DUFFBACKOFF(n0-1,1); \
   x+=(backoff+1)*NPAR; z+=(backoff+1)*NPAR; \
   switch(backoff){ \
   do{ \
   case -1: \
    u=_mm256_loadu_pd(x); loopbody0 _mm256_storeu_pd(z, u);  \
   case -2: \
    u=_mm256_loadu_pd(x+1*NPAR); loopbody1 _mm256_storeu_pd(z+1*NPAR, u);  \
   x+=2*NPAR; z+=2*NPAR; \
   }while(--n2!=0); \
   } \
  } \
 u=_mm256_maskload_pd(x,endmask);  loopbody0 _mm256_maskstore_pd(z, endmask, u); \
 x+=((n0-1)&(NPAR-1))+1; z+=((n0-1)&(NPAR-1))+1; \
 postloop

#elif defined(__GNUC__)   // vector extension

#if !(defined(__aarch64__)||defined(__arm__))
typedef int64_t int64x2_t __attribute__ ((vector_size (16),aligned(16)));
typedef double float64x2_t __attribute__ ((vector_size (16),aligned(16)));
#endif
#define dump_int64x2(a,x) {int64x2_t _b=x;fprintf(stderr,"%s %lli %lli \n", a, ((long long*)(&_b))[0], ((long long*)(&_b))[1]);}
#define dump_float64x2(a,x) {float64x2_t _b=x;fprintf(stderr,"%s %f %f \n", a, ((double*)(&_b))[0], ((double*)(&_b))[1]);}

static inline __attribute__((__always_inline__)) int vec_any_si128(int64x2_t mask)
{
   return (mask[0] & 0x8000000000000000)||(mask[1] & 0x8000000000000000);
}

static inline __attribute__((__always_inline__)) float64x2_t vec_maskload_pd(double const* mem_addr, int64x2_t mask)
{
   float64x2_t ret={0.0,0.0};
   int i;

    for (i=0; i<2; i++){
      if (mask[i] & 0x8000000000000000){
        ret[i] = mem_addr[i];
      }
    }
    return ret;
}

static inline __attribute__((__always_inline__)) void vec_maskstore_pd(double * mem_addr, int64x2_t  mask, float64x2_t a)
{
   int i;
    for (i=0; i<2; i++){
      if (mask[i] & 0x8000000000000000)
        mem_addr[i] = a[i];
    }
}

static inline __attribute__((__always_inline__)) int64x2_t vec_loadu_si128(int64x2_t const * a)
{
   int64x2_t ret;
   memcpy(&ret, (int64_t *)a, 2*sizeof(int64_t));  // must cast pointer otherwise segment
   return ret;
}

static inline __attribute__((__always_inline__)) float64x2_t vec_loadu_pd(double const * a)
{
   float64x2_t ret;
   memcpy(&ret, a, 2*sizeof(double));
   return ret;
}

static inline __attribute__((__always_inline__)) void vec_storeu_pd(double * mem_addr, float64x2_t a)
{
   memcpy(mem_addr, &a , 2*sizeof(double));
}

static inline __attribute__((__always_inline__)) float64x2_t vec_and_pd(float64x2_t a, float64x2_t b)
{
   int64x2_t a1,b1;
   float64x2_t ret;
   memcpy(&a1, &a, 2*sizeof(double));
   memcpy(&b1, &b, 2*sizeof(double));
   a1 &= b1;
   memcpy(&ret, &a1, 2*sizeof(double));
   return ret;
}

#define NPAR ((I)(sizeof(float64x2_t)/sizeof(D))) // number of Ds processed in parallel
#define LGNPAR 1  // 128-bit no good automatic way to do this
#define LGLGNPAR 0
// loop for atomic parallel ops.  // fixed: n is #atoms (never 0), x->input, z->result, u=input atom4 and result
//                                                                                  __SSE2__    atom2
#define AVXATOMLOOP(parms,preloop,loopbody,postloop) \
 int64x2_t endmask;  float64x2_t u; \
 endmask = vec_loadu_si128((int64x2_t*)(validitymask+((-n)&(NPAR-1))));  /* mask for 0 1 2 3 4 5 is xx 01 11 01 11 01 */ \
 preloop \
 I i=(n-1)>>LGNPAR;  /* # loops for 0 1 2 3 4 5 is x 0 0 0 0 1 */ \
            /* __SSE2__ # loops for 0 1 2 3 4 5 is x 1 0 1 0 1 */ \
 while(--i>=0){ u=vec_loadu_pd(x); \
  loopbody \
  vec_storeu_pd(z, u); x+=NPAR; z+=NPAR; \
 } \
 u=vec_maskload_pd(x,endmask); \
 loopbody \
 vec_maskstore_pd(z, endmask, u); \
 x+=((n-1)&(NPAR-1))+1; z+=((n-1)&(NPAR-1))+1; \
 postloop
#endif

#define MOVEIPWW(j) (J)(intptr_t)(((I)j&~JTINPLACEA)+2*((I)j&JTINPLACEW))  // copy w inplaceability to both args
#define MOVEIPWA(j) (J)(intptr_t)((I)j^SHMSK(0x3C,2*((I)j&JTINPLACEW+JTINPLACEA),JTINPLACEW+JTINPLACEA))  // exchange inplaceability of w and a
#define MOVEIP0A(j) (J)(intptr_t)((((I)j&~(JTINPLACEW+JTINPLACEA))+PEXT0((I)j,JTINPLACEAX-JTINPLACEWX,JTINPLACEW)))  // move a inplaceability to w, a's is 0
#define MOVEIPA0(j) (J)(intptr_t)((((I)j+JTINPLACEW)))  // move w inplaceability to a, w's is garbage

#define NUMMAX          9    // largest number represented in num[]
#define NUMMIN          (~NUMMAX)    // smallest number represented in num[]
#define OUTSEQ          "\n"  // string used for internal end-of-line (not jtpx)
// parser results have the LSB set if the last thing was an assignment
#define PARSERVALUE(p) ((A)((I)(p)&-2))   // the value part of the parser return, pointer to the A block
#define PARSERASGN(p) ((I)(p)&1)   // the assignment part of the parser return, 1 if assignment
#define PARSERASGNX 0  // bit# of asgn bit


// bp(type) returns the number of bytes in an atom of the type - not used for sparse args
// bplg(type) works for NOUN types and returns the lg of the size - for sparse args, the size of the underlying dense type
#if SY_64
#define bpctlg(i) (I)SHMSK8((I8)0x008b0222888dc6c0LL,3*(i),(I)7)  //  010 001 011   000 000 100 010 001 010 001 000   100 011 011 100 011 011 000 000 =  0 1000 1011 0000 0010 0010 0010 1000 1000 1000 1101 1100 0110 1100 0000
#else
#define bpctlg(i) (I)SHMSK8((I8)0x008a022288694680LL,3*(i),(I)7)  //  010 001 010   000 000 100 010 001 010 001 000   011 010 010 100 011 010 000 000 =  0 1000 1010 0000 0010 0010 0010 1000 1000 0110 1001 0100 0110 1000 0000
#endif
#define bplg(i) bpctlg(CTTZ(i))  //  010 001 010   000 000 100 010 001 010 001 000   011 010 010 100 011 010 000 000 =  0 1000 1010 0000 0010 0010 0010 1000 1000 0110 1001 0100 0110 1000 0000
// bpnonnoun is like 1<<bplg but we know that the value is not a noun.  It can't be a NAME either
#define bpnonnoun(i) (SZI==8?(unlikely(((i)&SYMB)!=0)?SYMBSIZE:INTSIZE):(unlikely(((i)&CONW)!=0)?CONWSIZE:INTSIZE))  // RPAR CONJ LPAR VERB CONW SYMB ASGN ADV MARK (NAME)   I I I I I8 I4 I I I (1)

// bpnoun is like bp but for NOUN types, and not sparse
#define bpnoun(i) BIT(bplg(i))
#define bp(i) (likely(CTTZ(i)<=LASTNOUNX)?bpnoun(i):bpnonnoun(i))

// conversion from priority index to bit# in a type with that priority
#define PRIORITYTYPE(p) (unlikely(BIT((p))&0x1000c)?(((((((((I)C4TX<<8)+C2TX)<<8)+0)<<8)+0)>>(((p)&0x3)<<3))&0x1f):(I)(((((((((((((((((((((((((((((((((UI8)CMPXX<<4)+QPX)<<4)+SPX)<<4)+HPX)<<4)+INT4X)<<4)+INT2X)<<4)+INT1X)<<4)+FLX)<<4)+RATX)<<4)+XNUMX)<<4)+BOXX)<<4)+INTX)<<4)+0)<<4)+0)<<4)+LITX)<<4)+B01X)>>((p)*4))&0xf))  // 0 for C2TX/C4Tx to avoid field overflow
// Conversion from type to priority
//  0   1   2   3   4   5   6    7  8  9  A  B  C  D  E   F    this has priorities for all types, even unimplemented ones
// B01 LIT C2T C4T INT BOX XNUM RAT FL I1 I2 I4 HP SP QP CMPX
#define TYPEPRIORITYNUM(t) ((I)SHMSK8((UI8)0x00edcba9765f8410LL,CTTZ(t)*4,0xf))  // used for types below 0x10000, which includes all numerics
#define TYPEPRIORITY(t) (unlikely(((t)&0xffff)==0)?((CTTZ(t)&0x3)+1):TYPEPRIORITYNUM(t))

// same but destroy w
#define PRISTCLRF(w) {if(unlikely((AFLAG(w)&AFVIRTUAL)!=0)){w=ABACK(w);} AFLAGPRISTNO(w)}   // used only at end, when w can be destroyed
#define PRISTCOMMON(w) awback=(w); PRISTCLRF(awback)
#define PRISTCLRNODCL(w) PRISTCOMMON(w)
// normal entry points.  clear PRISTINE flag in w (or its backer, if virtual) because we have removed something from it
#define PRISTCLR(w) A awback; PRISTCLRNODCL(w)
#define PRISTFROMW(w) (AFLAG(w)&((SGNTO0(AC(w))&((I)jtfg>>JTINPLACEWX))<<AFPRISTINEX))
#define PRISTFROMA(a) (AFLAG(a)&((SGNTO0(AC(a))&((I)jtfg>>JTINPLACEAX))<<AFPRISTINEX))
// same, but destroy w in the process
// transfer pristinity of w to z
#define PRISTXFER(z,w) AFLAGORLOCAL(z,PRISTFROMW(w)) PRISTCOMMON(w)
// transfer pristinity of w to z, destroying w
#define PRISTXFERF(z,w) AFLAGORLOCAL(z,PRISTFROMW(w)) PRISTCLRF(w)  // use w bit of jtfg
#define PRISTXFERAF(z,a) AFLAGORLOCAL(z,PRISTFROMA(a)) PRISTCLRF(a)  // use a bit of jtfg
// same, but with an added condition (in bit 0)
#define PRISTXFERFIF(z,w,cond)AFLAGORLOCAL(z,AFLAG(w)&(((cond)&SGNTO0(AC(w))&((I)jtfg>>JTINPLACEWX))<<AFPRISTINEX)) PRISTCLRF(w)
// transfer pristinity from a AND w to z (not if a==w)
#define PRISTXFERF2(z,a,w) if(likely(a!=w))AFLAGORLOCAL(z,AFLAG(a)&AFLAG(w)&((SGNTO0(AC(a)&AC(w))&((I)jtfg>>JTINPLACEAX)&((I)jtfg>>JTINPLACEWX))<<AFPRISTINEX)) \
                           PRISTCLRF(a) PRISTCLRF(w)
// PROD multiplies a list of numbers, where the product is known not to overflow a signed int (for example, it might be part of the shape of a nonempty dense array)
// assign length first so we can sneak some computation into ain in va2.  DON'T call a subroutine, to keep registers free
// This version uses only 3 registers
#define PRODCOMMON(z,length,ain,LTYPE) {I _i=(LTYPE)(length); I * _zzt=(ain); z=_zzt[_i-1]; \
if(likely(_i<3)){z=_i==1?_i:z; z*=_zzt[0]; _zzt=(I*)1; z=_i<1?(I)_zzt:z;} \
else{--_i; NOUNROLL do{z*=_zzt[_i-1];}while(--_i); } \
 }
#define PROD(z,length,ain) PRODCOMMON(z,length,ain,I)
// This version ignores bits of length above the low RANKTX bits
#define PRODRNK(z,length,ain) PRODCOMMON(z,length,ain,RANKT)

// PRODX replaces CPROD.  It is PROD with a test for overflow included.  To save calls to mult, PRODX takes an initial value
// PRODX takes the product of init and v[0..n-1], generating error if overflow, but waiting till the end so no error if there is a 0 in the product
// overflow sets z to the error value of 0; if we see a multiplicand of 0 we stop right away so we can skip the error
// This is written to be branchless for rank < 3
// n may be negative
#if SY_64
// I have been unable to make clang produce a simple loop that doesn't end with a backward branch.  So I am going to handle ranks 0-2 here and call a subroutine for the rest
#define PRODX(z,n,v,init) \
 {I nn=(n), temp=(init), *_zzt=(v); \
  if(likely(nn<3)){  /* must use temp because init may depend on z */ \
   _zzt+=nn-2; z=(I)&oneone; _zzt=nn>=1?_zzt:(I*)z; z=nn>1?(I)_zzt:z;   /* set up pointers to args, and init value */ \
   z=((I*)z)[0]; if(unlikely(z==0))goto had0##z; DPMULDZ(z,_zzt[1],z) if(unlikely(_zzt[1]==0))goto had0##z; DPMULDZ(z,temp,z)   /* no error if any nonzero */ \
  }else{z=temp; DQ(nn, DPMULDZ(z,_zzt[i],z) if(unlikely(_zzt[i]==0))goto had0##z;)} /* error if overflow */ \
  if(likely(temp!=0))ASSERT(z!=0,EVLIMIT) had0##z:; \
}
#else
#define PRODX(z,n,v,init) RE(z=mult(init,prod(n,v)))
#endif
// CPROD is to be used to create a test testing #atoms.  Because empty arrays can have cells that have too many atoms, we can't use PROD if
// we don't know that the array isn't empty or will be checked later
#define CPROD(t,z,x,a) PRODX(z,x,a,1)
// PROLOG/EPILOG are the main means of memory allocation/free.  jt->tstack contains a pointer to every block that is allocated by GATV(i. e. all blocks).
// GA causes a pointer to the block to be pushed onto tstack.  PROLOG saves a copy of the stack pointer in _ttop, a local variable in its function.  Later, tpop(_ttop)
// can be executed to free every block that the function allocated, without requiring bookkeeping in the function.  This may be done from time to time in
// long-running definitions, to free memory [for this application it is normal to do some allocating of working memory, then save the tstack pointer in a local name
// other than _ttop, then periodically do tpop(other local name); such a sequence will free up all memory that was allocated after the working memory; the working
// memory itself will be freed by the eventual tpop(_ttop)].
// EPILOG performs the tpop(_ttop), but it has another important function: that of preserving the result of a function.  Of all the blocks that were allocated by a function,
// one (possibly including its descendants) is the result of the function.  It must not be freed, so that it can carry the result back to the caller of this function.
// So, it is preserved by incrementing its usecount before the tpop(_ttop); then after the tpop, it is pushed back onto the tstack, indicating that it will be freed
// by the next-higher-level function.  Thus, when X calls Y inside PROLOG/EPILOG, the result of Y (which is an A block), has the same viability as any other GA executed in X
// (unless its usecount is > 1 because it was assigned elsewhere)
#define PROLOG(x)       A *_ttop=jt->tnextpushp
#define PROLOGNOTREQ(x)   // if nothing is allocated, we don't really need PROLOG
#define EPILOGNORET(z) (gc(z,_ttop))   // protect z and return its address
#define EPILOG(z)       RETF(EPILOGNORET(z))   // z is the result block
#define EPILOGNOVIRT(z)       R rifvsdebug((gc(z,_ttop)))   // use this when the repercussions of allowing virtual result are too severe
#define EPILOGZOMB(z)       if(unlikely(!gc3(&(z),0L,0L,_ttop)))R0; RETF(z);   // z is the result block.  Use this if z may contain inplaceable contents that would free prematurely
// Routines that do little except call a function that does PROLOG/EPILOG have EPILOGNULL as a placeholder
#define EPILOGNULL(z)   R z
#define EPILOGNOTREQ(z)   R z  // used if originak JE had needless EPILOG
// Routines that do not return A
#define EPILOG0         tpop(_ttop)
// Routines that modify the comparison tolerance must stack it
#define PUSHCCT(value) D cctstack = jt->cct; jt->cct=(value);   // declare the stacked value where it can be popped
#define PUSHCCTIF(value,cond) D cctstack = jt->cct; if(cond)jt->cct=(value);   // declare the stacked value where it can be popped
#define POPCCT jt->cct=cctstack;
// When we push, we are about to execute verbs before the last one, and an inplacement there would lead to the name's being assigned with invalid
// data.  So, we clear the inplace variables if we don't want to allow that: if the user set zomblevel=0
#define CLEARZOMBIE     {jt->zombieval=0;}  // Used when we know there shouldn't be an zombieval, just in case
#define PUSHZOMB A savasginfo = jt->zombieval; if(unlikely(JT(jt,asgzomblevel)==0)){CLEARZOMBIE}
#define POPZOMB {jt->zombieval=savasginfo;}
#define R               return

// In the original JE many verbs returned a clone of the input, i. e. R ca(w).  We have changed these to avoid the clone, but we preserve the memory in case we need to go back
#define RCA(w)          R w
#define REGOTO(exp,lbl) {if(unlikely(((exp),jt->jerr!=0)))goto lbl;}
#define RESETERRT(t)    {t->etxn=t->jerr=0;t->emsgstate&=~(EMSGSTATEUSERMSG+EMSGSTATEFORMATTED|EMSGSTATEPAREN);}
#define RESETERR        RESETERRT(jt)
#define RESETERRC       {jt->jerr=0; jt->etxn=MIN(jt->etxn,0);}  // clear error; clear error text too, but not if frozen.  Used only when formatting ARs or 13!:8
#define RESETERRNO      {jt->jerr=0;jt->emsgstate&=~(EMSGSTATEFORMATTED|EMSGSTATEPAREN);}  // reset the number but not the message; used in adverse/throw. to keep the user's message
#define RESIGERR(e)     if(unlikely(jt->emsgstate&EMSGSTATEUSERMSG))R 0; else {RESETERR ASSERT(0,e)}  // clear error and resignal, unless the message was frozen
#define RZSUFF(exp,suff) {if(unlikely(!(exp))){suff}}
#define RZ(exp)         RZSUFF(exp,R0)
#define RZQ(exp)         RZSUFF(exp,R 0;)  // allows FINDNULLRET without jt
#define RE(exp)         RZ(((exp),jt->jerr==0))  // execute exp, then return if error
#define RZGOTO(exp,lbl) RZSUFF(exp,goto lbl;)
#define RNE(exp)        {R unlikely(jt->jerr!=0)?0:(exp);}  // always return, with exp if no error, 0 if error
#define AUDITZAP(x)        if(((I)x&~3) && !(AFLAG((A)((I)x&~3))&AFVIRTUAL) && AC((A)((I)x&~3))<0 && *AZAPLOC((A)((I)x&~3))!=((A)((I)x&~3)))SEGFAULT;  // any inplaceable block should have a ZAPLOC that points back to it
#if MEMAUDIT&0x3e
#define DEADARG(x)      (((I)(x)&~3)?(AFLAG((A)((I)(x)&~3))&LPAR?SEGFAULT:0):0); if(MEMAUDIT&0x10)auditmemchains(); if(MEMAUDIT&0x2)audittstack(jt);
#define ARGCHK1D(x)     ARGCHK1(x)  // these not needed normally, but useful for debugging
#define ARGCHK2D(x,y)   ARGCHK2(x,y)
#else
#define DEADARG(x)
#define ARGCHK1D(x)
#define ARGCHK2D(x,y)
#endif
#define ARGCHK1(x)      {RZ(x) DEADARG(x)}   // bit set in deadbeef
#define ARGCHK2(x,y)    {ARGCHK1(x) ARGCHK1(y)}
#define ARGCHK3(x,y,z)  {ARGCHK1(x) ARGCHK1(y) ARGCHK1(z)}


#if ANASARGEEMENT
#define CHECKANAS(exp)  {A ZZZm=(A)(exp); if(ZZZm && !jt->jerr){ if((NOUN&AT(ZZZm))&&(!(ISGMP(ZZZm)))&&!ISSPARSE(AT(ZZZm))){I ZZZn; PRODRNK(ZZZn,AR(ZZZm),AS(ZZZm)); if(AN(ZZZm)!=ZZZn){fprintf(stderr,"AN() not agreed with */AS() : file %s line %d\n",__FILE__,__LINE__);SEGFAULT;}}}}
#else
#define CHECKANAS(exp)
#endif

// RETF is the normal function return.  For debugging we hook into it
#if AUDITEXECRESULTS && (FORCEVIRTUALINPUTS==2)
#define RETF(exp)       A ZZZz = (exp); if (!ZZZz && !jt->jerr) SEGFAULT; auditblock(jt,ZZZz,1,1); ZZZz = virtifnonip(jt,0,ZZZz); R ZZZz;
#else
#if MEMAUDIT&0x3e
#define RETF(exp)       {A ZZZz = (exp); DEADARG(ZZZz); AUDITZAP(ZZZz) R ZZZz;}
#else
#if FINDNULLRET   // When we return 0, we should always have an error code set.  trap if not
#define RETF(exp)       {A ZZZz = (exp); if(ZZZz==0)R0 R ZZZz;}
#else
#if ANASARGEEMENT   // For noun, AN() should always equal to */AS()  trap if not
#define RETF(exp)       {A ZZZz = (exp); CHECKANAS(ZZZz); R ZZZz;}
#else
#define RETF(exp)       R exp;
#endif
#endif
#endif
// Input is a byte.  It is replicated to all lanes of a UI
#endif
#if BW==64
#define REPLBYTETOW(in,out) (out=(UC)(in),out|=out<<8,out|=out<<16,out|=out<<32)
#else
#define REPLBYTETOW(in,out) (out=(UC)(in),out|=out<<8,out|=out<<16)
#endif
#if C_LE
// Output is pointer, Input is I/UI, count is # bytes to NOT store to output pointer (0-7).
#define STOREBYTES(out,in,n) {*(UI*)(out) = (*(UI*)(out)&~((UI)~(I)0 >> ((n)<<3))) | ((in)&((UI)~(I)0 >> ((n)<<3)));}
#endif
// Input is the name of word of bytes.  Result is modified name, 1 bit per input byte, spaced like B01s, with the bit 0 iff the corresponding input byte was all 0.  Non-boolean bits of result are garbage.
#define ZBYTESTOZBITS(b) (b=b|((b|(~b+VALIDBOOLEAN))>>7))  // for each byte: zero if b0 off, b7 off, and b7 turns on when you subtract 1 or 2
// to verify gah conversion #define RETF(exp)       { A retfff=(exp);  if ((retfff) && ((AT(retfff)&SPARSE && AN(retfff)!=1) || (!(AT(retfff)&SPARSE) && AN(retfff)!=prod(AR(retfff),AS(retfff)))))SEGFAULT;; R retfff; }
// #define SEGFAULT        (__builtin_trap())
#ifdef _WIN32
#define FSYNC_STDERR
#else
#define FSYNC_STDERR fsync(STDERR_FILENO);
#endif
#define SEGFAULT        ({do{ \
                         fprintf(stderr,"trap : file %s line %d\n",__FILE__,__LINE__); \
                         FSYNC_STDERR; \
                         (void)__builtin_trap(); \
                        }while(0);0;})
#define SGN(a)          ((I )(0<(a))-(I )(0>(a)))
#define SMAX            65535
#define SMIN            (-65536)
#if SY_64
#define SYMHASH(h,n)    (((UI)(h)*(UI)(n)>>32)+SYMLINFOSIZE)   // h is hash value for symbol; n is number of symbol chains (not including LINFO entries).  Never 0.
#else
#define SYMHASH(h,n)    ((UI)(((D)(h)*(D)(n)*(1.0/4294967296.0))+SYMLINFOSIZE))   // h is hash value for symbol; n is number of symbol chains (not including LINFO entries)
#endif
// symbol tables.   jt->locsyms is locals and jt->global is globals.  AN(table) gives #hashchains+1; if it's 1 we have an empty table, used to indicate that there are no locals
// (the empty table can also be recognized by its address which is not on a cacheline boundary)
// At all times we keep the k field of locsyms as a copy of jt->global so that if we need it for u./v. we know what the symbol tables were.  We could remove jt->global but that would cost
// some load instructions sometimes.  AM(local table) points to the previous local table in the stack, looping to self at end
#define SYMSETGLOBALINLOCAL(l,g) (AKGST(l)=(g))  // l is jt->locsyms, g is new global value
#define SYMSETGLOBAL(g) (jt->global=(g))  // g is new global value.  Do not disturb AKGST
#define SYMSETGLOBALS(l,g) (jt->global=(g), SYMSETGLOBALINLOCAL(l,jt->global))  // l is jt->locsyms, g is new global value
#define SYMSWITCHTOLOCAL(l) (jt->locsyms=(l), jt->global=AKGST(jt->locsyms))  // go to stacked local l
#define SYMRESTORELOCALGLOBAL(l,g) (jt->locsyms=(l), jt->global=(g))  // set locsyms/global but leave AKGST unchanged
#define SYMRESTORELOCALGLOBALS(l,g) (jt->locsyms=(l), SYMSETGLOBALS(l,g))  // set locsyms/global+AKGST
// unused#define SYMSWAPTOLOCAL(l,lsave) (lsave=jt->locsyms, SYMRESTOREFROMLOCAL(l))  // go to stacked local l, save current in lsave
#define SYMSETLOCAL(l) (jt->locsyms=(l), AKGST(jt->locsyms)=jt->global)  // change the locals to l
#define SYMPUSHLOCAL(l) (AM(l)=(I)jt->locsyms, SYMSETLOCAL(l))  // push l onto locals stack
#define SYMORIGIN JT(jt,sympv)  // the origin of the global symbol table
#define SYMGLOBALROOT SYMORIGIN[0].next   // the root of the shared free-symbol chain
#define SYMRESERVEPREFSUFF(n,pref,suff) if(unlikely(SYMNEXT(jt->symfreehead[0])==0||((n)>1&&SYMNEXT(SYMORIGIN[SYMNEXT(jt->symfreehead[0])].next)==0))){pref RZ(jtreservesym(jt,n)) suff}   // if call to reserve needed, bracket with pref/suff
#define SYMRESERVE(n) SYMRESERVEPREFSUFF(n,,)   // called outside of lock to make sure n symbols are available for assignment
// fa() the value (if there is one) when a symbol is deleted/reassigned.  If the symbol was ABANDONED, don't fa() because there was no ra() - but do revert 1 to 8..1 so that it may be freed by the caller as abandoned
// Implies that AM must not be modified when abandoned block is assigned to x/y.
// Clear KNOWNNAMED since we are removing the value from a name.  Never when PERMANENT, which can never be ABANDONED
// split into two parts: the symbol-dependent and not, so we can move the expensive part outside of lock
#define SYMVALFA1(l,faname) {if(faname!=0){if(unlikely(((l).flag&LWASABANDONED)!=0)){(l).flag&=~LWASABANDONED; AFLAGCLRKNOWN(faname); if(likely(AC(faname)<2))ACRESET(faname,ACINPLACE|ACUC1); faname=0;}}}
#define SYMVALFA2(faname) if(faname!=0){faactionrfo(jt,faname,AFLAGCLRKNOWN(faname))}   // must clear known before free, since once we reduce usect we cannot touch the block
#define SYMVALFA(l) {A v=QCWORD((l).fval); SYMVALFA1(l,v) SYMVALFA2(v)}   // l points to the symbol-table entry for the name
#define SETLOCALFVALTEST(val,sym,test) {if(likely(test))(sym)->name->mback.lookaside=(val); (sym)->fval=(val);}  // set value in local symbol, with copy to the lookaside if defined.  test is true if primary table
#define SETLOCALFVAL(val,sym,loc) SETLOCALFVALTEST(val,sym,AR(loc)&ARLSYMINUSE)  // set value in local symbol, with copy to the lookaside if defined.  Used when sym is in execution and thus flagged if primary
#define SZA             ((I)sizeof(A))
#define LGSZA    LGSZI  // we always require A and I to have same size
#define SZD             ((I)sizeof(D))
#define SZI             ((I)sizeof(I))
#define LGSZD    3  // lg(#bytes in a D)
#define SZI4            ((I)sizeof(I4))
#define LGSZI4   2  // lg (bytes in an I4)
#define SZUI4            ((I)sizeof(UI4))
#define LGSZUI4  2  // lg(#bytes in a UI4)
#define SZUS            ((I)sizeof(US))
#define LGSZUS   1  // lg(bytes in a US)
#define SZS            ((I)sizeof(S))
#define LGSZS   1  // lg (bytes in an S)

#if C_AVX2 || EMU_AVX2

#if HASFMA || 1  // fma emulated
// create quad-precision product of double-precision inputs.  outhi must not be an input; outlo can
#define TWOPROD(in0,in1,outhi,outlo) outhi=_mm256_mul_pd(in0,in1); outlo=_mm256_fmsub_pd(in0,in1,outhi);
#define TWOPROD1(in0,in1,outhi,outlo) {__m256d hhh=_mm256_set1_pd(in0); __m256d lll=_mm256_set1_pd(in1); __m256d ohhh,olll; TWOPROD(hhh,lll,ohhh,olll) outlo=_mm256_cvtsd_f64(olll); outhi=_mm256_cvtsd_f64(ohhh);}
// create quad-precision product of quad x double.  outlo can be qp0
// This result is not in canonical form: outlo may have magnitude more than 1 ULP of outhi, but not more than 2 ULP
#define TWOPRODQD(qp0,qp1,dp,outhi,outlo) TWOPROD(qp0,dp,outhi,outlo) outlo=_mm256_fmadd_pd(qp1,dp,outlo);
#endif

// create quad-precision sum of inputs, where it is not known which is larger  NOTE in0 and outhi might be identical.  outlo must not be an input.  Could reduce latency by 1 cycle be delaying blendv, but at a cost of 1 more instruction
#define TWOSUM(in0,in1,outhi,outlo) {__m256d s=_mm256_add_pd(in0,in1), t=_mm256_xor_pd(_mm256_sub_pd(in0,in1),s); /* single-prec diff & sum; sign of t=1 if in1 has larger |value| */ \
                                    outlo=_mm256_blendv_pd(in0,in1,t); t=_mm256_blendv_pd(in1,in0,t); /* outlo=val with larger abs t=val with smaller abs */ \
                                    outhi=s; outlo=_mm256_sub_pd(outlo,outhi); /* big-(big+small): implied val of -small after rounding */ \
                                    outlo=_mm256_add_pd(outlo,t);}  // amt by which actual value exceeds implied: this is the lost low precision
// Same, but we know first argument has bigger absval.  outhi cannot be an input; outlo can be the same as inbig
#define TWOSUMBS(inbig,insmall,outhi,outlo) {outhi=_mm256_add_pd(inbig,insmall); /* single-prec sum */ \
                                    outlo=_mm256_sub_pd(inbig,outhi); /* big-(big+small): implied val of -small after rounding */ \
                                    outlo=_mm256_add_pd(outlo,insmall);}  // amt by which actual value exceeds implied: this is the lost low precision
#define DPADD(hi0,lo0,hi1,lo1,outhi,outlo)  outhi=_mm256_add_pd(hi0,hi1); outlo=_mm256_add_pd(lo0,lo1);
// 3-address QP add
#define PLUSEE(x0,x1,y0,y1,z0,z1) {__m256d t,t0,t1;\
t0=_mm256_add_pd(x0,y0); t1=_mm256_sub_pd(t0,x0); \
t1=_mm256_add_pd(_mm256_sub_pd(x0,_mm256_sub_pd(t0,t1)),_mm256_sub_pd(y0,t1)); /* t1/t0 = x0+y0, QP */ \
t1=_mm256_add_pd(t1,_mm256_add_pd(x1,y1));  /* accumulate lower significance */ \
z0=_mm256_add_pd(t1,t0); z1=_mm256_add_pd(t1,_mm256_sub_pd(t0,z0));  /* remove any overlap */ \
}
// 3-address QP multiply
#define MULTEE(x0,x1,y0,y1,z0,z1) {__m256d t0,t1; \
TWOPROD(x0,y0,t0,t1)  /* pp0 in qp */ \
t1=_mm256_fmadd_pd(x0,y1,t1); t1=_mm256_fmadd_pd(x1,y0,t1); /* add in pp1 & 2 */ \
TWOSUMBS(t0,t1,z0,z1)  /* remove overlap */ \
}
// convert to canonical form: high & low are already separated in bits, but low must be forced to range -1/2ULP<=lo<1/2ULP (with only same-sign allowed if abs=0, opposite if abs=1/2ULP)
// mantmask is 0x000ff..f
#define CANONE(h,l) {__m256d mantis0=_mm256_castsi256_pd(_mm256_cmpeq_epi64(_mm256_castpd_si256(_mm256_and_pd(mantmask,l)),_mm256_setzero_si256())); /* 1s if mantissa is 0 */ \
if(unlikely(!_mm256_testz_pd(sgnbit,mantis0))){  /* if mantissa exactly 0, must check ends of interval */ \
 l=_mm256_blendv_pd(l,_mm256_and_pd(h,sgnbit),_mm256_cmp_pd(l,_mm256_setzero_pd(),_CMP_EQ_OQ));  /* if 0, make signs match */ \
 __m256d xferval=_mm256_and_pd(_mm256_add_pd(l,l),_mm256_cmp_pd(_mm256_fmsub_pd(_mm256_set1_pd(*(D*)&(I){0x3ca0000000000000}),_mm256_andnot_pd(mantmask,h),l),_mm256_setzero_pd(),_CMP_EQ_OQ)); \
   /* transfer 2*l if exponent of h is 53 more than l, and signs are identical */ \
 h=_mm256_add_pd(h,xferval); l=_mm256_sub_pd(l,xferval);  /* transfer significance */ \
}}
#endif

#ifndef TWOPROD1  // if FMA version not available for TWOPROD1, use slow way
#define TWOSPLIT1(a,x,y) y=(a)*134217729.0; x=y-(a); x=y-x; y=(a)-x;   // must avoid compiler tuning
#define TWOPROD1(in0,in1,outhi,outlo) {D i00, i01, i10, i11; TWOSPLIT1(in0,i00,i01) TWOSPLIT1(in1,i10,i11) outhi=(in0)*(in1); outlo=i01*i11 - (((outhi-i00*i10) - i01*i10) - i00*i11);}  // must avoid compiler tuning
#define TWOPROD(in0,in1,outhi,outlo) outhi=_mm256_mul_pd(in0,in1); outlo=_mm256_fmsub_pd(in0,in1,outhi);
#define TWOPRODQD(qp0,qp1,dp,outhi,outlo) TWOPROD(qp0,dp,outhi,outlo) outlo=_mm256_fmadd_pd(qp1,dp,outlo);
#endif

#define TWOSUM1(in0,in1,outhi,outlo) {D t=(in0)+(in1); outlo=t-(in0); outlo=((in0) - (t-outlo)) + ((in1)-outlo); outhi=t;}  //  in0 and outhi might be identical
#define TWOSUMBS1(inbig,insmall,outhi,outlo) outhi=inbig+insmall; outlo=inbig-outhi; outlo=outlo+insmall; //  outhi cannot be an input; outlo can be the same as inbig
#define DPADD1(hi0,lo0,hi1,lo1,outhi,outlo)  outhi=hi0+hi1; outlo=lo0+lo1;
#define TWOPRODE1(ein0,ein1) ({D dh0,dh1,dl0,dl1; E t0,t1,t2; TWOPROD1(ein0.hi,ein1.hi,dh0,dl0) dl0+=ein0.hi*ein1.lo; dl0+=ein0.lo*ein1.hi; TWOSUMBS1(dh0,dl0,dh1,dl1) CANONE1(dh1,dl1) })  // return E product
// finish conversion to canonical form: high & low are already separated in bits, but low must be forced to range -1/2ULP<=lo<1/2ULP (with only same-sign allowed if abs=0, opposite if abs=1/2ULP)
#define CANONE1(h,l) ({if(unlikely((*(IL*)&l&0x000fffffffffffff)==0)){if(l==0)*(IL*)&l=*(IL*)&h&0x8000000000000000; else if(((*(IL*)&h&~0x000fffffffffffff)-0x0350000000000000)==*(IL*)&l){h+=2*l; l=-l;}} (E){.hi=h,.lo=l}; })

#define VAL1            '\001'
#define VAL2            '\002'
// like vec(INT,n,v), but without the call and using shape-copy
#define VECI(z,n,v) {if(n==0)z=mtvi; else{GATV0(z,INT,(I)(n),1); MCISH(IAV1(z),(v),(I)(n));}}
#define POPMSGS jt->emsgstate=_e;  // restore previous state
#define MAYBEPUSHNOJTJERR(pushcond) C _e=jt->emsgstate; if(pushcond)jt->emsgstate|=EMSGSTATEFORMATTED;  // turn off jt->jerr by pretending we've already done it
#define PUSHNOJTJERR MAYBEPUSHNOJTJERR(1);  // turn off jt->jerr by pretending we've already done it
#define MAYBEWITHJTJERROFF(offcond,stmt) {MAYBEPUSHNOJTJERR(offcond) stmt POPMSGS}  // execute stmt, optionally with msgs off.  Use only around internal functions that never need to retry
#define WITHJTJERROFF(stmt) MAYBEWITHJTJERROFF(1,stmt)  // execute stmt, never taking any error processing including setting jt->jerr.  Use only around internal functions that never need to retry
#define MAYBEPUSHNOMSGS(pushcond) C _e=jt->emsgstate; if(pushcond)jt->emsgstate|=EMSGSTATENOTEXT;  // turn off message formatting by pretending we've already done it
#define PUSHNOMSGS MAYBEPUSHNOMSGS(1);  // turn off message formatting by pretending we've already done it
#define MAYBEWITHMSGSOFF(offcond,stmt) {MAYBEPUSHNOMSGS(offcond) stmt POPMSGS}  // execute stmt, optionally with msgs off.  Use only around internal functions
#define WITHMSGSOFF(v,expr) (v=({PUSHNOMSGS A z=expr; POPMSGS z;}))  // execute stmt with debug/eformat turned off; restore at end.  Sets jt->jerr if error, and should be used when calling possible user code
#define MAYBEWITHDEBUG(dbg,jt,stmt) if(dbg){stmt}else{UC _d=jt->uflags.trace&TRACEDB;jt->uflags.trace&=~TRACEDB; \
 US _e=jt->emsgstate; jt->emsgstate|=EMSGSTATENOTEXT|EMSGSTATENOLINE|EMSGSTATENOEFORMAT|EMSGSTATETRAPPING; \
 stmt jt->uflags.trace=_d|(jt->uflags.trace&~TRACEDB); jt->emsgstate=_e;}  // execute stmt with debug/eformat turned off; restore at end.  Sets jt->jerr if error, and should be used when calling possible user code.
               //  We would like to set TRAPPING only if tracedb is set because TRAPPING suppresses post-mortem, and we want to offer pm if debug is off; but many places run WITHDEBUGOFF to run, say, on a cell
               // of fills, which really is trapping.  If we find an error that is not offered for pm, we should look to ue a different error-test there.
#define WITHDEBUGOFF(stmt) MAYBEWITHDEBUG(0,jt,stmt)
#define WITHEFORMATDEFERRED(stmt) {US _e=jt->emsgstate; jt->emsgstate|=EMSGSTATENOTEXT|EMSGSTATENOLINE|EMSGSTATENOEFORMAT; \
 stmt US _f=jt->emsgstate; jt->emsgstate=_e|(_f&EMSGSTATEUSERMSG); \
 if(unlikely(jt->jerr!=0)&&likely(_f&EMSGSTATENOTEXT)){UC _d=jt->jerr; RESIGERR(_d)}}  // run stmt, but suppress eformatting & resignal any error so as to use caller's eformat.  If stmt set USERMSG, keep it to preserve the msg line
        //  Exception: in EMSGSTATENOTEXT was turned off (and not restored), we figure that user used 13!:8, which we don't eformat, so we don't resignal it
// If the abandoned value we want to ra is likely the last thing on the tstack, look to see if it is.  If so, just back up the tstack (if that backs over to the chain field, that will never match
// the ZAP pointer and we will not modify tnextpushp).  Otherwise ZAP the block
// It would be a disaster to back the tstack to in front of a valid 'old' pointer held somewhere.  The subsequent tpop would never end.  The case cannot occur, because we set 'old'
// only before sentence execution, and there is no way for an abandoned value to come from a higher level (name:_ pushes a stack entry at the current level).
// We do one store: either back up tnextpushp by 1, or zap w
#define ZAPTSTACKEND(w) {A *modloc=AZAPLOC(w); I modval=(I)(jt->tnextpushp-1); modloc=(I)AZAPLOC(w)==modval?(A*)&jt->tnextpushp:modloc; modval=(I)AZAPLOC(w)==modval?modval:0; *modloc=(A)modval;}

#if C_LE
#if BW==64
#define IHALF0  0x00000000ffffffffLL
#else
#define IHALF0  0x0000ffff
#endif
#define B0000   0x00000000
#define B0001   0x01000000
#define B0010   0x00010000
#define B0011   0x01010000
#define B0100   0x00000100
#define B0101   0x01000100
#define B0110   0x00010100
#define B0111   0x01010100
#define B1000   0x00000001
#define B1001   0x01000001
#define B1010   0x00010001
#define B1011   0x01010001
#define B1100   0x00000101
#define B1101   0x01000101
#define B1110   0x00010101
#define B1111   0x01010101
#define BS00    0x0000
#define BS01    0x0100
#define BS10    0x0001
#define BS11    0x0101
#else
#if BW==64
#define IHALF0  0xffffffff00000000LL
#else
#define IHALF0  0xffff0000
#endif
#define B0000   0x00000000
#define B0001   0x00000001
#define B0010   0x00000100
#define B0011   0x00000101
#define B0100   0x00010000
#define B0101   0x00010001
#define B0110   0x00010100
#define B0111   0x00010101
#define B1000   0x01000000
#define B1001   0x01000001
#define B1010   0x01000100
#define B1011   0x01000101
#define B1100   0x01010000
#define B1101   0x01010001
#define B1110   0x01010100
#define B1111   0x01010101
#define BS00    0x0000
#define BS01    0x0001
#define BS10    0x0100
#define BS11    0x0101
#endif



#if defined(__APPLE__) && defined(__aarch64__)
#define CACHELINESIZE 128  // size of processor cache line, in case we align to it
#else
#define CACHELINESIZE 64  // size of processor cache line, in case we align to it
#endif
#define ABDY 64  // minimum alignment for any A block (lower bits are used as flags)
#define VIRTPAGESIZE 4096  // size of the memory mapped by a single TLB entry


// flags in call to cachedmmult and blockedmmult
#define FLGCMPX 0
#define FLGCMP BIT(FLGCMPX)  // arguments are complex
#define FLGAUTRIX 1
#define FLGAUTRI BIT(FLGAUTRIX)  // left arg is upper-triangular
#define FLGWUTRIX 2
#define FLGWUTRI BIT(FLGWUTRIX)  // left arg is upper-triangular
#define FLGINTX 3
#define FLGINT BIT(FLGINTX)  // args are INT
#define FLGZFIRSTX 4
#define FLGZFIRST BIT(FLGZFIRSTX)  // first pass of the Z values, use 0
#define FLGZLASTX 5
#define FLGZLAST BIT(FLGZLASTX)  // last pass of the Z values, write to output
#define FLGWMINUSZX 6
#define FLGWMINUSZ BIT(FLGWMINUSZX)  // calculate z-x*y rather than x*y.  Used by %.




#if !defined(C_CRC32C)
#if C_AVX2 || (defined (__SSE4_2__) && (defined(__x86_64__)||defined(__wasm64__))) || defined(__aarch64__) || defined(_M_ARM64) || EMU_AVX2
#define C_CRC32C 1
#else
#define C_CRC32C 0
#endif

// JE source assumption of C_CRC32C
#if !(C_AVX2 || EMU_AVX2)
#undef C_CRC32C
#define C_CRC32C 0
#endif
#endif

// use viavx.c instead of vi.c
#if C_CRC32C && (C_AVX2 || EMU_AVX2)
#define C_VIAVX 1
#else
#define C_VIAVX 0
#endif

#define J struct JSTstruct *


#include "jtype.h"
#include "m.h"
#include "jt.h"
#if defined(_JDLL) || defined(JAMALGAM)
#include "ja.h"
#include "jc.h"
#include "jerr.h"
#endif

// ************* primitive function declarations **********************

typedef I AHDR1FN(J RESTRICT jt,I n,void* z,void* x);  // negative return is offset to failure point in >. or <.
typedef I AHDR2FN(I m,void* RESTRICTI z,void* RESTRICTI x,void* RESTRICTI y,I n,J jt);  // negative return is failure point for integer multiply
#define AHDR2(f,Tz,Tx,Ty) I f(I m,Tz* RESTRICTI z,Tx* RESTRICTI x,Ty* RESTRICTI y,I n,J jt)  // must match VF, AHDR2FN  n is #repeats of arg; if n neg, repeat x ~n times.  m is # times to repeat an n-cell

// following must match AHDR2FN
#define OP1XYZ(name,Tz,Tx,Ty,pfx) I name##1##Tx##Ty##Tz(I m, Tz *z, Tx *x, Ty *y, I n, J jt){DO(~m, z[i]=pfx(x[i],y[i]);) R EVOK;}
typedef I AHDRPFN(I d,I n,I m,void* RESTRICTI x,void* RESTRICTI z,J jt);  // these 3 must be the same for now, for VARPS.  The return is never negative
typedef I AHDRRFN(I d,I n,I m,void* RESTRICTI x,void* RESTRICTI z,J jt);
typedef I AHDRSFN(I d,I n,I m,void* RESTRICTI x,void* RESTRICTI z,J jt);

  // Calculate m: #cells of w to operate on; d: #atoms in an item of a cell of w (a cell to which u is applied);
 // Create  r: the effective rank; f: length of frame; n: # items in a CELL of w
#define AHDRP(f,Tz,Tx)          I f(I d,I n,I m,Tx* RESTRICTI x,Tz* RESTRICTI z,J jt)  // m is # cells to operate on; n is # items in 1 such cell; d is # atoms in one such item
#define AHDRR(f,Tz,Tx)          I f(I d,I n,I m,Tx* RESTRICTI x,Tz* RESTRICTI z,J jt)  // m is # cells to operate on; n is # items in 1 such cell; d is # atoms in one such item
#define AHDRS(f,Tz,Tx)          I f(I d,I n,I m,Tx* RESTRICTI x,Tz* RESTRICTI z,J jt)  // m is # cells to operate on; n is # items in 1 such cell; d is # atoms in one such item


#define AHDR1(f,Tz,Tx)          I f(J RESTRICT jt,I n,Tz* z,Tx* x)   // must match VA1F, AHDR1FN
#define AMON(f,Tz,Tx,stmt)      AHDR1(f,Tz,Tx){DQ(n, {stmt} ++z; ++x;); R EVOK;}
#define AMONPS(f,Tz,Tx,prefix,stmt,suffix)      AHDR1(f,Tz,Tx){prefix DQ(n, {stmt} ++z; ++x;) suffix}
#define HDR1JERR I rc=jt->jerr; jt->jerr=0; R rc?rc:EVOK;   // translate no error to no-error value
#define HDR1JERRNAN I rc=jt->jerr; rc=NANTEST?EVNAN:rc; jt->jerr=0; R rc?rc:EVOK;   // translate no error to no-error value

#include "jlib.h"
#if defined(_JDLL)||defined(JAMALGAM)
#include "mt.h"
#include "je.h"
#include "va.h"
#include "vq.h"
#include "vx.h"
#include "vz.h"
#include "a.h"
#include "s.h"
#include "jgmp.h"
#endif


// CTTZ(w) counts trailing zeros in low 32 bits of w.  Result is undefined if w is 0.
// CTTZZ(w) does the same, but returns 32 if w is 0
// CTTZI(w) counts trailing zeros in an argument of type I (32 or 64 bits depending on architecture)

// CTTZ uses the single-instruction count-trailing-zeros instruction to convert
// a 1-bit mask to a bit number.  If this instruction is available on your architecture/compiler,
// you should use the compiler intrinsic to create this instruction, and define the CTTZ and CTTZZ
// macros to use the instruction inline.  It is used enough in the J engine to make a difference.

// If you set AUDITCOMPILER to 1, i.c will include code to test CTTZ (and signed shift) on startup and crash if it
// does not perform properly, as a debugging aid.

// If CTTZ is not defined, the default routine defined in u.c will be used.  You can look there
// for the complete spec for CTTZ and CTTZZ.

// CTLZ(I) returns the bit position of the highest 1-bit

// CT1I returns the number of 1-bits.

#ifdef __GNUC__
#define CTTZ(w) __builtin_ctzl((UINT)(w))
#if SY_64
#define CTTZI(w) __builtin_ctzll((UI)(w))
#if (!C_AVX2) && (defined(__i386__) || defined(__x86_64__) || defined(_M_X64) || defined(_M_IX86))
#define CTLZI(w) (63-__builtin_clzll((UI)(w)|1))  // use this if we fear garbage if w=0
#else
#define CTLZI(w) (63-__builtin_clzll((UI)(w)))
#endif
#define CT1I(w) __builtin_popcountll((UI)(w))
#else
#define CTTZI(w) __builtin_ctzl((UINT)(w))
#if (!C_AVX2) && (defined(__i386__) || defined(__x86_64__) || defined(_M_X64) || defined(_M_IX86))
#define CTLZI(w) (31-__builtin_clzl((UI)(w)|1))  // use this if we fear garbage if w=0
#else
#define CTLZI(w) (31-__builtin_clzl((UI)(w)))
#endif
#define CT1I(w) __builtin_popcountl((UI)(w))
#endif
#define CTTZZ(w) ((w)==0 ? 32 : CTTZ(w))   // use this if we need 32 when w=0
#endif

// For older processors, TZCNT is executed as BSF, which differs from TZCNT in that it does not
// set the Z flag if the result is 0.  The optimizer sometimes turns a switch into tests rather than a branch
// table, and it expects TZCNT to set the Z flag properly.  We use CTTZNOFLAG to keep it in range
#define CTTZNOFLAG(w) (CTTZ(w)&31)

// parallel bit extract/deposit.  Operate on UI types.  In our use, the second argument is constant, so that if the compiler has to emulate
// the instruction it won't take too long.  It would be a good idea to check the generated code to ensure the compiler does this
#define SHMSK(s,x,m)  (((UI)(s)>>(x))&(m))  // x is bit#, m need not be contiguous.  x and m can be variables.  Use this version in constant expressions
#define SHMSK8(s,x,m)  (((UI8)(s)>>(x))&(m))  // x is bit#, m need not be contiguous.  x and m can be variables.  Use this version in constant expressions
#if C_AVX2 && (defined(__clang__) || !defined(_WIN32)) // more precisely, BMI2 support.  MINGW32 gcc missing _pext_u64
#define PEXT(s,m) _pext_u64((UI)(s),(UI)(m))
#define PEXT0(s,x,m)  _pext_u64((UI)(s),((UI)(m)<<(x)))  // x is bit#, m must be contiguous starting at bit 0.  x and m should be compile-time constants; otherwise use SHMSK
// scafdebug #define PEXT0(s,x,m)  ((m)&((m)+1)?SEGFAULT:_pext_u64((UI)(s),((UI)(m)<<(x))))  //use this to ensure masks OK after major changes in bit numbering
#define PEXT08(s,x,m) PEXT0(s,x,m)   // must be 8-byte value
#define PDEP(s,m) _pdep_u64((UI)(s),(UI)(m))
#else
#define PEXT0(s,x,m) SHMSK(s,x,m)  // x is bit#, m must be contiguous
#define PEXT08(s,x,m) SHMSK8(s,x,m)  // x is bit#, m must be contiguous
#define _bzhi_u64(s,i) ((UI8)(s)<<(64-((i)&255))>>(64-((i)&255)))  // does not allow i=0
#endif
#ifndef offsetof
#ifdef __GNUC__
#define offsetof(TYPE, MEMBER)  __builtin_offsetof (TYPE, MEMBER)
#else
#define offsetof(TYPE, MEMBER) ((size_t) &((TYPE *)0)->MEMBER)
#endif
#endif

// Given SZI B01s read into p, pack the bits into the MSBs of p and clear the lower bits of p
#if C_LE  // if anybody makes a bigendian CPU we'll have to recode
#if BW==64
#ifdef PEXT
#define PACKBITS(p) {p=PEXT(p,VALIDBOOLEAN)<<(BW-SZI);}
#define PACKBITSINTO(p,out) {out=PACKBITS(p)|(out>>SZI);}  // pack and shift into out, which must be unsigned
#else
// this is what it should be #define PACKBITS(p) {p|=p>>7LL;p|=p>>14LL;p|=p>>28LL;p<<=56LL;}
#define PACKBITS(p) {p&=VALIDBOOLEAN; p|=p>>7LL;p|=p>>14LL;p|=p<<28LL;p&=0xff0000000; p<<=28LL;}  // this generates one extra instruction, rather than the 3 for the correct version
#define PACKBITSINTO(p,out) {p&=VALIDBOOLEAN; p|=p>>7LL;p|=p>>14LL;out=((p|(p>>28LL))<<56)|(out>>SZI);}  // pack and shift into out, which must be unsigned
#endif
#else
#define PACKBITS(p) {p&=VALIDBOOLEAN; p|=p>>7LL;p|=p>>14LL;p<<=28LL;}
#define PACKBITSINTO(p,out) {p&=VALIDBOOLEAN; p|=p>>7LL;p|=p>>14LL;out=(p<<28)|(out>>SZI);}  // pack and shift into out
#endif
#endif

// Insert other compilers/architectures here

// Insert CTLZ here if CTTZ is not available

// If your machine supports count-leading-zeros but not count-trailing-zeros, you can define the macros
// CTLZ/CTLZI, which returns the number of high-order zeros in the low 32 bits of its argument, and the following
// CTTZ will be defined:
#if defined(CTLZ) && !defined(CTTZ)
#define CTTZ(w) (31-CTLZ((w)&-(w)))
#define CTTZI(w) (63-CTLZI((w)&-(w)))
#define CTTZZ(w) (0xffffffff&(w) ? CTTZ(w) : 32)
#endif

// If CTTZ is not defined, the following code will use the default from u.c:
#if !defined(CTTZ)
extern I CTTZ(I);
extern I CTTZI(I);
extern I CTTZZ(I);
#endif
#if !defined(CTLZI)
extern UI4 CTLZI_(UI,UI4*);
#define CTLZI(in) CTLZI_(in)
#endif

#if C_AVX2&&__x86_64__
#define BLSI(x) _blsi_u64(x)
#define BLSR(x) _blsr_u64(x)
#else
#define BLSI(x) ((x)&-(x))
#define BLSR(x) ((x)&~BLSI(x))
#endif

static inline UI4 rol32(UI4 x,I s){ R (x<<s)|(x>>(32-s)); }
static inline UI4 ror32(UI4 x,I s){ R (x>>s)|(x<<(32-s)); }

// Set these switches for testing
#define AUDITBP 0  // Verify that bp() returns expected data
#define AUDITCOMPILER 0  // Verify compiler features CTTZ, signed >>


// JPFX("here we are\n")
// JPF("size is %i\n", v)
// JPF("size and extra: %i %i\n", (v,x))
#define JPFX(s)  {char b[1000]; sprintf(b, s);    jsto(gjt,MTYOFM,b);}
#define JPF(s,v) {char b[1000]; sprintf(b, s, v); jsto(gjt,MTYOFM,b);}
extern JS gjt; // global for JPF (procs without jt)

#if SY_WINCE_MIPS
/* strchr fails for CE MIPS - neg chars - spellit fails in ws.c for f=.+.  */
#define strchr(a,b)     (C*)strchr((unsigned char*)(a), (unsigned char)(b))
#endif
#if (defined(__arm__)||defined(__aarch64__)||defined(_M_ARM64)) && !defined(__APPLE__)
// option -fsigned-char in android and raspberry
#ifdef strchr
#undef strchr
#endif
#define strchr(a,b)     (C*)strchr((unsigned char*)(a), (unsigned char)(b))
#endif
#define ZZ(x)

#if defined(__wasm__)
#define FE_INVALID    1
#define __FE_DENORM   2
#define FE_DIVBYZERO  4
#define FE_OVERFLOW   8
#define FE_UNDERFLOW  16
#define FE_INEXACT    32
#endif

/* workaround clang branch prediction side effect */
#if defined(__clang__) && ( (__clang_major__ > 3) || ((__clang_major__ == 3) && (__clang_minor__ > 3)))
#define dmul2(u,v) ({__asm__("" ::: "cc");(u)*(v);})
#define ddiv2(u,v) ({__asm__("" ::: "cc");(u)/(v);})
#else
#define dmul2(u,v) ((u)*(v))
#define ddiv2(u,v) ((u)/(v))
#endif

/* (hopefully) turn off some re-scheduling optimization  */
#ifdef __GNUC__
#define CCBLOCK __asm__("" ::: "cc")
#else
#define CCBLOCK
#endif

#include <fenv.h>
#if SYS & SYS_UNIX
// bug clang isnan(x) set NaN flag if x is NaN
#if defined(ANDROID) && (defined(__aarch32__)||defined(__arm__))
#define _isnan       __builtin_isnan
#else
#define _isnan       isnan
#endif
#define _SW_INVALID  FE_INVALID
#endif

// Return the FP exception flags INVALID and DIVBYZERO and clear them
#if defined(__x86_64__)
static inline UINT jclearfp(void){__asm__ volatile("":::"memory"); UINT c=_mm_getcsr();
 if(unlikely(c&(_MM_EXCEPT_INVALID|_MM_EXCEPT_DIV_ZERO)))_mm_setcsr(c&~(UINT)_MM_EXCEPT_MASK);
 return (c&_MM_EXCEPT_INVALID?_SW_INVALID:0)+(c&_MM_EXCEPT_DIV_ZERO?FE_DIVBYZERO:0);
}
#elif defined(__aarch64__)
static inline UINT jclearfp(void){UI8 c; __asm__ volatile("mrs %0, fpsr":"=r"(c)::"memory");
 if(unlikely(c&3))__asm__ volatile("msr fpsr, %0"::"r"(c&~(UI8)0x1f):"memory");
 return (c&1?_SW_INVALID:0)+(c&2?FE_DIVBYZERO:0);
}
#elif SYS & SYS_UNIX
static inline UINT jclearfp(void){UINT c=fetestexcept(FE_INVALID|FE_DIVBYZERO);
 if(unlikely(c))feclearexcept(FE_ALL_EXCEPT);
 return c;
}
#else
static inline UINT jclearfp(void){return _clearfp();}  // 32-bit Windows
#endif

// Define integer multiply, *z=x*y but do something else if integer overflow.
// Depending on the compiler, the overflowed result may or may not have been stored
#if SY_64

#if C_USEMULTINTRINSIC
#if defined(MMSC_VER)  // SY_WIN32
#define DPMULDECLS
// DPMUL: *z=x*y, execute s if overflow
#define DPMUL(x,y,z,s) {I _l,_h; *z=_l=_mul128(x,y,&_h); if(_h+(SGNTO0(_l))){s}}
#define DPMULDDECLS
#define DPMULD(x,y,z,s) {I _h; z=_mul128(x,y,&_h); if(_h+(SGNTO0(z))){s}}
#define DPMULDZ(x,y,z) DPMULD(x,y,z,z=0;)
#define DPMULDE(x,y,z)  DPMULD(x,y,z,ASSERT(0,EVLIMIT))
#define DPUMUL(x,y,z,h) {z=_umul128((x),(y),&(h));}  // product in z and h
#define DPUMULH(x,y,h) {_umul128((x),(y),&(h));}  // high product in h
#else
#define DPMULDECLS
#define DPMUL(x,y,z,s) if(unlikely(__builtin_smulll_overflow(x,y,z))){s}
#define DPMULDDECLS
#define DPMULD(x,y,z,s) if(unlikely(__builtin_smulll_overflow(x,y,&z))){s}  // x*y -> z
#define DPMULDZ(x,y,z) z=__builtin_smulll_overflow(x,y,&z)?0:z;
#define DPMULDE(x,y,z) ASSERT(!__builtin_smulll_overflow(x,y,&z),EVLIMIT)
#define DPUMUL(x,y,z,h) {__int128 _t; _t=(__int128)(x)*(__int128)(y); z=(I)_t; h=(I)(_t>>64);}  // product in z and h
#define DPUMULH(x,y,h) {__int128 _t; _t=(__int128)(x)*(__int128)(y); h=(I)(_t>>64);}  // high product in h
#define DPUMULU(x,y,z,h) {__uint128_t _t=(__uint128_t)(x)*(__uint128_t)(y);z=(UI)_t;h=(UI)(_t>>64);}
#endif
#else // C_USEMULTINTRINSIC 0 - use standard-C version (64-bit)
#define DPMULDECLS
#define DPMUL(x,y,z,s) {I _l, _x=(x), _y=(y); D _d; _l=_x*_y; _d=(D)_x*(D)_y-(D)_l; *z=_l; _d=ABS(_d); if(_d>1e8){s}}  // *z may be the same as x or y
#define DPMULDDECLS
#define DPMULD(x,y,z,s) {I _l, _x=(x), _y=(y); D _d; _l=_x*_y; _d=(D)_x*(D)_y-(D)_l; z=_l; _d=ABS(_d); if(_d>1e8){s}}
#define DPMULDZ(x,y,z) DPMULD(x,y,z,z=0;)
#define DPMULDE(x,y,z)  DPMULD(x,y,z,ASSERT(0,EVLIMIT))
#endif

#else  // 32-bit

#if C_USEMULTINTRINSIC
#if defined(MMSC_VER)  // SY_WIN32
// optimizer can't handle this #define SPDPADD(addend, sumlo, sumhi) {C c; c=_addcarry_u32(0,addend,sumlo,&sumlo); _addcarry_u32(c,0,sumhi,&sumhi);}
#define DPMULDECLS unsigned __int64 _p;
#define DPMUL(x,y,z,s) _p = __emul(x,y); *z=(I)_p; if((_p+0x80000000U)>0xFFFFFFFFU){s}
#define DPMULDDECLS unsigned __int64 _p;
#define DPMULD(x,y,z,s) _p = __emul(x,y); z=(I)_p; if((_p+0x80000000U)>0xFFFFFFFFU){s}
#else
#define DPMULDECLS
#define DPMUL(x,y,z,s) if(__builtin_smul_overflow(x,y,z)){s}
#define DPMULDDECLS
#define DPMULD(x,y,z,s) if(__builtin_smul_overflow(x,y,&z)){s}
#endif
#else // C_USEMULTINTRINSIC 0 - use standard-C version (32-bit)
#define DPMULDECLS D _p;
#define DPMUL(x,y,z,s) _p = (D)x*(D)y; *z=(I)_p; if(_p>IMAX||_p<IMIN){s}
#define DPMULDDECLS D _p;
#define DPMULD(x,y,z,s) _p = (D)x*(D)y; z=(I)_p; if(_p>IMAX||_p<IMIN){s}
#endif
#define DPMULDZ(x,y,z) DPMULD(x,y,z,z=0;)
#define DPMULDE(x,y,z) RE(z=mult(x,y))

#endif
// end of multiply builtins

// define single+double-precision integer add
#if SY_64
#define ADDCI(a,b,ci,co) __builtin_addcll(a,b,ci,&co)
#define SUBCI(a,b,ci,co) __builtin_subcll(a,b,ci,&co)
#if defined(MMSC_VER)  // SY_WIN32
#define SPDPADD(addend, sumlo, sumhi) {C c; c=_addcarry_u64(0,addend,sumlo,&sumlo); _addcarry_u64(c,0,sumhi,&sumhi);}
#endif
#else
#define ADDCI(a,b,ci,co) __builtin_addcl(a,b,ci,&co)
#define SUBCI(a,b,ci,co) __builtin_subcl(a,b,ci,&co)
#endif

#ifndef SPDPADD   // default version for systems without addcarry
#define SPDPADD(addend, sumlo, sumhi) sumlo += addend; sumhi += (addend > sumlo);
#endif
// end of addition builtins

// aligned memory allocation, assume align is power of 2
static INLINE void* aligned_malloc(size_t size, size_t align) {
 void *result;
 align = (align>=sizeof(void*))?align:sizeof(void*);
#ifdef _WIN32
 result = _aligned_malloc(size, align);
#elif ( !defined(ANDROID) || defined(__LP64__) )
/* posix_memalign does NOT set errno on failure; the error is returned */
 int err;
 if((err=posix_memalign(&result, align, size))){ errno = err; result = 0;}
#else
 void *mem = malloc(size+(align-1)+sizeof(void*));
 if(mem){
  result = (void*)((uintptr_t)(mem+(align-1)+sizeof(void*)) & ~(align-1));
  ((void**)result)[-1] = mem;
 } else result = 0;
#endif
 return result;
}

static INLINE void aligned_free(void *ptr) {
#ifdef _WIN32
 _aligned_free(ptr);
#elif ( !defined(ANDROID) || defined(__LP64__) )
 free(ptr);
#else
 free(((void**)ptr)[-1]);
#endif
}

// Create (x&y) where x and y are signed, so we can test for overflow.
#if defined(MMSC_VER)  // SY_WIN32
#define XANDY(x,y) ((x)&(y))
#else
#define XANDY(x,y) ((I)((UI)(x)&(UI)(y)))
#endif

// Supported in architecture ARMv8.1 and later
#if defined(__aarch64__) || defined(_M_ARM64)
  #define CRC32CW(crc, value) __asm__("crc32cw %w[c], %w[c], %w[v]":[c]"+r"(crc):[v]"r"(value))
  #define CRC32CX(crc, value) __asm__("crc32cx %w[c], %w[c], %x[v]":[c]"+r"(crc):[v]"r"(value))
  #define CRC32(crc,value)  ({ uint32_t crci=crc; CRC32CW(crci, value); crci; })
  #define CRC32L(crc,value) ({ uint64_t crci=crc; CRC32CX(crci, value); crci; })
  #define CRC32LL CRC32L                 // takes UIL (8 bytes), return UI

// The following definitions are used only in builds for the AVX instruction set
// 64-bit Atom cpu in android has hardware crc32c but not AVX
#elif defined(__SSE4_2__) && defined(__x86_64__)
  #if defined(MMSC_VER)  // SY_WIN32
    // Visual Studio definitions
    #define CRC32(x,y) _mm_crc32_u32(x,y)  // takes UI4, returns UI4
    #define CRC32L(x,y) _mm_crc32_u64(x,y)  // takes UI, returns UI (top 32 bits 0)
  #else
    // gcc/clang definition
    #define CRC32(x,y) __builtin_ia32_crc32si(x,y)  // returns UI4
    #define CRC32L(x,y) __builtin_ia32_crc32di(x,y)  // returns UI
  #endif
  #define CRC32LL CRC32L                 // takes UIL (8 bytes), return UI

#else   // we use CRC32 for fast hashing; if not fast, we'll do it another way
#if defined(_WIN64)||defined(__LP64__)
  extern uint64_t crc32csb8(uint64_t crc, uint64_t value);
#else
  extern uint32_t crc32csb8(uint32_t crc, uint64_t value);
#endif
  extern uint32_t crc32csb4(uint32_t crc, uint32_t value);
  #define CRC32(x,y)  crc32csb4(x,y) // returns UI4
  #define CRC32L(x,y) crc32csb8(x,y) // returns UI
  #define CRC32LL CRC32L                 // takes UIL (8 bytes), return UI
#endif

#if defined(__has_builtin)
#if !__has_builtin(__builtin_rotateleft16)
#define __builtin_rotateleft16(v,n) (((US)(v)<<(n))|((US)(v)>>(16-(n))))
#endif
#if !__has_builtin(__builtin_rotateleft32)
#define __builtin_rotateleft32(v,n) (((UI4)(v)<<(n))|((UI4)(v)>>(32-(n))))
#endif
#else
#define __builtin_rotateleft16(v,n) (((US)(v)<<(n))|((US)(v)>>(16-(n))))
#define __builtin_rotateleft32(v,n) (((UI4)(v)<<(n))|((UI4)(v)>>(32-(n))))
#endif

// Support for alignment

#if ALIGNREQ&0xf  // load/store must be aligned.  We do not distinguish boundaries
#define LDWALIGN(T,addr) ({T zzzv; I zzzi=sizeof(T)-1; do{zzzv=(zzzv<<BB)+((UI1*)(addr))[zzzi];}while(--zzzi>=0); zzzv;})
#define STWALIGN(len,addr,data) ({I##len zzzv=data; I zzzi=0; do{((*UI1)(addr))[zzzi]=(UI1)zzzv; zzzz>>=BB;}while(++zzzi<len); zzzv;})
#else
#define LDWALIGN(T,addr) (*(T *)(addr))
#define STWALIGN(len,addr,data) ((*(T *)(addr))=(data))
#endif
#define LDI4(addr) LDWALIGN(UI4,addr)
#define LDI8(addr) LDWALIGN(I8,addr)
#define LDUI8(addr) LDWALIGN(UI8,addr)
#define LDI(addr) LDWALIGN(I,addr)
#define ST4(addr) STWALIGN(len,addr,data)
#define ST8(addr) STWALIGN(8,addr,data)
#define STI(addr) STWALIGN(sizeof(I),addr,data)
