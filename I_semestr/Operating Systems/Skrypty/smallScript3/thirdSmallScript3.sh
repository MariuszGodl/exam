OPTION="none"
FILENAME=""
ORIGIN=""
MAXD=0
NANO="No"
CPYDIR=""
CONTENT=""


while [ "$OPTION" != "Exit program" ]
do

MENU=()
OPTION=$(zenity --list --column Menu "File name: $FILENAME" \
"Search from: $ORIGIN" "Max search depth: $MAXD" \
"Edit if found (y/n): $NANO" "Copy file to: $CPYDIR" \
"File content: $CONTENT" "Search for file: $FILENAME" "Exit program"\
 --width 500 --height 300)
case "$OPTION" in

	"File name: $FILENAME")
		FILENAME=$(zenity --entry --text "Enter file name:" --entry-text "$FILENAME");;

	"Search from: $ORIGIN") 
		ORIGIN=$(zenity --file-selection --title "Input search origin:" --directory);;

	"Max search depth: $MAXD") 
		MAXD=$(zenity --entry --text "Set max search depth to:" --entry-text "$MAXD");;

	"Edit if found (y/n): $NANO") 
		if (zenity --question --text="Do you want to edit file if it is found?:")
			then
			NANO="Yes"
		else
			NANO="No"
		fi;;

	"Copy file to: $CPYDIR") 
		CPYDIR=$(zenity --file-selection --title "Copy file to:" --directory);;

	"File content: $CONTENT")
		CONTENT=$(zenity --entry --text "Narrow down file content" --entry-text "$CONTENT");;

	"Search for file: $FILENAME")
		COMMAND="find "
		if [ -n "$ORIGIN" ]
			then
			COMMAND=$COMMAND" "$ORIGIN
		fi

		if [ 0 -ne "$MAXD" ]
			then
			COMMAND=$COMMAND" -maxdepth "$MAXD
		fi

		if [ -n "$FILENAME" ]
			then
			COMMAND=$COMMAND" -name "$FILENAME
		fi

		RESULT=$(eval $COMMAND)

		if [ -z "$RESULT" ]
			then
		zenity --warning --text "File not found"
		else
			if [ -n "$CONTENT" ]
				then
				RESULT=$(eval $COMMAND)
				COMMAND=$COMMAND" -exec grep -ls "$CONTENT" "$RESULT" {} \; | sort | uniq" 
			fi
				RESULT=$(eval $COMMAND)
				zenity --info --title "File found!" --text "$RESULT"
	
			
		fi


		if [ -n "$CPYDIR" ]
			then
			COMMAND="cp "$RESULT" "$CPYDIR
			eval $COMMAND
		fi

		if [ "$NANO" == "Yes" ]
			then
			COMMAND="nano "$RESULT
			eval $COMMAND
		fi;;
	"Exit program");;
		
	*) 
		OPTION="Exit program"

esac
done
