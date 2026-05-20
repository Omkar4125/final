i. Redirect output of ls command to outfile

ls > outfile


ii. Select lines containing digits and store in list

grep '[0-9]' outfile > list


iii. Assign execute permission to owner and remove read permission from other (relative way)

chmod u+x,o-r test


iv. Create alias rm for interactive delete

alias rm='rm -i'


v. Count currently logged-in users

who | wc -l