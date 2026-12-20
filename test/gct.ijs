prolog './gct.ijs'
NB. comparison tolerance ------------------------------------------------

e=: 0, 2 ^ - 42 43  45 46  52 53

f=: 3 : 0
 xx=: y
 yy=: y*1-e
 assert. 1 0 0 1 1 1 1   -: xx =  yy
 assert. 0 1 1 0 0 0 0   -: xx ~: yy
 assert. 0 0 0 0 0 0 0   -: xx <  yy
 assert. 1 0 0 1 1 1 1   -: xx <: yy
 assert. 0 1 1 0 0 0 0   -: xx >  yy
 assert. 1 1 1 1 1 1 1   -: xx >: yy
 assert. 0 1 2 0 0 0 0   -: i.~  yy
 assert. 0 1 2 0 0 0 0   -: yy i. 0+yy
 assert. 6 1 2 6 6 6 6   -: i:~  yy
 assert. 6 1 2 6 6 6 6   -: yy i: 0+yy
 assert. 1 1 1 0 0 0 0   -: ~:   yy
 assert. 0 1 2           -: I.@~: yy
 assert. (3{.yy)         -: ~.   yy
 assert. (1 2{yy)        -: yy -. xx
 assert. (1 2{yy)        -: yy -. 13$xx
 assert. (i < /.i.#e)    -: yy < /.i.#e [ i=: i.~yy
 assert. (i +//.i.#e)    -: yy +//.i.#e [ i=: i.~yy
 assert. (i # /.i.#e)    -: yy # /.i.#e [ i=: i.~yy
 1
)

f"0 ]1
f"0 ]0.001 * 5 10 ?@$ 2e9


'domain error' -: (2 2$3) <.!.0"1 0 etx 'ab'
'domain error' -: (2 2$3) |!.0"1 etx 'ab'
(2 2$3 4 1 1) -: (2 2$3 4) <.!.0"1 0 ] 5 1



epilog''

