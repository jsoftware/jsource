prolog './gb.ijs'
NB. n b. ----------------------------------------------------------------

0 0 0 1 -: 0 0 1 1 (1 b.) 0 1 0 1
0 1 1 1 -: 0 0 1 1 (7 b.) 0 1 0 1

0 0 0 1 -: 0 0 1 1 (+&.o.1) b. 0 1 0 1

(|:#:i.16) -: 0 0 1 1 (i.16) b. 0 1 0 1
(|:(4#2)#:_16+i.16) -: 0 0 1 1 (_16+i.16) b. 0 1 0 1

f =: (i.16) b.
(f 0 1) -: 0 f 0 1

f =: (_16+i.16) b.
(f 0 1) -: 0 f 0 1

5 6 3 0 4 -: $ (i.3 0 4) b. 5 6$1
4 3 0 2   -: $ 0 0 1 1 (i.3 0 2) b. 0 1 0 1

'domain error' -: ex '''b'' b.'
'index error'  -: ex '36    b.'
'index error'  -: ex '_17   b.'
'domain error' -: ex '3.4   b.'
'domain error' -: ex '3j4   b.'
'domain error' -: ex '(<1)  b.'

f =: (?16) b.

'domain error' -: 'a' f etx 1 
'domain error' -: 2   f etx 1      
'domain error' -: 3.4 f etx 1        
'domain error' -: 3j4 f etx 1         
'domain error' -: (<1)f etx 1            

'domain error' -: f etx 'a'   
'domain error' -: f etx 2              
'domain error' -: f etx 3.4              
'domain error' -: f etx 3j4             
'domain error' -: f etx <1     


NB. n b. bitwise operations ---------------------------------------------

N=: IF64{32 64
B=:  N $ 2 
f=: B&#:

x=: (_1^?100$2) * ?100$2e9
y=: (_1^?100$2) * ?100$2e9

(x 0"0   &f y) -: f x (16+#.0 0 0 0) b. y
(x *.    &f y) -: f x (16+#.0 0 0 1) b. y
(2 | y) -: 1&(17 b.) y
(2 | y) -: 1&(17 b.)"+ y
(x >     &f y) -: f x (16+#.0 0 1 0) b. y
(x ["0   &f y) -: f x (16+#.0 0 1 1) b. y
(x <     &f y) -: f x (16+#.0 1 0 0) b. y
(x ]"0   &f y) -: f x (16+#.0 1 0 1) b. y
(x ~:    &f y) -: f x (16+#.0 1 1 0) b. y
(x +.    &f y) -: f x (16+#.0 1 1 1) b. y
(x +:    &f y) -: f x (16+#.1 0 0 0) b. y
(x =     &f y) -: f x (16+#.1 0 0 1) b. y
(x -.@]"0&f y) -: f x (16+#.1 0 1 0) b. y
(x >:    &f y) -: f x (16+#.1 0 1 1) b. y
(x -.@["0&f y) -: f x (16+#.1 1 0 0) b. y
(x <:    &f y) -: f x (16+#.1 1 0 1) b. y
(x *:    &f y) -: f x (16+#.1 1 1 0) b. y
(x 1"0   &f y) -: f x (16+#.1 1 1 1) b. y

g0=: 4 : 0
 r=. x
 x=. y
 r1=. 1+r
 assert. (0"0   /"r1&f x) -: f (16+#.0 0 0 0) b./"r x
 assert. (*.    /"r1&f x) -: f (16+#.0 0 0 1) b./"r x
 assert. (>     /"r1&f x) -: f (16+#.0 0 1 0) b./"r x
 assert. (["0   /"r1&f x) -: f (16+#.0 0 1 1) b./"r x
 assert. (<     /"r1&f x) -: f (16+#.0 1 0 0) b./"r x
 assert. (]"0   /"r1&f x) -: f (16+#.0 1 0 1) b./"r x
 assert. (~:    /"r1&f x) -: f (16+#.0 1 1 0) b./"r x
 assert. (+.    /"r1&f x) -: f (16+#.0 1 1 1) b./"r x
 assert. (+:    /"r1&f x) -: f (16+#.1 0 0 0) b./"r x
 assert. (=     /"r1&f x) -: f (16+#.1 0 0 1) b./"r x
 assert. (-.@]"0/"r1&f x) -: f (16+#.1 0 1 0) b./"r x
 assert. (>:    /"r1&f x) -: f (16+#.1 0 1 1) b./"r x
 assert. (-.@["0/"r1&f x) -: f (16+#.1 1 0 0) b./"r x
 assert. (<:    /"r1&f x) -: f (16+#.1 1 0 1) b./"r x
 assert. (*:    /"r1&f x) -: f (16+#.1 1 1 0) b./"r x
 assert. (1"0   /"r1&f x) -: f (16+#.1 1 1 1) b./"r x
 1
)

1 g0 x=: (? * _1: ^ ?@($&2)@$) 7 13 11$2e9
2 g0 x
3 g0 x

g1=: 4 : 0
 r=. x
 x=. y
 r1=. 1+r
 assert. (0"0   /\."r1&f x) -: f (16+#.0 0 0 0) b./\."r x
 assert. (*.    /\."r1&f x) -: f (16+#.0 0 0 1) b./\."r x
 assert. (>     /\."r1&f x) -: f (16+#.0 0 1 0) b./\."r x
 assert. (["0   /\."r1&f x) -: f (16+#.0 0 1 1) b./\."r x
 assert. (<     /\."r1&f x) -: f (16+#.0 1 0 0) b./\."r x
 assert. (]"0   /\."r1&f x) -: f (16+#.0 1 0 1) b./\."r x
 assert. (~:    /\."r1&f x) -: f (16+#.0 1 1 0) b./\."r x
 assert. (+.    /\."r1&f x) -: f (16+#.0 1 1 1) b./\."r x
 assert. (+:    /\."r1&f x) -: f (16+#.1 0 0 0) b./\."r x
 assert. (=     /\."r1&f x) -: f (16+#.1 0 0 1) b./\."r x
 assert. (-.@]"0/\."r1&f x) -: f (16+#.1 0 1 0) b./\."r x
 assert. (>:    /\."r1&f x) -: f (16+#.1 0 1 1) b./\."r x
 assert. (-.@["0/\."r1&f x) -: f (16+#.1 1 0 0) b./\."r x
 assert. (<:    /\."r1&f x) -: f (16+#.1 1 0 1) b./\."r x
 assert. (*:    /\."r1&f x) -: f (16+#.1 1 1 0) b./\."r x
 assert. (1"0   /\."r1&f x) -: f (16+#.1 1 1 1) b./\."r x
 1
)

1 g1 x=: (? * _1: ^ ?@($&2)@$) 7 13 11$2e9
2 g1 x
3 g1 x

g2=: 4 : 0
 r=. x
 x=. y
 r1=. 1+r
 assert. (0"0   /\"r1&f x) -: f (16+#.0 0 0 0) b./\"r x
 assert. (*.    /\"r1&f x) -: f (16+#.0 0 0 1) b./\"r x
 assert. (>     /\"r1&f x) -: f (16+#.0 0 1 0) b./\"r x
 assert. (["0   /\"r1&f x) -: f (16+#.0 0 1 1) b./\"r x
 assert. (<     /\"r1&f x) -: f (16+#.0 1 0 0) b./\"r x
 assert. (]"0   /\"r1&f x) -: f (16+#.0 1 0 1) b./\"r x
 assert. (~:    /\"r1&f x) -: f (16+#.0 1 1 0) b./\"r x
 assert. (+.    /\"r1&f x) -: f (16+#.0 1 1 1) b./\"r x
 assert. (+:    /\"r1&f x) -: f (16+#.1 0 0 0) b./\"r x
 assert. (=     /\"r1&f x) -: f (16+#.1 0 0 1) b./\"r x
 assert. (-.@]"0/\"r1&f x) -: f (16+#.1 0 1 0) b./\"r x
 assert. (>:    /\"r1&f x) -: f (16+#.1 0 1 1) b./\"r x
 assert. (-.@["0/\"r1&f x) -: f (16+#.1 1 0 0) b./\"r x
 assert. (<:    /\"r1&f x) -: f (16+#.1 1 0 1) b./\"r x
 assert. (*:    /\"r1&f x) -: f (16+#.1 1 1 0) b./\"r x
 assert. (1"0   /\"r1&f x) -: f (16+#.1 1 1 1) b./\"r x
 1
)

1 g2 x=: (? * _1: ^ ?@($&2)@$) 7 13 11$2e9
2 g2 x
3 g2 x

x=: (? * _1: ^ ?@($&2)@$) 2 3 5$2e9
y=: (? * _1: ^ ?@($&2)@$) 7 3  $2e9

(x 0"0   "1/&f y) -: f x (16+#.0 0 0 0) b./y
(x *.    "1/&f y) -: f x (16+#.0 0 0 1) b./y
(x >     "1/&f y) -: f x (16+#.0 0 1 0) b./y
(x ["0   "1/&f y) -: f x (16+#.0 0 1 1) b./y
(x <     "1/&f y) -: f x (16+#.0 1 0 0) b./y
(x ]"0   "1/&f y) -: f x (16+#.0 1 0 1) b./y
(x ~:    "1/&f y) -: f x (16+#.0 1 1 0) b./y
(x +.    "1/&f y) -: f x (16+#.0 1 1 1) b./y
(x +:    "1/&f y) -: f x (16+#.1 0 0 0) b./y
(x =     "1/&f y) -: f x (16+#.1 0 0 1) b./y
(x -.@]"0"1/&f y) -: f x (16+#.1 0 1 0) b./y
(x >:    "1/&f y) -: f x (16+#.1 0 1 1) b./y
(x -.@["0"1/&f y) -: f x (16+#.1 1 0 0) b./y
(x <:    "1/&f y) -: f x (16+#.1 1 0 1) b./y
(x *:    "1/&f y) -: f x (16+#.1 1 1 0) b./y
(x 1"0   "1/&f y) -: f x (16+#.1 1 1 1) b./y

((27 b.) 0) -: 0 (27 b.) 0

(15!:19@(17 b.) = 15!:19) >: 6
(15!:19@(2&(17 b.)) = 15!:19) >: 6
(15!:19@(17 b.) = 15!:19) >: 6 7
(15!:19@(2&(17 b.)) = 15!:19) >: 6 7

(15!:19@(1&(17 b.)) ~: 15!:19) >: 6  NB. atom returns from num()
(15!:19@(01&(17 b.)) = 15!:19) >: 6  NB. must be SDT boolean 1
(15!:19@((0+.1)&(17 b.)) = 15!:19) >: 6  NB. must be SDT boolean 1
(15!:19@(1&(17 b.)) = 15!:19) >:,6   NB. anything else goes through atomic & can inplace


NB. 32 33 34 b. ---------------------------------------------------------

test=: 3 : 0
 assert. xx    (f -: g)   yy [ xx=: ?4 5$2e9  [ yy=: ?4 5$2e9
 assert. xx    (f -: g)  -yy
 assert. (-xx) (f -: g)   yy
 assert. (-xx) (f -: g)  -yy
 assert. xx    (f -: g) 0*yy 
 assert. (-xx) (f -: g) 0*yy
 assert. 0     (f -: g)   yy
 assert. 0     (f -: g)  -yy
 assert. xx    (f -: g)   yy [ xx=: imin
 assert. xx    (f -: g)  -yy
 assert. xx    (f -: g)   yy [ xx=: imax
 assert. xx    (f -: g)  -yy
 assert. xx    (f -: g)   yy [ xx=: 4 5 ?@$100  [ yy=: imin
 assert. (-xx) (f -: g)   yy
 assert. xx    (f -: g)   yy [ xx=: 4 5 ?@$2e9  [ yy=: imin
 assert. (-xx) (f -: g)   yy
 assert. xx    (f -: g)   yy [ xx=: 4 5 ?@$100  [ yy=: imax
 assert. (-xx) (f -: g)   yy
 assert. xx    (f -: g)   yy [ xx=: 4 5 ?@$2e9  [ yy=: imax
 assert. (-xx) (f -: g)   yy
 1
)

f=: 4 : 'x|. B#:y' " 0
g=: B&#:@(32 b.)
test ''

f=: 4 : 'x |.!.0 B#: y' " 0
g=: B&#:@(33 b.)
test ''

f=: 4 : '(N {. (N<.|x)$(0>x)*.0>y) +. x |.!.0"0 1 B#: y' " 0
g=: B&#:@(34 b.)
test ''

NB. Use b. to check for conversion to integer
(-: 20 b.) i. 15
(-: 20 b.) 0. + i. 15
'domain error' -: (-: 20 b.) etx 0.5 + i. 15
'domain error' -: (-: 20 b.) etx 1. + imax NB. always overflows to float
(-: 20 b.) _1024. + imax
'domain error' -: (-: 20 b.) etx +/\ 2 ^  (, 0 >. -&40) IF64 { 31 63
'domain error' -: (-: 20 b.) etx 2 # 1. + imax NB. always overflows to float
(-: 20 b.) 2 # _1024. + imax

'valence error' -: (32 b.) etx 5
'valence error' -: (33 b.) etx 5
'valence error' -: (34 b.) etx 5

NB. v b. ----------------------------------------------------------------

0 0 0 -: +  b. 0
2 _ 2 -: %. b. 0

NB. removed for Structural Under ((":/:p),'&({ )') -: p&{ b. _1 [ p=:?~13
('(/:@(',(":p),'&C.)@(i.@#) {  ]) :.(',(":p),'&C.)') -: p&C. b. _1 [ p=:?~13

'^.' -: ^ b. _1

(,';') -: <;.({.8$1) b. _1
(i.3) -: <;.({.8$1)^:_1 <"0 i.3
a -: b&(<;.({.8$1))^:_1 b <;.1 a =: i.3 4 [ b =: 1 0 1 ; 1 0 1 0

'0 $~ }.@$' -: +     b. 1
'0. $~ }.@$' -: *&.^  b. 1
'1 $~ }.@$' -: *     b. 1
'1. $~ }.@$' -: +&.^. b. 1
'domain error' -: $&.r. b. etx 1
'domain error' -: $&.r./ etx i. 0
'domain error' -: 6 8 b. b. etx 1
'domain error' -: 6 8 b./ etx i.0
'domain error' -: (,6) b./ etx i.0
0 -: (,22) b./ i.0

_ _ _ -: asdfnotexist b. 0

'domain error' -: + b. etx 2  
'domain error' -: ^ b. etx _2           
'domain error' -: - b. etx _                
'domain error' -: ^ b. etx 0.5

4!:55 ;:'l u'
4!:55 ;:'l u'
u =: > >: :. l
l =: > >: :. u
'domain error' -: u b. etx _1


NB. n b. inverse --------------------------------------------------------

x -: ]&.(12345&(22 b.)) x=: (] , -) 20 ?@$ 2e9
x -: ]&.(12345&(25 b.)) x
x -: ]&.(12345&(21 b.)) x
x -: ]&.(12345&(26 b.)) x

x -: ]&.(19 b.&12345) x
x -: ]&.(28 b.&12345) x

'domain error' -: ex '21 b.&12345   b. _1'
'domain error' -: ex '26 b.&12345   b. _1'
'domain error' -: ex '12345&(19 b.) b. _1'
'domain error' -: ex '12345&(28 b.) b. _1'
'domain error' -: ex '1&((0$0) b.) b. _1'
'domain error' -: + b. b. etx 1
'domain error' -: ex '1&(+ b.) b. _1'
'valence error' -: + b./\. etx 1 2 3
'valence error' -: 3 + b./\ etx 1 2 3 4 5
'domain error' -: + b.&.(a.&i.) etx 'ab'





epilog''

