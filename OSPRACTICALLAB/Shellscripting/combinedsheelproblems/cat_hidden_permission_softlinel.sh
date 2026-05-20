i. Redirect output of cat command to outfile

cat file1 > outfile


ii. List all hidden files and store in hidden file

ls -a | grep '^\.' > hidden


iii. Assign write permission to owner and remove execute permission from other (absolute way)

chmod 602 test


iv. Create soft link and hard link

ln -s file softlink
ln file hardlink


v. Convert lowercase to uppercase of a file

tr 'a-z' 'A-Z' < outfile


vi. Extract 1st and 10th character of a file

cut -c1,10 outfile


vii. Display how many times lines are repeated in a file

sort outfile | uniq -c