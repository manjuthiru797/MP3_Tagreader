/*
Name:Manjusha Thiruveedhula
Registration Number:25048_005
Description:This program is a MP3 Tag reader.In this i did view and  change the text info inside an MP3 file, 
            like the song title, artist, album, year, type of music, and composer. 
            You run it from the terminal using simple commands, and it does not ask you any extra questions while it works.
            When you type (./a.out -v sample.mp3), the program opens the file, checks if it has an ID3 tag, 
            then reads all the tags such as title, artist, album, year, content type, and composer. 
            It prints each of these tags with their current values on the screen so you can see what is stored in the file. 
            It does not change the file in this mode, only shows the information.
            When you type something like (./a.out -e -t "New Title" sample.mp3), the program goes into edit mode. 
            It opens the MP3 file, creates a temporary file, copies everything from the original except the tag you want to 
            change, and puts your new text in that tag. After it finishes, it deletes the old file and renames the temporary 
            file back to the original name, so your change becomes permanent. 
            You can also change artist with -a, album with -A, year with -y, content type with -m, or composer with -c, 
            all in the same way, using the text you give on the command line.
            Inside the code, there is a structure called MP3 that holds the file name, a file pointer, the tag name to 
            edit (like TIT2 for title or TALB for album), and the new text to write. 
            The validate_cla function checks your command line, makes sure you have the right number of arguments, and 
            fills this structure with the right values. 
            The view function reads the tags and prints them in a clear way, while the edit function updates only the 
            specified tag using the text from the command line . There is a help section to guide you that which command is 
            used for which tag so that you can edit properly.just type (./a.out --help).
            Overall, the program acts like a small command‑line tool that lets you view and edit MP3 tags quickly and directly.
*/
#include "mp3_header.h"
#include <stdio.h>

int main(int argc, char *argv[])
{
    struct MP3 mp3;
    int ret;

    ret = validate_cla(argc, argv, &mp3);
    if (ret == 0) 
    {
        return 1;
    }

    if (ret == VIEW) 
    {
        view(&mp3);
    }
    else if (ret == EDIT) 
    {
        edit(&mp3);
    }

    return 0;
}