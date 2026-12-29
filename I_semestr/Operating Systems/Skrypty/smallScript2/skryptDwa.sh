#!/bin/bash -f
OPTION=0
while [[ $OPTION -ne 7 ]]
do
echo "What do you want to do?"
echo "1.Name: $NAME"
echo "2.Directory $DIR"
echo "3.Size $SIZE"
echo "4.Time $TIME"
echo "5.What is the content of the file $CONTENT"
echo "6.Find"
echo "7.Finish"

read OPTION

if [[ $OPTION -eq 1 ]]
then
echo "Give me the name of the file: "
read NAME
fi

if [[ $OPTION -eq 2 ]]
then
echo "Give me your directory: "
read DIR
fi

if [[ $OPTION -eq 3 ]]
then
echo "Give me size: "
read SIZE
fi

if [[ $OPTION -eq 4 ]]
then
echo "Give time of last access date "
read TIME
fi

if [[ $OPTION -eq 5 ]]
then
echo "Give me the content of the file "
read CONTENT
fi


if [[ $OPTION -eq 6 ]]
then
FIND="find $DIR"

if [[ -n "$NAME" ]]
then
FIND="$FIND""-name $NAME"
fi


if [[ -n "$SIZE" ]]
then
FIND="$FIND"" -size $SIZE"
fi

if [[ -n "$TYPE" ]]
then
FIND="$FIND"" -type $TYPE"
fi


if [[ -n "$CONTENT" ]]
then
RESULT=$(eval $FIND)
FIND="$FIND"" -exec grep -ls $CONTENT $FIND {} \;"
fi

RESULT=$(eval $FIND)
echo $RESULT
fi
done
echo "THE END"
