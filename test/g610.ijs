prolog './g610.ijs'
NB. ` -------------------------------------------------------------------

do   =: 0!:100
ar   =: 5!:1
test =: 2 : 0
 do 'f9=.',u
 do 'g9=.',v
 =&ar/;:'f9 g9'
)

'+ -'     test '+`- `:6'
'+ - *'   test '+`-`* `:6'
'+ - * %' test '+`-`*`% `:6'

a =: `(<;:'@:"0')
((<,'+') , <;:'@:"0') -: + a
e =: `(<  (<,'3') , <,'0';'+:';'-')
((<,'+') , <  (<,'3') , <,'0';'+:';'-') -: + e

NB. Can't append in place - could be adverbial hook   20000 > 7!:2 '(16000#''a'')`(20#''b'')`(30#''c'')'  NB. append in place

(,. 0 1 0 1) -: $ S:0 'a' ;&.> +`-  NB. failed when AR returned inplaceable with memory corruption
(,. 0 1 0 1) -: $ S:0 'a' ;&.> +`-

epilog''

