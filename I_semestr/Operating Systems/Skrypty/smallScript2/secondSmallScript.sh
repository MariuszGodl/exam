OPTION=0
FILENAME=""
ORIGIN=""
MAXD=0
NANO="n"
CPYDIR=""
CONTENT=""


clear
while [ $OPTION -ne "8" ]
do
echo "Input option number to modify or execute:"
echo "1) File name:" $FILENAME
echo "2) Search form:" $ORIGIN
echo "3) Max search depth:" $MAXD
echo "4) Edit if found (y/n):" $NANO
echo "5) Copy file to:" $CPYDIR
echo "6) File content:" $CONTENT
echo "7) Search for file: " $FILENAME
echo "8) Exit program"

read OPTION
clear
case "$OPTION" in
"1") echo "Enter file name: " 
read FILENAME;;
"2") echo "Input search origin: "
read ORIGIN;;
"3") echo "Set max seach depth to: "
read MAXD;;
"4") echo "Edit file if found (y/n): "
read  NANO;;
"5") echo "Set directory to copy file to, if it's found: "
read CPYDIR;;
"6") echo "Narrow down file content: "
read CONTENT;;
"7")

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
	echo "File not found"
else
	if [ -n "$CONTENT" ]
		then
		RESULT=$(eval $COMMAND)
		COMMAND=$COMMAND" -exec grep -ls "$CONTENT" "$RESULT" {} \; | sort | uniq" 

	eval $COMMAND
	else
	echo "Path to file:"
	echo $RESULT
	fi
fi
echo " "
echo "Press enter to continue"
read KEY

if [ -n "$CPYDIR" ]
then
COMMAND="cp "$RESULT" "$CPYDIR
eval $COMMAND
fi

if [ "$NANO" == "y" ]
then
COMMAND="nano "$RESULT
eval $COMMAND
fi;;

"8")
echo "Exiting program";;

*) echo "Unknown option. Please try again"
echo "Press enter to continue"
read KEY

esac
clear
done
