#!/bin/bash
zenity --about
zenity --error --text "info"
zenity --warning --text "longer text... "
zenity --info --title "title" --text "info"
zenity --question --title "title" --text "info"
echo "$? was chosen. Press Enter"
read
( for A in  `seq 1 10 100`; do echo $A; sleep 1; done ) | zenity --progress --text "info" --title "title"
odp=`zenity --entry --title "title" --text "info"`
echo "Answer: $odp. Press Enter"
read
ls * | zenity --text-info –height 200 –title "File list"
odp=$(zenity --scale --text "info" --min-value 5 --max-value 25 --value 10)
echo "Chosen value: $odp. Press Enter"
read
menu=("option 1" "option 2" "option 3")
odp=`zenity --list --column=Menu "${menu[@]}" --height 170`
echo "Chosen value $odp. Press Enter"
read
zenity --file-selection
