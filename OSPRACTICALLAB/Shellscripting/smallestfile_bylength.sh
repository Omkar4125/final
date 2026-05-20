#!/bin/bash
min=999
smallest=""
for file in *
do
        len=${#file}
        if [ $len -lt $min ];then
                min=$len
                smallest=$file
        fi
done
echo "smallest file name is $smallest ."

~