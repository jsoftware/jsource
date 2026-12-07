/* Copyright (c) 1990-2026, Jsoftware Inc.  All rights reserved.           */
/* Licensed use only. Any other use is in violation of copyright.          */
/*                                                                         */
/* Words                                                                   */

#define CENDOFDEFN     0  // put into end+1 cw
#define CBBLOCK        1   /* control word types */
#define CTBLOCK        2
#define CDO            3
#define CIF            4
#define CWHILE         5
#define CEND           6
#define CELSE          7
#define CWHILST        8
#define CELSEIF        9
#define CFOR           10  // CFOR through CSELECTN contain the block-types that do not allow entry by GOTO
#define CDOF           11
#define CTRY           12
#define CCATCH         13
#define CCATCHD        14
#define CCATCHT        15
#define CSELECT        16  // paired with CSELECTN
#define CSELECTN       17
#define CCASE          18
#define CFCASE         19
#define CDOSEL         20
#define CBREAKF        21
#define CBREAK         22   // break. with for. as containing for./select. struct
#define CCONT          23   // continue. with for. as containing for./select. struct
#define CRETURN        24
#define CASSERT        25  // testcase depends on this number
#define CENDSEL        26
#define CTHROW         27
#define CLABEL         28
#define CGOTO          29
#define CBREAKS        30   // break. with select. as containing for./select. struct
#define CCONTS         31   // continue. with select. as containing for./select. struct
// following codes cannot be tested by a shift; they alias to lower values on 32-bit machines
#define CBBLOCKEND     (32+CBBLOCK)  // B followed by end. that falls through to NSI without other action