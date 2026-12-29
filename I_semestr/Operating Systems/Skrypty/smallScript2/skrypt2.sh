#!/bin/bash -f
OPCJA=0
NAZWA=""
DIR=""
ZAWARTOSC=""
POLECENIE=""
ROZMIAR=""
CZAS=""
UZYTKOWNIK=""

option(){
echo "1 - Nazwa pliku:" $NAZWA
echo "2 - Katalog:" $DIR
echo "3 - Plik nalezy do uzytkownika:" $UZYTKOWNIK
echo "4 - Dni od ostatniej modyfikacji" $CZAS
echo "5 - Plik mniejszy niz" $ROZMIAR
echo "6 - Zawartosc" $ZAWARTOSC
echo "7 - Szukaj"
echo "8 - Koniec"
}

while [ $OPCJA -ne 8 ]
do
   option
   read OPCJA
   case $OPCJA in
       1) read NAZWA;;
       2) read DIR;;
       3) read UZYTKOWNIK;;
       4) read CZAS;;
       5) read ROZMIAR;;
       6) read ZAWARTOSC;;
       8) echo "Konczenie pracy";;
   esac

   if [ $OPCJA -eq 7 ];
   then
	   POLECENIE=""    
	   if [ -n "$DIR" ];
	   then
		   POLECENIE=$POLECENIE' '$DIR
	   fi

	   if [ -n "$NAZWA" ];
	   then
		   POLECENIE=$POLECENIE' -name '$NAZWA
	   fi

	   if [ -n "$UZYTKOWNIK" ];
	   then
		   POLECENIE=$POLECENIE' -user '$UZYTKOWNIK
	   fi

	   if [ -n "$CZAS" ];
	   then
		   POLECENIE=$POLECENIE' -mtime '$CZAS
	   fi
	   
	   if [ -n "$ROZMIAR" ];
	   then
		   POLECENIE=$POLECENIE' -size '$ROZMIAR
	   fi
	   
	   if [ -n "$ZAWARTOSC" ];
	   then
		   POLECENIE=$POLECENIE' -exec  grep -l '$ZAWARTOSC' '$NAZWA
		   POLECENIE=$POLECENIE' {} ;'
	   fi
   echo `find $POLECENIE`
   

   fi
  
done
