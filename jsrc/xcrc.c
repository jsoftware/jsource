/* Copyright (c) 1990-2026, Jsoftware Inc.  All rights reserved.           */
/* Licensed use only. Any other use is in violation of copyright.          */
/*                                                                         */
/* Xenos: CRC calculation and base64 encode/decode                         */

#define XXH_NO_INLINE_HINTS 1
#define XXH_NO_STREAM
#define XXH_CPU_LITTLE_ENDIAN 1
#define XXH_PRIVATE_API
#define XXH_STATIC_LINKING_ONLY /* access advanced declarations */
#define XXH_IMPLEMENTATION      /* access definitions */
#include "xxhash.h"

#include "j.h"
#include "x.h"

extern UC* tohex(UC* dest, UC* src, I len);

#include "../base64/include/libbase64.h"
#if C_AVX512
#define B64CODEC BASE64_FORCE_AVX512
#elif C_AVX2
#define B64CODEC BASE64_FORCE_AVX2
#elif defined(__aarch64__)||defined(__arm64__)||defined(_M_ARM64)||defined(_M_ARM64EC)
#define B64CODEC BASE64_FORCE_NEON64
#elif defined(ANDROID)&&(defined(__aarch32__)||defined(__arm__)||defined(_M_ARM))
#define B64CODEC BASE64_FORCE_NEON32
#elif defined(__APPLE__)&&(defined(__x86_64__)||defined(_M_X64))
#define B64CODEC BASE64_FORCE_SSE42
#else
#define B64CODEC BASE64_FORCE_PLAIN
#endif

// Calculate byte-at-a-time CRC table in *crctab, and return the starting value as the result
static UINT jtcrcvalidate(J jt,A w, UINT* crctab){A*wv;B*v;I m;UINT p,x,z=-1;
 ARGCHK1(w);
 ASSERT(1>=AR(w),EVRANK);
 m=AN(w);
 if(m&&BOX&AT(w)){ASSERT(2>=m,EVLENGTH); wv=AAV(w);  w=C(wv[0]); if(2==m)z=(UINT)rei0(C(wv[1]));}
 if(B01&AT(w)){ASSERT(32==AN(w),EVLENGTH); v=BAV(w); p=0; DQ(32, p=2*p+*v++;);}
 else p=(UINT)rei0(w);
 DO(256, x=(UINT)i; DO(8, x=(x>>1)^(p&((UINT)-(I4)(x&1)));); crctab[i]=x;); 
 R z;
}

// 128!:3 monad
F1(jtcrc1){F12IP;R crc2(sc(-306674912),w);}

// 128!:3 dyad
F2(jtcrc2){F12IP;I n;UINT z;UC*v; UINT crctab[256];
 ARGCHK2(a,w);
 ASSERT(1>=AR(a)&&1>=AR(w),EVRANK);
 n=AN(w); v=UAV(w);
// ASSERT(!n||AT(w)&LIT+C2T+C4T,EVDOMAIN);
 ASSERT(!n||AT(w)&LIT,EVDOMAIN);
 RE(z=crcvalidate(a,crctab));
 n=AT(w)&C4T?(4*n):AT(w)&C2T?n+n:n;
 DQ(n, z=z>>8^crctab[255&(z^*v++)];);  // do the computation using unsigned z
 R sc((I)(I4)(z^-1L));  // sign-extend result if needed to make 64-bit and 32-bit the same numeric value
}

F1(jtcrccompile){F12IP;A h,*hv;UINT z; UINT crctab[256];
 ARGCHK1(w);
 GAT0(h,BOX,2,1); hv=AAV1(h);
 RE(z=crcvalidate(w,crctab));
 RZ(hv[0]=incorp(vec(LIT,sizeof(crctab),crctab)));  // Save the table.  We don't have any other good type to use
 RZ(hv[1]=incorp(sc((I)z)));
 R h;
}

// CRC where table has been precomputed and stored in h
DF1(jtcrcfixedleft){DF12IP;A h,*hv;I n;UINT*t,z;UC*v;
 ARGCHK1(w);
 h=FAV(self)->fgh[2]; hv=AAV(h); t=(UINT*)AV(C(hv[0])); z=(UINT)AV(C(hv[1]))[0];
 n=AN(w); v=UAV(w);
 ASSERT(!n||AT(w)&LIT+C2T+C4T,EVDOMAIN);
 n=AT(w)&C4T?(4*n):AT(w)&C2T?n+n:n;
 DQ(n, z=z>>8^t[255&(z^*v++)];);
 R sc((I)(I4)(z^-1L));
}

// 128!:8 CRC-based hash.  Bivalent
#ifndef CRC32L
#define CRC32L(acc,in) (0xffffffff&((acc*15015)^(in)))   // if no hardware CRC (rare), mix the bits a little
#endif
DF2(jtqhash12){DF12IP; I hsiz; UI crc;
 ARGCHK2(a,w);
 if(EPDYAD){hsiz=rei0(a);} else{w=a; hsiz=0;}  // fetch hashtable size; set w=data to hash
 ASSERT(hsiz>=0,EVDOMAIN);
 ASSERT(!ISSPARSE(AT(w)),EVNONCE);  // not sparse for now
 if((AT(w)&DIRECT)>0){ // Direct value, calculate CRC of atoms
  crc=hic(AN(w)<<bplg(AT(w)),UCAV(w));  // sign-extend result if needed to make 64-bit and 32-bit the same numeric value
 }else{   // not DIRECT, calculate CRC of component CRCs
  STACKCHKOFL
  crc=-1;  // where we accumulate CRC
  I lpct=AN(w)<<PEXT0(AT(w),RATX,1);  // number of component values
  A *av=AAV(w);  // pointer to subvalues
  DQ(lpct, A h; RZ(h=jtqhash12(jt,zeroionei(0),C(*av),self)); crc=CRC32L(crc,i0(h)); ++av;)  // recur
 }
#if SY_64
 if(hsiz)crc=(crc*(UI)hsiz)>>32;   // convert hash to user's range
#else
 if(hsiz)crc=crc%hsiz;   // convert hash to user's range
#endif
 R sc((I)(I4)crc);   // make the result a valid integer.  Could reuse the a arg inplace
}

// base64 stuff
#include<assert.h>
static C base64tab[65] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";  // wasm 65 including null terminating character
DF1(jttobase64){DF12IP;
 F1RANK(1,jttobase64,self);  // here we deal only with rank<= 1
 ASSERT(AT(w)&LIT,EVDOMAIN);  // we work only on ASCII (which includes UTF-8).  Other types must be converted first
 // Calculate # triples, #extras
 I n3=AN(w)/3; I ne=AN(w)%3;
 I zn=n3+SGNTO0(-ne);  // total # result 4-byte groups
 // Allocate result
 A z; GATV0(z,LIT,zn<<2,1); UI4 *zv=UI4AV1(z);  // result block, pointer into it
 C *wv=CAV(w);  // input pointer
#if defined(__wasm__)  // superseded by library
 // Handle each 3-byte group, producing a 4-byte result.  We load 3 bytes at a time, so we may read into the padding area, but never
 // past the valid allocation.  We don't worry about load alignment
 for(;n3;--n3){
  I bytes=*(I*)wv;   // read 3 bytes
  // extract each 6 bits, look it up, shift into result register.  Remember it's big-endian and we are little-endian
  // the 3 bytes are characters AAAAABB BBBBCCCC CCDDDDDD in bits
  //                            7     0 15     8 23    16
  // We do byte D first, then C B A, and shift each into the bottom of the result which becomes ABCD, 4 result bytes
  UI4 bytes4;
  bytes4 = base64tab[PEXT0(bytes,16,0x3f)];  // byte D
  bytes4 = (bytes4<<8) + base64tab[PEXT0(bytes,22,0x3)+PEXT0(bytes,8-2,0x3c)]; // byte C
  bytes4 = (bytes4<<8) + base64tab[PEXT0(bytes,12,0xf)+((bytes<<(4-0))&0x30)]; // byte B
  bytes4 = (bytes4<<8) + base64tab[PEXT0(bytes,2-0,0x3f)]; // byte A
  // store the result
  *zv++ = bytes4;
  wv+= 3;  // next input triple
 }
 // Handle the incomplete section if any
 if(ne>0){
  I bytes=*(I*)wv;   // read 3 bytes, possibly ovedreading
  bytes &= ((UI4)1<<(ne<<3))-1;  // clear bits past end of string
  UI4 bytes4=0;
//  bytes4 = base64tab[PEXT0(bytes,16,0x3f];  // byte D
  bytes4 = (bytes4<<8) + base64tab[PEXT0(bytes,22,0x3)+PEXT0(bytes,8-2,0x3c)]; // byte C
  bytes4 = (bytes4<<8) + base64tab[PEXT0(bytes,12,0xf)+((bytes<<(4-0))&0x30)]; // byte B
  bytes4 = (bytes4<<8) + base64tab[PEXT0(bytes,2-0,0x3f)]; // byte A
  // store the result
  *zv++ = bytes4;
  // stuff '=' over the last chars as needed
  if(ne>=1){((C*)zv)[-1]='=';if(ne==1){((C*)zv)[-2]='=';}}
 }
#else
size_t zlen=AN(z);
base64_encode(wv, AN(w), CAV(z), &zlen, B64CODEC );
ASSERT((I)zlen==AN(z),EVDOMAIN);  // make sure length agreed
#endif
 R z;

}

static C base64invtab[256] = {
0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,['+']=62,0xff,0xff,0xff,['/']=63,['0']=52,['1']=53,['2']=54,['3']=55,['4']=56,['5']=57,['6']=58,['7']=59,['8']=60,['9']=61,0xff,0xff,0xff,0xff,0xff,0xff,
0xff,['A']=0,['B']=1,['C']=2,['D']=3,['E']=4,['F']=5,['G']=6,['H']=7,['I']=8,['J']=9,['K']=10,['L']=11,['M']=12,['N']=13,['O']=14,['P']=15,['Q']=16,['R']=17,['S']=18,['T']=19,['U']=20,['V']=21,['W']=22,['X']=23,['Y']=24,['Z']=25,0xff,0xff,0xff,0xff,0xff,
0xff,['a']=26,['b']=27,['c']=28,['d']=29,['e']=30,['f']=31,['g']=32,['h']=33,['i']=34,['j']=35,['k']=36,['l']=37,['m']=38,['n']=39,['o']=40,['p']=41,['q']=42,['r']=43,['s']=44,['t']=45,['u']=46,['v']=47,['w']=48,['x']=49,['y']=50,['z']=51,0xff,0xff,0xff,0xff,0xff,
0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff
 };

DF1(jtfrombase64){DF12IP;
 F1RANK(1,jtfrombase64,self);  // here we deal only with rank<= 1
 ASSERT(AT(w)&LIT,EVDOMAIN);  // we work only on ASCII
 // Calculate the number of result bytes.  We take the number of input bytes, and discard trailing '=' on a 2- or 3-boundary
 I wn=AN(w);
 if((wn&3)==0 && wn && CAV(w)[wn-1]=='=')--wn;  // discard trailing = at boundary
 if((wn&3)==3 && CAV(w)[wn-1]=='=')--wn;  // discard trailing = at boundary
 ASSERT((wn&3)!=1,EVDOMAIN);  // cannot have remnant of 1 char
 // Allocate result
 A z; GATV0(z,LIT,(wn>>2)*3 + (((wn&3)+1)>>1),1);  // 3 bytes per full set, plus 0, 1, or 2
 // process the input in full 4-byte groups.  We may overread the input AND overwrite the result, but we will always stay in the padding area,
 // which is OK because we allocated the result here
#if defined(__wasm__)  // superseded by library
 UI4 *wv4=UI4AV(w); C *zv=CAV1(z);  // write result as bytes, to avoid requiring heroic action in the write combiners
 for(wn-=3;wn>0;wn-=4){  // for each block of 4, not counting an incomplete last one
  // translate the UTF8 via table lookup.  We could avoid the table reads if we didn't feel the need to validate the input
  UI4 bytes4=*wv4++; I ba=base64invtab[bytes4&0xff]; I bb=base64invtab[PEXT0(bytes4,8,0xff)];  I bc=base64invtab[PEXT0(bytes4,16,0xff)];  I bd=base64invtab[PEXT0(bytes4,24,0xff)];
  ASSERT((ba|bb|bc|bd)!=0xff,EVDOMAIN);  // make sure no invalid input bytes
  // Create the 3 result bytes, MSB first
  *zv++ = (C)((ba<<2) + (bb>>4));
  *zv++ = (C)((bb<<4) + (bc>>2));
  *zv++ = (C)((bc<<6) + (bd>>0));
 }
 // Do the incomplete last set if any, not reading any pad
 if((wn+=3)>0){
  UI4 bytes4=*wv4++; I ba=base64invtab[bytes4&0xff]; I bb=base64invtab[PEXT0(bytes4,8,0xff)];  I bc=wn>2?base64invtab[PEXT0(bytes4,16,0xff)]:0;
  ASSERT((ba|bb|bc)!=0xff,EVDOMAIN);  // make sure no invalid input bytes
  *zv++ = (C)((ba<<2) + (bb>>4));
  if(wn>2)*zv++ = (C)((bb<<4) + (bc>>2));
 }
#else
size_t zlen=AN(z);
int rc=base64_decode(CAV(w), AN(w), CAV1(z), &zlen, B64CODEC );
ASSERT(rc==1&&(I)zlen==AN(z),EVDOMAIN);  // make sure no invalid input bytes
#endif
 R z;
}
  // the 3 bytes are characters AAAAABB BBBBCCCC CCDDDDDD in bits
  //                            7     0 15     8 23    16

DF2(jtxxhash2){DF12IP;
  I n,s;
  A z;
  UC *v;
  if(AT(w)&NOUN){s=rei0(a);} else {w=a; s=4;}
  ASSERT(!ISSPARSE(AT(w)),EVNONCE);  // not sparse for now
  ASSERT(((AT(w)&DIRECT)>0),EVNONCE);
  n=AN(w)<<bplg(AT(w));
  v=UCAV(w);

  /*
  1   XXH32
  2   XXH64
  3   XXH3_64bits
  4   XXH3_128bits
  */

  switch(ABS(s)) {
  case 1: {
    UC dh[2*4];
    I4 r = XXH32(v, n, 0);  // sign-extend result if needed to make 64-bit and 32-bit the same numeric value
    z = sc(r);
    z = (s<0)?sc(r):str(2*4, tohex(dh,(UC*)&r,4));
  }
  break;
  case 2: {
    UC dh[2*8];
    XXH64_hash_t r = XXH64(v, n, 0);
    z = (s<0)?sc(r):str(2*8, tohex(dh,(UC*)&r,8));
  }
  break;
  case 3: {
    UC dh[2*8];
    XXH64_hash_t r = XXH3_64bits(v, n);
    z = (s<0)?sc(r):str(2*8, tohex(dh,(UC*)&r,8));
  }
  break;
  case 4: {
    UC dh[2*16];
    XXH128_hash_t r = XXH3_128bits(v, n);
    z = (s<0)?str(16, (UC*)&r):str(2*16, tohex(dh,(UC*)&r,16));
  }
  break;
  default:
    ASSERT(0,EVDOMAIN);
  }
  R z;
}
