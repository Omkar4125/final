i. Redirect output of cp command to outfile

cp file1 file2 > outfile


ii. Select lines having 4-letter words and store in list

grep '\b[a-zA-Z]\{4\}\b' outfile > list


iii. Give write permission to owner and remove read permission from group user (relative way)

chmod u+w,g-r test


iv. Create alias ls to always show hidden files

alias ls='ls -a'


v. Count number of words in list file

wc -w list