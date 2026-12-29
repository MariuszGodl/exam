#!/bin/bash
#Author:		
#Created on:		
#Last Modified by:	
#Last Modified on:	
#Version:		1.0
#
#Description:
#Script allows user to search keywords(tags) browser history (firefox).
#Possibility to view list of tags and log of found tags in history.
#User can add new tag and remove existing one.
#
#Licensed under GPL (see /usr/share/common-licenses/GPL for more details
#or contact # the Free Software Foundation for a copy
historyPath=`find ~/.mozilla/firefox/*.default -maxdepth 0`
historyPath2="$historyPath/places.sqlite"
history=$(mktemp)
input=0
unset toRem
unset toAdd
sqlite3 $historyPath2 "SELECT datetime(a.visit_date/1000000,'unixepoch') AS visit_date, b.url FROM moz_historyvisits AS a JOIN moz_places AS b ON a.place_id=b.id WHERE 1;" > $history
function menu {
	menu=("New tag" "See tags" "See log" "Remove tag(by name)" "Remove tag(list)" "Exit")
	odp=`zenity --list --column=Menu "${menu[@]}" --height 350 --width 250`
	case "$odp" in
		"New tag") input=1;;
		"See tags") input=2;;
		"See log") input=3;;
		"Remove tag(by name)") input=4;;
		"Remove tag(list)") input=5;;
		"Exit") input=6;;
	esac
}
function PrintTags {
	#delete repeats
	tags2=$(mktemp)
	cat tags.txt | sort | uniq > $tags2
	cat $tags2 > tags.txt
	rm $tags2
	unset list
	while read -r line
	do
		list+=("$line")
	done < tags.txt
	zen=`zenity --list\
		    --column="Tags" "${list[@]}"\
		    --height 250\
		    --width 250\
		    --separator=' '`
}
 
function PrintLogs {
	tags2=$(mktemp)
	cat tags.txt | sort | uniq > $tags2
	cat $tags2 > tags.txt
	rm $tags2
	unset list
	while read -r line
	do
		list+=("$line")
	done < tags.txt
	time=`date +%Y-%m-%d-%H-%M-%S`
	logs="logs/log.$time.txt"
	for element in ${list[@]}
	do
		array2=$(mktemp)
		cat $history | grep $element > $array2
		unset array
		while read -r line
		do 
			array+=("$line")
		done < $array2
		rm $array2
		echo $element >> $logs
		cat $history | grep $element >> $logs
		zen=`zenity --list\
		       	    --column="$element" "${array[@]}"\
		      	    --height 1000\
		       	    --width 500`
	done
}
 
function AddTag {
	zen=`zenity --entry --title "Add new tag" --text "Add new tag below"`
	echo $zen >> tags.txt
}
function AddTagOPTS {
echo $toAdd >> tags.txt
}
function RemoveTagN {
	zen=`zenity --entry --title "Remove tag" --text "Which tag should be removed?"`
	tagsRem=$(mktemp)
	cat tags.txt | uniq | sort | grep -v "$zen" > $tagsRem
	cat $tagsRem > tags.txt
	rm $tagsRem
	zenity --warning --text "Tag \"$zen\" successfully removed"
}
 
function RemoveTagNOPTS {
	tagsRem=$(mktemp)
	cat tags.txt | uniq | sort | grep -v "$toRem" > $tagsRem
	cat $tagsRem > tags.txt
	rm $tagsRem
	zenity --warning --text "Tag \"$toRem\" successfully removed"
}
function RemoveTagL {
	tags2=$(mktemp)
	cat tags.txt | sort | uniq > $tags2
	cat $tags2 > tags.txt
	rm $tags2
	unset list
	while read -r line
	do
		list+=("$line")
	done < tags.txt
	zen=`zenity --list\
		    --column="Tags" "${list[@]}"\
		    --height 250\
	  	    --width 250`
	tagsRem=$(mktemp)
	cat tags.txt | uniq | sort | grep -v "$zen" > $tagsRem
	cat $tagsRem > tags.txt
	rm $tagsRem
	zenity --warning --text "Tag \"$zen\" successfully removed"
}
 
function Version {
	zenity --info --title "Version" --text "HistorySearcher version 1.0"
}
 
function Help {
	zenity --info --title "Help" --text "Add tag - adds new tag.\n
See tags - shows list of tags.\n
See logs - shows list of tags found in history.\n
Remove tag (name/list) - removes tag searched by name or choosen from list.\n
Exit - close script."
}
 
function main {
 
	menu
	while [ $input -ne 6 ]; do
		case "$input" in
		"1") AddTag;;
		"2") PrintTags;;
		"3") PrintLogs;;
		"4") RemoveTagN;;
		"5") RemoveTagL;;
		esac
		menu
	done
	#zenity --warning --text "Script will close now"
}
while getopts a:r:tlvh OPT; do
		case $OPT in
			a) toAdd=$OPTARG;
			   AddTagOPTS;;
			r) toRem=$OPTARG;
			   RemoveTagNOPTS;;
			t) PrintTags;;
			l) PrintLogs;;
			h) Help;;
			v) Version;
		esac
	done
main
rm $history