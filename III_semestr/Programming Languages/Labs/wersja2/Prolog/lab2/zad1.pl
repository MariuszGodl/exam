kobieta(ania).
kobieta(asia).
kobieta(agnieszka).
kobieta(grazyna).
kobieta(elzbieta).
kobieta(ula).
mezczyzna(jacek).
mezczyzna(jarek).
mezczyzna(jan).
mezczyzna(wojtek).
mezczyzna(stanislaw).

matka(ania,asia).
matka(ania,agnieszka).
matka(ania,jan).
matka(elzbieta,ania).
matka(grazyna,jacek).
tata(jarek,jacek).
tata(jarek,agnieszka).
tata(jarek,jan).
tata(wojtek,ula).
tata(stanislaw,jarek).
tata(stanislaw,wojtek).

rodzenstwo(X,Y) :- matka(A,X),matka(A,Y),tata(B,X),tata(B,Y).
siostra(Y,X) :- kobieta(Y),rodzenstwo(Y,X).
brat(X,Y) :- mezczyzna(X),rodzenstwo(X,Y).