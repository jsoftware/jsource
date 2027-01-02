prolog './gdic.ijs'
NB. addon/dict

load 'dict'

d =: ('hash' ,&< 'valueshape' ; 0) conew 'jdict'
'' put__d i. 1000
techo 'hash ',": 100 (6!:2) 'has__d f."0 k' [ k =: 10 # i. 1000
destroy__d ''

d =: ('tree' ,&< 'valueshape' ; 0) conew 'jdict'
'' put__d i. 1000
techo 'tree ',": 100 (6!:2) 'has__d f."0 k' [ k =: 10 # i. 1000
destroy__d ''

cocurrent 'base'

INDEX_TYPES_CONCURRENT =: 'hash concurrent' ; 'tree concurrent'
INDEX_TYPES =: INDEX_TYPES_CONCURRENT , 'hash' ; 'tree'
KEYHASHES =: 16!:0`'' , 7"1`'' , {{ 16!:0 y }}"1`''
KEYCOMPARES =: 16!:0`'' , -@:(16!:0)`'' , {{ x 16!:0 y }}`''
COMBINATIONS =: INDEX_TYPES ,"1"0 _ KEYHASHES ,."0 _ KEYCOMPARES

NB. INCORRECT KEYS/VALUES.

GetError =: {{)a
u :: (<:@(13!:11)@'' >@{ 9!:8@'')
}}

{{
assert. 'length error' -: 'jdict' conew~ GetError y , < 'keyshape' ; 2 0 2
assert. 'length error' -: 'jdict' conew~ GetError y , < 'keyshape' ; 0
assert. 'length error' -: 'jdict' conew~ GetError y , < 'valueshape' ; 7 0
assert. 'length error' -: 'jdict' conew~ GetError y , < 'valueshape' ; 0 0
assert. 'domain error' -: 'jdict' conew~ GetError y , <_2]\'initcapacity';4;'occupancy';_0.5
coreset ''
jdict =. 'jdict' conew~ 'hash' ,&< 'keyhash' ,&< _1"0`''
'domain error' -: put__jdict GetError~ 7
destroy__jdict ''
params =. y , < 'valueshape' ; 5
jdict =. params conew 'jdict'
assert. 'domain error' -: (i. 5) put__jdict GetError 2.3 3.4
assert. 'domain error' -: (2 5 $ 'abcde') put__jdict GetError 0 1
assert. 'domain error' -: (3 5 $ 3.14) put__jdict GetError 2 3 4
assert. 'rank error' -: _1 get__jdict GetError 100
assert. 'domain error' -: get__jdict GetError 3.14
assert. 'domain error' -: has__jdict GetError 2r3 3r4
assert. 'domain error' -: del__jdict GetError 'abc'
destroy__jdict ''
EMPTY
}}"0 INDEX_TYPES

NB. BASIC.

test_basic1 =: {{
'index_type keyhash keycompare' =. <"0 y
params =. index_type , < ('keyhash' ,&< keyhash) , ('keycompare' ,&< keycompare) , ('initcapacity' ; 4.0) , ('kt' ; 'integer') , ('vs' ; 3) , ('ks' ; 2) ,: ('vt' ; 4)
mydict =. params conew 'jdict'
assert. 0 -: count__mydict ''
1 2 3 put__mydict 2 3
assert. 1 2 3 -: get__mydict 2 3
7 8 9 put__mydict 2 3
assert. 7 8 9 -: get__mydict 2 3
(1 2 3,:4 5 6) put__mydict 2 3,:2 3  NB. Double put existent
assert. 4 5 6 -: get__mydict 2 3
assert. 1 -: count__mydict ''
assert. 1 -: del__mydict 2 3
assert. 0 -: count__mydict ''
assert. 100 100 100 -: 100 100 100 get__mydict 2 3
(5 6 7,:1 2 3) put__mydict 2 3,:2 3  NB. Double put nonexistent
assert. 1 -: count__mydict ''
assert. 1 2 3 -: get__mydict 2 3
4 5 6 put__mydict 1 3
assert. 2 -: count__mydict ''
assert. 4 5 6 -: get__mydict 1 3
2 3 4 put__mydict 4 5
assert. 3 -: count__mydict ''
3 4 5 put__mydict 5 6
assert. 4 -: count__mydict ''
assert. (_3 ]\ 1 2 3  2 3 4  3 4 5) -: get__mydict 2 3 , 4 5 ,: 5 6
assert. 4 5 6 -: get__mydict 1 3
(4 5 6,:5 6 7) put__mydict 6 7,:7 8
assert. 6 -: count__mydict ''
assert. (_3 ]\ 3 4 5  4 5 6  5 6 7) -: get__mydict 5 6 , 6 7 ,: 7 8
assert. 100 -: get__mydict :: (100"_) 7 7
assert. 90 91 92 -: 90 91 92 get__mydict 7 7
50 51 52 put__mydict 7 7  NB. Put to nonexistent
assert. 7 -: count__mydict ''
assert. 50 51 52 -: get__mydict 7 7
60 61 62 put__mydict 7 7  NB. Put to existent
assert. 7 -: count__mydict ''
assert. 60 61 62 -: get__mydict 7 7
(10 11 12,:20 21 22) put__mydict 8 8,:8 8  NB. Double put nonexistent
assert. 8 -: count__mydict ''
assert. 20 21 22 -: get__mydict 8 8
(30 31 32,40 41 42,:50 51 52) put__mydict 9 9,9 9,:9 9  NB. Triple put nonexistent - keeps last
assert. 9 -: count__mydict ''
assert. 50 51 52 -: get__mydict 9 9
(60 61 62,:70 71 72) put__mydict 8 8,:8 8  NB. Double put existent
assert. 9 -: count__mydict ''
assert. 70 71 72 -: get__mydict 8 8
(80 81 82,83 84 85,:90 91 92) put__mydict 9 9,9 9,:9 9  NB. Triple put existent - keeps last
assert. 9 -: count__mydict ''
assert. 90 91 92 -: get__mydict 9 9
assert. 1 1 -: has__mydict 8 8,:9 9
assert. 9 -: count__mydict ''
assert. 1 -: del__mydict 9 9
assert. 1 0 -: has__mydict 8 8,:9 9
assert. 1 -: del__mydict 8 8
assert. 0 -: has__mydict 8 8
assert. 0 0 -: del__mydict 8 8,:9 9
destroy__mydict ''
EMPTY
}}"1

test_basic2 =: {{
'index_type keyhash keycompare' =. <"0 y
params =. index_type , < ('keyhash' ,&< keyhash) , ('keycompare' ,&< keycompare) , ('initcapacity' ; 4x) , ('keytype' ; 'boxed') , ('valueshape' ; 3) , ('keyshape' ; 2) ,: ('valuetype' ; 4)
mydict =. params conew 'jdict'
1 2 3 put__mydict <"(0) 2 3
assert. 1 2 3 -: get__mydict <"(0) 2 3
4 5 6 put__mydict <"(0) 1 3
assert. 4 5 6 -: get__mydict <"(0) 1 3
2 3 4 put__mydict <"(0) 4 5
3 4 5 put__mydict <"(0) 5 6
assert. (_3 ]\ 1 2 3 2 3 4 3 4 5) -: get__mydict <"(0) 2 3 , 4 5 ,: 5 6
assert. 4 5 6 -: get__mydict <"(0) 1 3
(4 5 6,:5 6 7) put__mydict <"(0) 6 7,:7 8
assert. 3 4 5 -: get__mydict <"(0) 5 6
assert. 100 -: get__mydict :: (100"_) <"(0) 7 7
assert. 90 91 92 -: 90 91 92 get__mydict <"(0) 7 7
50 51 52 put__mydict <"(0) 7 7  NB. Put to nonexistent
assert. 50 51 52 -: get__mydict <"(0) 7 7
60 61 62 put__mydict <"(0) 7 7  NB. Put to existent
assert. 60 61 62 -: get__mydict <"(0) 7 7
(10 11 12,:20 21 22) put__mydict <"(0) 8 8,:8 8  NB. Double put nonexistent
assert. 20 21 22 -: get__mydict <"(0) 8 8
(30 31 32,40 41 42,:50 51 52) put__mydict <"(0) 9 9,9 9,:9 9  NB. Triple put nonexistent - keeps last
assert. 50 51 52 -: get__mydict <"(0) 9 9
(60 61 62,:70 71 72) put__mydict <"(0) 8 8,:8 8  NB. Double put existent
assert. 70 71 72 -: get__mydict <"(0) 8 8
(80 81 82,83 84 85,:90 91 92) put__mydict <"(0) 9 9,9 9,:9 9  NB. Triple put existent - keeps last
assert. 90 91 92 -: get__mydict <"(0) 9 9
assert. 1 -: del__mydict <"(0) 8 8
assert. 1 -: del__mydict <"(0) 9 9
destroy__mydict ''
mydict =. 'jdict' conew~ index_type , < 'kt';'literal'
(i.50) put__mydict 50{.a.
50 -: count__mydict ''
destroy__mydict ''
EMPTY
}}"1

test_basic1 COMBINATIONS
test_basic2 COMBINATIONS

NB. INTERNAL RANK.

{{
d =. y conew 'jdict'
7 put__d i. 3
assert. 7 7 7 -: get__d i. 3
destroy__d ''
d =. 'jdict' conew~ y ,&< ('keyshape' ; 2) ,: 'valueshape' ; 3 3
(i. 3 3) put__d i. 3 2
assert. (2 3 3 $ i. 9) -: get__d i. 2 2
destroy__d ''
}}@> INDEX_TYPES

{{
d =. y conew 'jdict'
assert. 'length error' -: (i. 0) put__d GetError 5
assert. 'length error' -: (2 0 $ 0) put__d GetError 5
assert. 'length error' -: (0 3 $ 0) put__d GetError 5 6 7
assert. 'length error' -: 1 2 3 put__d GetError 5
assert. 'length error' -: (2 2 $ 4 5 6 7) put__d GetError 1 2
assert. 0 -: count__d ''
7 put__d 1 2 3
(1 2) put__d 2 2 $ 4 5 6 7
(i. 0) put__d i. 0
(0 3 $ 0) put__d 0 3 $ 0
5 put__d i. 0
assert. 7 -: count__d ''
assert. 7 7 7 1 2 1 2 -: get__d 1 2 3 4 5 6 7
destroy__d ''
d =. 'jdict' conew~ y ,&< 'valueshape' ; 0
(i. 0) put__d 5
'' put__d 6 7
(2 0 $ 0) put__d 8 9
assert. 'length error' -: (0 0 $ 0) put__d GetError 1
assert. 'length error' -: (3 0 $ 0) put__d GetError 1
assert. 1 1 1 1 1 0 -: has__d 5 6 7 8 9 1
assert. 5 -: count__d ''
destroy__d ''
EMPTY
}}@> INDEX_TYPES

NB. DESTROY.

{{
jdict =. y conew 'jdict'
put__jdict~ i. 7
invalidate__jdict ''
assert. 'untimely request' -: get__jdict GetError 0
assert. 'untimely request' -: put__jdict GetError~ i. 10
assert. 'untimely request' -: has__jdict GetError i. 10
assert. 'untimely request' -: del__jdict GetError 0
assert. 'untimely request' -: count__jdict GetError ''
assert. 1 -: destroy__jdict ''
EMPTY
}}@> INDEX_TYPES

NB. CUSTOM KEYHASH & KEYCOMPARE

{{
params =. y , < ('keycompare' ,&< 13!:8@16`'') ,: ('keyhash' ,&< 13!:8@16`'') NB. Return spelling error.
jdict =. params conew 'jdict'
42 put__jdict GetError 7 NB. No comparison for empty tree dictionary.
assert. 'spelling error' -: 43 put__jdict GetError 8
assert. 'spelling error' -: get__jdict GetError 7
assert. 'spelling error' -: has__jdict GetError 7
assert. 'spelling error' -: del__jdict GetError 7
destroy__jdict ''
EMPTY
}}"0 INDEX_TYPES

{{
params =. y , < ('keycompare' ,&< 0:`'') ,: ('keyhash' ,&< 0"0`'')
mydict =. params conew 'jdict'
put__mydict~ i. 5 [ put__mydict~ 2 3 [ put__mydict~ 1
assert. 1 -: count__mydict ''
destroy__mydict ''
EMPTY
}}"0 INDEX_TYPES

{{
d =. 'jdict' conew~ 'tree' ,&< 'keycompare' ,&< {{ x 16!:0 y }}`''
(10 + i. 5) put__d i. 5
assert. (3 4 ; 13 14) -: after__d 2
assert. (3 4 ; 13 14) -: after__d 2.0
assert. 'domain error' -: after__d etx 'q'
destroy__d ''
EMPTY
}} ''

NB. EMPTY.

{{
'index_type keyshape valshape' =. y
params =. index_type ,&< ('keyshape' ; keyshape) ,: ('valueshape' ; valshape)
mydict =. params conew 'jdict'
frames =. 0 0 ; 0 2 ; 2 0 3 4 ; , 0
'keys vals' =. <"1 frames (0 $~ ,)&.>"_ 0 keyshape ; valshape
assert. frames (-: $@:has__mydict)&> keys
if. valshape -: 0 do.
  assert. (4 # ,: 'domain error') -: get__mydict GetError@> keys
else.
  assert. vals (-: get__mydict)&> keys
end.
assert. frames (-: $@:del__mydict)&> keys
destroy__mydict ''
EMPTY
}}"1 INDEX_TYPES ,"1"0 _ (,."0 _ (0)&;) 7 ; 2 3 4 ; i. 0

NB. SPARSE ARRAYS.

{{
'index_type sparsetype' =. y
assert. 'domain error' -: 'jdict' conew~ GetError index_type ,&< 'keytype' ; sparsetype
assert. 'domain error' -: 'jdict' conew~ GetError index_type ,&< 'valuetype' ; sparsetype
EMPTY
}}"1 INDEX_TYPES (, <)"0"_ 0 ] 2 ^ 10 + i. 6

coreset ''

NB. TYPES AND SHAPES.

coclass 'naivedictionary'

create =: {{
keys =: 0 $ a:
vals =: 0 $ a:
}}

destroy =: codestroy

has =: {{ keys e.~ < y }}

put =: {{
del y
keys =: keys , < y
vals =: vals , < x
EMPTY
}}

get =: {{ > vals {~ keys i. < y }}

del =: {{
idx =. keys i. < y
if. idx < # keys do.
  keys =: keys -. < y
  vals =: (idx {. vals) , (>: idx) }. vals
end.
assert. (# keys) -: # vals
EMPTY
}}

count =: {{ # keys }}

cocurrent 'base'

rand_integer =: {{ >: ? <. 3 }}
rand_floating =: {{ 8 c. -: rand_integer '' }}
rand_boolean =: {{ ? 2 }}
rand_byte =: {{ ({~ ?@#) 'abc' }}
rand_complex =: {{ (rand_floating '') j. rand_floating '' }}
rand_extended =: {{ x: rand_integer '' }}
rand_rational =: {{ x: rand_floating '' }}
rand_boxed =: {{ < (2 3 $ rand_complex '') ; 1 2 $ rand_integer '' }}
rand_sparse_floating =: {{ $. 1 2.5 999 (3 ? 14)} 14 $ 0 }}

NB. x is jdict
NB. y is gerund generating atom of keytype  ;
NB.      gerund generating atom of valuetype ;
NB.      shape of key ;
NB.      shape of value ;
NB.      shape of batch ;
NB.      number of iterations
test_type =: {{)d
'genkey genval keyshape valshape batchshape n_iter' =. y
NB. techo 5!:5 < 'y'
naivedict =. '' conew 'naivedictionary'
keyrank =. # keyshape
valrank =. # valshape
for. i. n_iter do.
  assert. (count__x '') -: count__naivedict '' [ 1
  NB. Put.
  keys =. (batchshape , keyshape) genkey"0@$ 0
  vals =. (batchshape , valshape) genval"0@$ 0
  vals put__naivedict"(valrank , keyrank) keys
  assert. EMPTY -: vals put__x keys [ 2
  assert. (count__x '') -: count__naivedict '' [ 3
  NB. Get.
  keys =. (batchshape , keyshape) genkey"0@$ 0
  vals =. (batchshape , valshape) genval"0@$ 0
  naivemask =. has__naivedict"keyrank keys
  jhasans =. has__x keys
  assert. jhasans -: naivemask [ 4
  if. -. valshape -: 0 do.
    fillatom =. {. (3!:0 (genval`:6) 0) c. ''
    jgetans =. (valshape $ fillatom) get__x keys
    jmask =. +./@,"valrank ] fillatom ~: jgetans
    assert. jmask -: naivemask [ 5
    naivegetans =. get__naivedict"keyrank (, naivemask) # (_ , keyshape) ($ ,) keys
    if. 1 -: +./ , naivemask do.
      assert. naivegetans -: (, jmask) # (_ , valshape) ($ ,) jgetans [ 6
    end.
  end.
  NB. Delete.
  batchshapefordel =. <. -: batchshape
  keys =. (batchshapefordel , keyshape) genkey"0@$ 0
  naivemask =. has__naivedict"keyrank keys
  del__naivedict"keyrank keys
  jdelans =. del__x keys
  assert. (count__x '') -: count__naivedict '' [ 7
  assert. jdelans -: naivemask *. batchshapefordel ($ ,) ~:&.|. (_ , keyshape) ($ ,) keys [ 8
end.
if. valshape -: 0 do.
  assert. (> keys__naivedict) (-: +. *.&(0=#))&(/:~) items__x '' [ 9  NB. naive matches dict, or both are empty
else.
  'keys vals' =. items__x ''
  assert. (> keys__naivedict) (-: +. *.&(0=#))&(/:~) keys [ 10  NB. naive matches dict, or both are empty
  assert. (# vals) -: # keys [ 11
end.
destroy__naivedict ''
destroy__x ''
EMPTY
}}

0 1 {{
n_iter =. QKTEST{10 1

keyshape =. 3 2
valueshape =. 0:^:x 5 8
params =. y , < ('kt' ; 'boolean') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_boolean`'' ; rand_integer`'' ; keyshape ; valueshape ; 5 25 ; n_iter

keyshape =. 2 3
valueshape =. 0:^:x 4 5 4
params =. y , < ('vt' ; 'floating') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_integer`'' ; rand_floating`'' ; keyshape ; valueshape ; 100 ; n_iter

keyshape =. 7 1
valueshape =. 0:^:x 1 7
params =. y , < ('kt' ; 'floating') , ('vt' ; 'complex') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_floating`'' ; rand_complex`'' ; keyshape ; valueshape ; 10 10 ; n_iter

keyshape =. 3 3
valueshape =. 0:^:x 2 2 2
params =. y , < ('kt' ; 'complex') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_complex`'' ; rand_integer`'' ; keyshape ; valueshape ; 2 3 4 5 ; n_iter

keyshape =. 9
valueshape =. 0:^:x 10
params =. y , < ('kt' ; 'extended') , ('vt' ; 'rational') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_extended`'' ; rand_rational`'' ; keyshape ; valueshape ; 7 7 ; n_iter

keyshape =. 5
valueshape =. 0:^:x 6
params =. y , < ('kt' ; 'rational') , ('vt' ; 'literal') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_rational`'' ; rand_byte`'' ; keyshape ; valueshape ; 3 2 ; n_iter

keyshape =. 8
valueshape =. 0:^:x 5 5
params =. y , < ('kt' ; 'literal') , ('vt' ; 'extended') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_byte`'' ; rand_extended`'' ; keyshape ; valueshape ; 100 ; n_iter

keyshape =. 2 2
valueshape =. 0:^:x 2 4
params =. y , < ('kt' ; 'boxed') , ('vt' ; 'boxed') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_boxed`'' ; rand_boxed`'' ; keyshape ; valueshape ; 25 2 ; n_iter
}}"0"_ 0 INDEX_TYPES

0 1 {{
n_iter =. QKTEST{300 1

keyshape =. 3 2
valueshape =. 0:^:x 5 8
params =. y , < ('kt' ; 'boolean') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_boolean`'' ; rand_integer`'' ; keyshape ; valueshape ; (i. 0) ; n_iter

keyshape =. 2 3
valueshape =. 0:^:x 4 5 4
params =. y , < ('vt' ; 'floating') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_integer`'' ; rand_floating`'' ; keyshape ; valueshape ; (i. 0) ; n_iter

keyshape =. 7 1
valueshape =. 0:^:x 1 7
params =. y , < ('kt' ; 'floating') , ('vt' ; 'complex') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_floating`'' ; rand_complex`'' ; keyshape ; valueshape ; (i. 0) ; n_iter

keyshape =. 3 3
valueshape =. 0:^:x 2 2 2
params =. y , < ('kt' ; 'complex') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_complex`'' ; rand_integer`'' ; keyshape ; valueshape ; (i. 0) ; n_iter

keyshape =. 9
valueshape =. 0:^:x 10
params =. y , < ('kt' ; 'extended') , ('vt' ; 'rational') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_extended`'' ; rand_rational`'' ; keyshape ; valueshape ; (i. 0) ; n_iter

keyshape =. 5
valueshape =. 0:^:x 6
params =. y , < ('kt' ; 'rational') , ('vt' ; 'literal') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_rational`'' ; rand_byte`'' ; keyshape ; valueshape ; (i. 0) ; n_iter

keyshape =. 8
valueshape =. 0:^:x 5 5
params =. y , < ('kt' ; 'literal') , ('vt' ; 'extended') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_byte`'' ; rand_extended`'' ; keyshape ; valueshape ; (i. 0) ; n_iter

keyshape =. 2 2
valueshape =. 0:^:x 2 4
params =. y , < ('kt' ; 'boxed') , ('vt' ; 'boxed') , ('ks' ; keyshape) ,: ('vs' ; valueshape)
jdict =. params conew 'jdict'
jdict test_type rand_boxed`'' ; rand_boxed`'' ; keyshape ; valueshape ; (i. 0) ; n_iter
}}"0"_ 0 INDEX_TYPES

NB. GET, PUT, DEL, HAS IN BATCHES.
NB. Keys are boxed strings, values are integers.

NB. https://code.jsoftware.com/wiki/Essays/DataStructures
coclass 'refdictionary'
create =: 0:
destroy =: codestroy
okchar =: ~. (,toupper) '0123456789abcdefghijklmnopqrstuz'
ok =: ] [ [: assert [: *./ e.&okchar
intern =: [: ('z' , ok)&.> boxxopen
has =: _1 < nc@intern
set =: {{ empty (intern x) =: y }}
get =: ".@>@intern
del =: erase@intern

cocurrent 'base'

NB. x is boxed name of index type.
NB. y is initial size ; number of batches (iterations) ; size of batch ; max element.
test_batches =: {{)d
'initsz n_iter sz mx' =. y
refdict =. conew 'refdictionary'
params =. x , < ('initcapacity' ; initsz) ,: ('keytype' ; 'boxed')
jdict =. params conew 'jdict'
for. i. n_iter do.
  keys =. <@":"0 vals =. sz ?@$ mx NB. Keys, vals for put.
  keys (>@[ set__refdict ])"0 vals
  assert. EMPTY -: vals put__jdict keys
  keys =. <@":"0 vals =. sz ?@$ mx NB. New keys, vals for queries.
  refmask =. has__refdict@> keys
  jgetans =. _1 get__jdict keys
  jhasans =. has__jdict keys
  jmask =. 0 <: jgetans
  assert. jmask -: jhasans
  assert. jmask -: refmask
  if. 1 -: +./ refmask do. NB. Reference dictionary fails for get__refdict@> 0 $ 0
    assert. (refmask # vals) -: get__refdict@> refmask # keys
  end.
  assert. (jmask # vals) -: jmask # jgetans
  del__refdict keys =. (sz ?@$ 2) # keys NB. Delete some keys.
  del__jdict keys
end.
destroy__refdict ''
destroy__jdict ''
EMPTY
}}"0 _

NB. RUN BATCHES.

9!:39 ] 3 13 NB. It makes refdictionary faster.
INDEX_TYPES test_batches 3 ; (QKTEST{1000 100) ; 10 ; 20
INDEX_TYPES test_batches 142 ; (QKTEST{1000 10) ; 100 ; 200
INDEX_TYPES test_batches 20001 ; (QKTEST{3 1) ; 10000 ; 20000
9!:39 ] 3 2

NB. MULTITHREADING.

NB. Create/remove threads so that there are exactly y worker threads.
NB. y is number of worker threads.
set_threads =: {{)m
{{55 T. 0}}^:] 0 >. y -~ 1 T. ''
{{0 T. 0}}^:] 0 >. y - 1 T. ''
assert. y -: 1 T. ''
EMPTY
}}

NB. BASIC FROM MUTIPLE THREADS.
NB. Each thread creates, uses and destroys its own dictionary.

NB. y is number of threads.
test_basic_multithreading =: {{
set_threads y
> pyxes =. test_basic1 t.''"1 COMBINATIONS
> pyxes =. test_basic2 t.''"1 COMBINATIONS
EMPTY
}}

NB. GET, PUT IN MULTIPLE THREADS.
NB. Keys and values are integers (permutations).

NB. x is boxed name of index type.
NB. y is number of iterations , number of worker threads , number of keys and values.
test_multithreading1 =: {{)d
'n_iter n_threads sz' =. y
jdict =. (x , < '') conew 'jdict'
'keys vals' =. ?~ ,~ sz
NB. smoutput'put init',' ',":{.3 T.''
vals put__jdict keys
NB. x is jdict
NB. y is number of iterations ; keys
prog =: {{)d
  'n_iter keys' =. y
  sz =. # keys
  for_el. i. n_iter do.
    vals =. get__x keys
    vals put__x keys NB. Put exactly the same keys and values.
    keys =. vals
  end.
  }}
NB. Run prog in main thread.
res_mt =. jdict prog n_iter ; keys
NB. Copy input for each thread and run prog in each thread.
set_threads n_threads
res_wts =. jdict prog t.''"1 (n_threads , 2) $ n_iter ; keys
NB. Check if result from each thread is the same as the result from main thread.
mask =. (res_mt -: >)"0 res_wts
erase 'prog'
destroy__jdict ''
assert. mask -: n_threads $ 1
EMPTY
}}"0 _

NB. Given matrix represented by dyadic verb magic which returns value of matrix at index (x, y).
NB. Each thread (task per column) will add values from one column to dictionary which stores sums of rows.
NB. Dictionary stores pairs of atomic values (currect_row_sum and counter_of_additions).
NB. When a row is handled by all threads, the last thread (according to counter for the row) removes it from dictionary and stores value in global array.
NB. x is boxed name of index type.
NB. y is number of rows , number of columns , number of threads
test_multithreading2 =: {{)d
'rows cols n_threads' =. y
params =. x , < ('valueshape' ; 2) ,: 'valuetype' ; 'boxed'
jdict =. params conew 'jdict'
(16&T."0 (rows , 2) $ 0) put__jdict i. rows
row_sums =: rows $ 0
magic =: {{ (2 * x + 3) + 3 * y + 7 }}
NB. x is jdict
NB. y is number of rows , number of columns, index of column
prog =: {{)d
  'rows cols col' =. y
  for_row. i. rows do.
    res =. row magic col
    val =. get__x row
    17 T. ({. val) , < res NB. Update sum of row.
    if. cols -: >: 17 T. ({: val) , < 1 do. NB. Update and check counter - is it the last thread?
      row_sums =: (17 T. ({. val) , < 0) row} row_sums NB. Store sum of row in global array row_sums.
      del__x row
    end.
  end.
  EMPTY
  }}
set_threads n_threads
> pyxes =. jdict prog t.''"1 ] (rows , cols)&,"0 i. cols
correct_row_sums =. +/"1 (i. rows) magic"0/ i. cols
assert. row_sums -: correct_row_sums
erase 'magic'
erase 'prog'
erase 'row_sums'
destroy__jdict ''
EMPTY
}}"0 _

NB. x is boxed name of index type.
NB. y is number of iterations , number of worker threads.
test_multithreading3 =: {{)d
'n_iter n_threads' =. y
jdict =. (x , < '') conew 'jdict'
NB. x is jdict
NB. y is number of iterations
prog =: {{)d
  for_k. i. y do.
    _1 get__x 2 | k
    k put__x 2 | >: k
    has__x 2 | >: k
    del__x 2 | k
  end.
  }}
NB. Run prog in each thread.
set_threads n_threads
> pyxes =. jdict prog t.''"0 n_threads $ n_iter
erase 'prog'
destroy__jdict ''
EMPTY
}}"0 _

NB. RUN MULTITHREADING.
{{
test_basic_multithreading"0 i. 5
INDEX_TYPES_CONCURRENT test_multithreading1 1000 5 200
INDEX_TYPES_CONCURRENT test_multithreading2 1 10000 3
{{ for. i. QKTEST{10 2 do. INDEX_TYPES_CONCURRENT test_multithreading2 50 70 5 end. }} ''
{{ for. i. QKTEST{10 2 do. INDEX_TYPES_CONCURRENT test_multithreading3 1000 3 end. }} ''
set_threads 0
EMPTY
}}^:((2 *@(17 b.) 9!:56'memaudit') < (9!:56'pyxes') *. IF64) ''

NB. TEST APPLICATIONS (SINGLETHREADED).

NB. x is graph, y is source vertex.
NB. Result is array of two boxes:
NB. * array of shortest-path distances from the source to every vertex
NB. * predecessor array for shortest-path tree.
dijkstra =: {{
  q =. conew&'jdict' 'tree' ,&< ('keyshape' ; 2)  ,: 'valueshape' ; 0
  'ds ps' =. ($&_ ; $&_1)@# x  NB. Initialize distances and predecessors.
  '' put__q 0 , y [ ds =. 0 y} ds  NB. Distance to source is 0.
  while. 0 < count__q '' do.
    del__q 'd i' =. min__q ''  NB. Extract vertex with minimum distance.
    if. d > i { ds do. continue. end.  NB. Skip outdated entry.
    'js ws' =. i { x  NB. Adjacent vertices and edge weights.
    NB. Filter out edges that do not improve shortest paths.
    'js ws' =. (#&js (~.@[ ; <.//.) #&ws) (d + ws) < js { ds
    ds =. ds js}~ d + ws  NB. Update distances.
    ps =. i js} ps  NB. Update predecessors.
    '' put__q js ,.~ d + ws  NB. Insert the updated distance–vertex pairs.
  end.
  destroy__q ''
  ds ; ps
}}"2 0

NB. x is density.
NB. y is number of vertices.
NB. Result is table (rank 2) of edges.
randedges =: ] |:@:(?@$~) 2 , *

NB. x is number of vertices.
NB. y is table (rank 2) of weighted edges.
NB. Result is graph: adjacency ,. weights
digraph =: {{
  idxs =. {."1 y
  (idxs ;/@|:/. }."1 y) (~. idxs)} a: $~ x , 2
}}

NB. Convert table of edges to adjacency matrix.
NB. x is number of vertices (vertices are 0, 1, ..., x - 1).
NB. y is table (rank 2). Each row u v w ... represents directed edge u -> v with weight w with optional ignored other attributes.
matrix =: {{
  y =. y (, (,.&0)@:,.~@:i.) x NB. Add edges u -> u with weight 0.
  idxs =. 2&{."1 y NB. Edges u -> v are indices (u, v) to adjacency matrix.
  ws =. , idxs <.//. 2&{"1 y NB. Weights.
  ws (~. idxs)} (2 # x) $ _
}}

NB. https://code.jsoftware.com/wiki/Essays/Floyd
NB. y is adjacency matrix (rank 2).
floyd =: {{
  for_k. i. # y do.
    y =. y <. k ({"1 +/ {) y
  end.
}}

NB. x is density (average number of edges per vertex).
NB. y is number of vertices.
testdijkstra =: {{
  es =. (,. ?@$&1000@#) x randedges y
  g1 =. y digraph es
  g2 =. y matrix es
  r1 =. >@:({."1) g1 dijkstra i. y
  r2 =. floyd g2
  assert. r1 -: r2
  EMPTY
}}"0

3 testdijkstra QKTEST{::10 30 100 300;10 30 60

NB. x is density (average number of edges per vertex).
NB. y is number of vertices.
benchmarkdijkstra =: {{
  es =. (,. ?@$&1000@#) x randedges y
  g =. y digraph es
  6!:2 'g dijkstra 0'
}}"0

techo 'Dijkstra (1e5 vertices, 3e5 edges): ' , (": 3 benchmarkdijkstra (*9!:56'memaudit'){1e5 1e3) , 's'

NB. x is the maximum height for jumping and falling.
NB. y is table (rank 2) where each row represents a platform (y, x_left, x_right)
NB. The result is an array of boxes, where each box contains indices of platforms
NB. such that any platform in the box is reachable from any other.
partition =: {{
  ids =: i. # y
  find =. {{
    js =. ids {~^:a: y
    ids =: ids js}~ {: js
    {: js
  }}"0
  NB. Dictionary s will be used as sweep line.
  NB. Key is x-coord of platform right end (r).
  NB. Value is ((l , h) ; id) where:
  NB. * l is x-coord of platform left end
  NB. * h is y-coord of platform
  NB. * id is unique platform ID.
  s =. 'jdict' conew~ 'tree concurrent' ,&< ('keytype' ; datatype y) , ('valuetype' ; 'boxed') ,: 'valueshape' ; 2
  NB. Is key r in y greater then l from value ((l , h) ; id) in x.
  NB. This tells whether entry represents non-empty platform.
  ok =. (> (0 ; 0)&{::)~
  idxs =. /: y
  for_p. idxs { y do. NB. Process platforms in ascending order of h.
    'h l r' =. p
    NB. Find all entries in s that may be reachable from the platform p.
    'r0 val0' =. 1&since__s r
    r0 =. r0"_^:(r > ])  0&{::^:3`(r"_)@.(0 -: */@$) val0
    'rs vals' =. 0 1 range__s l , r0
    if. 0 < # rs do. NB. If there are entries that may be reachable for the platform.
      'lhs js' =. |: vals NB. lhs is array (ls ,. hs). js is array of IDs.
      NB. Replace all of them by 3 platforms: left, middle (p) and right, so that they do not overlap.
      del__s rs NB. First, remove found entries.
      ({. vals) put__s^:ok l NB. Put left platform if it represents non-empty line segment.
      ((({: ,~ r >. {.)@{: lhs) ; {: js) put__s^:ok {: rs NB. Similarly put right platform.
      js =. find js #~ x >: h - {:"1 lhs NB. Filter out entries that are distant more then by h.
      root =. find p_index
      ids =: root js} ids NB. Mark that those entries are reachable from the platform p.
    end.
    r put__s~ p_index ;~ l , h NB. Always put p as middle platform.
NB. debug only    assert. audittree__s 0
  end.
  destroy__s ''
  NB. Map every index to its group root in ids and compute groups.
  ((find i. # y) {~ /: idxs) </. i. # y
}}"0 2

NB. x is the maximum height for jumping and falling.
NB. y is table (rank 2) where each row represents a platform (y, x_left, x_right)
NB. The result is boolean matrix where 0 means not directly reachable, 1 means reachable.
NB. y-coords are compared and pairs of x_coords.
matrix =: ((>: |@:-"1 0~) {."1) *. ([: (>.&{. < <.&{:)"1"1 2~ }."1)@]

NB. y is boolean square matrix.
NB. Result is transitive closure of y.
transitiveclosure =: {{
  for_k. i. # y do.
    y =. y +. k ({"1 *./ {) y
  end.
}}

NB. x is the maximum height for jumping and falling.
NB. y is table (rank 2) where each row represents a platform (y, x_left, x_right)
testpartition =: {{
  r1 =. x partition y
  r2 =. (transitiveclosure x matrix y) </. (i. # y)
  assert. r1 -: r2
  EMPTY
}}

{{ (>: ? 5) testpartition (?@$~ y) ,. 0 1&+"1 /:"1~ (?@$~ ,&2) y }}"0 >: i. QKTEST{200 100

NB. Context-Tree Weighting method (lossless compression).
NB. https://ieeexplore.ieee.org/document/382012

ktratio =: >:@:+ %~ 1r2 + [ NB. (9).
f =: {.@[ 1r2&*@:+ (* {:)~ NB. (12).

NB. x is D.
NB. y is x(1 - D, T).
enc =: {{
'a b' =. 'jdict' (conew ,&< conew)~ 'hash' ,&< 'keytype' ; 'extended'
'pe pw' =. 'jdict' (conew ,&< conew)~ 'hash' ,&< ('keytype' ; 'extended') ,: 'valuetype' ; 'rational'
B =. 0x
for_bit. x }. y do.
  idxs =. (bit_index ,: x) (1x , 1x&(]F::(+ +:)));.0 y
  as =. 0 get__a idxs
  bs =. 0 get__b idxs
  pes =. 1x get__pe idxs
  NB. Dummy 0-update to find pc.
  pes1 =. pes * as ktratio bs NB. (9).
  pws1 =. 1x get__pw >:`<:@.(2&|) }. idxs
  pc =. ({: pes1) ]F.:f pws1 ,.~ }: pes1 NB. (14), (12).
  B =. B + pc * bit NB. (29).
  NB. Actual update of nodes.
  pes1 =. pes * as ktratio`(ktratio~)@.bit bs NB. (9).
  pes1 put__pe idxs
  idxs put__pw~ ({: pes1) |.@, ({: pes1) ]F::f pws1 ,.~ }: pes1 NB. (12).
  if. bit do. idxs put__b~ >: bs else. idxs put__a~ >: as end.
end.
NB. (36).
L =. >: 2 >.@:^. % get__pw~ 1
destroy__pw '' [ destroy__pe '' [ destroy__b '' [ destroy__a ''
F =. >.&.(*&(2x ^ L)) B
2 ~:/\ 0x , 0x ]F:.(+^:(F&>:@:+)) 1r2 ^ >: i. L
}}"0 1

NB. x is x(1 - D, 0)
NB. y is T ; c
dec =: {{
'T c' =. y
F =. +/@:(* 1r2 ^ #\) c NB. (35).
D =. # x
'a b' =. 'jdict' (conew ,&< conew)~ 'hash' ,&< 'keytype' ; 'extended'
'pe pw' =. 'jdict' (conew ,&< conew)~ 'hash' ,&< ('keytype' ; 'extended') ,: 'valuetype' ; 'rational'
B =. 0x
for. i. T do.
  idxs =. 1x , 1x ]F::(+ +:) (-D) {. x
  as =. 0 get__a idxs
  bs =. 0 get__b idxs
  pes =. 1x get__pe idxs
  NB. Dummy 0-update to find pc.
  pes1 =. pes * as ktratio bs NB. (9).
  pws1 =. 1x get__pw >:`<:@.(2&|) }. idxs
  pc =. ({: pes1) ]F.:f pws1 ,.~ }: pes1 NB. (14), (12).
  x =. x , bit =. F >: B + pc
  B =. B + pc * bit NB. (29).
  NB. Actual update of nodes.
  pes1 =. pes * as ktratio`(ktratio~)@.bit bs NB. (9).
  pes1 put__pe idxs
  idxs put__pw~ ({: pes1) |.@, ({: pes1) ]F::f pws1 ,.~ }: pes1 NB. (12).
  if. bit do. idxs put__b~ >: bs else. idxs put__a~ >: as end.
end.
destroy__pw '' [ destroy__pe '' [ destroy__b '' [ destroy__a ''
x
}}"1

NB. Example from paper.
0 1 1 1 0 0 0 0 0 1 -: 3 enc 0 1 0 0 1 1 0 1 0 0
0 1 0 0 1 1 0 1 0 0 -: 0 1 0 dec 7 ; 0 1 1 1 0 0 0 0 0 1

NB. Binary Bounded Memory Tree Source.
NB. x is Theta ,&< S (reversed suffixes in sorted order).
NB. y is T.
gen =: {{
'Theta S' =. x
D =. >./@:(#@>) S
s =. 0 $ 0
beta =. S&(#@[ {&Theta@:<:@:- (I.~ |.)~)
for. i. y do.
  s =. s , (? 0) < beta < |. (-D) {. s
end.
s
}}

NB. Example.
T =: 500
D =: 100 NB. 2 is sufficient for below tree source, but this is a test of dictionary.
NB. Fig. 1.
X =: (D # 0) , (0.5 0.3 0.1 ,&< 0 0 ; 0 1 ; , 1) gen T
C =: D enc X
Y =: (D # 0) dec T ; C
X -: Y

NB. Named dict

s0 =: 7!:0 ''
1: create_jdict_ 'hash';<_2 ]\ 'name';'_xxx_base_'
put_xxx~ i. 1000
1 3 5 -: get_xxx 1 3 5
1: close_xxx''
s1 =: 7!:0''
1024 > s1-s0

NB. Boxed keys holding empty arrays
a =: (1 1$3x);(i.0 3);(0 2$0);(3 0$0);(,5);2 2$1
d =: 'jdict' conew~ 'tree',&<'kt';'boxed'
(i.6) put__d a
(i.6) -: get__d a
1 1 0 -: has__d (0 3$'');(0 2$0);0 5$0
4 2 1 3 5 0 -: 1 {:: items__d ''
destroy__d ''
d =: 'jdict' conew~ 'hash',&<'kt';'boxed'
(i.6) put__d a
(i.6) -: get__d a
1 1 0 -: has__d (0 3$'');(0 2$0);0 5$0
destroy__d ''

NB. Leak test.
{{
 f =. {{
  d =. 'jdict' conew~ 'tree' ,&< _2]\'kt';'boxed';'vt';'boxed'
  (<@(10&+)@i."0 ] 1 2 3 4 5) put__d <@i."0 ] 1 2 3 4 5
  min__d ''
  max__d ''
  after__d <i.3
  since__d <i.3
  before__d <i.3
  until__d <i.3
  0 1 range__d (<i.2),<i.4
  items__d ''
  destroy__d ''
  EMPTY
 }}
 s0 =. 7!:0 ''
 f"0 i. 200
 100 > (7!:0 '') - s0
}} ''

1: 0!:_1^:(-.IF64) '$'   NB. skip if not 64-bit...
d =: 'jdict' conew~ 'hash' ,&< 'initcapacity' ; 17e6  NB. Test 4-byte hashele to make sure keyhash bits fit
1 put__d i. 100
100 = +/ has__d i. 100
destroy__d''
d =: 'jdict' conew~ 'hash' ,&< 'initcapacity' ; 24e6  NB. Test 4-byte hashele to make sure keyhash bits fit
1 put__d i. 100
100 = +/ has__d i. 100
destroy__d''
d =: 'jdict' conew~ 'hash' ,&< 'initcapacity' ; 30e6  NB. Test 4-byte hashele to make sure keyhash bits fit
1 put__d i. 100
100 = +/ has__d i. 100
destroy__d''
d =: 'jdict' conew~ 'hash' ,&< 'initcapacity' ; 32e6  NB. Test 4-byte hashele to make sure keyhash bits fit
1 put__d i. 100
100 = +/ has__d i. 100
destroy__d''
d =: 'jdict' conew~ 'hash' ,&< 'initcapacity' ; 40e6  NB. Test 4-byte hashele to make sure keyhash bits fit
1 put__d i. 100
100 = +/ has__d i. 100
destroy__d''
NB.$  end of skip
d =: 'jdict' conew~ 'hash' ,&< 'initcapacity' ; 14e6  NB. Test 3-byte hashele to make sure keyhash bits fit
1 put__d i. 100
100 = +/ has__d i. 100
destroy__d''
d =: 'jdict' conew~ 'hash' ,&< 'initcapacity' ; 7e6  NB. Test 3-byte hashele to make sure keyhash bits fit
1 put__d i. 100
100 = +/ has__d i. 100
destroy__d''

NB. Symbols
dict =: ('hash';<_2 ]\ 'keytype';32) conew 'jsymbol'
put__dict <'abc'
put__dict ;: 'def ghi'
0 = get__dict <'abc'
1 = get__dict <'def'
2 = get__dict <'ghi'
_1 = get__dict <'xxx'
(<'ghi') = get__dict 2
'index error' -: get__dict etx 4
destroy__dict''

NB. creation
'domain error' -: 'jsymbol' conew etx~ 'tree';<_2]\'kt';'boxed'
'domain error' -: 'jsymbol' conew etx~ 'hash';<_2]\'kt';'integer'
s =: 'jsymbol' conew~ 'hash';<_2]\'kt';'boxed';'vt';'integer';'vs';2  NB. values are ignored
put__s"0 ;: 'a b'
0 1 -: get__s ;: 'a b'
destroy__s ''

s =: 'jsymbol' conew~ 'hash';<_2]\'kt';'boxed'
put__s"0 ;: 'a b c'
0 1 2 -: get__s ;: 'a b c'
2 -: get__s <,'c'
_1 -: get__s <'zz'
(2 2 $ 0 1 _1 2) -: get__s 2 2 $ ;: 'a b zz c'
_1 -: get__s <<'a'
3 -: count__s ''
put__s ;: 'c a'
0 1 2 -: get__s ;: 'a b c'
3 -: count__s ''
1 0 -: has__s ;: 'a zz'
put__s k =: ;: 'd e f g'
(3 + i. 4) -: get__s k
7 -: count__s ''
put__s ;: 'h h i h'
9 -: count__s ''
7 8 -: get__s ;: 'h i'

NB. reverse lookup
(;: 'a b c') -: get__s 0 1 2
(<,'b') -: get__s 1
(2 2 $ ;: 'a b c a') -: get__s 2 2 $ 0 1 2 0
(;: 'b c') -: get__s 1.0 2
(<,'b') -: get__s 1x
(;: 'a b') -: get__s 0 1
(items__s '') -: get__s i. count__s ''
(items__s '') -: get__s get__s items__s ''

NB. errors
'index error' -: get__s etx 9
'index error' -: get__s etx _1
'domain error' -: get__s etx 1.5
'domain error' -: get__s etx 'a'
'domain error' -: has__s etx 1
'value error' -: del__s etx <'a'
'valence error' -: (<'x') put__s etx <'q'

NB. empty arguments
put__s 0 $ a:
9 -: count__s ''
0 -: # get__s 0 $ a:
0 -: # get__s 0 $ 0
2 0 -: $ get__s 2 0 $ a:
0 3 -: $ get__s i. 0 3
2 0 -: $ has__s 2 0 $ a:
destroy__s ''

NB. resizes
s =: 'jsymbol' conew~ 'hash';<_2]\'kt';'boxed';'initcapacity';5
put__s"0 k =: <"0 'abcdefghijklmnopqrst'
(i. 20) -: get__s k
destroy__s ''
s =: 'jsymbol' conew~ 'hash';<_2]\'kt';'boxed'
(i. 1000) -: {{ get__s y [ put__s y }}"0 k =: <@":"0 i. 1000
(i. 1000) -: get__s k
(k -: get__s i. 1000) *. 1000 -: count__s ''
destroy__s ''

NB. no memory leak
{{
f =. {{
 s =. 'jsymbol' conew~ 'hash';<_2]\'kt';'boxed';'initcapacity';1
 put__s"0 k =. <@":"0 i. 50
 put__s <@":"0 i. 100
 get__s k
 get__s i. 100
 has__s k
 items__s ''
 destroy__s ''
 EMPTY
}}
s0 =. 7!:0 ''
f"0 i. 50
100 > (7!:0 '') - s0
}} ''

s =: 'jsymbol' conew~ 'hash';<_2]\'kt';'boxed';'initcapacity';3
put__s ;: 'a b c d e f'
6 -: count__s ''
destroy__s ''
s =: 'jsymbol' conew~ 'hash';<_2]\'kt';'boxed'
put__s <@":"0 i. 1000
1000 -: count__s ''
0 -: get__s <,'0'
destroy__s ''

s =: 'jsymbol' conew~ 'hash';<_2]\'kt';'boxed';'initcapacity';7
put__s k =: <"0 'abcdef'
6 -: count__s ''
(i. 6) -:&(/:~) get__s k
destroy__s ''

s =: 'jsymbol' conew~ 'hash',&<'kt';'boxed'
put__s"0 ;: 'a b'
_1 -: get__s <'zz'
'valence error' -: _9 get__s etx ;: 'a zz'
4 -: 3!:0 get__s 0 $ a:
destroy__s ''

NB. ======= Caution (road work ahead) =======

0!:_1`1:@.(0) '?'   NB. skip not yet work

s =: 'jsymbol' conew~ 'hash';<_2]\'kt';'literal';'ks';3
put__s"1 ] 4 3 $ 'abcdefghijkl'
'ghi' -: get__s 2
(4 3 $ 'abcdefghijkl') -: get__s i. 4
(2 2 3 $ 'abcdefghijkl') -: get__s i. 2 2
destroy__s ''

NB.?  end of skip not yet work

epilog''

