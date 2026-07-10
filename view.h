#ifndef VIEW_H
#define VIEW_H

#include "types.h"

// Structure to store MP3 file information
typedef struct TagInfo
{
    FILE *fp_mp3;
} TagInfo;

// Check the operation type based on command-line arguments
OperationType check_operation(char *argv[]);

// Validate and open the MP3 file
Status read_and_validate_mp3_file(char *argv[], TagInfo *mp3tagInfo);

// Display the MP3 tag information
Status view_tag(char *argv[], TagInfo *mp3tagInfo);

#endif