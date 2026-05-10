#ifndef MP3_HEADER_H
#define MP3_HEADER_H

#include <stdio.h>

// project constants
#define VIEW 1
#define EDIT 2

// MP3 structure
struct MP3 {
    char *mp3_filename;
    FILE *org_mp3_fptr;
    char tag_to_edit[5];      
    char new_content[256];
};

// function declarations
int validate_cla(int argc, char *argv[], struct MP3 *mp3);

void view(struct MP3 *mp3);
void edit(struct MP3 *mp3);

void toggle_endianess(struct MP3 *mp3, int *size);

#endif