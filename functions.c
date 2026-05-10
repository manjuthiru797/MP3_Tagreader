#include "mp3_header.h"
#include <stdio.h>
#include <string.h>


int g_content_size = 0;


int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
    char *r;
    int count = argc;   // no need for loop; argc is the count

    if (count == 1) {
        printf("------------------------------------------------------------------------------\n");
        printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
        printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
        printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c \"new text\" mp3filename\n");
        printf("To get help pass like : ./a.out --help\n");
        printf("------------------------------------------------------------------------------\n");
        return 0;
    }

    if (strcmp(argv[1], "--help") == 0) {
        printf("------------------------------->HELP<-----------------------------------------\n");
        printf("1. -v -> to view mp3 file contents\n");
        printf("2. -e -> to edit mp3 file contents\n");
        printf("\t2.1. -t -> to edit title\n");
        printf("\t2.2. -a -> to edit artist\n");
        printf("\t2.3. -A -> to edit album\n");
        printf("\t2.4. -y -> to edit year\n");
        printf("\t2.5. -m -> to edit content type\n");
        printf("\t2.6. -c -> to edit comment\n");
        printf("------------------------------------------------------------------------------\n");
        return 0;
    }

    if (strcmp(argv[1], "-v") == 0) {
        if (count == 3) {
            r = strstr(argv[2], ".mp3");
            if (r != NULL) {
                mp3->mp3_filename = argv[2];
                return VIEW;
            } else {
                printf("Not an mp3 file\n");
            }
        } else {
            printf("Must contain 3 arguments\n");
        }
        return 0;
    }

    if (strcmp(argv[1], "-e") == 0) {
        if (count == 5) {
            if (strstr(argv[4], ".mp3") != NULL) {
                if (strcmp(argv[2], "-t") == 0) {
                    strcpy(mp3->tag_to_edit, "TIT2");
                } else if (strcmp(argv[2], "-a") == 0) {
                    strcpy(mp3->tag_to_edit, "TPE1");
                } else if (strcmp(argv[2], "-A") == 0) {
                    strcpy(mp3->tag_to_edit, "TALB");
                } else if (strcmp(argv[2], "-y") == 0 || strcmp(argv[2], "-Y") == 0) {
                    strcpy(mp3->tag_to_edit, "TYER");
                } else if (strcmp(argv[2], "-m") == 0) {
                    strcpy(mp3->tag_to_edit, "TCON");
                } else if (strcmp(argv[2], "-c") == 0) {
                    strcpy(mp3->tag_to_edit, "TCOM");
                } else {
                    printf("Enter valid character\n");
                    return 0;
                }

                mp3->mp3_filename = argv[4];
                strncpy(mp3->new_content, argv[3], sizeof(mp3->new_content) - 1);
                mp3->new_content[sizeof(mp3->new_content) - 1] = '\0';

                return EDIT;
            } else {
                printf("Not an MP3 file\n");
            }
        } else {
            printf("Wrong number of arguments for -e\n");
        }
        return 0;
    }

    printf("Not an MP3 file\n");
    return 0;
}


void toggle_endianess(struct MP3 *mp3, int *size)
{
    unsigned char bytes[4];

    if (!mp3 || !mp3->org_mp3_fptr) {
        *size = 0;
        g_content_size = 0;
        return;
    }

    if (fread(bytes, 1, 4, mp3->org_mp3_fptr) != 4) {
        *size = 0;
        g_content_size = 0;
        return;
    }

    *size = (bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3];
    g_content_size = *size;
}