#include "mp3_header.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void edit(struct MP3 *mp3)
{
    if (!mp3 || !mp3->mp3_filename || !mp3->tag_to_edit[0] || !mp3->new_content[0]) {
        printf("Invalid MP3 structure, filename, tag, or content.\n");
        return;
    }

    char tag[5];
    int content_size;

    FILE *src = fopen(mp3->mp3_filename, "rb");
    FILE *dst = fopen("temp.mp3", "wb");
    if (!src || !dst) {
        perror("File open failed");
        if (src) fclose(src);
        if (dst) fclose(dst);
        return;
    }

    // copy ID3 header (10 bytes)
    unsigned char header[10];
    if (fread(header, 1, 10, src) != 10) {
        printf("Invalid or missing ID3 header.\n");
        fclose(src);
        fclose(dst);
        return;
    }
    fwrite(header, 1, 10, dst);

    while (fread(tag, 1, 4, src) == 4) {
        tag[4] = '\0';

        if (tag[0] == 0) {
            fseek(src, -4, SEEK_CUR);
            break;
        }

        unsigned char size_bytes[4];
        if (fread(size_bytes, 1, 4, src) != 4) break;
        content_size = (size_bytes[0] << 24)
                     | (size_bytes[1] << 16)
                     | (size_bytes[2] << 8)
                     |  size_bytes[3];

        unsigned char flags[2];
        if (fread(flags, 1, 2, src) != 2) break;

        if (content_size <= 1 || content_size > 10000) {
            fseek(src, -6, SEEK_CUR);
            break;
        }

        unsigned char *frame_data = malloc(content_size);
        if (!frame_data) {
            perror("malloc failed");
            break;
        }

        size_t bytesRead = fread(frame_data, 1, content_size, src);
        if (bytesRead != (size_t)content_size) {
            free(frame_data);
            break;
        }

        if (strcmp(tag, mp3->tag_to_edit) == 0) {
            int new_size = strlen(mp3->new_content) + 1;

            unsigned char new_size_bytes[4] = {
                (new_size >> 24) & 0xFF,
                (new_size >> 16) & 0xFF,
                (new_size >> 8)  & 0xFF,
                new_size & 0xFF
            };

            fwrite(tag, 1, 4, dst);
            fwrite(new_size_bytes, 1, 4, dst);
            fwrite(flags, 1, 2, dst);

            unsigned char encoding = 0x00;
            fwrite(&encoding, 1, 1, dst);
            fwrite(mp3->new_content, 1, strlen(mp3->new_content), dst);

            printf("Edited %s successfully to: %s\n", tag, mp3->new_content);
        } else {
            unsigned char sz_bytes[4] = {
                (content_size >> 24) & 0xFF,
                (content_size >> 16) & 0xFF,
                (content_size >> 8)  & 0xFF,
                content_size & 0xFF
            };

            fwrite(tag, 1, 4, dst);
            fwrite(sz_bytes, 1, 4, dst);
            fwrite(flags, 1, 2, dst);
            fwrite(frame_data, 1, content_size, dst);
        }

        free(frame_data);
    }

    // copy the rest (audio)
    unsigned char buffer[4096];
    size_t n;
    while ((n = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        fwrite(buffer, 1, n, dst);
    }

    fclose(src);
    fclose(dst);

    if (remove(mp3->mp3_filename) != 0) perror("remove failed");
    if (rename("temp.mp3", mp3->mp3_filename) != 0) perror("rename failed");

    printf("Edit completed.\n");
}