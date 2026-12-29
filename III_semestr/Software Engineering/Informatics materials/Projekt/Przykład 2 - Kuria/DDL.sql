CREATE TABLE Bierzmowanie
(
	Imiê ,
	Œwiadek Osoba,
	bierzmowanieID Integer NOT NULL,
	PRIMARY KEY (bierzmowanieID)

) 
;


CREATE TABLE Chrzest
(
	Chrzestna Osoba,
	Chrzestny Osoba,
	Matka Osoba,
	Ojciec Osoba,
	chrzestID Integer NOT NULL,
	PRIMARY KEY (chrzestID)

) 
;


CREATE TABLE Dokument
(
	Data wystawienia Data,
	Interesant Osoba,
	Treœæ string,
	dokumentID Integer NOT NULL,
	parafiaID Integer,
	PRIMARY KEY (dokumentID),
	KEY (parafiaID)

) 
;


CREATE TABLE Doradca
(
	typ ,
	PK_Doradca  NOT NULL,
	PRIMARY KEY (PK_Doradca)

) 
;


CREATE TABLE edukowa³
(
	ksi¹dzID Integer,
	statystyka roczna szko³yID Integer,
	KEY (ksi¹dzID),
	KEY (statystyka roczna szko³yID)

) 
;


CREATE TABLE edukuje
(
	szko³aID Integer,
	ksi¹dzID Integer,
	KEY (szko³aID),
	KEY (ksi¹dzID)

) 
;


CREATE TABLE Kap³añstwo
(
	Biskup Osoba,
	kap³añstwoID Integer NOT NULL,
	PRIMARY KEY (kap³añstwoID)

) 
;


CREATE TABLE Katecheta œwiecki
(
	Wykszta³cenie string,
	katecheta œwieckiID Integer NOT NULL,
	PRIMARY KEY (katecheta œwieckiID)

) 
;


CREATE TABLE Komunia
(
	komuniaID Integer NOT NULL,
	PRIMARY KEY (komuniaID)

) 
;


CREATE TABLE Ksi¹dz
(
	czyNaucza boolean,
	Prze³o¿ony Ksi¹dz,
	ksi¹dzID Integer NOT NULL,
	parafiaID Integer NOT NULL,
	PRIMARY KEY (ksi¹dzID),
	KEY (parafiaID),
	KEY (Prze³o¿ony)

) 
;


CREATE TABLE naucza
(
	szko³aID Integer,
	katecheta œwieckiID Integer,
	KEY (szko³aID),
	KEY (katecheta œwieckiID)

) 
;


CREATE TABLE naucza³
(
	statystyka roczna szko³yID Integer,
	katecheta œwieckiID Integer,
	KEY (statystyka roczna szko³yID),
	KEY (katecheta œwieckiID)

) 
;


CREATE TABLE Œlub
(
	Ma³¿onka Osoba,
	œlubID Integer NOT NULL,
	PRIMARY KEY (œlubID)

) 
;


CREATE TABLE Osoba
(
	Imiê i nazwisko string,
	PESEL long,
	osobaID Integer NOT NULL,
	PRIMARY KEY (osobaID)

) 
;


CREATE TABLE Parafia
(
	Adres string,
	Iloœæ parafian int,
	Nazwa string,
	parafiaID Integer NOT NULL,
	proboszczID Integer NOT NULL,
	PRIMARY KEY (parafiaID),
	KEY (proboszczID)

) 
;


CREATE TABLE Parafianin
(
	Parafia macierzysta Parafia,
	parafianinID Integer NOT NULL,
	parafiaID  NOT NULL,
	PRIMARY KEY (parafianinID),
	KEY (parafiaID)

) 
;


CREATE TABLE Podanie
(
	Koszty int,
	Nazwa string,
	Opis string,
	Status string,
	podanieID Integer NOT NULL,
	proboszczID Integer,
	PRIMARY KEY (podanieID),
	KEY (proboszczID)

) 
;


CREATE TABLE Pogrzeb
(
	pogrzebID Integer NOT NULL,
	PRIMARY KEY (pogrzebID)

) 
;


CREATE TABLE posiada³
(
	ksi¹dzID Integer,
	statystyka rocznaID Integer,
	KEY (ksi¹dzID),
	KEY (statystyka rocznaID)

) 
;


CREATE TABLE Proboszcz
(
	proboszczID Integer NOT NULL,
	PRIMARY KEY (proboszczID)

) 
;


CREATE TABLE Program
(
	Grupa string,
	Treœæ string,
	programID Integer NOT NULL,
	PRIMARY KEY (programID)

) 
;


CREATE TABLE Raport
(
	raportID Integer NOT NULL,
	PRIMARY KEY (raportID)

) 
;


CREATE TABLE Statystyka roczna
(
	Iloœæ parafian int,
	Iloœæ parafian praktykuj¹cych int,
	Pobieraj¹cy komuniê int,
	Rok int,
	Saldo koñcowe int,
	Saldo pocz¹tkowe int,
	statystyka rocznaID Integer NOT NULL,
	parafiaID Integer,
	PRIMARY KEY (statystyka rocznaID),
	KEY (parafiaID)

) 
;


CREATE TABLE Statystyka roczna szko³y
(
	Iloœæ uczniów int,
	Iloœæ uczniów religii int,
	Rok int,
	statystyka roczna szko³yID Integer NOT NULL,
	szko³aID Integer,
	PRIMARY KEY (statystyka roczna szko³yID),
	KEY (szko³aID)

) 
;


CREATE TABLE Szko³a
(
	Adres string,
	Iloœæ uczniów int,
	Nazwa string,
	Typ string,
	szko³aID Integer NOT NULL,
	parafiaID Integer NOT NULL,
	doradca_ds_edukacjiID Integer NOT NULL,
	PRIMARY KEY (szko³aID),
	KEY (parafiaID)

) 
;


CREATE TABLE U¿ytkownik
(
	has³o string,
	login string,
	u¿ytkownikID Integer NOT NULL,
	PRIMARY KEY (u¿ytkownikID)

) 
;


CREATE TABLE Zlecenie
(
	Data zamówienia Data,
	Sk³adaj¹cy Parafianin,
	Status string,
	zlecenieID Integer NOT NULL,
	parafiaID Integer,
	dokumentID Integer,
	PRIMARY KEY (zlecenieID),
	KEY (parafiaID),
	KEY (dokumentID)

) 
;