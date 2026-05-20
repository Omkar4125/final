#!/bin/bash

# Command line arguments
str=$1
sub=$2

count=0

temp=$str

while [[ "$temp" == *"$sub"* ]]
do
    temp=${temp#*"$sub"}
    count=$((count + 1))
done

echo "String : $str"

echo "Substring : $sub"

echo "Occurrence Count : $count"
#input must be
./script.sh "banana" "an"