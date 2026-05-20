#!/bin/bash

echo "1. Decimal to Binary"
echo "2. Binary to Decimal"

echo "Enter your choice:"
read ch

case $ch in

1)
    echo "Enter Decimal Number:"
    read n

    bin=""

    while [ $n -gt 0 ]
    do
        rem=$((n % 2))
        bin=$rem$bin
        n=$((n / 2))
    done

    echo "Binary Number: $bin"
    ;;

2)
    echo "Enter Binary Number:"
    read bin

    dec=0
    power=1

    while [ $bin -gt 0 ]
    do
        rem=$((bin % 10))
        dec=$((dec + rem * power))
        power=$((power * 2))
        bin=$((bin / 10))
    done

    echo "Decimal Number: $dec"
    ;;

*)
    echo "Invalid Choice"
    ;;

esac