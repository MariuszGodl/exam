    #!/bin/bash
    PLIK=
    KATALOG=
    WYBOR=
    WAIT=
    TRESC=
    menu=
    odp=
function menuZen {
clear
menu=("1. Plik $PLIK" "2. Katalog $KATALOG" "3. Opcja 1: (...)" "4. Opcja 2: (...)" "5. Zawartosc" "6. Szukaj" "7. Zakoncz")
odp=`zenity --list \
	--title "tytul listy" \
	--column=Menu "${menu[@]}" \
	--height 170`
case "$odp" in
"1. Plik $PLIK") WYBOR="1";;
"2. Katalog $KATALOG") WYBOR=2;;
"3. Opcja 1: (...)") WYBOR=3;;
"4. Opcja 2: (...)") WYBOR=4;;
"5. Zawartosc") WYBOR=5;;
"6. Szukaj") WYBOR=6;;
"7. Zakoncz") WYBOR=7;;
esac
}
    function menu {
    clear
        echo "1. Plik $PLIK"
        echo "2. Katalog $KATALOG"
        echo "3. Opcja 1: (...)"
        echo "4. Opcja 2: (...)"
        echo "5. Zawartosc"
        echo "6. Szukaj"
        echo "7. Zakoncz"
    }
    function searchName {
    echo "Szukanie pliku $PLIK w katalogu $KATALOG"
    FIND=`find $KATALOG -name $PLIK`
    	if [ $FIND ];
    	then
    		echo "Znaleziono"
    	else
    		echo "nie znaleziono"
    	fi
    read WAIT
    }
    function searchContent {
    	echo "Podaj szukana tresc:"
    read TRESC
    #echo "Szukanie $TRESC w $KATALOG$PLIK"
    FIND=`find $KATALOG -name $PLIK | xargs grep $TRESC`
    if [ -z $FIND ];
    then
    	echo "Znaleziono"
    else 
    	echo "nie znaleziono"
    fi
    read WAIT
    }
#menu
menuZen
    read WYBOR
    while [ ! $WYBOR -eq 7 ]; do
    clear
        case "$WYBOR" in
        "1") 
    	echo "Wpisz nazwe pliku do wyszukania:"
    	read PLIK ;;
        "2")
    	echo "Podaj katalog, w ktorym szukac pliku":
    	read KATALOG ;;
        "3") echo "Wybrano opcję 1";;
        "4") echo "Wybrano opcję 2" ;;
        "5") echo "Szukanie zawartości"
    	searchContent ;;
        "6") echo "Szukanie po nazwie";	
    	 searchName ;;
        esac
#menu
menuZen
        read WYBOR
    done
    clear
    echo "Wybrano $WYBOR. Zakonczenie programu"