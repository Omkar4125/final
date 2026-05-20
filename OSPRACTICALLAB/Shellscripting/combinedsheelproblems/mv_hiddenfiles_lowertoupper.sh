a. Redirect output of mv command to outfile

mv file1 file2 > outfile


b. List all hidden files and store in hidden file

ls -a | grep '^\.' > hidden


c. Assign write permission to group and remove execute permission from owner (absolute way)

chmod 462 test


d. Create soft link and hard link

ln -s file softlink
ln file hardlink


e. Convert lowercase to uppercase of a file

tr 'a-z' 'A-Z' < outfile


f. Extract 2nd and 3rd character of a file

cut -c2-3 outfile