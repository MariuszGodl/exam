#!/bin/bash -f

while [[ $OPTION != "7. Finish" ]]
	do
	menu=("1. Name $NAME" "2. Directory $DIRECTORY"  "3. Size $SIZE" "4. Time $TIME" "5. What is the content of the file $CONTENT" "6. Find" "7. Finish")
	OPTION=$(zenity --list --column=Menu "${menu[@]}" --width 300 --height 450)
	if [[ $OPTION == "1. Name $NAME" ]]
	then

		NAME=$(zenity --entry --text "Give name")
		find_name="-name $NAME"

	fi

	if [[ $OPTION == "2. Directory $DIRECTORY" ]]
	then

		DIRECTORY=$(zenity --entry --text "Give directory")
		find_directory="$DIRECTORY"

	fi

	if [[ $OPTION == "3. Size $SIZE" ]]
	then

		SIZE=$(zenity --entry --text "Give the size of the file")
		find_size="-size $SIZE"

	fi

	if [[ $OPTION == "4. Time $TIME" ]]
	then

		TIME=$(zenity --entry --text "Give the time of last access date")
		find_time="-mtime $TIME"

	fi

	if [[ $OPTION == "5. What is the content of the file $CONTENT" ]]
	then

		CONTENT=$(zenity --entry --text "Give content")
		find_content="-exec grep -li $content"

	fi
	if [[ $OPTION == "6. Find" ]]
	then
		FIND=$(find $find_directory $find_name  $find_size $find_time $find_content)
zenity --info --title "File" --text "$FIND"

	fi
done
