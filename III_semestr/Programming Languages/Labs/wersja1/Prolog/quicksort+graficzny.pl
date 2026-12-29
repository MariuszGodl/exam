% by Piotr Juszczyk
% na 100%

get_pivot(_, [], [], []).

get_pivot(Pivot, [H|T], [H|Bigger], SmallerEqual) :-
	Pivot < H,
	get_pivot(Pivot, T, Bigger, SmallerEqual).

get_pivot(Pivot, [H|T], Bigger, [H|SmallerEqual]) :-
	get_pivot(Pivot, T, Bigger, SmallerEqual).


quicksort([], []).

quicksort([H|T], Sorted):-
	get_pivot(H, T, L, R),
	quicksort(L, SortedLeft),
	quicksort(R, SortedRight),
	append(SortedLeft, [H|SortedRight], Sorted).


decrement([], 0, []).

decrement([H|T], K, Result) :-
	L is K-1,
	decrement(T, L, Decr),
	G is H-1,
	append([G], Decr, Result).


check_graphical([0|_]).

check_graphical([SortedHead|SortedTail]) :-
	SortedHead > 0,
	decrement(SortedTail, SortedHead, DecreasedTail),
	append([0], DecreasedTail, New),
	quicksort(New, SortedNew),
	check_graphical(SortedNew).


is_graphical(Seq) :-
	quicksort(Seq, SortedSeq),
	check_graphical(SortedSeq).
