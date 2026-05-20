#!/bin/bash

echo "Enter Student Name:"
read name

echo "Enter Marks of 3 Subjects:"
read m1 m2 m3

total=$((m1 + m2 + m3))

per=$((total / 3))

echo "Name : $name"

echo "Total Marks : $total"

echo "Percentage : $per"

if [ $per -ge 60 ]
then
    echo "First Class"

elif [ $per -ge 50 ]
then
    echo "Second Class"

elif [ $per -ge 35 ]
then
    echo "Pass Class"

else
    echo "Fail"
fi