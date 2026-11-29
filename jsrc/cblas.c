/* Copyright (c) 1990-2026, Jsoftware Inc.  All rights reserved.           */
/* Licensed use only. Any other use is in violation of copyright.          */
/*                                                                         */
/* cblas                                                                   */

#ifdef _WIN32
#define __iamcu__
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define LOADLIBRARY(p)      LoadLibraryA(p)
#define GETPROCADDRESS(h,p) GetProcAddress(h,p)
#define FREELIBRARY(p)      FreeLibrary(p)
#else
#include <unistd.h>
#include <dlfcn.h>
#define LOADLIBRARY(p)      dlopen(p,RTLD_LAZY)
#define GETPROCADDRESS(h,p)	dlsym(h,p)
#define FREELIBRARY(p)      dlclose(p)
#endif
#include <stdio.h>

#define CBLASINIT
#include "j.h"
#include "cpuinfo.h"

void*libcblas=0;
char hascblas=0;
C    cblasfile[1000]="";
char hasopenmp=0;
void (*jopenblas_set_num_threads)(int)=0; // OpenBLAS only, else NULL
int (*jopenblas_get_num_threads)(void)=0; // OpenBLAS only, else NULL
char blasnt_user=0; // user set OPENBLAS_NUM_THREADS, GOTO_NUM_THREADS or OMP_NUM_THREADS

#if defined(__APPLE__)
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE||TARGET_OS_IOS||TARGET_OS_TV||TARGET_OS_WATCH||TARGET_OS_SIMULATOR||TARGET_OS_EMBEDDED||TARGET_IPHONE_SIMULATOR
#define LIBCBLASNAME "/System/Library/Frameworks/Accelerate.framework/Frameworks/vecLib.framework/vecLib"
#else
#define LIBCBLASNAME "/System/Library/Frameworks/Accelerate.framework/Versions/A/Frameworks/vecLib.framework/Versions/A/vecLib"
#endif
#define LIBCBLASNAME2 ""
#elif defined(_WIN32)
#define LIBCBLASNAME "libopenblas.dll"
#if SY_64
#define LIBCBLASNAME2 ""
#else
#define LIBCBLASNAME2 "libopenblas_32.dll"
#endif
#elif defined(ANDROID)
#define LIBCBLASNAME "libopenblas.so"
#define LIBCBLASNAME2 ""
#elif defined(__OpenBSD__)
#define LIBCBLASNAME "liblapack.so"
#define LIBCBLASNAME2 "libopenblas.so"
#elif defined(__FreeBSD__)
#define LIBCBLASNAME "libopenblas.so.0"
#define LIBCBLASNAME2 "libopenblas.so"
#else
#define LIBCBLASNAME "liblapack.so.3"
#define LIBCBLASNAME2 "libopenblas.so"
#endif

#ifdef _WIN32
static void dldiag(){}
#define jcblasfn1(fn) j##fn= GETPROCADDRESS(libcblas,""#fn); if(!(j##fn)){fprintf(stderr,"%s\n","error loading "#fn);};
#elif defined(__wasm__)
static void dldiag(){}
#define jcblasfn1(fn)
#else
#if defined(__APPLE__)
#define jcblasfn1(fn) j##fn= fn;    // from framework accelerate
#else
static void dldiag(){char*s=dlerror();if(s)fprintf(stderr,"%s\n",s);}
#define jcblasfn1(fn) j##fn= GETPROCADDRESS(libcblas,""#fn); if(!(j##fn)){fprintf(stderr,"%s\n","error loading "#fn);};
#endif
#endif

// cblas dynamic linking
void cblasinit(C*libpath) {
#if defined(_OPENMP)
 hasopenmp= 1;
#else
 hasopenmp= 0;
#endif
#ifdef IMPORTCBLASLIB
 strcpy(cblasfile,"libopenblas");
 libcblas= 1;
#else
#if defined(__APPLE__)
 libcblas= LOADLIBRARY(strcpy(cblasfile,LIBCBLASNAME));
#elif defined(__wasm__)
 libcblas= 0;
#else
 libcblas= 0;
/* first try current directory */
 if(!libcblas&&libpath&&*libpath&&!!*LIBCBLASNAME2){
#ifdef _WIN32
  strcpy(cblasfile,libpath);strcat(cblasfile,"\\");strcat(cblasfile,LIBCBLASNAME2);
#else
  strcpy(cblasfile,libpath);strcat(cblasfile,"/");strcat(cblasfile,LIBCBLASNAME2);
#endif
  if((libcblas= LOADLIBRARY(cblasfile))){
   if(!GETPROCADDRESS(libcblas,"cblas_dgemm")){   /* check cblas routine */
    FREELIBRARY(libcblas); libcblas= 0;
   }
  }
 }
 if(!libcblas&&libpath&&*libpath){
#ifdef _WIN32
  strcpy(cblasfile,libpath);strcat(cblasfile,"\\");strcat(cblasfile,LIBCBLASNAME);
#else
  strcpy(cblasfile,libpath);strcat(cblasfile,"/");strcat(cblasfile,LIBCBLASNAME);
#endif
  if((libcblas= LOADLIBRARY(cblasfile))){
   if(!GETPROCADDRESS(libcblas,"cblas_dgemm")){   /* check cblas routine */
    FREELIBRARY(libcblas); libcblas= 0;
   }
  }
 }
/* lapack2 addon lib folder */
 if(!libcblas&&libpath&&*libpath&&!!*LIBCBLASNAME2){
#ifdef _WIN32
  strcpy(cblasfile,libpath);strcat(cblasfile,"\\..\\addons\\math\\lapack2\\lib\\");strcat(cblasfile,LIBCBLASNAME2);
#else
  strcpy(cblasfile,libpath);strcat(cblasfile,"/../addons/math/lapack2/lib/");strcat(cblasfile,LIBCBLASNAME2);
#endif
  if((libcblas= LOADLIBRARY(cblasfile))){
   if(!GETPROCADDRESS(libcblas,"cblas_dgemm")){   /* check cblas routine */
    FREELIBRARY(libcblas); libcblas= 0;
   }
  }
 }
 if(!libcblas&&libpath&&*libpath){
#ifdef _WIN32
  strcpy(cblasfile,libpath);strcat(cblasfile,"\\..\\addons\\math\\lapack2\\lib\\");strcat(cblasfile,LIBCBLASNAME);
#else
  strcpy(cblasfile,libpath);strcat(cblasfile,"/../addons/math/lapack2/lib/");strcat(cblasfile,LIBCBLASNAME);
#endif
  if((libcblas= LOADLIBRARY(cblasfile))){
   if(!GETPROCADDRESS(libcblas,"cblas_dgemm")){   /* check cblas routine */
    FREELIBRARY(libcblas); libcblas= 0;
   }
  }
 }

/* usr folder */
#ifndef _WIN32
 if(!libcblas){
  int i=0;
  while(usrlib[i]){
   if(!libcblas&!!*LIBCBLASNAME2){
    strcpy(cblasfile,usrlib[i]);strcat(cblasfile,"/");strcat(cblasfile,LIBCBLASNAME2);
    if((libcblas= LOADLIBRARY(cblasfile))){
     if(!GETPROCADDRESS(libcblas,"cblas_dgemm")){   /* check cblas routine */
      FREELIBRARY(libcblas); libcblas= 0;
     }
    }
   }
   if(!libcblas){
    strcpy(cblasfile,usrlib[i]);strcat(cblasfile,"/");strcat(cblasfile,LIBCBLASNAME);
    if((libcblas= LOADLIBRARY(cblasfile))){
     if(!GETPROCADDRESS(libcblas,"cblas_dgemm")){   /* check cblas routine */
      FREELIBRARY(libcblas); libcblas= 0;
     }
    }
   }
   if(libcblas)break;
   i++;
  }
 }
#endif

/* system folder */
 if(!libcblas&&!!*LIBCBLASNAME2){
  strcpy(cblasfile,LIBCBLASNAME2);
  if((libcblas= LOADLIBRARY(cblasfile))){
   if(!GETPROCADDRESS(libcblas,"cblas_dgemm")){   /* check cblas routine */
    FREELIBRARY(libcblas); libcblas= 0;
   }
  }
 }
 if(!libcblas){
  strcpy(cblasfile,LIBCBLASNAME);
  if((libcblas= LOADLIBRARY(cblasfile))){
   if(!GETPROCADDRESS(libcblas,"cblas_dgemm")){   /* check cblas routine */
    FREELIBRARY(libcblas); libcblas= 0;
   }
  }
 }
#endif
// fprintf(stderr, "%s\n", (libcblas)?"using cblas":"not using cblas");

 if(libcblas) {
//   jcblasfn1(cblas_sdsdot)
//   jcblasfn1(cblas_dsdot)
//   jcblasfn1(cblas_sdot)
//   jcblasfn1(cblas_ddot)
//   jcblasfn1(cblas_cdotu_sub)
//   jcblasfn1(cblas_cdotc_sub)
//   jcblasfn1(cblas_zdotu_sub)
//   jcblasfn1(cblas_zdotc_sub)
//   jcblasfn1(cblas_snrm2)
//   jcblasfn1(cblas_sasum)
//   jcblasfn1(cblas_dnrm2)
//   jcblasfn1(cblas_dasum)
//   jcblasfn1(cblas_scnrm2)
//   jcblasfn1(cblas_scasum)
//   jcblasfn1(cblas_dznrm2)
//   jcblasfn1(cblas_dzasum)
//   jcblasfn1(cblas_isamax)
//   jcblasfn1(cblas_idamax)
//   jcblasfn1(cblas_icamax)
//   jcblasfn1(cblas_izamax)
//   jcblasfn1(cblas_sswap)
//   jcblasfn1(cblas_scopy)
//   jcblasfn1(cblas_saxpy)
//   jcblasfn1(cblas_dswap)
//   jcblasfn1(cblas_dcopy)
//   jcblasfn1(cblas_daxpy)
//   jcblasfn1(cblas_cswap)
//   jcblasfn1(cblas_ccopy)
//   jcblasfn1(cblas_caxpy)
//   jcblasfn1(cblas_zswap)
//   jcblasfn1(cblas_zcopy)
//   jcblasfn1(cblas_zaxpy)
//   jcblasfn1(cblas_srotg)
//   jcblasfn1(cblas_srotmg)
//   jcblasfn1(cblas_srot)
//   jcblasfn1(cblas_srotm)
//   jcblasfn1(cblas_drotg)
//   jcblasfn1(cblas_drotmg)
//   jcblasfn1(cblas_drot)
//   jcblasfn1(cblas_drotm)
//   jcblasfn1(cblas_sscal)
   jcblasfn1(cblas_dscal)
//   jcblasfn1(cblas_cscal)
   jcblasfn1(cblas_zscal)
//   jcblasfn1(cblas_csscal)
//   jcblasfn1(cblas_zdscal)
//   jcblasfn1(cblas_sgemv)
//   jcblasfn1(cblas_sgbmv)
//   jcblasfn1(cblas_strmv)
//   jcblasfn1(cblas_stbmv)
//   jcblasfn1(cblas_stpmv)
//   jcblasfn1(cblas_strsv)
//   jcblasfn1(cblas_stbsv)
//   jcblasfn1(cblas_stpsv)
//   jcblasfn1(cblas_dgemv)
//   jcblasfn1(cblas_dgbmv)
//   jcblasfn1(cblas_dtrmv)
//   jcblasfn1(cblas_dtbmv)
//   jcblasfn1(cblas_dtpmv)
//   jcblasfn1(cblas_dtrsv)
//   jcblasfn1(cblas_dtbsv)
//   jcblasfn1(cblas_dtpsv)
//   jcblasfn1(cblas_cgemv)
//   jcblasfn1(cblas_cgbmv)
//   jcblasfn1(cblas_ctrmv)
//   jcblasfn1(cblas_ctbmv)
//   jcblasfn1(cblas_ctpmv)
//   jcblasfn1(cblas_ctrsv)
//   jcblasfn1(cblas_ctbsv)
//   jcblasfn1(cblas_ctpsv)
//   jcblasfn1(cblas_zgemv)
//   jcblasfn1(cblas_zgbmv)
//   jcblasfn1(cblas_ztrmv)
//   jcblasfn1(cblas_ztbmv)
//   jcblasfn1(cblas_ztpmv)
//   jcblasfn1(cblas_ztrsv)
//   jcblasfn1(cblas_ztbsv)
//   jcblasfn1(cblas_ztpsv)
//   jcblasfn1(cblas_ssymv)
//   jcblasfn1(cblas_ssbmv)
//   jcblasfn1(cblas_sspmv)
//   jcblasfn1(cblas_sger)
//   jcblasfn1(cblas_ssyr)
//   jcblasfn1(cblas_sspr)
//   jcblasfn1(cblas_ssyr2)
//   jcblasfn1(cblas_sspr2)
//   jcblasfn1(cblas_dsymv)
//   jcblasfn1(cblas_dsbmv)
//   jcblasfn1(cblas_dspmv)
//   jcblasfn1(cblas_dger)
//   jcblasfn1(cblas_dsyr)
//   jcblasfn1(cblas_dspr)
//   jcblasfn1(cblas_dsyr2)
//   jcblasfn1(cblas_dspr2)
//   jcblasfn1(cblas_chemv)
//   jcblasfn1(cblas_chbmv)
//   jcblasfn1(cblas_chpmv)
//   jcblasfn1(cblas_cgeru)
//   jcblasfn1(cblas_cgerc)
//   jcblasfn1(cblas_cher)
//   jcblasfn1(cblas_chpr)
//   jcblasfn1(cblas_cher2)
//   jcblasfn1(cblas_chpr2)
//   jcblasfn1(cblas_zhemv)
//   jcblasfn1(cblas_zhbmv)
//   jcblasfn1(cblas_zhpmv)
//   jcblasfn1(cblas_zgeru)
//   jcblasfn1(cblas_zgerc)
//   jcblasfn1(cblas_zher)
//   jcblasfn1(cblas_zhpr)
//   jcblasfn1(cblas_zher2)
//   jcblasfn1(cblas_zhpr2)
//   jcblasfn1(cblas_sgemm)
//   jcblasfn1(cblas_ssymm)
//   jcblasfn1(cblas_ssyrk)
//   jcblasfn1(cblas_ssyr2k)
//   jcblasfn1(cblas_strmm)
//   jcblasfn1(cblas_strsm)
   jcblasfn1(cblas_dgemm)
//   jcblasfn1(cblas_dsymm)
//   jcblasfn1(cblas_dsyrk)
//   jcblasfn1(cblas_dsyr2k)
//   jcblasfn1(cblas_dtrmm)
   jcblasfn1(cblas_dtrsm)
//   jcblasfn1(cblas_cgemm)
//   jcblasfn1(cblas_csymm)
//   jcblasfn1(cblas_csyrk)
//   jcblasfn1(cblas_csyr2k)
//   jcblasfn1(cblas_ctrmm)
//   jcblasfn1(cblas_ctrsm)
   jcblasfn1(cblas_zgemm)
//   jcblasfn1(cblas_zsymm)
//   jcblasfn1(cblas_zsyrk)
//   jcblasfn1(cblas_zsyr2k)
//   jcblasfn1(cblas_ztrmm)
   jcblasfn1(cblas_ztrsm)
//   jcblasfn1(cblas_chemm)
//   jcblasfn1(cblas_cherk)
//   jcblasfn1(cblas_cher2k)
//   jcblasfn1(cblas_zhemm)
//   jcblasfn1(cblas_zherk)
//   jcblasfn1(cblas_zher2k)
//   jcblasfn1(cblas_xerbla)
   jcblasfn1(dgetrf_)
   jcblasfn1(zgetrf_)
   jcblasfn1(dgetrs_)
   jcblasfn1(zgetrs_)
   jcblasfn1(dgetri_)
   jcblasfn1(zgetri_)
   jcblasfn1(dgels_)
   jcblasfn1(zgels_)
   jcblasfn1(dgecon_)
   jcblasfn1(zgecon_)
   jcblasfn1(dgeqrf_)
   jcblasfn1(zgeqrf_)
   jcblasfn1(dorgqr_)
   jcblasfn1(zungqr_)
   jcblasfn1(dtrcon_)
   jcblasfn1(ztrcon_)
 }else{
  *cblasfile=0;
 }
#endif // IMPORTCBLASLIB

 hascblas= !!libcblas;
#if !defined(__APPLE__) && !defined(__wasm__) && !defined(IMPORTCBLASLIB)
 if(libcblas){
  jopenblas_set_num_threads=(void(*)(int))GETPROCADDRESS(libcblas,"openblas_set_num_threads");
  jopenblas_get_num_threads=(int(*)(void))GETPROCADDRESS(libcblas,"openblas_get_num_threads");
  if(!jopenblas_get_num_threads)jopenblas_set_num_threads=0; // need both
  blasnt_user=getenv("OPENBLAS_NUM_THREADS")||getenv("GOTO_NUM_THREADS")||getenv("OMP_NUM_THREADS");
 }
#endif
}

int jtblasnt1(J jt,D work){
 if(!hascblas||!jopenblas_set_num_threads||blasnt_user)R 0;
 int nt=jopenblas_get_num_threads(); // current count, possibly set by the user at run time
 D want=sqrt(work/BLASNT_SQRTDIV); // best thread count for this product
 if(nt<=1||want>=nt)R 0;
 if(__atomic_load_n(&JT(jt,wthreadhwmk),__ATOMIC_ACQUIRE))R -1; // J has created worker threads: leave OpenBLAS alone
 jopenblas_set_num_threads(want<1?1:(int)want);
 R nt;
}
void blasntrestore(int nt){
 if(nt>0)jopenblas_set_num_threads(nt);
}
