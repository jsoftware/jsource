prolog './gj.ijs'
NB. j. ------------------------------------------------------------------

jdot =: 0j1&*

(j. -: jdot) 0.1*_500+?10 20$1000
(j. -: jdot) (?40$100)*^0j1*?40$100

a =: 0.1 * _500 + ?10 20$1000
b =: 0.1 * _500 + ?10 20$1000
(a j. b) -: a+0j1*b
(a j.&(^@j.) b) -: (^0j1*a)+0j1*^0j1*b
(3 j. b ) -: 3+0j1*b
(a j. _4) -: a+0j1*_4

a -: [ &. j. a

'domain error' -: j. etx 'abc'
'domain error' -: j. etx <'abc'
'domain error' -: j. etx u:'abc'
'domain error' -: j. etx <u:'abc'
'domain error' -: j. etx 10&u:'abc'
'domain error' -: j. etx <10&u:'abc'

'domain error' -: 'abc' j. etx 3
'domain error' -: 'abc' j.~etx 3
'domain error' -: 4     j. etx <'abc'
'domain error' -: 4     j.~etx <'abc'
'domain error' -: (u:'abc') j. etx 3
'domain error' -: (u:'abc') j.~etx 3
'domain error' -: 4     j. etx <u:'abc'
'domain error' -: 4     j.~etx <u:'abc'
'domain error' -: (10&u:'abc') j. etx 3
'domain error' -: (10&u:'abc') j.~etx 3
'domain error' -: 4     j. etx <10&u:'abc'
'domain error' -: 4     j.~etx <10&u:'abc'

'length error' -: 3 4   j. etx 5 6 7
'length error' -: 3 4   j.~etx 5 6 7
'length error' -: 3 4   j. etx i.3 4
'length error' -: 3 4   j.~etx i.3 4


NB. complex numbers -----------------------------------------------------

16     =  type 3j4
9j8    -: +/2j3 7j5
2j_3   -: +2j3

_5j_2  -: -/2j3 7j5
_2j_3  -: -2j3

_1j31  -: */2j3 7j5
(*2j3) -: (%|) 2j3
t      -: *t=:0 0j1 _1 0j_1 1

(29j11%74) -: %/2j3 7j5
(2j_3%13)  -: %2j3

NB. -0
a =: 1 % __  NB. -0
__ -: % a
a = 0.
__ __ -: % +. a j. a
_ __ -: % +. 0 j. a
__ _ -: % +. a j. 0
_ _ -: % +. 0 j. 0
1 = # ~. , % +. a j. 3 # a
2 = # ~. , % +. a j. 3 # 0.

f =: (j./"1@:(+"1) -: +&:(j./"1))  NB. test cmplx add.  Last axis must be length 2
f2 =: {{  NB. x iterations, max axis length y
 for. i. x do.
  rs =. 1 >. ? y  NB. max shape
  xs =. (- 0.2 0.5 0.2 _ I. ?0) }. rs [ ys =. (- 0.2 0.5 0.2 _ I. ?0) }. rs
  xd =: (xs,2) ?@$ 0 [ yd =: (ys,2) ?@$ 0
  assert. xd u yd
 end.
1
}}
1000 (f f2) 5 5 5 20
f =: (j./"1@:(-"1) -: -&:(j./"1))  NB. test cmplx asub.  Last axis must be length 2
1000 (f f2) 5 5 5 20

0j0 = 1j0 % _j_

0!:_1 '?'  NB. discard sentences till NB.?
0
13!:5 ] 8
NB.?
NB. Tests for qp

'?' 0!:_1@[^:(-. 'SLEEF' +./@:E. 9!:14'') 1  NB. skip if not SLEEF

NB. tests requiring conforming arguments, qp vs xnum
argrand =: {{  NB. x is max value (extended).  y is (min sizes),(max sizes),:(cumulative freq for probability of each rank)  args are large random integers
xs =. (({: y) I. ?0) {. s [ys =. (({: y) I. ?0) {. s [ s =. (+ ?@(1&>.))/ -~/\ 2 {. y  NB. conforming shapes
sf =. 0 i.&1@:~: {: y
xs =. (sf {. ys) , sf }. xs
dx =. 8 c. qx =. 11 c. xx =. xs ?@$ x [ dy =. 8 c. qy =. 11 c. xy =. ys ?@$ x  NB. exactly representable integers
dx;xx;qx;dy;xy;qy
}}
argnear =: {{  NB. x is max value (extended).  y is (min sizes),(max sizes),:(cumulative freq for probability of each rank)  args are large random in a small range
xs =. (({: y) I. ?0) {. s [ys =. (({: y) I. ?0) {. s [ s =. (+ ?)/ -~/\ 2 {. y  NB. conforming shapes
base =. ?x  NB. random big #
dx =. 8 c. qx =. 11 c. xx =. base + xs ?@$ 10 [ dy =. 8 c. qy =. 11 c. xy =. base + ys ?@$ 10  NB. exactly representable integers
dx;xx;qx;dy;xy;qy
}}

f =: {{
'dx xx qx dy xy qy' =. y
NB. The tests
assert. qx -:!.0 xx
assert. xy -:!.0 qy
assert. (>:qy) -:!.0 >: xy
assert. (<:qy) -:!.0 <: xy
assert. (|qy) -:!.0 | xy
assert. (^.qy) -: ^.xy
assert. (+/"1 qy) -: +/"1 xy 
assert. (+/"2 qy) -: +/"2 xy 
assert. (+/"3 qy) -: +/"3 xy 
NB. assert. (0&<: *. qx&>:) qy - qx * (<.!.0 qy%qx)
NB. assert. (0&<: *. qx&>:) qy -~ qx * (>.!.0 qy%qx)
assert. ((0&<: *. qx&>:) qy - qx * (<.!.0 qy%qx)) +. ((0&<: *. qx&>:) qy -~ qx * (>.!.0 qy%qx))
assert. (+:qy) -:!.0 +: xy
assert. (-:qy) -:!.0 -: xy
assert. 2 > | (*:%:qy) - xy
assert. (>:qy) -:!.0 >: xy
assert. (<:qy) -:!.0 <: xy
assert. (%:qy) -: %:xy
assert. (qx + qy) -:!.0 xx+xy
assert. (qx - qy) -:!.0 xx-xy
assert. (qx * qy) -: xx*xy
assert. (qx % qy) -: xx%xy
assert. (qx + qy) -:!.0 xx+xy
assert. (dx = dy) -: qx = qy
assert. (dx ~: dy) -: qx ~: qy
assert. (dx < dy) -: qx < qy
assert. (dx <: dy) -: qx <: qy
assert. (dx > dy) -: qx > qy
assert. (dx >: dy) -: qx >: qy
assert. (qx =!.0 qy) -: xx = xy
assert. (qx ~:!.0 qy) -: xx ~: xy
assert. (qx <!.0 qy) -: xx < xy
assert. (qx <:!.0 qy) -: xx <: xy
assert. (qx >!.0 qy) -: xx > xy
assert. (qx >:!.0 qy) -: xx >: xy
assert. (qx >. qy) -:!.0 xx >. xy
assert. (qx <. qy) -:!.0 xx <. xy
assert. (qx | qy) -:!.0 qx |&(8&c.) qy
1
}}
fsmall =: {{
'dx xx qx dy xy qy' =. y
NB. The tests
assert. (*:qy) -:!.0 *: xy
assert. (qx >:!.0 qy) -: xx >: xy
1
}}
f (2^100x) argrand 10 10 10 10 , 10 10 10 10 ,: 0.05 0.3 0.6 0.9
NB. smoutput (7!:0 , 7!:7) ''
f (2^100x) argnear 0 0 0 0 , 10 10 10 10 ,: 0.05 0.3 0.6 0.9
f (2^55x) argrand 0 0 0 0 , 10 10 10 10 ,: 0.05 0.3 0.6 0.9
f (2^55x) argnear 0 0 0 0 , 10 10 10 10 ,: 0.05 0.3 0.6 0.9
fsmall (2^40x) argrand 0 0 0 0 , 10 10 10 10 ,: 0.05 0.3 0.6 0.9

{{ (-:!.0&(+/))&>/ 4 5 { (2^90x) argrand (0*y) , y ,: 0 }}"0 (100) $ 200

NB. {{ 1e_28 >  |@(-/"1 % >./) (+/@:*"1)&>/"1&((1 4,:2 5)&{) (2^90x) argrand (0*y) , y ,: 0 }}"0 (20) $ 40
techo {{ |@(-/"1 % >./) (+/@:*"1)&>/"1&((1 4,:2 5)&{) (2^90x) argrand (0*y) , y ,: 0 }}"0 (20) $ 40
{{ 1e_24 >  |@(-/"1 % >./) (+/@:*"1)&>/"1&((1 4,:2 5)&{) (2^90x) argrand (0*y) , y ,: 0 }}"0 (20) $ 40

_ = % 11 c. 0
1 = ^&(11&c.) 0
0 = %~ 11 c. 0



NB. non-atomic arithmetic

(%. -: %.&(11&c.)) a =: 2 2 $ 3. 1 1 3
(-/ . * -: -/ . *&(11&c.)) a
(b =:2 2 $ 1 4 4 2) (%. -: %.&(11&c.)) a
b (-/ . * -: -/ . *&(11&c.)) a
b (+/ . * -: +/ . *&(11&c.)) a
(b =:4 2 $ 1 4 4 2 3 8 2 4) (%. -: %.&(11&c.)) a =: 4 2 $ 3. 1 1 3 2 4 7 6

NB. Ranks of atomic dyads
(1 2 3) (*"1 -: ((11 c. [) *"1 ])) i. 4 3
(1 2 3) (*"1 -: ([ *"1 (11 c. ]))) i. 4 3
(1 2 3) (*"1 -: ((11 c. [) *"1 (11 c. ]))) i. 4 3
(i. 4 3) (*"1 -: ((11 c. [) *"1 ])) 1 2 3
(i. 4 3) (*"1 -: ([ *"1 (11 c. ]))) 1 2 3
(i. 4 3) (*"1 -: ((11 c. [) *"1 (11 c. ]))) 1 2 3

'domain error' -: ". etx '? 2^20 +&(11&c.) 0.5'
1: ". etx '? 2^20 +&(11&c.) 0.'  NB. ok if integer

a =: 1. 2 3 +&(11&c.) 1e_17 * _0.5 + 3 ?@$ 0

b =: 1 +&(11&c.) 1e_17 * _0.5 + '' ?@$ 0
1e_27 >!.0 | (1 + b * 2 + b * 3) - 1 2 3 p. b
b =: 1 +&(11&c.) -4.3684341099157587388856542887e_18
1e_27 >!.0 | (1 + b * 2 + b * 3) - 1 2 3 p. b
(1;11) -: (; 3!:0) 1 2 p. 11&c. 0

NB. ordering

a =: , (1e15 + 1 2 3 5 6) +/&(11&c.) /:~ ~.!.0 ] 1e_10 * 10 ?@$ 0
b =: , (1e15 + 1 2 3 5 6) +/&(11&c.) 1e_10 * 10 ?@$ 0
a (I. -: +/@:(<:!.0)"1 0) b
a (I. -: (1: i.~ >!.0)"1 0) b
a (I. -: (1 i.~ >!.0)"1 0) b

a -:!.0 /:~ ({~ ?~@#) a
0 < 2 -~/\ /:~ ({~ ?~@#) a

NB. i.-family

a =: +/ |: ,/ 11 c. ((] ,"0"0 1 *)   (2e15 + 1e9 ?@$~ #)) (2^_53) * _0.5 + 100 100 ?@$ 0  NB. 100 rows, each row close together
b =: ((] ,"0&:(8&c.) -)   ([: 11&c. 8&c.)) a
a -:!.0 +/ |: (11) c. b  NB. verify perfect split
c =: +/ |: ,/ 11 c. ((] ,"0"0 1 *)   ([: - 2e15 + 1e9 ?@$~ #)) (2^_53) * _0.5 + 10 10 ?@$ 0  NB. 100 rows, each row close together  NB. some misses
d =: ((] ,"0 (8) c. -)   ([: 11&c. 8&c.)) c

(i.~ a) -: i.~ {."1 b
(i.!.0~ a) -: i.!.0~ b

p =: ?~ a +&# c  NB. perm of a,c
(b i.&:({."1) p { b,d) -: a i. p { a,c
(b i.!.0 p { b,d) -: a i.!.0 p { a,c

((+//. i.@#) {."1 p { b,d) -: (+//. i.@#) p { a,c
((+/(/.!.0) i.@#) p { b,d) -: (+/(/.!.0) i.@#) p { a,c

p =: ?~ #a
((p{b) i.&:({."1) 100{b) -: (p{a) i. 100 { a
((p{b) i.!.0 (100){b) -: (p{a) i.!.0 (100) { a

1 1 -:  ~: 6 c. 2 3 $ 1 2 3 4 5 6

NB. circle functions
carg =: _2. _1. _0.5 _0.001 0 0.01 0.5 1 2
0&(o. = (o. 11&c.))"0 carg
1&(o. = (o. 11&c.))"0 carg
2&(o. = (o. 11&c.))"0 carg
3&(o. = (o. 11&c.))"0 carg
4&(o. = (o. 11&c.))"0 carg
5&(o. = (o. 11&c.))"0 carg
6&(o. = (o. 11&c.))"0 carg
7&(o. = (o. 11&c.))"0 carg
8&(o. = (o. 11&c.))"0 carg
9&(o. = (o. 11&c.))"0 carg
10&(o. = (o. 11&c.))"0 carg
11&(o. = (o. 11&c.))"0 carg
12&(o. = (o. 11&c.))"0 carg
_1&(o. = (o. 11&c.))"0 carg
_2&(o. = (o. 11&c.))"0 carg
_3&(o. = (o. 11&c.))"0 carg
_4&(o. = (o. 11&c.))"0 carg
_5&(o. =!.1e_11 (o. 11&c.))"0 carg
_6&(o. =!.1e_11 (o. 11&c.))"0 carg
_7&(o. = (o. 11&c.))"0 carg
_8&(o. = (o. 11&c.))"0 carg
_9&(o. = (o. 11&c.))"0 carg
_10&(o. = (o. 11&c.))"0 carg
_11&(o. = (o. 11&c.))"0 carg
_12&(o. = (o. 11&c.))"0 carg

NB. 1e_27 > | (- ^@^.)"0 ] 11 c. 1 + (%~ i:) 100
1e_23 > | (- ^@^.)"0 ] 11 c. 1 + (%~ i:) 100
1e_27 > >./ | (- ^@^.)"0 ] 1 +&(11&c.) 1e_15 * 0.5 + 1000 ?@$ 0
a =: 1 +&(11&c.) 1e_20
1e_25 > (*~ - ^&2) a
1e_25 > ((* *~) - ^&3) a

NB. 1e_25 > >./ | 1 - (1&o. +&:*: 2&o.) +/ 11 c. 1. 1e_15 * _0.5 + 2 100 ?@$ 0.  NB. precision test
1e_22 > >./ | 1 - (1&o. +&:*: 2&o.) +/ 11 c. 1. 1e_15 * _0.5 + 2 100 ?@$ 0.  NB. precision test

'3.141592653589793238462643383279' ([ -: #@[ {. ]) 0j30 ": o. 11 c. 1

'1.000000000000000000000000000000' -: 0j30 ": (*%) 11 c. 665142606648569600281099799288x

'1.00000000000000004' -: ":!.20[1.00000000000000004fq
(,'1') -: ":[1.00000000000000004fq
'_1.00000000000000004' -: ":!.20[_1.00000000000000004fq
(,'_1') -: ":[_1.00000000000000004fq
(,'_4e_17') -: ":!.20[_0.00000000000000004fq
('4e_17') -: ":!.20[0.00000000000000004fq

('12345678901234567890.1') -:  ":!.21[12345678901234567890.1fq
('12345678901234567890.1') -:  ":!.21[12345678901234567890.051fq
('12345678901234567890.1') -:  ":!.21[12345678901234567890.149fq
('9999999999999999999.99') -:  ":!.21[9999999999999999999.99fq
('100000000000000000000') -: ":!.21[99999999999999999999.99fq
('9999999999999999999.9') -:    ":!.21[9999999999999999999.9fq
('99999999999999999999.9') -:    ":!.21[99999999999999999999.9fq

42 -: 64 c. 42fq
42 -: 128 c. 42fq
'domain error' -: 64 c. etx 42.1fq


'0.0e0' -: 0j_1 ": 0fq
'0.00e0' -: 0j_2 ": 0fq
'5.00e_1' -: 0j_2 ": 0.5fq
'_5.00e_1' -: 0j_2 ": _0.5fq


NB. qx =: 11 c. 665142606648569600281099799288x
NB. qy =: 11 c. 665142606648569600281099799280x
NB. t =: 9!:12
NB. 9!:11 ] 30
NB. qy%qx
NB. 9!:11 t

NB. <. >. return integer when possible, float otherwise
3 4 _4 _4 -:  <. 11 c. 3.5 4.0000000000000001 _3.5 _4.0000000000000001
4 -: 3!:0 <. 11 c. 3.5 4.0000000000000001 _3.5 _4.0000000000000001
4 4 _3 _4 -:  >. 11 c. 3.5 4.0000000000000001 _3.5 _4.0000000000000001
4 -: 3!:0 >. 11 c. 3.5 4.0000000000000001 _3.5 _4.0000000000000001
3 4 _4 _4 _ -:  <. 11 c. 3.5 4.0000000000000001 _3.5 _4.0000000000000001 _
8 -: 3!:0 <. 11 c. 3.5 4.0000000000000001 _3.5 _4.0000000000000001 _
4 4 _3 _4 _ -:  >. 11 c. 3.5 4.0000000000000001 _3.5 _4.0000000000000001 _
8 -: 3!:0 >. 11 c. 3.5 4.0000000000000001 _3.5 _4.0000000000000001 _

NB. Test type priority and conversion
NB.  0   1   2   3   4   5   6    7  8  9  A  B  C  D  E   F     // priorities
NB. B01 LIT C2T C4T INT BOX XNUM RAT FL I1 I2 I4 HP SP QP CMPX
tpri =: 4 64 128 8 6 7 11 16   NB. the 3!:0 values in priority order
args =: , tpri c.&.>/ 3 4 5  NB. all the different types
vbs =: =`<`<.`<:`>`>.`>:`+`+.`*`*.`-`%`^`^.`!`(17 b.)`(32 b.)`(34 b.)   NB. o. cannot handle extended with multiple x
f =: {{  NB. adverb.  u is list of dyad gerunds, x and y are values. Verify that the result of verb matches the conversion rules
xx =: x [ yy =: y
mp =: x >.&.(tpri&i.)&(3!:0) y  NB. higher pri
px =. mp c. x [ py =. mp c. y  NB. the expected conversion
for_g. m do.
 gg =: g`:6  NB. Turn gerund into verb
 for_r. ]`(,~)`((?10)&#) do.
  rr =: r`:6
  assert. x gg  ((&(mp&c.)) ([. (-: *. =&(3!:0 * 0~:#)) ].)) y
  assert. x gg  ((&(mp&c.)) ((((([.~)`rr)(`:6))~) (-: *. =&(3!:0 * 0~:#)) (rr@].))) y
  assert. x gg  ((&(mp&c.)) ((([.`rr)(`:6)) (-: *. =&(3!:0 * 0~:#)) (rr@].))) y
  assert. x (gg  ((&(mp&c.)) ([. (-: *. =&(3!:0 * 0~:#)) ].)))&rr y
 end.
end.
1
}}&>
vbs f/~ args   NB. Run most of the dyads on all pairs of types
(<'|') f/~ 3 }. args  NB. | is different since it converts back to INT; we don't use INT
(<'%:') f/~ (<<<12 13 14 15 16 17) { args  NB. int %: int2 fails  


-. (15!:19 -: 15!:19@(11&c.)) 0. + i. 10   NB. new block allocated
(15!:19 -: 15!:19@(11&c.)) 11 c. 0. + i. 10   NB. not allocated allocated
(15!:19 -: 15!:19@(8&c.)) 0. + i. 10  NB. not allocated if already correct type 

'domain error' -: 12 c. etx 1
'domain error' -: 5 c. etx 1
'domain error' -: 17 c. etx 1
'rank error' -: 4 8 c. etx 1
'domain error' -: 4.5 c. etx 1
'rank error' -: (,4) c. etx 1

'limit error' -: 11 c. etx 10x^400x
'limit error' -: 11 c. etx - 10x^400x

NB.? end of skip


0!:_1`1:@.(1 e. 'gcc-4-' E. 9!:14'') '?'   NB. skip if gcc-4

NB. int2 and int4
'fixed-precision overflow' -: 10000 + etx 6 c. 30000
'fixed-precision overflow' -: +~ etx 6 c. 30000
'fixed-precision overflow' -: _10000 - etx 6 c. 30000
'fixed-precision overflow' -: (6 c. _30000) - etx 6 c. 30000
'fixed-precision overflow' -: (6 c. 4) * etx 6 c. 10000
'fixed-precision overflow' -: 4 * etx 6 c. 10000
'fixed-precision overflow' -: | etx 6 c. _32768

'fixed-precision overflow' -: 1e9 + etx 7 c. 2e9
'fixed-precision overflow' -: +~ etx 7 c. 2e9
'fixed-precision overflow' -: _1e9 - etx 7 c. 2e9
'fixed-precision overflow' -: (7 c. _2e9) - etx 7 c. 2e9
'fixed-precision overflow' -: 4 * etx 7 c. 1e9
'fixed-precision overflow' -: (7 c. 4) * etx 7 c. 1e9
'fixed-precision overflow' -: | etx 7 c. _2147483648

100100 = (6 c. 100) + (7 c. 100000)

NB.?  end of skip if gcc-4

{{
xx =: y ?@$ 100
if. (UNAME-:'OpenBSD') *: 'x86_64'-:9!:56'cpu'  do.
assert. ((1&=@:#@[ +. (-: *. -:&(3!:0))&:(+/)) 6&c.) xx
assert. ((1&=@:#@[ +. (-: *. -:&(3!:0))&:(+/)) 7&c.) xx
assert. ((-: *. (1&>:@:# +. 0=(*/@:$))@] +. 6 -: (3!:0)@])&:(+/\) 6&c.) xx
assert. ((-: *. (1&>:@:# +. 0=(*/@:$))@] +. 7 -: (3!:0)@])&:(+/\) 7&c.) xx
assert. ((-: *. (1&>:@:# +. 0=(*/@:$))@] +. 6 -: (3!:0)@])&:(+/\.) 6&c.) xx
assert. ((-: *. (1&>:@:# +. 0=(*/@:$))@] +. 7 -: (3!:0)@])&:(+/\.) 7&c.) xx
end.
1 }} &> (<"0 i. 50) , <"1 (2 5 ?@$ 30)

81 -: 3 ^ 6 c. 4
8 = 3!:0 ] 3 ^ 6 c. 4
8 = 3!:0 ] _3 ^ 6 c. 4
0.0625 = _4 ^ 6 c. _2
81 -: 4 ^~ 6 c. 3
8 = 3!:0 ] 4 ^~ 6 c. 3
8 = 3!:0 ] 4 ^~ 6 c. _3
0.0625 = _2 ^~ 6 c. _4
4 2048 = (10 3 +/ 16 * i: 6) (32 b.)"0 (6) c. 256
1020 _1021 = (10 2 +/ 16 * i: 6) (32 b.)"0 (6) c. _256
0 0 0 0 0 0 0 0 1 2 4 8 16 32 64 128 256 512 1024 2048 4096 8192 16384 _32768 0 0 0 0 0 0 0 0 0 -: (i: 16) (33 b.)"0 (6) c. 256
0 1 3 7 15 31 63 127 255 510 1020 2040 4080 8160 16320 32640 _256 _512 _1024 _2048 _4096 _8192 _16384 _32768 0 0 0 0 0 0 0 0 0 -: (i: 16) (33 b.)"0 (6) c. _256
0 0 0 0 0 0 0 0 1 2 4 8 16 32 64 128 256 512 1024 2048 4096 8192 16384 _32768 0 0 0 0 0 0 0 0 0 -: (i: 16) (34 b.)"0 (6) c. 256
_1 _1 _1 _1 _1 _1 _1 _1 _1 _2 _4 _8 _16 _32 _64 _128 _256 _512 _1024 _2048 _4096 _8192 _16384 _32768 0 0 0 0 0 0 0 0 0 -: (i: 16) (34 b.)"0 (6) c. _256

81 -: 3 ^ 7 c. 4
8 = 3!:0 ] 3 ^ 7 c. 4
8 = 3!:0 ] _3 ^ 7 c. 4
0.0625 = _4 ^ 7 c. _2
81 -: 4 ^~ 7 c. 3
8 = 3!:0 ] 4 ^~ 7 c. 3
8 = 3!:0 ] 4 ^~ 7 c. _3
0.0625 = _2 ^~ 7 c. _4
4 2048 = (10 3 +/ 32 * i: 6) (32 b.)"0 (6) c. 256
1020 _1021 = (10 2 +/ 32 * i: 6) (32 b.)"0 (6) c. _256
0 0 1 2 4 8 16 32 64 128 256 512 1024 2048 4096 8192 16384 32768 65536 131072 262144 524288 1048576 2097152 4194304 8388608 16777216 33554432 67108864 134217728 268435456 536870912 1073741824 _2147483648 0 0 0 -: (i: 18) (33 b.)"0 (7) c. 65536
16383 32767 65535 131070 262140 524280 1048560 2097120 4194240 8388480 16776960 33553920 67107840 134215680 268431360 536862720 1073725440 2147450880 _65536 _131072 _262144 _524288 _1048576 _2097152 _4194304 _8388608 _16777216 _33554432 _67108864 _134217728 _268435456 _536870912 _1073741824 _2147483648 0 0 0 -: (i: 18) (33 b.)"0 (7) c. _65536
0 0 1 2 4 8 16 32 64 128 256 512 1024 2048 4096 8192 16384 32768 65536 131072 262144 524288 1048576 2097152 4194304 8388608 16777216 33554432 67108864 134217728 268435456 536870912 1073741824 _2147483648 0 0 0 -: (i: 18) (34 b.)"0 (7) c. 65536
_1 _1 _1 _2 _4 _8 _16 _32 _64 _128 _256 _512 _1024 _2048 _4096 _8192 _16384 _32768 _65536 _131072 _262144 _524288 _1048576 _2097152 _4194304 _8388608 _16777216 _33554432 _67108864 _134217728 _268435456 _536870912 _1073741824 _2147483648 0 0 0 -: (i: 18) (34 b.)"0 (7) c. _65536

(2;5 3) -: p. 7 c. 30 _16 2 
(2;5 3) -: p. 6 c. 30 _16 2 
_5280 1448 _132 4 -: p. (7 c. 4);(7 c. 10 11 12)
64 = 3!:0 p. (7 c. 4);(7 c. 10 11 12)

2 -: 119 I.~ 6 c. 81 118 153 207

(_2 _71 <.&(6&c.)&,&|:&i. 2 71) -: (_2 _71 <.&,&|:&i. 2 71)  NB. Test op length
(_2 _71 <.&(7&c.)&,&|:&i. 2 71) -: (_2 _71 <.&,&|:&i. 2 71)
(_2 _71 +&(6&c.)&,&|:&i. 2 71) -: (_2 _71 +&,&|:&i. 2 71)
(_2 _71 -&(7&c.)&,&|:&i. 2 71) -: (_2 _71 -&,&|:&i. 2 71)
(_2 _71 (+ -)&(6&c.)&,&|:&i. 2 71) -: (_2 _71 (+ -)&,&|:&i. 2 71)
(_2 _71 (- -)&(7&c.)&,&|:&i. 2 71) -: (_2 _71 (- -)&,&|:&i. 2 71)
(| 6 c. xx) -: | xx =: _500 + 71 ?@$ 1000
(| 7 c. xx) -: | xx =: _500 + 71 ?@$ 1000
+/ :: 1:~ "1 (6) c. 32 32 $ 33 {. 16384  NB. oflo detection at each lane
+/ :: 1:~ "1 (6) c. 7 7 $ 8 {. 16384  NB. oflo detection at each lane
+/ :: 1:~ "1 (7) c. 32 32 $ 33 {. 1073741824  NB. oflo detection at each lane
+/ :: 1:~ "1 (7) c. 7 7 $ 8 {. 1073741824  NB. oflo detection at each lane
-/ :: 1: "2 (6) c. 0 (,:"1) 32 32 $ 33 {. _32768  NB. oflo detection at each lane
-/ :: 1: "2 (6) c. 0 (,:"1) 7 7 $ 7 {. _32768  NB. oflo detection at each lane
-/ :: 1: "2 (7) c. 0 (,:"1) 32 32 $ 33 {. _2147483648  NB. oflo detection at each lane
-/ :: 1: "2 (7) c. 0 (,:"1) 7 7 $ 7 {. _2147483648  NB. oflo detection at each lane
| :: 1: "2 (6) c. 0 (,:"1) 32 32 $ 33 {. _32768  NB. oflo detection at each lane
| :: 1: "2 (6) c. 0 (,:"1) 7 7 $ 7 {. _32768  NB. oflo detection at each lane
| :: 1: "2 (7) c. 0 (,:"1) 32 32 $ 33 {. _2147483648  NB. oflo detection at each lane
| :: 1: "2 (7) c. 0 (,:"1) 7 7 $ 7 {. _2147483648  NB. oflo detection at each lane

epilog''


