#!/bin/sh
set -e

cd "$(dirname "$0")"
echo "entering $(pwd)"

unameop=$(uname -o || uname -s)
eval "$(./jplatform64.sh)"

unset TARGET

NO_UNDEFINED=${NO_UNDEFINED:=0}
OPTL=${OPTL:="-O2"}
OPTLD=${OPTLD:="-O2"}

if [ "" = "$CFLAGS" ]; then
 # OPTLEVEL will be merged back into CFLAGS, further down
 # OPTLEVEL is probably overly elaborate, but it works
 case "$_DEBUG" in
  1|2|3)
   if [ "$OPTLD" = "-O0" ]; then
    OPTLEVEL=" $OPTLD -g -DOPTMO0 "
   else
    OPTLEVEL=" $OPTLD -g "
   fi
   DEBUG=1
   NASM_FLAGS="-g"
   ;;
  *)
   if [ "$OPTL" = "-O0" ]; then
    OPTLEVEL=" $OPTL -DOPTMO0 "
   else
    OPTLEVEL=" $OPTL "
   fi
   DEBUG=0
   NASM_FLAGS=""
   ;;
 esac
else
 case "$CFLAGS" in
  *-O0*) OPTLEVEL=" -DOPTMO0 " ;;
 esac
 case "$CFLAGS" in
  *\ -g\ *)
   DEBUG=1
   NASM_FLAGS="-g"
   ;;
  *\ -ggdb\ *)
   DEBUG=1
   NASM_FLAGS="-g"
   ;;
  *)
   DEBUG=0 ;;
 esac
fi
echo "jplatform=$jplatform"
echo "j64x=$j64x"

LIBBACKTRACE="${LIBBACKTRACE:=1}"
USE_READLINE="${USE_READLINE:=1}"
USE_LINENOISE="${USE_LINENOISE:=1}"

# gcc 5 vs 4 - killing off linux asm routines (overflow detection)
# new fast code uses builtins not available in gcc 4
# use -DC_NOMULTINTRINSIC to continue to use more standard c in gcc 4
# too early to move main linux release package to gcc 5

case "$jplatform/$j64x" in
 darwin/j64iphoneos)
  LIBBACKTRACE=0
  USE_READLINE=0
  USE_LINENOISE=0
  USE_OPENMP=0
  LDTHREAD=" -pthread "
  if [ -z "$CC" ]; then
   CC="$(xcrun --sdk iphoneos --find clang)"
   AR="$(xcrun --sdk iphoneos --find libtool)"
   macmin="-isysroot $(xcrun --sdk iphoneos --show-sdk-path) -arch arm64"
  else
   macmin="-arch arm64"
  fi
  ;;
 darwin/j64iphonesimulator)
  LIBBACKTRACE=0
  USE_READLINE=0
  USE_LINENOISE=0
  USE_OPENMP=0
  LDTHREAD=" -pthread "
  if [ -z "$CC" ]; then
   CC="$(xcrun --sdk iphonesimulator --find clang)"
   AR="$(xcrun --sdk iphonesimulator --find libtool)"
   macmin="-isysroot $(xcrun --sdk iphonesimulator --show-sdk-path)"
  else
   macmin=""
  fi
  ;;
 darwin/j64arm)
  if [ -z "$CC" ]; then
   CC="$(xcrun --sdk macosx --find clang)"
   AR="$(xcrun --sdk macosx --find libtool)"
   macmin="-isysroot $(xcrun --sdk macosx --show-sdk-path) -arch arm64 -mmacosx-version-min=11"
  else
   macmin="-arch arm64 -mmacosx-version-min=11"
  fi
  ;;
 darwin/*)
  if [ -z "$CC" ]; then
   CC="$(xcrun --sdk macosx --find clang)"
   AR="$(xcrun --sdk macosx --find libtool)"
   macmin="-isysroot $(xcrun --sdk macosx --show-sdk-path) -arch x86_64 -mmacosx-version-min=10.6"
  else
   macmin="-arch x86_64 -mmacosx-version-min=10.6"
  fi
  ;;
 openbsd/*)
  NO_SHA_ASM=1
  LIBBACKTRACE=0
  make=gmake
  ;;
 freebsd/*)
  LIBBACKTRACE=0
  make=gmake
  ;;
 windows/*)
  LIBBACKTRACE=0
  USE_READLINE=0
  USE_LINENOISE=0
  ;;
 wasm/*)
  LIBBACKTRACE=0
  USE_READLINE=0
  USE_LINENOISE=0
  USE_OPENMP=0
  LDTHREAD=" -pthread "
  NO_SHA_ASM=1
  USE_PYXES="${USE_PYXES:=0}"
  ;;
esac
case "$j64x" in
 j32*) USE_PYXES="${USE_PYXES:=0}" ;;
 *) USE_PYXES="${USE_PYXES:=1}" ;;
esac
make="${make:=make}"

CC=${CC-"$(which cc clang gcc 2> /dev/null | head -n1 | xargs basename)"}
CXX="${CXX:=$CC}"
echo "CC=$CC"
if [ 1 -eq $($CC -dM -E - < /dev/null | grep -c __clang__) ]; then
 compiler=clang
elif [ 1 -eq $($CC -dM -E - < /dev/null | grep -c __GNUC__) ]; then
 compiler=gcc
else
 compiler=$(readlink -f $(which $CC) || which $CC)
fi
echo "compiler=$compiler"
echo "$($CC --version)"
ldd --version || true

USE_OPENMP="${USE_OPENMP:=0}"
if [ $USE_OPENMP -eq 1 ]; then
 case "$jplatform/$j64x" in
  darwin/j64arm*)
   # assume libomp installed at /opt/homebrew/
   OPENMP=" -Xpreprocessor -fopenmp -I/opt/homebrew/include "
   LDOPENMP=" -L/opt/homebrew/lib -Wl,-rpath,/opt/homebrew/lib -lomp "
   ;;
  darwin/*)
   # assume libomp installed at /usr/local/
   OPENMP=" -Xpreprocessor -fopenmp -I/usr/local/include "
   LDOPENMP=" -L/usr/local/lib -Wl,-rpath,/usr/local/lib -lomp "
   ;;
  windows/j32)
   OPENMP=" -fopenmp "
   LDOPENMP=" ../openmp/obj/windows/x86/libomp.lib "
   ;;
  windows/j64arm)
   OPENMP=" -fopenmp "
   LDOPENMP=" ../openmp/obj/windows/arm64/libomp.lib "
   ;;
  windows/*)
   OPENMP=" -fopenmp "
   LDOPENMP=" ../openmp/obj/windows/x64/libomp.lib "
   ;;
  *)
   OPENMP=" -fopenmp "
   LDOPENMP=" -fopenmp "
   if [ -z "${compiler##*gcc*}" ] || [ -z "${CC##*gcc*}" ]; then
    LDOPENMP32=" -l:libgomp.so.1 " # gcc
   elif [ -f /etc/redhat-release ]; then
    LDOPENMP32=" -l:libomp.so " # clang
   else
    LDOPENMP32=" -l:libomp.so.5 " # clang
   fi
   ;;
 esac
fi

if [ -z "${compiler##*gcc*}" ] || [ -z "${CC##*gcc*}" ]; then
 # gcc
 common="$OPENMP -fPIC $OPTLEVEL -falign-functions=4 -fvisibility=hidden -fno-strict-aliasing -fno-stack-protector -flax-vector-conversions -ffp-contract=off -fno-finite-math-only \
 -Werror -Wextra -Wno-unknown-warning-option \
 -fsignaling-nans \
 -Wno-attributes \
 -Wno-cast-function-type \
 -Wno-clobbered \
 -Wno-empty-body \
 -Wno-format-overflow \
 -Wno-implicit-fallthrough \
 -Wno-incompatible-function-pointer-types \
 -Wno-int-to-pointer-cast \
 -Wno-maybe-uninitialized \
 -Wno-missing-field-initializers \
 -Wno-null-pointer-arithmetic \
 -Wno-null-pointer-subtraction \
 -Wno-overflow \
 -Wno-parentheses \
 -Wno-pointer-sign \
 -Wno-pointer-to-int-cast \
 -Wno-return-local-addr \
 -Wno-shift-negative-value \
 -Wno-sign-compare \
 -Wno-string-plus-int \
 -Wno-type-limits \
 -Wno-uninitialized \
 -Wno-unused-parameter \
 -Wno-unused-value \
 $CFLAGS"

 GNUC_MAJOR=$(echo __GNUC__ | $CC -E -x c - | tail -n 1)
 GNUC_MINOR=$(echo __GNUC_MINOR__ | $CC -E -x c - | tail -n 1)
 if [ $GNUC_MAJOR -ge 5 ]; then
  common="$common -std=gnu17 -Wno-error=stringop-overflow"
 else
  common="$common -std=gnu99 -DC_NOMULTINTRINSIC"
 fi

else
 # clang
 common="$OPENMP -fPIC $OPTLEVEL -fvisibility=hidden -fno-strict-aliasing -fno-finite-math-only \
 -Werror -Wextra -Wno-unknown-warning-option \
 -Wconstant-conversion \
 -Wsign-compare \
 -Wtautological-constant-out-of-range-compare \
 -Wtypedef-redefinition \
 -Wuninitialized \
 -Wno-braced-scalar-init \
 -Wno-cast-function-type-mismatch \
 -Wno-char-subscripts \
 -Wno-consumed \
 -Wno-delete-non-abstract-non-virtual-dtor \
 -Wno-deprecated-non-prototype \
 -Wno-empty-body \
 -Wno-gnu-folding-constant \
 -Wno-implicit-float-conversion \
 -Wno-implicit-int-float-conversion \
 -Wno-incompatible-function-pointer-types \
 -Wno-int-conversion \
 -Wno-int-in-bool-context \
 -Wno-missing-braces \
 -Wno-missing-field-initializers \
 -Wno-null-pointer-arithmetic \
 -Wno-null-pointer-subtraction \
 -Wno-parentheses \
 -Wno-pass-failed \
 -Wno-pointer-sign \
 -Wno-pointer-to-int-cast \
 -Wno-sometimes-uninitialized \
 -Wno-string-plus-int \
 -Wno-unknown-pragmas \
 -Wno-unsequenced \
 -Wno-unused-but-set-variable \
 -Wno-unused-function \
 -Wno-unused-parameter \
 -Wno-unused-value \
 -Wno-unused-variable \
 $CFLAGS"

fi

common="$common -DJAMALGAM -DNO_UNDEFINED=$NO_UNDEFINED"

if [ $DEBUG -eq 1 ]; then
 common="$common -DDEBUG"
fi

case "$jplatform/$j64x" in
 darwin/*) common="$common -fno-common" ;; # other platforms already default to this
esac

case "$jplatform/$j64x" in
 */j64)
  if [ $j64x != "j64arm" ] && [ $j64x != "j64iphoneos" ] && [ $j64x != "j64iphonesimulator" ] ; then
   _SSE4_2="${_SSE4_2:=0}"
   if [ $_SSE4_2 -eq 1 ]; then
    common="$common -msse4.2 "
   fi
  fi
  ;;
esac

if [ $USE_OPENMP -eq 1 ]; then
 common="$common -I../openmp/include"
fi

USE_BOXEDSPARSE="${USE_BOXEDSPARSE:=0}"
if [ $USE_BOXEDSPARSE -eq 1 ]; then
 common="$common -DBOXEDSPARSE"
fi

if [ $USE_PYXES -eq 1 ]; then
 case "$jplatform/$j64x" in
  windows/j32)
   common="$common -DPYXES=1"
   PTHREADS4WSRC="${PTHREADS4WSRC:=0}"
   if [ $PTHREADS4WSRC -eq 1 ]; then
    OBJS_PTHREADS4W=" ../pthreads4w/src/pthread.o "
    common="$common -DPTHREADS4WSRC=1"
   else
    LDTHREAD=" -pthread "
   fi
   ;;
  windows/j64arm)
   common="$common -DPYXES=1"
   PTHREADS4WSRC="${PTHREADS4WSRC:=0}"
   if [ $PTHREADS4WSRC -eq 1 ]; then
    OBJS_PTHREADS4W=" ../pthreads4w/src/pthread.o "
    common="$common -DPTHREADS4WSRC=1"
   else
    LDTHREAD=" -pthread "
   fi
   ;;
  windows/*)
   common="$common -DPYXES=1"
   PTHREADS4WSRC="${PTHREADS4WSRC:=0}"
   if [ $PTHREADS4WSRC -eq 1 ]; then
    OBJS_PTHREADS4W=" ../pthreads4w/src/pthread.o "
    common="$common -DPTHREADS4WSRC=1"
   else
    LDTHREAD=" -pthread "
   fi
   ;;
  darwin/*)
   common="$common -DPYXES=1"
   LDTHREAD=" -pthread "
   ;;
  openbsd/*)
   common="$common -DPYXES=1"
   LDTHREAD=" -pthread "
   ;;
  *)
   common="$common -DPYXES=1"
   LDTHREAD=" -pthread -lrt "
   ;;
 esac
else
 case "$jplatform/$j64x" in
  openbsd/*)
   LDTHREAD=" -pthread "
   ;;
  freebsd/*)
   LDTHREAD=" -pthread "
   ;;
 esac
 common="$common -DPYXES=0"
fi

case "$jplatform/$j64x" in
 */j64)
  USE_SLEEF=0
  USE_SLEEFQUAD=1
  ;;
 raspberry/j32*)
  USE_SLEEF=0
  USE_SLEEFQUAD=1
  ;;
 wasm*) USE_SLEEF=0 ;;
 *) USE_SLEEF="${USE_SLEEF:=1}" ;;
esac
USE_SLEEFQUAD="${USE_SLEEFQUAD:=$USE_SLEEF}"
if [ $USE_SLEEF -eq 1 ]; then
 common="$common -DSLEEF=1"
else
 common="$common -DSLEEF=0"
fi
if [ $USE_SLEEFQUAD -eq 1 ]; then
 common="$common -DSLEEFQUAD=1"
else
 common="$common -DSLEEFQUAD=0"
fi

if [ $jplatform = wasm ]; then
 true
elif [ "$USE_READLINE" -eq 1 ]; then
 common="$common -DREADLINE"
elif [ "$USE_LINENOISE" -eq 1 ]; then
 common="$common -DREADLINE -DUSE_LINENOISE"
 OBJSLN="linenoise.o"
fi

if [ $LIBBACKTRACE -eq 1 ]; then
 common="$common -DLIBBACKTRACE=1"
# elf.o
# pecoff.o
# alloc.o -- alternative to mmap.o
# read.o -- alternative to mmapio.o; probably mmap is more robust in this case
# not included
#  alloc.o
#  allocfail.o
#  instrumented_alloc.o
#  nounwind.o
#  pecoff.o
#  read.o
#  testlib.o

case "$jplatform/$j64x" in
 darwin/*)
  BACKTRACE_OBJS=" \
   ../libbacktrace/atomic.o \
   ../libbacktrace/backtrace.o \
   ../libbacktrace/dwarf.o \
   ../libbacktrace/fileline.o \
   ../libbacktrace/mmap.o \
   ../libbacktrace/mmapio.o \
   ../libbacktrace/posix.o \
   ../libbacktrace/print.o \
   ../libbacktrace/simple.o \
   ../libbacktrace/sort.o \
   ../libbacktrace/state.o \
   ../libbacktrace/macho.o "
  ;;
 *)
  BACKTRACE_OBJS=" \
   ../libbacktrace/atomic.o \
   ../libbacktrace/backtrace.o \
   ../libbacktrace/dwarf.o \
   ../libbacktrace/fileline.o \
   ../libbacktrace/mmap.o \
   ../libbacktrace/mmapio.o \
   ../libbacktrace/posix.o \
   ../libbacktrace/print.o \
   ../libbacktrace/simple.o \
   ../libbacktrace/sort.o \
   ../libbacktrace/state.o \
   ../libbacktrace/elf.o "
  ;;
esac
fi

if [ -n "$_MEMAUDIT" ]; then
 common="$common -DMEMAUDIT=$_MEMAUDIT"
fi

if [ -n "$_ASSERT" ]; then
 common="$common -D_ASSERT"
fi

# enforce _ASSERT on file level
if [ -n "$_ASSERT2" ]; then
 common="$common -D_ASSERT2"
fi

if [ -n "$AUDITEXECRESULTS" ]; then
 common="$common -DAUDITEXECRESULTS=$AUDITEXECRESULTS"
fi

if [ -n "$C_CRC32C" ]; then
 common="$common -DC_CRC32C=$C_CRC32C"
fi

if [ -n "$NOSTACKCHK" ]; then
 common="$common -DNOSTACKCHK"
fi

if [ -n "$_NAN" ]; then
 common="$common -D_NAN"
fi

if [ -n "$_NAMETRACK" ]; then
 common="$common -DNAMETRACK=$_NAMETRACK"
fi

if [ -n "$MAX_ERRORS" ]; then
  if [ -z "${compiler##*gcc*}" ] || [ -z "${CC##*gcc*}" ]; then
   common="$common -fmax-errors=$MAX_ERRORS "
  else
   common="$common -ferror-limit=$MAX_ERRORS "
  fi
fi

if [ -n "$__MSYS__" ]; then
 common="$common -D__MSYS__ "
fi

case "$jplatform/$j64x" in
 *32*) USE_EMU_AVX=0 ;;
 wasm/*) USE_EMU_AVX="${USE_EMU_AVX:=0}" ;;
 *) USE_EMU_AVX="${USE_EMU_AVX:=1}" ;;
esac
if [ $USE_EMU_AVX -eq 1 ]; then
 common="$common -DEMU_AVX2=1"
else
 common="$common -DEMU_AVX2=0"
fi

NASM="${NASM:=nasm}"

NO_SHA_ASM="${NO_SHA_ASM:=0}"

if [ $NO_SHA_ASM -ne 0 ]; then

 common="$common -DNO_SHA_ASM"

else

 SRC_ASM_LINUXAVX512=" \
 openssl/sha/asm/md5-x86_64-elf.o \
 openssl/sha/asm/keccak1600-avx512-elf.o \
 openssl/sha/asm/sha1-x86_64-elf.o \
 openssl/sha/asm/sha256-x86_64-elf.o \
 openssl/sha/asm/sha512-x86_64-elf.o \
 viixamd64.o "

 SRC_ASM_LINUXAVX2=" \
 openssl/sha/asm/md5-x86_64-elf.o \
 openssl/sha/asm/keccak1600-avx2-elf.o \
 openssl/sha/asm/sha1-x86_64-elf.o \
 openssl/sha/asm/sha256-x86_64-elf.o \
 openssl/sha/asm/sha512-x86_64-elf.o "

 SRC_ASM_LINUX=" \
 openssl/sha/asm/md5-x86_64-elf.o \
 openssl/sha/asm/keccak1600-x86_64-elf.o \
 openssl/sha/asm/sha1-x86_64-elf.o \
 openssl/sha/asm/sha256-x86_64-elf.o \
 openssl/sha/asm/sha512-x86_64-elf.o "

 SRC_ASM_LINUX32=" \
 openssl/sha/asm/md5-586-elf.o \
 openssl/sha/asm/keccak1600-mmx-elf.o \
 openssl/sha/asm/sha1-586-elf.o \
 openssl/sha/asm/sha256-586-elf.o \
 openssl/sha/asm/sha512-586-elf.o "

 SRC_ASM_RASPI=" \
 openssl/sha/asm/md5-aarch64-elf.o \
 openssl/sha/asm/keccak1600-armv8-elf.o \
 openssl/sha/asm/sha1-armv8-elf.o \
 openssl/sha/asm/sha256-armv8-elf.o \
 openssl/sha/asm/sha512-armv8-elf.o "

 SRC_ASM_RASPI32=" \
 openssl/sha/asm/keccak1600-armv4-elf.o \
 openssl/sha/asm/sha1-armv4-elf.o \
 openssl/sha/asm/sha256-armv4-elf.o \
 openssl/sha/asm/sha512-armv4-elf.o "

 SRC_ASM_MAC=" \
 openssl/sha/asm/md5-x86_64-macho.o \
 openssl/sha/asm/keccak1600-x86_64-macho.o \
 openssl/sha/asm/sha1-x86_64-macho.o \
 openssl/sha/asm/sha256-x86_64-macho.o \
 openssl/sha/asm/sha512-x86_64-macho.o "

 SRC_ASM_MAC32=" \
 openssl/sha/asm/md5-586-macho.o \
 openssl/sha/asm/keccak1600-mmx-macho.o \
 openssl/sha/asm/sha1-586-macho.o \
 openssl/sha/asm/sha256-586-macho.o \
 openssl/sha/asm/sha512-586-macho.o "

 SRC_ASM_IOS=" \
 openssl/sha/asm/md5-aarch64-ios.o \
 openssl/sha/asm/keccak1600-armv8-ios.o \
 openssl/sha/asm/sha1-armv8-ios.o \
 openssl/sha/asm/sha256-armv8-ios.o \
 openssl/sha/asm/sha512-armv8-ios.o "

 SRC_ASM_WIN=" \
 openssl/sha/asm/md5-x86_64-nasm.o \
 openssl/sha/asm/keccak1600-x86_64-nasm.o \
 openssl/sha/asm/sha1-x86_64-nasm.o \
 openssl/sha/asm/sha256-x86_64-nasm.o \
 openssl/sha/asm/sha512-x86_64-nasm.o "

 SRC_ASM_WINARM64=" \
 openssl/sha/asm/sha1-armv8-win64.o \
 openssl/sha/asm/sha256-armv8-win64.o \
 openssl/sha/asm/sha512-armv8-win64.o "

 SRC_ASM_WIN32=" \
 openssl/sha/asm/md5-586-nasm.o \
 openssl/sha/asm/keccak1600-mmx-nasm.o \
 openssl/sha/asm/sha1-586-nasm.o \
 openssl/sha/asm/sha256-586-nasm.o \
 openssl/sha/asm/sha512-586-nasm.o "

 OBJS_ASM_WIN=" \
 ../openssl-asm/md5-x86_64-nasm.o \
 ../openssl-asm/keccak1600-x86_64-nasm.o \
 ../openssl-asm/sha1-x86_64-nasm.o \
 ../openssl-asm/sha256-x86_64-nasm.o \
 ../openssl-asm/sha512-x86_64-nasm.o "

 OBJS_ASM_WIN32=" \
 ../openssl-asm/md5-586-nasm.o \
 ../openssl-asm/keccak1600-mmx-nasm.o \
 ../openssl-asm/sha1-586-nasm.o \
 ../openssl-asm/sha256-586-nasm.o \
 ../openssl-asm/sha512-586-nasm.o "

fi

OBJS_BASE64=" \
  ../base64/lib/arch/avx2/codec.o \
  ../base64/lib/arch/avx512/codec.o \
  ../base64/lib/arch/generic/codec.o \
  ../base64/lib/arch/neon32/codec.o \
  ../base64/lib/arch/neon64/codec.o \
  ../base64/lib/arch/ssse3/codec.o \
  ../base64/lib/arch/sse41/codec.o \
  ../base64/lib/arch/sse42/codec.o \
  ../base64/lib/arch/avx/codec.o \
  ../base64/lib/lib.o \
  ../base64/lib/codec_choose.o \
  ../base64/lib/tables/tables.o "

OBJS_SIMDUTF8_ASM=" \
  utf/utf8_to_utf16le_avx512.o \
  utf/utf16le_to_utf8_avx512.o "

case "$jplatform/$j64x" in

 linux/j32) # linux x86
  TARGET=jamalgam
  CFLAGS="$common -march=i686 -m32 -msse2 -mfpmath=sse "
  LDFLAGS=" -m32 -lm -ldl $LDOPENMP32 $LDTHREAD -Wl,-z,noexecstack "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_LINUX32}"
  GASM_FLAGS="-m32"
  FLAGS_BASE64=""
  ;;

 linux/j64avx512*) # linux intel 64bit avx512
  TARGET=jamalgam
  CFLAGS="$common -DC_AVX2=1 -DC_AVX512=1 "
  LDFLAGS=" -lm -ldl $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  CFLAGS_SIMD=" -march=skylake-avx512 -mtune=skylake-avx512 -msse4.1 -msse4.2 -mavx2 -mfma -mbmi -mbmi2 -mlzcnt -mmovbe -mpopcnt -mno-vzeroupper "
  OBJS_FMA=" blis/gemm_int-fma.o "
  OBJS_AESNI=" aes-ni.o "
  OBJS_SIMDUTF8="${OBJS_SIMDUTF8_ASM}"
  SRC_ASM="${SRC_ASM_LINUXAVX512}"
  NASM_FLAGS="$NASM_FLAGS -felf64"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_AVX512F=1 "
  ;;

 linux/j64avx2*) # linux intel 64bit avx2
  TARGET=jamalgam
  CFLAGS="$common -DC_AVX2=1 "
  LDFLAGS=" -lm -ldl $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  CFLAGS_SIMD=" -march=skylake -mtune=skylake -msse4.1 -msse4.2 -mavx2 -mfma -mbmi -mbmi2 -mlzcnt -mmovbe -mpopcnt -mno-vzeroupper "
  OBJS_FMA=" blis/gemm_int-fma.o "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_LINUXAVX2}"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_AVX2=1 "
  ;;

 linux/j64*) # linux intel 64bit nonavx
  TARGET=jamalgam
  CFLAGS="$common -msse3 "
  LDFLAGS=" -lm -ldl $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_LINUX}"
  GASM_FLAGS=""
  FLAGS_BASE64=""
  ;;

 raspberry/j32*) # linux raspbian arm
  TARGET=jamalgam
  CFLAGS="$common -Wno-overflow -marm -march=armv6 -mfloat-abi=hard -mfpu=vfp -DRASPI "
  LDFLAGS=" -lm -ldl $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  SRC_ASM="${SRC_ASM_RASPI32}"
  GASM_FLAGS=""
  FLAGS_BASE64=""
  ;;

 raspberry/j64*) # linux arm64
  TARGET=jamalgam
  CFLAGS="$common -march=armv8-a+crc -DRASPI -fwrapv " # mno-outline-atomics unavailable on clang-7
  LDFLAGS=" -lm -ldl $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  OBJS_AESARM=" aes-arm.o "
  SRC_ASM="${SRC_ASM_RASPI}"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_NEON64=1 "
  ;;

 openbsd/j64arm) # openbsd arm64
  TARGET=jamalgam
  CFLAGS="$common -march=armv8-a+crc " # mno-outline-atomics unavailable on clang-7
  LDFLAGS=" -lm -lkvm $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  OBJS_AESARM=" aes-arm.o "
  SRC_ASM="${SRC_ASM_RASPI}"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_NEON64=1 "
  ;;

 openbsd/j64avx512*) # openbsd intel 64bit avx512
  TARGET=jamalgam
  CFLAGS="$common -DC_AVX2=1 -DC_AVX512=1 "
  LDFLAGS=" -lm -lkvm $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  CFLAGS_SIMD=" -march=skylake-avx512 -mtune=skylake-avx512 -msse4.1 -msse4.2 -mavx2 -mfma -mbmi -mbmi2 -mlzcnt -mmovbe -mpopcnt -mno-vzeroupper "
  OBJS_FMA=" blis/gemm_int-fma.o "
  OBJS_AESNI=" aes-ni.o "
  OBJS_SIMDUTF8="${OBJS_SIMDUTF8_ASM}"
  SRC_ASM="${SRC_ASM_LINUXAVX512}"
  NASM_FLAGS="$NASM_FLAGS -felf64"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_AVX512F=1 "
  ;;

 openbsd/j64avx2*) # openbsd intel 64bit avx2
  TARGET=jamalgam
  CFLAGS="$common -DC_AVX2=1 "
  LDFLAGS=" -lm -lkvm $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  CFLAGS_SIMD=" -march=skylake -mtune=skylake -msse4.1 -msse4.2 -mavx2 -mfma -mbmi -mbmi2 -mlzcnt -mmovbe -mpopcnt -mno-vzeroupper "
  OBJS_FMA=" blis/gemm_int-fma.o "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_LINUXAVX2}"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_AVX2=1 "
  ;;

 openbsd/j64*) # openbsd intel 64bit nonavx
  TARGET=jamalgam
  CFLAGS="$common -msse3 "
  LDFLAGS=" -lm -lkvm $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_LINUX}"
  GASM_FLAGS=""
  FLAGS_BASE64=""
  ;;

 freebsd/j64arm) # freebsd arm64
  TARGET=jamalgam
  CFLAGS="$common -march=armv8-a+crc " # mno-outline-atomics unavailable on clang-7
  LDFLAGS=" -lm $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  OBJS_AESARM=" aes-arm.o "
  SRC_ASM="${SRC_ASM_RASPI}"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_NEON64=1 "
  ;;

 freebsd/j64avx512*) # freebsd intel 64bit avx512
  TARGET=jamalgam
  CFLAGS="$common -DC_AVX2=1 -DC_AVX512=1 "
  LDFLAGS=" -lm $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  CFLAGS_SIMD=" -march=skylake-avx512 -mtune=skylake-avx512 -msse4.1 -msse4.2 -mavx2 -mfma -mbmi -mbmi2 -mlzcnt -mmovbe -mpopcnt -mno-vzeroupper "
  OBJS_FMA=" blis/gemm_int-fma.o "
  OBJS_AESNI=" aes-ni.o "
  OBJS_SIMDUTF8="${OBJS_SIMDUTF8_ASM}"
  SRC_ASM="${SRC_ASM_LINUXAVX512}"
  NASM_FLAGS="$NASM_FLAGS -felf64"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_AVX512F=1 "
  ;;

 freebsd/j64avx2*) # freebsd intel 64bit avx2
  TARGET=jamalgam
  CFLAGS="$common -DC_AVX2=1 "
  LDFLAGS=" -lm $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  CFLAGS_SIMD=" -march=skylake -mtune=skylake -msse4.1 -msse4.2 -mavx2 -mfma -mbmi -mbmi2 -mlzcnt -mmovbe -mpopcnt -mno-vzeroupper "
  OBJS_FMA=" blis/gemm_int-fma.o "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_LINUXAVX2}"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_AVX2=1 "
  ;;

 freebsd/j64*) # freebsd intel 64bit nonavx
  TARGET=jamalgam
  CFLAGS="$common -msse3 "
  LDFLAGS=" -lm $LDTHREAD $LDOPENMP -Wl,-z,noexecstack "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_LINUX}"
  GASM_FLAGS=""
  FLAGS_BASE64=""
  ;;

 darwin/j64avx512*) # darwin intel 64bit
  TARGET=jamalgam
  CFLAGS="$common $macmin -DC_AVX2=1 -DC_AVX512=1 "
  LDFLAGS=" -ldl $LDTHREAD $LDOPENMP $macmin -framework Accelerate "
  CFLAGS_SIMD=" -march=skylake-avx512 -mtune=skylake-avx512 -msse4.1 -msse4.2 -mavx2 -mfma -mbmi -mbmi2 -mlzcnt -mmovbe -mpopcnt -mno-vzeroupper "
  OBJS_FMA=" blis/gemm_int-fma.o "
  OBJS_AESNI=" aes-ni.o "
  OBJS_SIMDUTF8="${OBJS_SIMDUTF8_ASM}"
  SRC_ASM="${SRC_ASM_MAC}"
  NASM_FLAGS="$NASM_FLAGS -felf64"
  GASM_FLAGS="$macmin"
  FLAGS_BASE64=" -DHAVE_AVX512F=1 "
  ;;

 darwin/j64avx2*) # darwin intel 64bit
  TARGET=jamalgam
  CFLAGS="$common $macmin -DC_AVX2=1 "
  LDFLAGS=" -ldl $LDTHREAD $LDOPENMP $macmin -framework Accelerate "
  CFLAGS_SIMD=" -march=skylake -mtune=skylake -msse4.1 -msse4.2 -mavx2 -mfma -mbmi -mbmi2 -mlzcnt -mmovbe -mpopcnt -mno-vzeroupper "
  OBJS_FMA=" blis/gemm_int-fma.o "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_MAC}"
  GASM_FLAGS="$macmin"
  FLAGS_BASE64=" -DHAVE_AVX2=1 "
  ;;

 darwin/j64arm*) # darwin arm
  TARGET=jamalgam
  CFLAGS="$common $macmin -march=armv8-a+crc -mno-outline-atomics -fwrapv "
  LDFLAGS=" -Wl,-stack_size,0xc00000 -lm -ldl $LDTHREAD $LDOPENMP $macmin -framework Accelerate "
  OBJS_AESARM=" aes-arm.o "
  SRC_ASM="${SRC_ASM_IOS}"
  GASM_FLAGS="$macmin"
  FLAGS_BASE64=" -DHAVE_NEON64=1 "
  ;;

 darwin/j64iphoneos) # iphone
  TARGET=jamalgam
  CFLAGS="$common $macmin -D IMPORTGMPLIB -march=armv8-a+crc -mno-outline-atomics "
  LDFLAGS=" -Wl,-stack_size,0xc00000 -lm $LDTHREAD $LDOPENMP $macmin -framework Accelerate "
  OBJS_AESARM=" aes-arm.o "
  SRC_ASM="${SRC_ASM_IOS}"
  GASM_FLAGS="$macmin"
  FLAGS_BASE64=" -DHAVE_NEON64=1 "
  ;;

 darwin/j64iphonesimulator) # iphone simulator
  TARGET=jamalgam
  if [ $(uname -m) != "arm64" ]; then
   CFLAGS="$common $macmin -D IMPORTGMPLIB -msse4.2 "
   LDFLAGS=" -Wl,-stack_size,0xc00000 -lm $LDTHREAD $LDOPENMP $macmin -framework Accelerate "
  else
   CFLAGS="$common $macmin -D IMPORTGMPLIB "
   LDFLAGS=" -lm $LDTHREAD $LDOPENMP $macmin -framework Accelerate "
  fi
  if [ $(uname -m) != "arm64" ]; then
   OBJS_AESNI=" aes-ni.o "
   SRC_ASM="${SRC_ASM_MAC}"
  else
   OBJS_AESARM=" aes-arm.o "
   SRC_ASM="${SRC_ASM_IOS}"
  fi
  GASM_FLAGS="$macmin"
  FLAGS_BASE64=""
  ;;

 darwin/j64*) # darwin intel 64bit nonavx
  TARGET=jamalgam
  CFLAGS="$common $macmin -msse3 "
  LDFLAGS=" -ldl $LDTHREAD $LDOPENMP $macmin -framework Accelerate "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_MAC}"
  GASM_FLAGS="$macmin"
  FLAGS_BASE64=" -DHAVE_SSE42=1 "
  ;;

 windows/j32) # windows x86
  jolecom="${jolecom:=1}"
  if [ $jolecom -eq 1 ]; then
   DOLECOM="-DOLECOM"
  fi
  WINDRES="${WINDRES:=windres}"
  TARGET=jamalgam
  CFLAGS="$common -Wno-psabi -Wno-incompatible-pointer-types -march=i686 -m32 -msse2 -mfpmath=sse $DOLECOM -D_FILE_OFFSET_BITS=64 -D_WIN32 "
  CPPFLAGS="-fPIC $OPTLEVEL -falign-functions=4 -fvisibility=hidden -Wno-psabi $DOLECOM -march=i686 -m32 -msse2 -mfpmath=sse -D_FILE_OFFSET_BITS=64 -D_WIN32 -DJAMALGAM "
  LDFLAGS=" -Wl,--stack=0xc00000,--subsystem,console -Wl,--enable-stdcall-fixup -lm -static-libgcc -static-libstdc++ -Wl,-Bstatic -Wl,-Bdynamic -lole32 -ladvapi32 -loleaut32 -lsynchronization -lpsapi -luuid $LDTHREAD $LDOPENMP "
  if [ $jolecom -eq 1 ]; then
   DLLOBJS=" ../dllsrc/jdll.o ../dllsrc/jdllcomx.o "
   LIBJDEF=" ../dllsrc/jdll.def "
  else
   DLLOBJS=" ../dllsrc/jdll.o "
   LIBJDEF=" ../dllsrc/jdll2.def "
  fi
  LIBJRES=" ../makevs/jconsole/jconsole.res "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_WIN32}"
  OBJS_ASM=""
  NASM_FLAGS="$NASM_FLAGS -fwin32"
  GASM_FLAGS=""
  FLAGS_BASE64=""
  ;;

 windows/j64arm) # windows arm64
  jolecom="${jolecom:=1}"
  if [ $jolecom -eq 1 ]; then
   DOLECOM="-DOLECOM"
  fi
  WINDRES="${WINDRES:=windres}"
  TARGET=jamalgam
  CFLAGS="$common -march=armv8-a+crc -Wno-incompatible-pointer-types $DOLECOM -D_FILE_OFFSET_BITS=64 -D_WIN32 -D_WIN64 "
  CPPFLAGS="-fPIC $OPTLEVEL -falign-functions=4 -fvisibility=hidden $DOLECOM -D_FILE_OFFSET_BITS=64 -D_WIN32 -D_WIN64 -DJAMALGAM "
  LDFLAGS=" -Wl,--stack=0xc00000,--subsystem,console -Wl,--enable-stdcall-fixup -lm -static-libgcc -static-libstdc++ -Wl,-Bstatic -Wl,-Bdynamic -lole32 -ladvapi32 -loleaut32 -lsynchronization -luuid $LDTHREAD $LDOPENMP "
  if [ $jolecom -eq 1 ]; then
   DLLOBJS=" ../dllsrc/jdll.o ../dllsrc/jdllcomx.o "
   LIBJDEF=" ../dllsrc/jdll.def "
  else
   DLLOBJS=" ../dllsrc/jdll.o "
   LIBJDEF=" ../dllsrc/jdll2.def "
  fi
  LIBJRES=" ../makevs/jconsole/jconsole.res "
  OBJS_AESARM=" aes-arm.o "
  SRC_ASM="$SRC_ASM_WINARM64"
  OBJS_ASM=""
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_NEON64=1 "
  ;;

 windows/j64avx512*) # windows intel 64bit avx512
  jolecom="${jolecom:=1}"
  if [ $jolecom -eq 1 ]; then
   DOLECOM="-DOLECOM"
  fi
  WINDRES="${WINDRES:=windres}"
  TARGET=jamalgam
  CFLAGS="$common -Wno-incompatible-pointer-types $DOLECOM -DC_AVX2=1 -DC_AVX512=1 -D_FILE_OFFSET_BITS=64 -D_WIN32 -D_WIN64 "
  CPPFLAGS="-fPIC $OPTLEVEL -falign-functions=4 -fvisibility=hidden $DOLECOM -DC_AVX2=1 -DC_AVX512=1 -D_FILE_OFFSET_BITS=64 -D_WIN32 -D_WIN64 -DJAMALGAM "
  LDFLAGS=" -Wl,--stack=0xc00000,--subsystem,console -Wl,--enable-stdcall-fixup -lm -static-libgcc -static-libstdc++ -Wl,-Bstatic -Wl,-Bdynamic -lole32 -ladvapi32 -loleaut32 -lsynchronization -luuid $LDTHREAD $LDOPENMP "
  CFLAGS_SIMD=" -march=skylake-avx512 -mtune=skylake-avx512 -msse4.1 -msse4.2 -mavx2 -mfma -mbmi -mbmi2 -mlzcnt -mmovbe -mpopcnt -mno-vzeroupper "
  if [ $jolecom -eq 1 ]; then
   DLLOBJS=" ../dllsrc/jdll.o ../dllsrc/jdllcomx.o "
   LIBJDEF=" ../dllsrc/jdll.def "
  else
   DLLOBJS=" ../dllsrc/jdll.o "
   LIBJDEF=" ../dllsrc/jdll2.def "
  fi
  LIBJRES=" ../makevs/jconsole/jconsole.res "
  OBJS_FMA=" blis/gemm_int-fma.o "
  OBJS_AESNI=" aes-ni.o "
  OBJS_SIMDUTF8="${OBJS_SIMDUTF8_ASM}"
  SRC_ASM="${SRC_ASM_WIN}"
  OBJS_ASM=""
  NASM_FLAGS="$NASM_FLAGS -fwin64"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_AVX512F=1 "
  ;;

 windows/j64avx2*) # windows intel 64bit avx2
  jolecom="${jolecom:=1}"
  if [ $jolecom -eq 1 ]; then
   DOLECOM="-DOLECOM"
  fi
  WINDRES="${WINDRES:=windres}"
  TARGET=jamalgam
  CFLAGS="$common -Wno-incompatible-pointer-types $DOLECOM -DC_AVX2=1 -D_FILE_OFFSET_BITS=64 -D_WIN32 -D_WIN64 "
  CPPFLAGS="-fPIC $OPTLEVEL -falign-functions=4 -fvisibility=hidden $DOLECOM -DC_AVX2=1 -D_FILE_OFFSET_BITS=64 -D_WIN32 -D_WIN64 -DJAMALGAM "
  LDFLAGS=" -Wl,--stack=0xc00000,--subsystem,console -Wl,--enable-stdcall-fixup -lm -static-libgcc -static-libstdc++ -Wl,-Bstatic -Wl,-Bdynamic -lole32 -ladvapi32 -loleaut32 -lsynchronization -luuid $LDTHREAD $LDOPENMP "
  CFLAGS_SIMD=" -march=skylake -mtune=skylake -msse4.1 -msse4.2 -mavx2 -mfma -mbmi -mbmi2 -mlzcnt -mmovbe -mpopcnt -mno-vzeroupper "
  if [ $jolecom -eq 1 ]; then
   DLLOBJS=" ../dllsrc/jdll.o ../dllsrc/jdllcomx.o "
   LIBJDEF=" ../dllsrc/jdll.def "
  else
   DLLOBJS=" ../dllsrc/jdll.o "
   LIBJDEF=" ../dllsrc/jdll2.def "
  fi
  LIBJRES=" ../makevs/jconsole/jconsole.res "
  OBJS_FMA=" blis/gemm_int-fma.o "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_WIN}"
  OBJS_ASM=""
  NASM_FLAGS="$NASM_FLAGS -fwin64"
  GASM_FLAGS=""
  FLAGS_BASE64=" -DHAVE_AVX2=1 "
  ;;

 windows/j64*) # windows intel 64bit nonavx
  jolecom="${jolecom:=1}"
  if [ $jolecom -eq 1 ]; then
   DOLECOM="-DOLECOM"
  fi
  WINDRES="${WINDRES:=windres}"
  TARGET=jamalgam
  CFLAGS="$common -Wno-incompatible-pointer-types -msse3 $DOLECOM -D_FILE_OFFSET_BITS=64 -D_WIN32 -D_WIN64 "
  CPPFLAGS="-fPIC $OPTLEVEL -falign-functions=4 -fvisibility=hidden $DOLECOM -D_FILE_OFFSET_BITS=64 -D_WIN32 -D_WIN64 -DJAMALGAM "
  LDFLAGS=" -Wl,--stack=0xc00000,--subsystem,console -Wl,--enable-stdcall-fixup -lm -static-libgcc -static-libstdc++ -Wl,-Bstatic -Wl,-Bdynamic -lole32 -ladvapi32 -loleaut32 -lsynchronization -luuid $LDTHREAD $LDOPENMP "
  if [ $jolecom -eq 1 ]; then
   DLLOBJS=" ../dllsrc/jdll.o ../dllsrc/jdllcomx.o "
   LIBJDEF=" ../dllsrc/jdll.def "
  else
   DLLOBJS=" ../dllsrc/jdll.o "
   LIBJDEF=" ../dllsrc/jdll2.def "
  fi
  LIBJRES=" ../makevs/jconsole/jconsole.res "
  OBJS_AESNI=" aes-ni.o "
  SRC_ASM="${SRC_ASM_WIN}"
  OBJS_ASM=""
  NASM_FLAGS="$NASM_FLAGS -fwin64"
  GASM_FLAGS=""
  FLAGS_BASE64=""
  ;;

 wasm/j64*) # webassembly
  TARGET=jamalgam.js
  # 948KB stack on v8
  CFLAGS="$common -msse4.2 -msimd128 -mbulk-memory -matomics -m64 --target=wasm64 -Wno-unused-but-set-parameter -Wno-constant-conversion -D IMPORTGMPLIB -D CSTACKSIZE=1007616 -D CSTACKRESERVE=100000 -Wno-cast-function-type-mismatch -D TESTS "
  # these flags do not work on iOS
  # -msse4.2 -msse2 -msimd128
  # EMSCRIPTEN_KEEPALIVE instead of -s LINKABLE=1 -s EXPORT_ALL=1
  LDFLAGS=" $LDTHREAD -L../mpir/linux/wasm64 -lgmp \
 -s WASM=1 -s ASSERTIONS=1 -s INITIAL_MEMORY=720MB -s GROWABLE_ARRAYBUFFERS=2 -s STACK_SIZE=984KB \
 -s BINARYEN_EXTRA_PASSES="--pass-arg=max-func-params@80" -s EMULATE_FUNCTION_POINTER_CASTS=1 -s EXIT_RUNTIME=1 \
 -s WASM_BIGINT -s MEMORY64=1 -s PROXY_TO_PTHREAD -s PTHREAD_POOL_SIZE=4 -s ENVIRONMENT=node -s MAXIMUM_MEMORY=1GB \
 --no-entry \
 -s EXPORTED_RUNTIME_METHODS='[\"cwrap\",\"ccall\", \"UTF8ToString\", \"lengthBytesUTF8\", \"stringToUTF8\"]' \
 --embed-file ../jlibrary/@/home/web_user/j --exclude-file *.dylib --exclude-file *.so --exclude-file *.dll \
 --exclude-file *.exe --exclude-file jconsole* --exclude-file jamalgam* --exclude-file bin32 \
 --embed-file ../test/@/home/web_user/j/test "
  SRC_ASM=""
  GASM_FLAGS=""
  FLAGS_BASE64=""
  ;;

 wasm/j32*) # webassembly
  TARGET=jamalgam.js
  # 948KB stack on v8
  CFLAGS="$common -mbulk-memory -matomics -m32 --target=wasm32 -Wno-unused-but-set-parameter -Wno-constant-conversion -D IMPORTGMPLIB -D CSTACKSIZE=1007616 -D CSTACKRESERVE=100000 -Wno-cast-function-type-mismatch -D TESTS "
  # these flags do not work on iOS
  # -msse2 -msimd128
  # EMSCRIPTEN_KEEPALIVE instead of -s LINKABLE=1 -s EXPORT_ALL=1
  LDFLAGS=" $LDTHREAD -L../mpir/linux/wasm32 -lgmp \
 -s WASM=1 -s ASSERTIONS=1 -s INITIAL_MEMORY=720MB -s GROWABLE_ARRAYBUFFERS=2 -s STACK_SIZE=984KB \
 -s BINARYEN_EXTRA_PASSES="--pass-arg=max-func-params@80" -s EMULATE_FUNCTION_POINTER_CASTS=1 -s EXIT_RUNTIME=1 \
 -s PROXY_TO_PTHREAD -s PTHREAD_POOL_SIZE=4 -s ENVIRONMENT=node -s MAXIMUM_MEMORY=1GB \
 -s EXPORTED_RUNTIME_METHODS='[\"cwrap\",\"ccall\", \"UTF8ToString\", \"lengthBytesUTF8\", \"stringToUTF8\"]' \
 --no-entry \
 --embed-file ../jlibrary/@/home/web_user/j --exclude-file *.dylib --exclude-file *.so --exclude-file *.dll \
 --exclude-file *.exe --exclude-file jconsole* --exclude-file jamalgam* --exclude-file bin32 \
 --embed-file ../test/@/home/web_user/j/test "
  SRC_ASM=""
  GASM_FLAGS=""
  FLAGS_BASE64=""
  ;;

 *)
  echo no case for those parameters
  exit
  ;;
esac

echo "CFLAGS=$CFLAGS"

if [ ! -f ../jsrc/jversion.h ]; then
 cp ../jsrc/jversion-x.h ../jsrc/jversion.h
fi

mkdir -p ../bin/$jplatform/$j64x
export LIBBACKTRACE BACKTRACE_OBJS CFLAGS CPPFLAGS LDFLAGS TARGET CFLAGS_SIMD GASM_FLAGS NASM NASM_FLAGS FLAGS_BASE64 DLLOBJS LIBJDEF LIBJRES WINDRES OBJS_BASE64 OBJS_FMA OBJS_AESNI OBJS_AESARM OBJS_SIMDUTF8 OBJS_PTHREADS4W OBJS_ASM SRC_ASM OBJSLN jplatform j64x
if [ "x$MAKEFLAGS" = x'' ]; then
 if ([ "$unameop" = "Linux" ] || [ "$unameop" = "GNU/Linux" ]); then
  par=$(nproc)
 elif [ "$unameop" = "Darwin" ] || [ "$unameop" = "OpenBSD" ] || [ "$unameop" = "FreeBSD" ]; then
  par=$(sysctl -n hw.ncpu)
 else
  par=2
 fi
 export MAKEFLAGS=-j$par
fi
echo "MAKEFLAGS=$MAKEFLAGS"
if [ $jplatform != wasm ]; then
 cd ../jsrc/
 if [ "1" != "$NOCLEAN" ] && [ "$1" != "noclean" ]; then
  $make -f ../make2/makefile-jamalgam clean
 fi
 $make -f ../make2/makefile-jamalgam
else
# emcc stupidity. jconsole public symbol defined twice is compiled at jsrc folder
 cd ../script
 if [ "1" != "$NOCLEAN" ] && [ "$1" != "noclean" ]; then
  $make -f ../make2/makefile-jamalgam2 clean
 fi
 $make -f ../make2/makefile-jamalgam2
fi
retval=$?
cd -
exit $retval
