woman(ania).
woman(asia).
man(maciej).
matka(kasia).
matka(kasia,ania).
matka(kasia,asia).

rodzenstwo(X,Y) :- matka(Z,X),matka(Z,Y).