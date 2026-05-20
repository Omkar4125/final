#!/bin/bash

dircount=0
filecount=0
linkcount=0
totalsize=0

for f in *
do

    # Regular File
    if [ -f "$f" ]
    then
        echo "FILE $f"

        filecount=$((filecount + 1))

        size=$(stat -c%s "$f")

        totalsize=$((totalsize + size))
    fi

    # Directory
    if [ -d "$f" ]
    then
        echo "DIR $f/"

        dircount=$((dircount + 1))
    fi

    # Symbolic Link
    if [ -L "$f" ]
    then
        echo "LINK $f@"

        linkcount=$((linkcount + 1))
    fi

done

echo
echo "Number of Directories : $dircount"

echo "Number of Regular Files : $filecount"

echo "Number of Symbolic Links : $linkcount"

echo "Total Size of Regular Files : $totalsize bytes"