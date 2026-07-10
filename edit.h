#ifndef EDIT_H
#define EDIT_H

#include "types.h"      // Contains status definitions and data types

// Structure to store MP3 tag editing information
typedef struct _TagData
{
    FILE* fp_mp3;                  // Source MP3 file pointer
    FILE* fp_temp;                 // Temporary file pointer
    char frame_Id[5];              // Stores frame ID (e.g., TIT2, TPE1)
    char frame_Id_value[100];      // Stores frame value to be updated
    uint frame_Id_size;            // Stores size of frame data
} TagData;

// Validate command-line arguments and MP3 file for editing
Status read_and_validate_mp3_file_args(char* argv[], TagData* mp3tagData);

// Perform tag editing operation
Status edit_tag(char* argv[], TagData* mp3tagData);

// Copy frame data from source file to temporary file
Status copy_data(TagData* mp3tagData, char flag);

// Copy remaining MP3 data after editing
Status copy_remaining_data(TagData* mp3tagData);

// Copy updated data from temporary file back to source file
Status copy_back_to_src(TagData* mp3tagData);

#endif