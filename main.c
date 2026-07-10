/*
===========================================================
             MP3 TAG READER & EDITOR (C PROGRAM)
===========================================================

Name        : Yashwantha M B
Date        : 07-06-2026
Batch No    : 26001B

Description :
-------------
This project is an MP3 Tag Reader and Editor implemented
in C. It provides a command-line interface to view and
modify metadata information stored in MP3 files using
ID3v2.3 tags.

Features:
---------
1. View MP3 Tags
   - Reads metadata from MP3 files
   - Displays Title, Artist, Album, Year,
     Genre, and Comments
   - Verifies ID3v2.3 file signature

2. Edit MP3 Tags
   - Modify Title tag
   - Modify Artist tag
   - Modify Album tag
   - Modify Year tag
   - Modify Content Type tag
   - Modify Composer tag

3. MP3 File Validation
   - Checks whether the file exists
   - Verifies ID3 signature ("ID3")
   - Rejects unsupported file formats

4. Frame Handling
   - Supports common ID3v2.3 frames:
       TIT2 -> Title
       TPE1 -> Artist
       TALB -> Album
       TYER -> Year
       TCON -> Content Type 
       COMM -> Composer
   - Reads and updates frame data safely

5. Temporary File Processing
   - Creates a temporary MP3 file
   - Copies original data
   - Updates selected tag
   - Deletes original file
   - Renames temporary file as a original file name

6. Command Line Interface
   - View operation using -v option
   - Edit operation using -e option
   - User-friendly status and error messages

7. File Handling
   - Opens MP3 files in binary mode
   - Reads and writes frame information
   - Preserves original audio data
   - Uses temporary file for safe editing

8. Data Validation
   - Validates command-line arguments
   - Validates frame modifiers
   - Checks tag value length
   - Prevents invalid operations

Operation Syntax:
-----------------
View Tags:
    ./a.out -v song.mp3

Edit Tags:
    ./a.out -e <modifier> "New_name" song.mp3

Modifiers:
-----------
-t    Modify Title
-a    Modify Artist
-A    Modify Album
-y    Modify Year
-d    Modify Content Type
-c    Modify Composer

Example:
---------
View:
    ./a.out -v song.mp3

Edit Title:
    ./a.out -e -t "My Song" song.mp3

===========================================================
*/


#include<stdio.h>      // Standard input/output functions
#include"types.h"      // Contains status and operation type definitions
#include"view.h"       // Contains view operation declarations
#include"edit.h"       // Contains edit operation declarations

#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define RESET   "\033[0m"

// Main function execution starts here
int main(int argc,char* argv[])
{
    // Structure to store MP3 file information for viewing
    TagInfo mp3tagInfo;

    // Structure to store MP3 tag information for editing
    TagData mp3tagData;

    // Check whether minimum command-line arguments are provided
    if(argc<2)
    {
        printf(RED "ERROR: Incorrect format of command Line arguments\n" RESET);
        printf(YELLOW "INFO: ./a.out -v or -e followed by file name\n" RESET);

        return m_failure;    // Return failure if arguments are insufficient
    }
    else
    {
        // Determine the operation type from command-line arguments
        OperationType ret=check_operation(argv);

        // Check for view operation
        if(ret==m_view)
        {
            printf("\n" BLUE "================mp3 tag view operation=================" RESET "\n\n");

            // Validate MP3 file before viewing tags
            if(read_and_validate_mp3_file(argv, &mp3tagInfo)==m_success)
            {
                // Display MP3 tag information
                if(view_tag(argv, &mp3tagInfo)==m_success)
                {
                    printf(GREEN "INFO:  Done successfully  \n" RESET);
                    printf(BLUE "---------------------------\n" RESET);
                }
            }
        }

        // Check for edit operation
        else if(ret==m_edit)
        {
            printf ("\n\n" BLUE "================mp3 tag edit operation================\n\n" RESET);

            // Validate command-line arguments for edit operation
            if (read_and_validate_mp3_file_args(argv,&mp3tagData) == m_success)
            {
                // Edit the specified MP3 tag
                if (edit_tag(argv,&mp3tagData) == m_success)
                {
                    printf (BLUE "-----------------------------------------------------\n" RESET);
                    printf (GREEN "INFO: mp3 tag edit operation is Done  \n" RESET);
                    printf (BLUE "-----------------------------------------------------\n\n" RESET);
                }
            }
        }

        // Handle unsupported operation
        else if(ret==m_unsupported)
        {
            printf (RED "ERROR: Unsupported Operation.\n" RESET);
            printf (YELLOW "INFO: Please use -v for view and -e for edit operations.\n" RESET);
        }
    }

    // Indicate successful program termination
    return 0;
}