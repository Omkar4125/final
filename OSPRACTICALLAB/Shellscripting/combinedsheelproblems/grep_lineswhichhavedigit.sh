vi. Redirect output of grep command to outfile

grep "text" file1 > outfile


vii. Select lines containing digits and store in list

grep '[0-9]' outfile > list


viii. Assign execute permission to others and remove write permission from group (relative way)

chmod o+x,g-w test


ix. Create alias rm for interactive delete

alias rm='rm -i'


x. Count currently logged-in users

who | wc -l