#!/bin/bash
echo "enter the number:- "
read n
temp=$n
rev=0
while [$temp -gt 0 ]
do
rem=$((temp%10))
rev+=$((rev * 10 + rem ))
temp=$((temp/10))
done
echo "reverse is $rev"
# prime number
flag=0
if [ $n -le 1]; then
flag =1
fi
for((i=0 ; i<=n/2 ;i++))
do
if [$((n%i)) -eq 0];then
flag=1
break
fi
done
if [ $flag -eq 0 ]
then
    echo "$n is Prime"
else
    echo "$n is Not Prime"
fi