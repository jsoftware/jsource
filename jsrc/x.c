/* Copyright (c) 1990-2026, Jsoftware Inc.  All rights reserved.           */
/* Licensed use only. Any other use is in violation of copyright.          */
/*                                                                         */
/* Xenos aka Foreign: External, Experimental, & Extra                      */

#include <sys/types.h>
#ifndef _WIN32
#include <unistd.h>
#endif

#include "j.h"
#include "x.h"

// 0!:_1 set skip character for scripts (0!:_1 '' terminates script immediately; 0!:_1 c makes scripts discard lines till one starts with NB.c)
// Behavior undefined if a script is not being read
// Returns empty, which will not fail assert.
static DF1(jtskipinscript){DF12IP;
 ARGCHK1(w);
 ASSERT(AT(w)&LIT,EVDOMAIN) ASSERT(AR(w)<=1, EVRANK) ASSERT(AN(w)<=1, EVLENGTH)
 jt->scriptskipbyte=AN(w)==0?255:CAV(w)[0];  // save the skip byte, or 255 for EOF
 R mtm;
}

static DF2(jttoggledissect12){DF12IP; if(AT(w)&VERB)jt->dissectrunning^=1; else a=sc(jt->dissectrunning); R RETARG(a);}    // 9!:_4 toggle dissect status.  Bivalent.  Monad result is y, dyad result is current setting

// undocumented 13!: functions, used to test condrange
static DF2(jtfindrange){DF12IP;
 ARGCHK2(a,w);
 I *av = AV(a);
 CR rng = condrange(AV(w),AN(w),av[0],av[1],av[2]);  // starting min, starting max, max range
 R v2(rng.min,rng.range);
} // 13!:_1
static DF2(jtfindrange4){DF12IP;
 ARGCHK2(a,w);
 I *av = AV(a);
 CR rng = condrange4(C4AV(w),AN(w),av[0],av[1],av[2]);
 R v2(rng.min,rng.range);
}  // 13!:_2
static DF2(jtfindrange2){DF12IP;
 ARGCHK2(a,w);
 I *av = AV(a);
 CR rng = condrange2(USAV(w),AN(w),av[0],av[1],av[2]);
 R v2(rng.min,rng.range);
}  // 13!:_3

// 13!:_4  Return header info: k, flag, m, type, c, n, r
static DF1(jthdrinfo){DF12IP;A z;
 ARGCHK1(w);
 GAT0(z,INT,7,1);
 IAV1(z)[0]=AK(w); IAV1(z)[1]=AFLAG(w); IAV1(z)[2]=AM(w); IAV1(z)[3]=AT(w); IAV1(z)[4]=AC(w); IAV1(z)[5]=AN(w); IAV1(z)[6]=AR(w);
 R z;
}

// 15!:24 <'name', query/set anchored.  name must be a global name found in the starting locale
static DF1(jtanchor1){DF12IP;
 ARGCHK1(w); ASSERT(AT(w)&BOX,EVDOMAIN) ASSERT(AN(w)==1,EVLENGTH) A bc=C(AAV(w)[0]); ASSERT(AT(bc)&LIT,EVDOMAIN) ASSERT(AR(bc)<2,EVRANK) A nm; RZ(nm=nfs(AN(bc),CAV(bc),0)) ASSERT(vnm(NAV(nm)->n,NAV(nm)->s),EVILNAME) // audit name & get NM block
 ASSERT((w=jtprobequiet(jt,nm))!=0,EVVALUE) // look up the symbol, get its value.  scaf kludge! the value could be disappearing.  That seems vanishingly unlikely for the anchored flag in particular
 RETF(num(!!(AFLAG(w)&AFANCHORED)))  // return old value
}
static DF2(jtanchor2){DF12IP; I newval=reb0(a);
 ARGCHK1(w); ASSERT(AT(w)&BOX,EVDOMAIN) ASSERT(AN(w)==1,EVLENGTH) A bc=C(AAV(w)[0]); ASSERT(AT(bc)&LIT,EVDOMAIN) ASSERT(AR(bc)<2,EVRANK) A nm; RZ(nm=nfs(AN(bc),CAV(bc),0)) ASSERT(vnm(NAV(nm)->n,NAV(nm)->s),EVILNAME)  // audit name & get NM block
 ASSERT((w=jtprobequiet(jt,nm))!=0,EVVALUE) // look up the symbol, get its value.  scaf kludge! the value could be disappearing.  That seems vanishingly unlikely for the anchored flag in particular
 ASSERT(!(AFLAG(w)&AFRO+AFVIRTUAL),EVRO) ASSERT(AC(w)==ACUC1,EVUNTIMELY) ASSERT(!(newval&(AFLAG(w)>>AFANCHOREDX)),EVUNTIMELY)   // error if value is read-only or already aliased, or has been anchored already
 if(newval==1){AFLAGSETANCHORED(w)} else AFLAGCLRANCHORED(w);  // set the flag
 RETF(sc(newval))  // return the value we set
} // error if trying to mark a block that is already aliased

// 9!:48 and 9!:49, query/set exit sentence
static DF1(jtexitsq){DF12IP;
 ARGCHK1(w); ASSERTMTV(w);  // w must be empty
 A exp=0; while(!__atomic_compare_exchange_n(&JT(jt,exitsentence), &exp, (A)~0, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE))exp=exp==(A)~0?0:exp;  // wait till we have read the sentence & written ~0 to it.  Ignore ~0, which means busy
 // We have the value, and have stored ~0 as a busy signal.  Protect the block, restore it to jt, and return it
 if(exp){ra(exp) tpush(exp)} __atomic_store_n(&JT(jt,exitsentence),exp,__ATOMIC_RELEASE);
 RETF(exp?exp:aqq)  // return empty string if no value
}

static DF1(jtexitss){DF12IP;
 ARGCHK1(w) RZ(w=vs(w)) if(AN(w)!=0){ra(w)}else w=0;  // w must be a string; protect it is not empty, otherwise set to 0
 A exp=0; while(!__atomic_compare_exchange_n(&JT(jt,exitsentence), &exp, w, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE))exp=exp==(A)~0?0:exp;  // wait till we have read the sentence & written w to it.  Ignore ~0, which means busy
 if(exp!=0)fa(exp)   // if there was an old value, free it
 RETF(mtv);  // no return
}

// TUNE static I totprobes=0, totslots=0;  // umber of probes/slots




// the table of A blocks for each foreign.  m and n are in localuse.  Last A block is for 18!:4, which is not available directly
static PRIM foreignA[320] = { {{AKXR(0),VERB&RECURSIBLE,0,VERB,ACPERMANENT,0,0},{{.valencefns={jtvalenceerr,jtvalenceerr},.fgh={0,0,0},.localuse.lu1.foreignmn={0xfff,0xfff},.flag=VNOLOCCHG+VNONAME+VNOSELF,.flag2=0,.lrr=(RANK2T)((RMAX<<RANKTX)+RMAX),.mr=(RANKT)RMAX,.id=CIBEAM,}}} };

#ifndef CRC32
#define CRC32(m,n) (2401*(m))
#endif

// probe at location given by (m,n), return index of empty slot
static NOINLINE I emptyslot(I m, I n){
 I probe=((CRC32(~0,(m<<16)+n)&0xffff)*((sizeof(foreignA)/sizeof(foreignA[0]))-1))>>16;  // create initial probe
// TUNE I nprobes=1;
 while((FAV((A)&foreignA[probe])->localuse.lu1.foreignmn[0]&FAV(((A)&foreignA[probe]))->localuse.lu1.foreignmn[1])!=0xfff){if(unlikely(--probe<0))probe=(sizeof(foreignA)/sizeof(foreignA[0]))-2;}  // search for empty
// TUNE  if(nprobes>1)printf("mn=%d %d, nprobes=%lld\n",m,n,nprobes);
// TUNE totprobes+=nprobes; ++totslots; // TUNE
 R probe;  // return index of empty
}

// return addr of prim block for m!:n, or 0 if not found
static A findslot(I m,I n){
 I probe=((CRC32(~0,(m<<16)+n)&0xffff)*((sizeof(foreignA)/sizeof(foreignA[0]))-1))>>16;  // create initial probe
 while((FAV((A)&foreignA[probe])->localuse.lu1.foreignmn[0]^m)|(FAV((A)&foreignA[probe])->localuse.lu1.foreignmn[1]^n)){
  if(((FAV((A)&foreignA[probe]))->localuse.lu1.foreignmn[0]&FAV(((A)&foreignA[probe]))->localuse.lu1.foreignmn[1])==0xfff)R 0;  // not found
  if(unlikely(--probe<0))probe=(sizeof(foreignA)/sizeof(foreignA[0]))-2; // advance probe
 }  // search for match
 R (A)&foreignA[probe];  // return address of match
}

// called at initialization before memory reset
void jtforeigninit(J jt){UI i;
 // Copy the template from the first initialized row to all the rest
 for(i=1;i<sizeof(foreignA)/sizeof(foreignA[0]);++i)foreignA[i]=foreignA[0];  // init most of the fields in each verb
 I Andx;  // index of next slot in the mn table, and next A block.  These are built sequentially

#define MN(m,n) Andx=emptyslot((m),(n)); FAV((A)&foreignA[Andx])->localuse.lu1.foreignmn[0]=(m); FAV((A)&foreignA[Andx])->localuse.lu1.foreignmn[1]=(n);  // point Andx to the next A to be built

#define XPRIM(ps,fn1,fn2,flg1,flg2,m,lr,rr) \
 if((ps)!=VERB){AT((A)&foreignA[Andx])=(ps);AFLAG((A)&foreignA[Andx])=(ps)&RECURSIBLE;}\
 if((fn1)!=0)FAV((A)&foreignA[Andx])->valencefns[0]=(fn1); if((fn2)!=0)FAV((A)&foreignA[Andx])->valencefns[1]=(fn2); \
 if((flg1)!=VNOLOCCHG+VNONAME+VNOSELF)FAV((A)&foreignA[Andx])->flag=(flg1); if((flg2)!=0)FAV((A)&foreignA[Andx])->flag2=(flg2); \
 if((m)!=RMAX)FAV((A)&foreignA[Andx])->mr=(m); if((((lr)<<RANKTX)+(rr))!=((RMAX<<RANKTX)+RMAX))FAV((A)&foreignA[Andx])->lrr=((lr)<<RANKTX)+(rr);

 // Create all the blocks.  They must not produce CONJ
 // order the creation of blocks by importance, because the earliest blocks added to the hash will resolve with fewest misses
 // Most of the first section resolve in a single probe.  Avg # probes 2.3
 // Since none of the routines called here support inplace assignment, we use NOLOCCHG to indicate 'OK to exec during PPPP'
 MN(0,100) XPRIM(VERB, jtscm00,      jtscm002,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(1,0)   XPRIM(VERB, jtjdir,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(1,1)   XPRIM(VERB, jtjfread,     0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(1,2)   XPRIM(VERB, 0,            jtjfwrite,    VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,0   );
 MN(1,3)   XPRIM(VERB, 0,            jtjfappend,   VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,0   );
 MN(1,4)   XPRIM(VERB, jtjfsize,     0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(1,5)   XPRIM(VERB, jtjmkdir,     0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);

 MN(1,11)  XPRIM(VERB, jtjiread,     0,            VNONAME+VNOSELF,VF2NONE,1,   RMAX,RMAX);
 MN(1,12)  XPRIM(VERB, 0,            jtjiwrite,    VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,1   );

 MN(3,0)   XPRIM(VERB, jtstype,      0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,4)   XPRIM(VERB, 0,            jtic2,        VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,5)   XPRIM(VERB, 0,            jtfc2,        VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,7)   XPRIM(VERB, 0,            jtpackbyte,        VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,8)   XPRIM(ADV, jtpkbyte,             0,        VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,10)  XPRIM(VERB, jttobase64,   0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,11)  XPRIM(VERB, jtfrombase64, 0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,12)  XPRIM(VERB, 0,            jtlowerupper, VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(4,0)   XPRIM(VERB, jtnc,         0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(6,0)   XPRIM(VERB, jtts0,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,1)   XPRIM(VERB, jttss,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,14)  XPRIM(VERB, jtinttoe,     0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,15)  XPRIM(VERB, jtetoint,     0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,16)  XPRIM(VERB, jtetoiso8601,jtetoiso8601,  VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,17)  XPRIM(VERB, jtiso8601toe,jtiso8601toe,  VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,18)  XPRIM(VERB, jtstringtoe,jtstringtoe,    VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(8,0)   XPRIM(VERB, jtfmt01,      jtfmt02,      VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(8,1)   XPRIM(VERB, jtfmt11,      jtfmt12,      VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(8,2)   XPRIM(VERB, jtfmt21,      jtfmt22,      VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,0)  XPRIM(VERB, 0,            jtcd,         VNONAME+VNOSELF,VF2NONE,RMAX,   1L,  1L  );
 MN(15,1)  XPRIM(VERB, jtmemr,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,2)  XPRIM(VERB, 0,            jtmemw,       VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(15,3)  XPRIM(VERB, jtmema,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,4)  XPRIM(VERB, jtmemf,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,15) XPRIM(VERB, jtmemu,       jtmemu2,      VNONAME+VNOSELF,VF2NONE,RMAX,0,   0   );
 MN(18,2)  XPRIM(VERB, jtlocpath1,   jtlocpath2,   VNONAME+VNOSELF,VF2NONE,0,   1,   0   );
 MN(18,3)  XPRIM(VERB, jtloccre1,    jtloccre2,    VNONAME+VNOSELF,VF2NONE,RMAX,0,   RMAX);
 Andx=(sizeof(foreignA)/sizeof(foreignA[0]))-1;
 XPRIM(VERB, jtlocswitch,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);  // cocurrent/coclass, in end slot
   AFLAG((A)&foreignA[Andx])|=AFRO;  // mark as read-only value, as a flag to lrep etc
 MN(18,5)  XPRIM(VERB, jtlocname,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(16,-2)  XPRIM(ADV, jtdicgetc,     0,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(16,-12)  XPRIM(ADV, jtdichasc,     0,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(16,-3)  XPRIM(ADV, jtdicputc,     0,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(16,-4)  XPRIM(ADV, jtdicdelc,     0,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(16,-6)  XPRIM(ADV, jtdicmgetc,     0,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(128,2) XPRIM(VERB, 0,            jtapplystr,   VNONAME+VNOSELF,VF2NONE,RMAX,1,   RMAX);
 MN(128,5) XPRIM(VERB, jtisnan,      0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(128,9) XPRIM(VERB, jtmvmsparse,  0,            VNOLOCCHG+VNONAME+VNOSELF,VF2WILLOPEN1,RMAX,   RMAX,RMAX);
 MN(128,19) XPRIM(VERB, jtmvmsparsee,  0,            VNOLOCCHG+VNONAME+VNOSELF,VF2WILLOPEN1,RMAX,   RMAX,RMAX);
 MN(128,11) XPRIM(VERB, 0,           jtlrtrim,     VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(128,12) XPRIM(VERB, 0,           jtekupdate,   VNOLOCCHG+VNONAME+VNOSELF,VF2WILLOPEN2A,RMAX,RMAX,RMAX);
 MN(128,13) XPRIM(VERB, jtfindspr,   0,            VNOLOCCHG+VNONAME+VNOSELF,VF2WILLOPEN2A,RMAX,RMAX,RMAX);
 MN(128,14) XPRIM(VERB, jtbatchop,   jtbatchop,            VNOLOCCHG+VNONAME+VNOSELF,VF2WILLOPEN2A,RMAX,RMAX,RMAX);
 MN(128,22) XPRIM(VERB, 0,           jtqktupdate,   VNOLOCCHG+VNONAME+VNOSELF,VF2WILLOPEN2A,RMAX,RMAX,RMAX);
 MN(9,-5)   XPRIM(VERB, jtpeekdata,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);  // turn on to provide a J window into the running system

// infrequently-used fns follow

 MN(0,  0) XPRIM(VERB, jtscm00,      jtscm002,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(0,  1) XPRIM(VERB, jtscm01,      jtscm012,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(0,101) XPRIM(VERB, jtscm01,      jtscm012,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(0, 10) XPRIM(VERB, jtscm10,      jtscm102,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(0,110) XPRIM(VERB, jtscm10,      jtscm102,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(0, 11) XPRIM(VERB, jtscm11,      jtscm112,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(0,111) XPRIM(VERB, jtscm11,      jtscm112,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(0,2)   XPRIM(VERB, jtsct1,       jtsct2,       VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(0,3)   XPRIM(VERB, jtscz1,       jtscz2,       VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(0,4)   XPRIM(VERB, jtscy1,       jtscy2,       VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(1,6)   XPRIM(VERB, jtjfatt1,     jtjfatt2,     VNONAME+VNOSELF,VF2NONE,0,   1,   0   );
 MN(1,7)   XPRIM(VERB, jtjfperm1,    jtjfperm2,    VNONAME+VNOSELF,VF2NONE,0,   1,   0   );
 MN(1,20)  XPRIM(VERB, jtjfiles,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(1,21)  XPRIM(VERB, jtjopen,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(1,22)  XPRIM(VERB, jtjclose,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
// #if (SYS & SYS_DOS+SYS_MACINTOSH+SYS_UNIX)
#if (SYS & SYS_DOS+SYS_MACINTOSH)
 MN(1,30)  XPRIM(VERB, jtjlocks,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(1,31)  XPRIM(VERB, jtjlock,      0,            VNONAME+VNOSELF,VF2NONE,1,   RMAX,RMAX);
 MN(1,32)  XPRIM(VERB, jtjunlock,    0,            VNONAME+VNOSELF,VF2NONE,1,   RMAX,RMAX);
#endif
  
 MN(1,43)  XPRIM(VERB, jtpathcwd,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(1,44)  XPRIM(VERB, jtpathchdir,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(1,46)  XPRIM(VERB, jtpathdll,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);

 MN(1,55)  XPRIM(VERB, jtjferase,    0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(16,0)  XPRIM(VERB, jthashy,     jttao,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(16,-1)  XPRIM(ADV, jtcreatedic,  0,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(16,-5)  XPRIM(VERB, 0,     jtdicempties,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(16,-8)  XPRIM(VERB, 0,     jtdicstats,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(16,-9)  XPRIM(VERB, 0,     jtdiclock,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(16,-10) XPRIM(VERB, 0,     jtdicload,               VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(2,0)   XPRIM(VERB, jthost,       0,            VNONAME+VNOSELF,VF2NONE,1,   RMAX,RMAX);
 MN(2,1)   XPRIM(VERB, jthostne,     0,            VNONAME+VNOSELF,VF2NONE,1,   RMAX,RMAX);
#if 0  // doesn't work
 MN(2,2)   XPRIM(VERB, jthostio,     0,            VNONAME+VNOSELF,VF2NONE,1,   RMAX,RMAX);
 MN(2,3)   XPRIM(VERB, jtjwait,      0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
#endif
// (2,4) reserved for messages from host OS
// (2,9) reserved for messages from host OS
 MN(2,5)   XPRIM(VERB, jtjgetenv,    0,            VNONAME+VNOSELF,VF2NONE,1,   RMAX,RMAX);
 MN(2,6)   XPRIM(VERB, jtjgetpid,    0,            VNONAME+VNOSELF,VF2NONE,1,   RMAX,RMAX);
 MN(2,7)   XPRIM(VERB, jtjgetx,      0,            VNONAME+VNOSELF,VF2NONE,1,   RMAX,RMAX);
 MN(2,8)   XPRIM(VERB, jtcerrno,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(2,10)  XPRIM(VERB, jtgsignal,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(2,55)  XPRIM(VERB,jtjoff,0,VNONAME+VNOSELF,VF2NONE,RMAX,0,0);
 MN(3,1)   XPRIM(VERB, jtbinrep1,    jtbinrep2,    VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,2)   XPRIM(VERB, jtunbin,      0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,3)   XPRIM(VERB, jthexrep1,    jthexrep2,    VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,6)   XPRIM(VERB, jtlock1,      jtlock2,      VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(3,9)   XPRIM(VERB, 0,            jtnouninfo2,  VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(4,1)   XPRIM(VERB, jtnl1,        jtnl2,        VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(4,3)   XPRIM(VERB, jtsnl,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(4,4)   XPRIM(VERB, jtscind,      0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(4,5)   XPRIM(VERB, jtnch,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(4,6)   XPRIM(VERB, jtscriptstring, 0,          VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(4,7)   XPRIM(VERB, jtscriptnum,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(4,8)   XPRIM(ADV, jtcreatecachedref,jtvalenceerr,   VNONAME+VNOSELF,VF2NONE,0L,  0L,  0L  );
 MN(4,55)  XPRIM(VERB, jtex,         jtvalenceerr, VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(5,0)   XPRIM(ADV, jtfxx,jtvalenceerr,          VNONAME+VNOSELF,VF2NONE,0L,  0L,  0L  );
 MN(5,1)   XPRIM(VERB, jtarx,        0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(5,2)   XPRIM(VERB, jtdrx,        0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(5,4)   XPRIM(VERB, jttrx,        0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(5,5)   XPRIM(VERB, jtlrx1,       jtlrx2,       VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(5,6)   XPRIM(VERB, jtprx,        0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(5,7)   XPRIM(VERB, 0,            jtxrx,        VNONAME+VNOSELF,VF2NONE,RMAX,0,   0   );  // explicit defn info
 MN(6,2)   XPRIM(VERB, jttsit1,      jttsit2,      VNONAME+VNOSELF,VF2NONE,1,   0,   1   );
 MN(6,3)   XPRIM(VERB, jtdl,         0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(6,4)   XPRIM(VERB, jtparsercalls,0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
  // MN(6,6)   XPRIM(VERB, jtprocarch,   0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);   // read whether AVX supported
  // MN(6,7)   XPRIM(VERB, jtprocfeat,   0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);   // report cpu features
 MN(6,8)   XPRIM(VERB, jtqpfreq,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,9)   XPRIM(VERB, jtqpctr,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,10)  XPRIM(VERB, jtpmarea1,    jtpmarea2,    VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,11)  XPRIM(VERB, jtpmunpack,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,12)  XPRIM(VERB, jtpmlvl,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(6,13)  XPRIM(VERB, jtpmstats,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(7,0)   XPRIM(VERB, jtsp,         0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(7,1)   XPRIM(VERB, jtsphwmk,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(7,2)   XPRIM(VERB, jtspit,       0,            VNONAME+VNOSELF,VF2NONE,1,   RMAX,RMAX);
 MN(7,3)   XPRIM(VERB, jtspcount,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(7,5)   XPRIM(VERB, jtspfor,      0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(7,6)   XPRIM(VERB, jtspforloc,   0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(7,7)   XPRIM(VERB, jtspresident, 0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(7,8)   XPRIM(VERB, (PYXES?jtspallthreads:jtsp), 0, VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,0)   XPRIM(VERB, jtrngseedq,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,1)   XPRIM(VERB, jtrngseeds,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,2)   XPRIM(VERB, jtdispq,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,3)   XPRIM(VERB, jtdisps,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,4)   XPRIM(VERB, jtnmcacheq,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,5)   XPRIM(VERB, jtnmcaches,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,6)   XPRIM(VERB, jtboxq,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,7)   XPRIM(VERB, jtboxs,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,8)   XPRIM(VERB, jtevmq,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,9)   XPRIM(VERB, jtevms,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,10)  XPRIM(VERB, jtppq,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,11)  XPRIM(VERB, jtpps,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,12)  XPRIM(VERB, jtsysq,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,14)  XPRIM(VERB, jtversq,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,16)  XPRIM(VERB, jtposq,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,17)  XPRIM(VERB, jtposs,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,18)  XPRIM(VERB, jtctq,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,19)  XPRIM(VERB, jtcts,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,20)  XPRIM(VERB, jtmmaxq,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,21)  XPRIM(VERB, jtmmaxs,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,22)  XPRIM(VERB, jtqfill,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,23)  XPRIM(VERB, 0,            jtindaudit,   VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,24)  XPRIM(VERB, jtseclevq,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,25)  XPRIM(VERB, jtseclevs,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,26)  XPRIM(VERB, jtiepq,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX); 
 MN(9,27)  XPRIM(VERB, jtieps,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX); 
 MN(9,28)  XPRIM(VERB, jtiepdoq,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX); 
 MN(9,29)  XPRIM(VERB, jtiepdos,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX); 
 MN(9,30)  XPRIM(VERB, jtcurnameq,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX); 
 MN(9,31)  XPRIM(VERB, jttraceexf,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,32)  XPRIM(VERB, jtecmtriesq,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX); 
 MN(9,33)  XPRIM(VERB, jtecmtriess,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,34)  XPRIM(VERB, jtassertq,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX); 
 MN(9,35)  XPRIM(VERB, jtasserts,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,36)  XPRIM(VERB, jtoutparmq,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,37)  XPRIM(VERB, jtoutparms,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,38)  XPRIM(VERB, jtlocsizeq,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,39)  XPRIM(VERB, jtlocsizes,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,40)  XPRIM(VERB, jtretcommq,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,41)  XPRIM(VERB, jtretcomms,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,42)  XPRIM(VERB, jtrngselectq, 0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,43)  XPRIM(VERB, jtrngselects, 0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,44)  XPRIM(VERB, jtrngstateq,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,45)  XPRIM(VERB, jtrngstates,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,46)  XPRIM(VERB, jtbreakfnq,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,47)  XPRIM(VERB, jtbreakfns,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,48)  XPRIM(VERB, jtexitsq,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,49)  XPRIM(VERB, jtexitss,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,52)  XPRIM(VERB, jtasgzombq,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,53)  XPRIM(VERB, jtasgzombs,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,54)  XPRIM(VERB, jtdeprecxq,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,55)  XPRIM(VERB, jtdeprecxs,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
#if MEMHISTO
 MN(9,-6)  XPRIM(VERB, jtmemhistoq, 0,             VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,-7)  XPRIM(VERB, jtmemhistos, 0,             VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,-8)  XPRIM(VERB, jtmemhashq,  0,             VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,-9)  XPRIM(VERB, jtmemhashs,  0,             VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
#endif
 MN(9,51)  XPRIM(VERB, jttraceexc,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,56)  XPRIM(VERB, jtcpufeature, jtcpufeature2, VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,57)  XPRIM(VERB, jtaudittdisab, 0,           VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,58)  XPRIM(VERB, jtgemmtune, jtgemmtune2,    VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,59)  XPRIM(VERB, jtemsglevel,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,65)  XPRIM(VERB, jtboxedsparse, 0,           VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,66)  XPRIM(VERB, jtcheckcompfeatures, 0,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,0)  XPRIM(VERB, jtdbc,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,1)  XPRIM(VERB, jtdbstack,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,2)  XPRIM(VERB, jtdbstopq,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,3)  XPRIM(VERB, jtdbstops,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,4)  XPRIM(VERB, jtdbrun,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,5)  XPRIM(VERB, jtdbnext,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,6)  XPRIM(VERB, jtdbret,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,7)  XPRIM(VERB, jtdbjump,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,8)  XPRIM(VERB, jtdbsig12,    jtdbsig12,    VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,9)  XPRIM(VERB, jtdbrr1,      jtdbrr2,      VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,10) XPRIM(VERB, 0,0, VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);  // still in stdlib
 MN(13,11) XPRIM(VERB, jtdberr,      jtdberr2,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,12) XPRIM(VERB, jtdbetx,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,13) XPRIM(VERB, jtdbcall,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,14) XPRIM(VERB, jtdbtrapq,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,15) XPRIM(VERB, jtdbtraps,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,16) XPRIM(VERB, 0,0, VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);  // still in stdlib
 MN(13,17) XPRIM(VERB, jtdbq,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,18) XPRIM(VERB, jtdbstackz,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,19) XPRIM(VERB, jtdbcutback,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,20) XPRIM(VERB, jtdbstepover1,jtdbstepover2,VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,21) XPRIM(VERB, jtdbstepinto1,jtdbstepinto2,VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,22) XPRIM(VERB, jtdbstepout1, jtdbstepout2, VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,23) XPRIM(VERB, jtdbpasss, jtdbpasss, VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,24) XPRIM(VERB, jtdbisolatestk, 0,          VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,5)  XPRIM(VERB, jtcdf,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,7)  XPRIM(VERB, jtdllsymset,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);   
 MN(15,8)  XPRIM(VERB, jtgh15,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,9)  XPRIM(VERB, jtfh15,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,10) XPRIM(VERB, jtcder,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,11) XPRIM(VERB, jtcderx,      0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,12) XPRIM(VERB, jtdllsymhdr,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
#if 0  //
 MN(15,12) XPRIM(VERB, jtsmmblks,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
#endif
 MN(15,13) XPRIM(VERB, jtcallback,   jtcallback2,  VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,14) XPRIM(VERB, jtdllsymdat,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,16) XPRIM(VERB, jtnfes,       0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,17) XPRIM(VERB, jtcallbackx,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,18) XPRIM(VERB, jtmemalign,   jtmemalign,   VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,19) XPRIM(VERB, jtdllvaladdr, 0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);  // address of header
 MN(15,20) XPRIM(VERB, jtcddlopen,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,21) XPRIM(VERB, 0,            jtcddlsym,    VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,22) XPRIM(VERB, jtcddlclose,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,23) XPRIM(VERB, jtcdq,        0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,24) XPRIM(VERB, jtanchor1,    jtanchor2,  VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(16,-7) XPRIM(VERB, jtdisprbdic,jtdisprbdic,   VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(18,0)  XPRIM(VERB, jtlocnc,      0,            VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(18,1)  XPRIM(VERB, jtlocnl1,     jtlocnl2,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(18,55) XPRIM(VERB, jtlocexmark,  jtlocexmark,  VNONAME+VNOSELF,VF2NONE,0,   RMAX,RMAX);
 MN(128,0) XPRIM(VERB, jtqr,         0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,2,   RMAX,RMAX);
 MN(128,1) XPRIM(VERB, jtrinv,       0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,2,   RMAX,RMAX);
 MN(128,3) XPRIM(VERB, jtcrc1,       jtcrc2,       VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(128,4) XPRIM(VERB, jtrngraw,     0,            VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(128,6) XPRIM(VERB, jtshasum1,    jtshasum2,    VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,1,1,RMAX);
 MN(128,7) XPRIM(VERB, 0,            jtaes2,       VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(128,8) XPRIM(VERB, jtqhash12,    jtqhash12,    VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);  
 MN(128,10) XPRIM(VERB, jtludecomp,  jtludecomp,   VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,   RMAX,RMAX);
 MN(128,15) XPRIM(VERB, jtxxhash2,   jtxxhash2,    VNOLOCCHG+VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(18,6)  XPRIM(VERB, jtresetbloom, 0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
#if 0   // no longer supported
MN(18,7)  XPRIM(VERB, jtsetpermanent,    0,       VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
#endif

 MN(0,-1) XPRIM(VERB, jtskipinscript,     0,       VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(5,-1)  XPRIM(VERB, 0,            jtoutstr,     VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(7,-1)  XPRIM(VERB, jtspfree1,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,-1)  XPRIM(VERB, jtleakblockread, 0,         VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,-2)  XPRIM(VERB, jtleakblockreset, 0,        VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,-3)  XPRIM(VERB, jtshowinplacing1, jtshowinplacing2,  VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,-4)  XPRIM(VERB, jttoggledissect12, jttoggledissect12,  VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,-10) XPRIM(VERB, jtadmodeq,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(9,-11) XPRIM(VERB, jtadmodes,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,-1) XPRIM(VERB, 0,            jtfindrange,  VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,-2) XPRIM(VERB, 0,            jtfindrange4, VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,-3) XPRIM(VERB, 0,            jtfindrange2, VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,-4) XPRIM(VERB, jthdrinfo,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,-5) XPRIM(VERB, 0,            jtauditpyx,   VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,-6) XPRIM(VERB, jtstackfault, 0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
#if PYXES
 MN(13,-7) XPRIM(VERB, jtnulljob,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
#endif
 MN(13,-8) XPRIM(VERB, jtcheckfreepool, 0,         VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,-9) XPRIM(VERB, jtsetgetrecurstate, 0,      VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(13,-10) XPRIM(VERB, jtcallJDo,   0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(15,6)  XPRIM(VERB, 0,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);  // slated for removal
 MN(15,-1)  XPRIM(VERB, jtdllsymget,  0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(18,-1) XPRIM(VERB, jtlocmap,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(18,-2) XPRIM(VERB, jtsympool,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(18,-3) XPRIM(VERB, jtlocnlz1,    0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(18,-4) XPRIM(VERB, jtlochdr,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
 MN(18,-5) XPRIM(VERB, jtquerybloom,     0,            VNONAME+VNOSELF,VF2NONE,RMAX,RMAX,RMAX);
//  MN(13,-11) XPRIM(VERB, jttest1,    0,            VNOLOCCHG,VF2NONE,RMAX,RMAX,RMAX);

// TUNE printf("avg # probes=%7.3f\n",(double)totprobes/(double)totslots);
}

// called at initialization after memory reset, to assign cocurrent_z_ and coclass_z_.  The 18!:4 block is at the end of foreignA and is a read-only value
static char __attribute__ ((aligned (8))) ronames[2][16] = {"cocurrent_z_   " , "coclass_z_     "};  // names to be assigned.  aligned because the hash function overfetches.  There is an unused NUL
I jtforeignassigninit(J jt){A nm;L *e;
 DO(2, RZ(nm=nfs((char*)strchr(ronames[i],' ')-ronames[i],(C*)ronames[i],0)); AFLAG(nm)|=AFRO; symbis(nm,(A)&foreignA[(sizeof(foreignA)/sizeof(foreignA[0]))-1],jt->global);
     e=probeisres(nm, *JT(jt,zpath)); e->flag|=LREADONLY;  // the assignment is in z, but we need a valid global table as an arg
   )
 R 1;
}


// m!:n, requiring m & n to be nouns, and always returning AVN (never C)
// All the verbs are prebuilt in foreignA.  Only the second cacheline of each will be used.  The m & n args are in localuse.lu1.foreignmn[] and are not
// saved in fgh.  foreignA is accessed as an open hash with linear probing.  We install the most common foreigns first so they will take the fewest probes.
F2(jtforeign){F12IP;I p,q;A z;
 ARGCHK2(a,w);
 ASSERT(!((AT(a)|AT(w))&VERB),EVDOMAIN)
 p=rei0(a); q=rei0(w);
 if(p!=11){  // normal m!:n
  ASSERT(BETWEENC(p,0,128),EVDOMAIN) ASSERT(BETWEENC(q,-20,111),EVDOMAIN)   // check reasonable inputs
  ASSERT((z=findslot(p,q))!=0,EVDOMAIN)  // look up the (m,n), fail if not found
 }else{
  // 11!:n (wd) has a wide range of options, but they all go through one routine.  We allocate each time
  fdefallo(z);  // allocate the block
  fdeffillall(z,0,CIBEAM,VERB, jtwd,jtvalenceerr, 0,0,0L,VNONAME+VNOSELF, 1L,RMAX,RMAX,fffv->localuse.lu1.foreignmn[0]=p,fffv->localuse.lu1.foreignmn[1]=q);
 }
 RETF(z);  // return the block we found
}

/* SY_64 double trick - null routines here to avoid optimization */
#if SY_64 & SY_WIN32
void double_trick(D a,D b,D c,D d){;}
#endif

#if SY_64 && (SY_LINUX || SY_MAC || SY_FREEBSD || SY_OPENBSD)
void double_trick(D a,D b,D c,D d,D e,D f,D g,D h){;}
#endif

#ifdef C_CD_ARMHF
void double_trick(float f0,float f1,float f2,float f3,float f4,float f5,float f6,float f7,float f8,float f9,float f10,float f11,float f12,float f13,float f14,float f15){;}
#endif
