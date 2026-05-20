viii. Redirect output of head command to outfile

head file1 > outfile


ix. List all hidden files and store in hidden file

ls -a | grep '^\.' > hidden


x. Assign write permission to owner and remove execute permission from other (absolute way)

chmod 602 test


xi. Create soft link and hard link

ln -s file softlink
ln file hardlink


xii. Convert lowercase to uppercase of a file

tr 'a-z' 'A-Z' < outfile


xiii. Extract 1st and 10th character of a file

cut -c1,10 outfile


xiv. Display repeated lines count in a file

sort outfile | uniq -c