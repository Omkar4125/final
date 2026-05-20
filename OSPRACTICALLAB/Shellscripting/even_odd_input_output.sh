#!/bin/bash
if [ $# -eq 0 ]; then
        echo "usage : $0 inputfile"
        exit 1
fi
> even
> odd
while read num
do
        if [ $((num%2)) -eq 0 ];then
                echo "$num" >> even
        else
                echo "$num" >> odd
        fi
do < "$1"
~