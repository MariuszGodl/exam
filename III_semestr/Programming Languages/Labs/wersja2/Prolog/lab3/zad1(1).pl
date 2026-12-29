
wiek(adam,21).
wiek(janek,18).
wiek(ania,17).

dorosly(A) :- wiek(A,W), W>=18.
alkohol(A) :- dorosly(A).


zapalona_zarowka(21).
odsloniete_zaluzje(20).

jest_jasno(A,B) :- zapalona_zarowka(A); odsloniete_zaluzje(A), B = TRUE.


add_opr(L,R,P) :- P = L+R.
add_opr(L,R,P) :- P = L-R.
add_opr(L,R,P) :- P = L*R.
add_opr(L,R,P) :- R\=0, P = L/R.


join([],L,L).
join([H|T],L,[H|R]) :- join(T,L,R).

is_empty([]).

split(L,L1,L2) :- join(L1,L2,L).


