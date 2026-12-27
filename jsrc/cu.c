/* Copyright (c) 1990-2026, Jsoftware Inc.  All rights reserved.           */
/* Licensed use only. Any other use is in violation of copyright.          */
/*                                                                         */
/* Conjunctions: Under and Each                                            */

#include "j.h"
#include "ve.h"

#ifdef BOXEDSPARSE
extern UC fboxedsparse;
#endif

static A jteverysp(J jt,A w,A fs){A*wv,x,z,*zv;P*wp,*zp;
 ARGCHK1(w);
 AF f1=FAV(fs)->valencefns[0];
 ASSERT((AT(w)&SPARSE+BOX)==SPARSE+BOX,EVNONCE);
 RZ(z=ca(w));
 wp=PAV(w); x=SPA(wp,x); wv=AAV(x);
 zp=PAV(z); x=SPA(zp,x); zv=AAV(x);
 DQ(AN(x), RZ(*zv++=CALL1(f1,C(*wv++),fs)));
 R z;
}

#define EVERYI(exp)  {RZ(x=exp); INCORP(x); RZ(*zv++=x); ASSERT(!ISSPARSE(AT(x)),EVNONCE);}
     /* note: x can be non-noun */

// NOTE: internal calls to every/every2 use a skeletal fs created by the EVERYFS macro.  It fills in only
// AK, valencefns, and flag.  If these routines use other fields, EVERYFS will need to fill them in
DF1(jteveryself){DF12IP;R jtevery(jtfg,w,FAV(self)->fgh[0]);}   // replace u&.> with u and process.  Pass inplaceability through
// u&.>, but w may be a gerund, which makes the result a list of functions masquerading as an array of boxes
A jtevery(J jtfg, A wfg, A fs){A * RESTRICT wv,x,z,* RESTRICT zv;
 IARG1 F12IP;  // we claim to support IRS1 but really there's nothing to do for it since the operation is guaranteed atomic
 I wt=AT(w), wflag=AFLAG(w), wr=AR(w);
 if(unlikely(ISSPARSE(wt)))R everysp(w,fs);
 I natoms=AN(w);
 // Allocate result area
 GATV(z,BOX,natoms,wr,AS(w));
 if(!natoms)R z;  // exit if no result atoms
 AF f1=FAV(fs)->valencefns[0];   // pointer to function to call
 I flags;  // flags are: ACINPLACE=pristine result; JTWILLBEOPENED=nonrecursive result; BOX=input was boxed; ACPERMANENT=input was recursive inplaceable pristine, contents can be inplaced AFPRISTINE=w must be marked non-PRIST
 // If the result will be immediately unboxed, we create a NONrecursive result and we can store virtual blocks in it.  This echoes what result.h does.
 flags=ACINPLACE|((I)jtfg&JTWILLBEOPENED)|(wt&BOX);
 // Get input pointer
 fauxblockINT(virtblockw,0,0); A virtw;  // virtual block of rank 0, 0 atoms
 if(likely((flags&BOX)!=0)){virtw=C(*(wv=AAV(w)));  // if input is boxed, point to first box
  if(ASGNINPLACESGN(SGNIF(jtfg,JTINPLACEWX)&SGNIF(wflag,AFPRISTINEX),w))flags|=ACPERMANENT&-(wflag&RECURSIBLE);  // indicates inplaceability of boxed contents - only if recursive block
 }else{
  // if input is not boxed, use a faux-virtual block to point to the atoms.  Repurpose unneeded wv to hold length
  fauxvirtual(virtw,virtblockw,w,0,ACUC1); AN(virtw)=1; wv=(A*)bpnoun(wt);  // note if w has gerunds, it is always boxed & doesn't go through here
  // If not boxed, can't be pristine
 }
 AFLAGINIT(z,(~flags<<(BOXX-JTWILLBEOPENEDX))&BOX)  // if WILLBEOPENED is NOT set, make the result a recursive box
 zv=AAV(z);
 // Get jt flags to pass to next level -  we always inplace this verb, which will allow us to set pristinity better
 // We must remove raze flags since we are using them here
 jtfg=(J)((I)jt+JTINPLACEW);
 // If the verb returns its input block, we will have to turn off pristinity of the arg.  Replace w by its backing block
 if(wflag&AFVIRTUAL)w=ABACK(w);
 // *** now w has been replaced by its backing block, if it was virtual
 while(1){
  // If the input was pristine inplaceable and not virtual (i. e. originally unboxed), flag the contents as inplaceable UNLESS they are PERMANENT
  // If the input is inplaceable, there is no more use for it after this verb.  If it was pristine, every block in it is DIRECT and was either permanent or inplaceable when it was added; so if it's
  // not PERMANENT it is OK to change the usecount to inplaceable.  We must remove inplaceability on the usecount after execution, in case the input block is recursive and the contents now show a count of 2 (one
  // of which is the tpop).  Then we create a block with usecount 8..2: That's OK, but it must not be fa'd unless it is ra'd first, so that the ra will wipe out the inplaceability; if it is zapped or fa'd without
  // ra (as when FORK frees an unused block), the count must be tested so that it is zapped only if it is 8..1.  We do need to keep the usecount accurate after the return, though.
  // In fact the usecount of a pristine contents may be anything.  Consider ]&.> ]&.> y.  The first execution produces a recursive pristine block containing usecount 2.  The second
  // execution raises the usecount to 3 but the block is still inplaceable and has no other owner except the tstack.
  I wcbefore=AC(virtw); // get (always non-inplaceable) usecount before the call
  if(((AC(virtw)-(flags&ACPERMANENT))&ACINPLACE)<0){  // AC(virtw) always has sign 0, but may be PERMANENT
   ACIPYESLOCAL(virtw);  // make the block inplaceable
   // If we are setting the usecount to inplaceable, that must be a change, because we do that only on contents of boxes.  If the block is inplaceable, the system requires that AM point to a tpop-stack entry
   // that will free the block, and code may simulate a free by clearing that entry.  We can't be sure that the original tpush entry is still valid, but we do know that our w block is recursive and inplaceable, so we can use
   // any pointer to the block - for example *wv - as a zappable location.  If the block weren't recursive this wouldn't work.  See every2 for more
   AZAPLOC(virtw)=wv;  // point to a zappable entry
  }
  if(unlikely((x=CALL1IP(f1,virtw,fs))==0)){ // run the user's verb
   if(likely(flags&BOX))if(likely((I)*wv!=0))ACIPNO(virtw); R0;  // error: restore noninplaceability before we exit
  }
  // If x is DIRECT inplaceable, it must be unique and we can inherit them into a pristine result.  Otherwise clear pristinity
  if(likely((AT(x)&DIRECT)>0)){
   flags&=SGNIFPRISTINABLE(AC(x))|~ACINPLACE;  // sign bit of flags will hold PRISTINE status of result: 1 if all DIRECT and inplaceable or PERMANENT.  NOTE that x may be the initial virtw.
         // If so, we will still let it show PRISTINE in z, because for virtw to be inplace, it must be abandoned or virtual, neither of which can be used again
  }else{
   // not DIRECT.  result must be non-pristine, and we need to turn off pristinity of x since we are going to incorporate it
   flags&=~ACINPLACE;  // result not pristine
   {PRISTCLR(x)}  // x can never be pristine, since is being incorped
  }

  // Now that we have looked at the original usecount of x (in case it is =virtw), remove inplacing from virtw to restore its proper status
  // BUT: virtw may have been zapped & freed: detect that and don't touch virtw then.  We ensure (in FORK) that we leave *wv non0 unless we free the block
  if(likely(flags&BOX))if(likely((I)*wv!=0)){  // virtw was not destroyed
   ACIPNO(virtw);
   // if x=virtw, or the usecount of virtw changed, virtw has escaped and w must be marked as not PRISTINE
   flags|=(((wcbefore!=AC(virtw))|(x==virtw))<<AFPRISTINEX);
  }

  // prepare the result so that it can be incorporated into the overall boxed result
  if(likely(!(flags&JTWILLBEOPENED))) {
   // normal case where we are creating the result box.  Must incorp the result
   if(unlikely(AFLAG(x)&AFANCHORED)){RZ(x=ca(x)) ACINITZAP(x);}  // user shouldn't box a ANCHORED, but if so we clone it
   else{realizeifvirtual(x); razaptstackend(x);}   // Since we are moving the result into a recursive box, we must ra() it.  This plus rifv plus pristine removal=INCORPRA.  We could save some fetches by bundling this code into the DIRECT path
     // razap OK, because if the result is inplaceable it must be newly created or an input from here; in either case the value is not up the tstack
  } else {
   // result will be opened.  It is nonrecursive.  description in result.h.  We don't have to realize or ra.  Since it is about to be opened that doesn't count as aliasing
   if(AFLAG(x)&AFUNINCORPABLE){RZ(x=clonevirtual(x));}
   // since we are adding the block to a NONrecursive boxed result,  we DO NOT have to raise the usecount of the block, but we do have to mark the block
   // non-inplaceable, because the next thing to open it might be each: each will set the inplaceable flag if the parent is abandoned, so as to allow
   // pristinity of lower results; thus we may not relax the rule that all contents must be non-inplaceable
   ACIPNO(x);  // can't ever have inplaceable contents
#if 0  // not clear this is worth doing, and must check for pyxes
   if(ZZFLAGWORD&ZZFLAGCOUNTITEMS){
    // if the result will be razed next, we will count the items and store that in AM.  We will also ensure that the result boxes' contents have the same type
    // and item-shape.  If one does not, we turn off special raze processing.  It is safe to take over the AM field in this case, because we know this is WILLBEOPENED and
    // (1) will never assemble or epilog; (2) will feed directly into a verb that will discard it without doing any usecount modification
#if !ZZSTARTATEND  // going forwards
    A result0=AAV(zz)[0];   // fetch pointer to the first 
#else
    A result0=AAV(zz)[AN(zz)-1];  // fetch pointer to first value stored, which is in the last position
#endif
    I* zs=AS(z); I* ress=AS(result0); I zr=AR(z); I resr=AR(result0); //fetch info
    I diff=TYPESXOR(AT(z),AT(result0))|(MAX(zr,1)^MAX(resr,1)); resr=(zr>resr)?resr:zr;  DO(resr-1, diff|=zs[i+1]^ress[i+1];)  // see if there is a mismatch.  Fixed loop to avoid misprediction
    ZZFLAGWORD^=(diff!=0)<<ZZFLAGCOUNTITEMSX;  // turn off bit if so 
    I nitems=zs[0]; nitems=(zr==0)?1:nitems; AM(zz)+=nitems;  // add new items to count in zz.  zs[0] will never segfault, even if z is empty
   }
   // Note: by checking COUNTITEMS inside WILLBEOPENED we suppress support for COUNTITEMS in \. which sets WILLBEOPENEDNEVER.  It would be safe to
   // count then, because no virtual contents would be allowed.  But we are not sure that the EPILOG is safe, and this path is now off to the side
#endif
  }
#ifndef BOXEDSPARSE
  ASSERT(!ISSPARSE(AT(x)),EVNONCE);
#else
  ASSERT(fboxedsparse||!ISSPARSE(AT(x)),EVNONCE);
#endif
  // Store result & advance to next cell
  *zv++=x;
  if(unlikely(!--natoms))break;  // break to avoid fetching over the end of the input
  if(flags&BOX){virtw=C(*++wv);}else AK(virtw)+=(I)wv;  // advance to next input cell - either by fetching the next box or advancing the virtual pointer to the next atom
 }

 if(unlikely(flags&AFLAG(w)&AFPRISTINE))AFLAGCLRPRIST(w);  // if contents of w escaped, mark w no longer pristine
 // indicate pristinity of result
 AFLAGORLOCAL(z,SHMSK(flags,ACINPLACEX-AFPRISTINEX,AFPRISTINE))   // could synthesize rather than loading from z
 R z;
}

// u&.> called from user level
// obsolete DF2(jtevery2self){DF12IP;
// obsolete  ARGCHK2(a,w);
// obsolete  I ar=AR(a); I wr=AR(w);
// obsolete  I cf=ar; cf=ar<wr?cf:wr;
// obsolete  R jtevery2(jtfg,a,w,FAV(self)->fgh[0]);  // replace u&.> with u and process
// obsolete } 
DF2(jtevery2self){DF12IP; ARGCHK2(a,w); R jtevery2(jtfg,a,w,FAV(self)->fgh[0]);}  // replace u&.> with u and process
// u&.>, but w may be a gerund, which makes the result a list of functions masquerading as an array of boxes
// This routine is called internally from many places without agreement checks
// We could use a flag in jt to indicate agreement already checked
 // This is called with skeletal fs sometimes.  This routine refers to valencefns[1] and flag, and passes fs into execution
A jtevery2(J jtfg, A a, A w, A fs){F12IP;A*av,*wv,x,z,*zv;
 ARGCHK2(a,w);
 AF f2=FAV(fs)->valencefns[1];
 // Get the number of atoms, and the number of times to repeat the short side.
 // The repetition is the count of the surplus frame.
 I rpti;  // number of times short frame must be repeated
 I natoms;  // total # cells
 I flags;  // 20=w is boxed 40=a is boxed 1=w is repeated 2=a is repeated
 // other flags are: ACINPLACE=pristine result; JTWILLBEOPENED=nonrecursive result; BOX=w input was boxed; BOX<<1=a was boxed;
 //            ACPERMANENT>>1=w input was inplaceable pristine, contents can be inplaced; ACPERMANENT=same for a
 //            AFPRISTINE=a contents of w has escaped; w must be marked non-PRISTINE  AFPRISTINE<<1=same for a
 {
  I ar=AR(a); I wr=AR(w);
  I cf=ar; A la=w; cf=ar<wr?cf:wr; la=ar<wr?la:a; I lr=ar+wr-cf;  // #common frame, Ablock with long shape, long rank.
  PROD(rpti,lr-cf,AS(la)+cf);   // */ excess rank, = # repeats needed of shorter
  natoms=MAX(AN(a),AN(w)); natoms=rpti==0?rpti:natoms;  // number of atoms.  Beware of empty arg with surplus frame containing 0; if an arg is empty, so is the result
  flags=(C)(REPSGN(1-rpti)&(SGNTO0(ar-wr)+1));  // if rpti<2, no repeat; otherwise repeat short frame 1 if ar>wr 2 if wr>ar
  // Verify agreement
  ASSERTAGREE(AS(a),AS(w),cf);  // frames must agree
  // Allocate result
  GATV(z,BOX,natoms,lr,AS(la)); if(unlikely(!natoms))RETF(z) zv=AAVn(lr,z);  // make sure we don't fetch outside empty arg
 }
 // If the result will be immediately unboxed, we create a NONrecursive result and we can store virtual blocks in it.  This echoes what result.h does.
 flags|=ACINPLACE|((I)jtfg&JTWILLBEOPENED)|(AT(w)&BOX)|((AT(a)&BOX)<<1);
 AFLAGINIT(z,(~flags<<(BOXX-JTWILLBEOPENEDX))&BOX)  // if WILLBEOPENED is NOT set, make the result a recursive box
 // Get input pointer
 fauxblockINT(virtblockw,0,0); A virtw;  // virtual block of rank 0, 0 atoms
 if(likely((flags&BOX)!=0)){
  virtw=C(*(wv=AAV(w)));  // if input is boxed, point to first box
  if(ASGNINPLACESGN(SGNIF((I)jtfg&~flags,JTINPLACEWX)&SGNIF(AFLAG(w),AFPRISTINEX),w))flags|=(ACPERMANENT>>1)&-(AFLAG(w)&RECURSIBLE);  // indicates inplaceability of boxed contents.  Never if arg repeated, only if recursive
 }else{
  // if input is not boxed, use a faux-virtual block to point to the atoms.  Repurpose unneeded wv to hold length
  fauxvirtual(virtw,virtblockw,w,0,ACUC1); AN(virtw)=1; wv=(A*)bpnoun(AT(w));  // note if w has gerunds, it is always boxed & doesn't go through here
  // If not boxed, can't be pristine
 }
 // repeat for a
 fauxblockINT(virtblocka,0,0); A virta;  // virtual block of rank 0, 0 atoms
 if(likely((flags&(BOX<<1))!=0)){
  virta=C(*(av=AAV(a)));
  if(ASGNINPLACESGN(SGNIF((I)jtfg&~flags,JTINPLACEAX)&SGNIF(AFLAG(a),AFPRISTINEX),a))flags|=ACPERMANENT&-(AFLAG(a)&RECURSIBLE);
 }else{
  fauxvirtual(virta,virtblocka,a,0,ACUC1); AN(virta)=1; av=(A*)bpnoun(AT(a));
 }
 // Get jt flags to pass to next level - take them from fs, so that we always inplace this verb, which will allow us to set pristinity better
 // We must remove raze flags since we are using them here
 // If the arguments are the same, we turn off inplacing for the function but not for the argument blocks.  It only matters if a block is returned: then
 // it's OK to treat the return as pristine the arguments are zombie, even if noninplaceable ones
 if(likely(a!=w))jtfg=(J)((I)jt+(JTINPLACEW+JTINPLACEA));
 // If the verb returns its input block, we will have to turn off pristinity of the arg.  Replace w by its backing block
 if(AFLAG(w)&AFVIRTUAL)w=ABACK(w);
 if(AFLAG(a)&AFVIRTUAL)a=ABACK(a);
 // *** now a & w have been replaced by its backing block, if it was virtual

 I rpt=rpti=-rpti;  // repeat counters
 while(1){
  // If the input was pristine inplaceable and not virtual (i. e. originally unboxed), flag the contents as inplaceable UNLESS they are PERMANENT
  // If the input is inplaceable, there is no more use for it after this verb.  If it was pristine, every block in it is DIRECT and was either permanent or inplaceable when it was added; so if it's
  // not PERMANENT it is OK to change the usecount to inplaceable.  We must remove inplaceability on the usecount after execution, in case the input block is recursive and the contents now show a count of 2
  // (the scenario is that a pristine recursive block has a contents that is on the tstack as well, thus with usecount 2, but it's still inplaceable
  // We may thus set the usecount in an arg to 8..2,  That's OK, because it cannot be fa'd unless it is ra'd first, and the ra will wipe out the inplaceability.  We do need to keep the usecount accurate, though.
  // Actually it is possible for the usecount of a pristine contents to be 8..anything.  Consider (]&.>@:hrecur)
  I wcbefore=AC(virtw); // get (always non-inplaceable) usecount before the call
  if(((AC(virtw)-((flags<<1)&ACPERMANENT))&ACINPLACE)<0){  // AC(virtw) always has sign 0
   ACIPYESLOCAL(virtw);  // make the block inplaceable
   // If we are setting the usecount to inplaceable, that must be a change, because we do that only on contents of boxes.  If the block is inplaceable, the system requires that AM point to a tpop-stack entry
   // that will free the block, and code may simulate a free by clearing that entry.  We can't be sure that the original tpush entry is still valid, but we do know that our w block is recursive and inplaceable, so we can use
   // any pointer to the block - for example *wv - as a zappable location
   AZAPLOC(virtw)=wv;  // point to a zappable entry
  }
  I acbefore=AC(virta);if(((AC(virta)-(flags&ACPERMANENT))&ACINPLACE)<0){ACIPYESLOCAL(virta);AZAPLOC(virta)=av;}  // note uses different flag

  if(unlikely((x=CALL2IP(f2,virta,virtw,fs))==0)){ // run the user's verb
   if(likely(flags&BOX))if(likely((I)*wv!=0))ACIPNO(virtw); if(likely(flags&(BOX<<1)))if(likely((I)*av!=0))ACIPNO(virta);  R0;  // error: restore noninplaceability before we exit
  }
  // If x is DIRECT inplaceable, it must be unique and we can inherit them into a pristine result.  Otherwise clear pristinity
  if(likely((AT(x)&DIRECT)>0)){
   flags&=SGNIFPRISTINABLE(AC(x))|~ACINPLACE;  // sign bit of flags will hold PRISTINE status of result: 1 if all DIRECT and inplaceable or PERMANENT.  NOTE that x may be the initial virtw.
         // If so, we will still let it show PRISTINE in z, because for virtw to be inplace, it must be abandoned or virtual, neither of which can be used again
  }else{
   // not DIRECT.  result must be non-pristine, and we need to turn off pristinity of x since we are going to incorporate it
   flags&=~ACINPLACE;  // result not pristine
   {PRISTCLR(x)}  // x can never be pristine, since is being incorped
  }

  // Now that we have looked at the original usecount of x (in case it is =virt[aw]), remove inplacing from virt[aw] to restore its proper status
  // We have to worry that block may have been freed.  That can happen only if it is zapped AND the usecount was 1; we can see if that happened.
  // Whenever w was boxed, wv points to it, possibly as a zaploc; and in FORK we ensure that we don't zap unless the block is freed; so if *wv is not clear the block has nott been freed
  if(likely(flags&BOX))if(likely((I)*wv!=0)){  // virtw was not destroyed
   ACIPNO(virtw);
   // if x=virtw, or the usecount of virtw changed, virtw has escaped and w must be marked as not PRISTINE.
   flags|=(((wcbefore!=AC(virtw))|(x==virtw))<<AFPRISTINEX); // block escaped, arg is no longer pristine
  }
  if(likely(flags&(BOX<<1)))if(likely((I)*av!=0)){ACIPNO(virta); flags|=(((acbefore!=AC(virta))|(x==virta))<<(AFPRISTINEX+1));}
  
  // prepare the result so that it can be incorporated into the overall boxed result
  if(likely(!(flags&JTWILLBEOPENED))) {
   // normal case where we are creating the result box.  Must incorp the result
   if(unlikely(AFLAG(x)&AFANCHORED)){RZ(x=ca(x)) ACINITZAP(x);}  // user shouldn't box a ANCHORED, but if so we clone it
   else{realizeifvirtual(x); razaptstackend(x);}   // Since we are moving the result into a recursive box, we must ra() it.  This plus rifv plus pristine removal=INCORPRA.  We could save some fetches by bundling this code into the DIRECT path
  } else {
   // result will be opened.  It is nonrecursive.  description in result.h.  We don't have to realize or ra, and this will be opened so it doesn't count as aliasing
   if(AFLAG(x)&AFUNINCORPABLE){RZ(x=clonevirtual(x));}
   // since we are adding the block to a NONrecursive boxed result,  we DO NOT have to raise the usecount of the block, but we do have to mark the block
   // non-inplaceable, because the next thing to open it might be each: each will set the inplaceable flag if the parent is abandoned, so as to allow
   // pristinity of lower results; thus we may not relax the rule that all contents must be non-inplaceable
   ACIPNO(x);  // can't ever have inplaceable contents
  }

  ASSERT(!ISSPARSE(AT(x)),EVNONCE);
  // Store result & advance to next cell
  *zv++=x;
  if(!--natoms)break;
  ++rpt; I endrpt=REPSGN(rpt); rpt=rpt==0?rpti:rpt;  // endrpt=0 if end of repeat, otherwise ~0.  Reload rpt at end
  if(!(flags&endrpt&2)){if(flags&(BOX<<1)){virta=C(*++av);}else AK(virta)+=(I)av;}  // advance unrepeated arg
  if(!(flags&endrpt&1)){if(flags&BOX){virtw=C(*++wv);}else AK(virtw)+=(I)wv;}
 }
 // remove pristinity of [aw] if necessary.  If they are virtual they point to their backer, which is already non-pristine, so no harm
 if(unlikely(flags&AFLAG(w)&AFPRISTINE))AFLAGCLRPRIST(w);  // if contents of w escaped, mark w no longer pristine
 if(unlikely((flags>>1)&AFLAG(a)&AFPRISTINE))AFLAGCLRPRIST(a);  // if contents of a escaped, mark a no longer pristine
 // indicate pristinity of result
 // for a repeated argument, we must remove pristinity from the result if we have cause to remove pristinity from the argument, since what
 // was captured externally could have been repeated in both places.  This is not needed if WILLBEOPENED but it doesn't hurt
 I xfernoprist = flags&(flags>>AFPRISTINEX); xfernoprist|=xfernoprist>>1;   // low 2 bits are repeat flags, then combine them
 AFLAGORLOCAL(z,SHMSK(flags,ACINPLACEX-AFPRISTINEX,AFPRISTINE)&~(xfernoprist<<AFPRISTINEX))   // could synthesize rather than loading from z
 RETF(z);
}

// apply f2 on items of a or w against the entirety of the other argument.  Pass on rank of f2 to reduce rank nesting; pass inplaceability through
DF2(jteachl){DF12IP;ARGCHK3(a,w,self); I lcr=AR(a)-((UI)AR(a)>0); I lr=lr(self); lr=lcr<lr?lcr:lr; I rr=rr(self); rr=AR(w)<rr?AR(w):rr; R rank2exip(a,w,self,lr,rr,lcr,AR(w),FAV(self)->valencefns[1]);}
DF2(jteachr){DF12IP;ARGCHK3(a,w,self); I rcr=AR(w)-((UI)AR(w)>0); I rr=rr(self); rr=rcr<rr?rcr:rr; I lr=lr(self); lr=AR(a)<lr?AR(a):lr; R rank2exip(a,w,self,lr,rr,AR(a),rcr,FAV(self)->valencefns[1]);}

// u&.v
// PUSH/POP ZOMB is performed in atop/amp/ampcosc
// under is for when we could not precalculate the inverse.  The verb is in localuse
static DF1(jtunder1){DF12IP;A fullf; RZ(fullf=atop(invrecur(fix(FAV(self)->localuse.lu1.wvb,num(FIXASTOPATINV>>FIXAFINTX))),FAV(self)->fgh[2])); R (FAV(fullf)->valencefns[0])(jtfg,w,fullf,fullf);}
static DF2(jtunder2){DF12IP;A fullf; RZ(fullf=atop(invrecur(fix(FAV(self)->localuse.lu1.wvb,num(FIXASTOPATINV>>FIXAFINTX))),FAV(self)->fgh[2])); R (FAV(fullf)->valencefns[1])(jtfg,a,w,fullf);}
// underh has the inverse precalculated, and the inplaceability set from it.  It handles &. and &.: which differ only in rank
DF1(jtunderh1){DF12IP;A hs=FAV(self)->fgh[2]; R (FAV(hs)->valencefns[0])(jtfg,w,hs,hs);}
DF2(jtunderh2){DF12IP;A hs=FAV(self)->fgh[2]; R (FAV(hs)->valencefns[1])(jtfg,a,w,hs);}
// undco is for when we could not precalculate the inverse
static DF1(jtundco1){DF12IP;A fullf; RZ(fullf=atop(inv(FAV(self)->localuse.lu1.wvb),FAV(self)->fgh[2])); R (FAV(fullf)->valencefns[0])(jtfg,w,fullf,fullf);}
static DF2(jtundco2){DF12IP;A fullf; RZ(fullf=atop(inv(FAV(self)->localuse.lu1.wvb),FAV(self)->fgh[2])); R (FAV(fullf)->valencefns[1])(jtfg,a,w,fullf);}

// versions for rank 0 (including each).  Passes inplaceability through
// if there is only one cell, process it through under[h]1, which understands this type; if more, loop through
static DF1(jtunder10){DF12IP;R jtrank1ex0(jtfg,w,self,jtunder1);}  // pass inplaceability through
static DF1(jtunderh10){DF12IP;R jtrank1ex0(jtfg,w,self,jtunderh1);}  // pass inplaceability through
static DF2(jtunder20){DF12IP;R jtrank2ex0(jtfg,a,w,self,jtunder2);}  // pass inplaceability through
static DF2(jtunderh20){DF12IP;R jtrank2ex0(jtfg,a,w,self,jtunderh2);}  // pass inplaceability through

// inverse for m&(];.0) on one axis - structural inverse
static A jtrightcut0inv(J jt, A w, A vz, A uz, I negifipw,A sself){I t;
 I wr=AR(vz);  // rank of w
 ASSERT(wr==AR(uz),EVRANK) ASSERTAGREE(AS(vz),AS(uz),AR(vz)) // shape of uz must match shape of vz, the hole we took from
 A origw=w;  // remember if we copied w
 if(unlikely((t=AT(w))!=AT(uz))){ // bring uz and w to same type
  t=maxtypedne(t,AT(uz)); if(t!=AT(w)){RZ(w=ccvt(t,w,0)) negifipw=-1;}else if(t!=AT(uz))RZ(uz=ccvt(t,uz,0))
 }
 if(negifipw>=0)RZ(w=ca(w)) // if w not inplaceable, copy it
 // get address to copy into.  If w has not changed, we can take the address out of vz - we are updating in place
 // if w has changed, we have to reach into sself to find the starting index, and convert that to an address
 void *wv; I kg=bplg(t);  // target address of the copy, length of an atom
 if(w==origw)wv=voidAV(vz);   // inplace - the address is found from the original virtual block
 else{  // not inplace
  I a0=IAV(FAV(FAV(sself)->fgh[1])->fgh[0])[0],a1=IAV(FAV(FAV(sself)->fgh[1])->fgh[0])[1];  // starting index/length
  I wi=AS(w)[0];  // number of items
  a1=a1>wi?wi:a1;  // replace infinite length by max feasible
  a0+=REPSGN(a0)&(wi-(a1-1)); if(unlikely(a0<0)){ASSERT((a1+=a0)>=0,EVINDEX) a0=0;}  // resolve negative length, clamp begin to 0
  I in; PROD(in,wr-1,&AS(w)[1])   // #atoms in an item of w
  wv=(void*)((I)voidAV(w)+((a0*in)<<kg));  // address of destination
 }
 I na=AN(vz), nb=na<<kg;   // number of atoms and bytes to copy
 if(AFLAG(w)&RECURSIBLE){na<<=PEXT0(t,RATX,1); DO(na, ra(AAV(uz)[i])); DO(na, fa(((A*)wv)[i]);) } // if w is recursive, raise the new blocks then lower the old
 MC(wv,voidAV(uz),nb);  // copy the data into the hole
 R w;   // return the block we copied into
}

// structural under, i. e. u&.v when v is a special noninvertible form that we recognize.  Currently only ,   m&{   m&(];.0) are recognized
static DF1(jtsunder){DF12IP;PROLOG(777);
 I origacw=AC(w);  // preserve original inplaceability of y
 I negifipw=ASGNINPLACENEG(SGNIF(jtfg,JTINPLACEWX),w);   // get inplaceability of y
 A v=FAV(self)->fgh[1]; A vz; RZ(vz=(FAV(v)->valencefns[0])(jt,w,v));  // execute v y, not allowing inplacing since we have to store back
 I negifip;  // inplaceability of final result
 if((negifip=negifipw&SGNIF(AFLAG(vz),AFVIRTUALX))<0){
  // v returned a virtual block (which must be backed by y or its backer), and y was inplaceable: mark the result as virtual inplaceable nonincorpable
  AFLAG(vz)|=AFUNINCORPABLE; ACSETLOCAL(vz,ACINPLACE+ACUC1);
 }
 negifipw=vz!=w?negifipw:0;  // if we pass y into  u, clear flag that allows us to restore usecount of y
 A u=FAV(self)->fgh[0]; I ipok=vz!=w?JTINPLACEW:0;
 A uz; RZ(uz=(FAV(u)->valencefns[0])((J)((I)jt+ipok),vz,u,u)); negifip=uz==vz?negifip:0;     // execute u rv; rv is inplaceable unless it was passthrough
 if(negifip<0){  // u inplaced and didn't change the rank or item count
  // if u returned the block backed by originally-inplaceable y, it must have run inplace, and we can return the original y, restored to inplaceability.  tpop the virtual result of v first
  // NOTE that jtvirtual will not virtual-in-place an UNINCORPABLE block, which vz must be; so we can be sure the shape didn't change
  tpop(_ttop);  // free up whatever we allocated here
  RETF(RETARG(w));
 }else{A z;
  // otherwise return u-result v^:_1 y.  How much we have to do depends on what we use for the inverse
  // do the structural inverse
  if(FAV(self)->localuse.lu1.sundern==0)z=reshape(shape(w),uz);
  else if(FAV(self)->localuse.lu1.sundern==2){
   // m&(];.0) - copy en bloc into original y, inplace if possible.  We know that vz was a virtual into w
   z=jtrightcut0inv(jt,w,vz,uz,negifipw,self);
  }else{
   // m&{.  The inverse is m} which has to get everything set up ab initio for inplacing
   // we want to inplace into y if possible.  To do this, we restore the original usecount of y (provided y was not passed in to u - we know v doesn't change it); but before
   // we do that we have to remove any virtual blocks created here so that they don't raise y
   rifv(uz);  // if uz is a virtual, realize it in case it is backed by y
   RZ(uz=EPILOGNORET(uz));  // free any virtual blocks we created
   if((origacw&negifipw&(AC(w)-2))<0)ACRESET(w,origacw)  // usecount of y has been restored; restore inplaceability.  The use of origacw is subtle.  In a multithreaded system you mustn't reset the usecount lest another thread
      // has raised it.  So, we reset AC to ACINPLACE only in the case where it was originally inplaceable, because then we can be sure the same block is not in use in another thread.
      // Also, if AC(w) is above 1, it has escaped and must no longer be inplaced.  If it isn't above 1, it must be confined to here
   z=jtamendn2(jtfg,uz,w,FAV(v)->fgh[0],ds(CAMEND));   // inv for m&{ is m}&w
  }
  EPILOG(z);
 }
}


// u&.v
F2(jtunder){F12IP;A x,wvb=w;AF f1,f2;B b,b1;C uid;I flag=0,gside=-1;V*u,*v;
 ARGCHK2(a,w);
 A z; fdefallo(z)
 if(AT(w)&BOX){
  // Must be the gerund form.  Extract v and remember which argument it will apply to
  ASSERT((AR(w)^1)+(AN(w)^2)==0,EVDOMAIN);  // must be 2-element list
  ASSERT(((AN(AAV(w)[0])==0)>(AT(AAV(w)[0])&VERB)) | ((AN(AAV(w)[1])==0)>(AT(AAV(w)[1])&VERB)),EVDOMAIN);  // at least one must be empty noun
  gside=((AN(AAV(w)[0])==0)>(AT(AAV(w)[0])&VERB));  // the index to the argument v will act on (0=a, 1=w, or -1 if not gerund).  Can't be a pyx
  RZ(wvb=fx(AAV(w)[gside])); ASSERT(AT(wvb)&VERB,EVDOMAIN)  // turn the gerund into a verb
  RZ(w=take(sc(-(4*gside-2)),box(wvb)))  // box the verb; overtake to add a:, _2 {. if gside is 1, 2 {. if gside is 0
  flag|=VGERR;  // for display, format this as a gerund.  We can set this only if we have verified that all gerunds are verbs or a:
 }
 ASSERTVV(a,wvb); v=FAV(wvb);  // v is V* for w
 f1=0; f2=0; I sundern;   // type of structural under
 // Set flag with NOLOCCHG status of u/v, and inplaceable.  It will stay inplaceable unless we select an uninplaceable processing routine, or we
 // learn that v is uninplaceable.  If v is unknown, keep inplaceable, because we will later evaluate the compound & might be able to inplace then
 flag|=(FAV(a)->flag&v->flag&VNOLOCCHG+VNONAME+VNOSELF);
 // Look for special cases of v.  If v is WILLOPEN, so will the compound be - for all valences
 switch(v->id&gside){  // never special if gerund - this could evaluate to 0 or 1, neither of which is one of these codes
 case COPE:   // u&.>
  fdeffill(z,VF2WILLOPEN1|VF2WILLOPEN2A|VF2WILLOPEN2W,CUNDER,VERB,jteveryself,jtevery2self,a,w,0,flag|VIRS1,0,0,0) R z;   // this is the commonest case.  Return fast, avoiding analysis below
   // We do not expose BOXATOP or ATOPOPEN flags, because we want all u&.> to go through this path & thus we don't want to allow other loops to break in
   // We set VIRS1 just in case a user writes u&.>"n which we can ignore
   // The flags are ignored during u&.>, but they can forward through to affect previous verbs.
 case CFORK: if(((ID(v->fgh[2]))&~1)!=CLEFT)break;  // if ( f g ][), fall through - equivalent to f&g if monad.
 case CAMP: {
   u=FAV(a);  // point to u in u&.v.  v is f1&g1 or (f1 g1 ][)
   if(b1=CSLASH==(uid=u->id)){x=u->fgh[0]; if(AT(x)&VERB){u=FAV(x);uid=u->id;}else uid=0;}   // uid=id of u; b1=u is x/, then uid=id of x      cases: f&.{f1&g1 or (f1 g1 h1)}  b1=0    f/&.{f1&g1 or (f1 g1 h1)}   b1=1
   b=BETWEENC(IDBW(u),CBW0000,CBW1111);   // b if f=m b. or m b./   where m is atomic int 16<=m<32
   C vv=IDD(v->fgh[1]);  // id of g1
   if(vv==CIOTA&&v->fgh[0]==ds(CALP)){   // w is   (  a.&i.  or  (a. i. ][)  )
    f1=b&b1?jtbitwiseinsertchar:f1;    // m b./ &. (  a.&i.  or  (a. i. ][)  )   or  f &. (  a.&i.  or  (a. i. ][)  )
    f2=((uid^CMIN)>>1)+b1?f2:(AF)jtcharfn2; f2=b>b1?(AF)jtbitwisechar:f2;   // {>. or <.} &. {a.&i.  or  (a. i. ][)}   or m b. &. {a.&i.  or  (a. i. ][)}
   }else if(vv==CFROM&&AT(v->fgh[0])&NOUN){sundern=1; goto sunder;  // u&.(m&{)) or u.&.(m { ][), structural under
   }else if(AT(v->fgh[1])&FUNC&&FAV(v->fgh[1])->valencefns[1]==jtrightcut0&&AT(v->fgh[0])&INT&&AR(v->fgh[0])==2&&AS(v->fgh[0])[0]==2&&AS(v->fgh[0])[1]==1&&IAV(v->fgh[0])[1]>0){
       // m&(];.0) where m is integer, shapes 2 1, with length field positive
    sundern=2; goto sunder;
   }

   break;
  }
 case CCOMMA:  // u&., structural under
  sundern=0;  // indic type of under
sunder:  // come here for all structural under
  fdeffillall(z,VF2NONE,CUNDER,VERB,jtsunder,jtvalenceerr,a,w,0,flag,RMAX,RMAX,RMAX,fffv->localuse.lu1.sundern=sundern,) R z;  // process the structural under when the argument arrives
 }
 I flag2=(FAV(wvb)->flag2&(VF2WILLOPEN1|VF2WILLREALIZE1|VF2USESITEMCOUNT1))*((VF2WILLOPEN1+VF2WILLOPEN2A+VF2WILLOPEN2W)>>VF2WILLOPEN1X);   // copy open/realize/retore from monad w to monad/dyads
 I r=mr(wvb);
 // Create the standard g^:_1 @ (f & g) to use if we have no special processing (allows easy reversion)
 // if gerund form, use (f g)"lf mg  for a:`v or (f~ g)~"mg rf for v`a:
 // First, create the part after the inverse
 A h; I rmr=r, rlr, rrr; 
 if(gside<0){h=amp(a,wvb); rlr=rrr=rmr;  // normal case, f&g"mg
 }else{
  f1=jtvalenceerr;  // monad not allowed with gerund v
  if(gside==0){rlr=rmr; rrr=(RANKT)FAV(a)->lrr; h=qq(swap(hook(swap(a),wvb,0)),v2(rlr,rrr));  // (f~ g)~"mw rf
  }else{rlr=FAV(a)->lrr>>RANKTX; rrr=rmr; h=qq(hook(a,wvb,0),v2(rlr,rrr));  // (f g)"lf mg
  }
 }
 ASSERT(h!=0,EVDOMAIN);
 // If we can calculate the inverse now, do it and so indicate
 if(nameless(wvb)){h=atop(inv(wvb),h); ASSERT(h!=0,EVDOMAIN); flag|=VFUNDERHASINV; } // h must be valid for free.  If no names or locchg in w, take the inverse and mark it as done  names not in obverse are ok
 // under12 are inplaceable, and pass inplaceability based on the calculated verb.  underh just passes inplaceability through, so we have to transfer the setting from h here,
 // just in case the calculated verb is not inplaceable
 // The standard verbs start with a rank loop; set the flag indicating that
 if(!f1){f1=r?(flag&VFUNDERHASINV?jtunderh1:jtunder1):(flag&VFUNDERHASINV?jtunderh10:jtunder10); flag2|=VF2RANKATOP1;}  // allow inplace if v is known inplaceable
 if(!f2){f2=rlr+rrr?(flag&VFUNDERHASINV?jtunderh2:jtunder2):(flag&VFUNDERHASINV?jtunderh20:jtunder20); flag2|=VF2RANKATOP2;}  // allow inplace if v is known inplaceable
 fdeffillall(z,flag2,CUNDER,VERB,(AF)(f1),(AF)(f2),a,w,h,(flag),rmr,rlr,rrr,fffv->localuse.lu0.cachedloc=0,FAV(z)->localuse.lu1.wvb=wvb); R z;  // the verb is part of w & protected by it.  We could take it from w but this is easier (questionable decision)
}

F2(jtundco){F12IP;AF f1=0,f2;I gside=-1, flag=0;
 ARGCHK2(a,w);
 A z; fdefallo(z)
 A wvb=w;  // the verb we will take the inverse of
 if(AT(w)&BOX){
  // Must be the gerund form.  Extract v and remember which argument it will apply to
  ASSERT((AR(w)^1)+(AN(w)^2)==0,EVDOMAIN);  // must be 2-element list
  ASSERT((AN(AAV(w)[0])==0) | (AN(AAV(w)[1])==0),EVDOMAIN);  // one must be empty
  gside=AN(AAV(w)[0])==0;  // the index to the argument v will act on (or -1 if not gerund)
  wvb=fx(AAV(w)[gside]);  // turn the gerund into a verb
 }
 ASSERTVV(a,wvb);
 // Set flag with NOLOCCHG status of u/v, and inplaceability of f1/f2
 flag=FAV(a)->flag&FAV(wvb)->flag&VNOLOCCHG+VNONAME+VNOSELF;
 // Create the standard g^:_1 @ (f & g) to use if we have no special processing (not needed if a.&i., but that's rare)
 // if gerund form, use (f g)"lf mg  for a:`v or (f~ g)~"mg rf for v`a:
 // First, create the part after the inverse
 A h;
 if(gside<0){h=ampco(a,wvb); // normal case, f&:g
 }else{
  f1=jtvalenceerr;  // monad not allowed with gerund v
  if(gside==0){h=swap(hook(swap(a),wvb,0));  // (f~ g)~
  }else{h=hook(a,wvb,0);  // (f g)
  }
 }
 ASSERT(h!=0,EVDOMAIN);
 // If we can calculate the inverse now, do it and so indicate
 if(nameless(wvb)){h=atop(inv(wvb),h); ASSERT(h!=0,EVDOMAIN); flag|=VFUNDERHASINV; } // h must be valid for free.  If no names or locchg in w, take the inverse and mark it as done
 // under12 are inplaceable, and pass inplaceability based on the calculated verb.  underh just passes inplaceability through, so we have to transfer the setting from h here,
 // just in case the calculated verb is not inplaceable
 if(!f1)f1=flag&VFUNDERHASINV?jtunderh1:jtundco1; f2=flag&VFUNDERHASINV?jtunderh2:jtundco2; flag |= (FAV(a)->flag&FAV(wvb)->flag&VNOLOCCHG);
 fdeffillall(z,0,CUNDCO,VERB,(AF)(f1),(AF)(f2),a,w,h,flag,RMAX,RMAX,RMAX,fffv->localuse.lu0.cachedloc=0,FAV(z)->localuse.lu1.wvb=wvb); R z;
}
