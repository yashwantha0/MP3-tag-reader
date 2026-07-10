#include <stdio.h>      // Standard input/output functions
#include <string.h>     // String manipulation functions
#include "types.h"      // Status and datatype definitions
#include "edit.h"       // Edit operation declarations

#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define RESET   "\033[0m"

// Validate command-line arguments and MP3 file for editing
Status read_and_validate_mp3_file_args(char* argv[],TagData* mp3tagData)
{
    // Check whether modifier argument is provided
    if (argv[2]==NULL)
    {
        printf(RED "ERROR: Modifier is missing.\n" RESET);
        printf (YELLOW "INFO: For Editing the Tags -> .\\a.out -e <modifier> \"New_Value\" <file_name.mp3>\n" RESET);
        printf (YELLOW "INFO: Modifier Functions:\n" RESET);
        printf (YELLOW "-t\t Title Tag\n-a\t Artist Tag\n-A\t Album Tag\n-y\t Year Tag\n-c\t Content Type Tag\n-C\t Composer Tag\n" RESET);
        return m_failure;
    }
    else
    {
        // Map modifier to corresponding frame ID
        if ((strncmp(argv[2],"-t",2)==0))
        {
            strncpy(mp3tagData->frame_Id,"TIT2",5);
        }
        else if((strncmp(argv[2],"-a",2)==0))
        {
            strncpy(mp3tagData->frame_Id,"TPE1",5);
        }
        else if((strncmp(argv[2],"-A",2)==0))
        {
            strncpy(mp3tagData->frame_Id,"TALB",5);
        }
        else if ((strncmp(argv[2],"-y",2)==0))
        {
            strncpy(mp3tagData->frame_Id,"TYER",5);
        }
        else if ((strncmp(argv[2],"-c",2)==0))
        {
            strncpy(mp3tagData->frame_Id,"TCON",5);
        }
        else if ((strncmp(argv[2],"-C",2)==0))
        {
            strncpy(mp3tagData->frame_Id,"COMM",5);
        }
        else
        {
            printf (RED "ERROR: Unsupported Modifier.\n" RESET);
            printf (YELLOW "INFO: Modifier Functions:\n" RESET);
            printf (YELLOW "-t\tModify Title Tag\n-a\tModify Artist Tag\n-A\tModify Album Tag\n-y\tModify Year Tag\n-c\tModify Content Type Tag\n-C\tModify Composer Tag\n" RESET);
            return m_failure;
        }

        // Display selected frame ID
        printf ( "Frame ID to change: %s.\n",mp3tagData->frame_Id);
    }

    // Check whether new value is provided
    if (argv[3]==NULL)
    {
        printf(RED "ERROR: New value is missing for the selected tag.\n" RESET);
        printf(YELLOW "INFO: Correct format: ./a.out -e <modifier> \"New_Value\" <file_name.mp3>\n" RESET);
        return m_failure;
    }
    else
    {
        // Calculate size of new frame value
        mp3tagData->frame_Id_size = strlen(argv[3])+1;

        // Validate value length
        if (mp3tagData->frame_Id_size<100)
        {
            printf ("Length of the Data in CLA = %d.\n", mp3tagData->frame_Id_size);

            // Store new frame value
            strncpy (mp3tagData->frame_Id_value, argv [3], mp3tagData->frame_Id_size);

            // Display updated value
            printf ("Updated Value of Frame ID to %s.\n", mp3tagData->frame_Id_value);
        }
        else
        {
            printf (RED "ERROR: Length of the Data is too Long!.\n" RESET);
            return m_failure;
        }
    }

    // Check whether MP3 filename is provided
    if (argv[4]==NULL)
    {
        printf(RED "ERROR: No MP3 file specified for editing.\n" RESET);
        printf(YELLOW "INFO: For Editing the Tags -> .\\a.out -e <modifier> \"New_Value\" <file_name.mp3>\n" RESET);
        return m_failure;
    }
    else
    {
        // Open MP3 file
        mp3tagData->fp_mp3 = fopen(argv[4],"r");

        // Check file opening status
        if (mp3tagData->fp_mp3 != NULL)
        {
            char str[3];     // Buffer to store file signature

            // Read first 3 bytes
            fread(str,1,3,mp3tagData->fp_mp3);

            // Verify ID3 signature
            if ((strncmp (str, "ID3", 3)) == 0)
            {
                printf (BLUE "-----------------------------------------------------\n" RESET);
            }
            else
            {
                printf (RED "ERROR: The file Signature is not matching with that of a '.mp3' file.\n" RESET);
                printf (YELLOW "INFO: For Editing the Tags -> .//a.out -e <modifier> \"New_Value\" <file_name.mp3>\n" RESET);
                return m_failure;
            }
        }
        else
        {
            printf (RED "ERROR: Unable to Open the \"%s\" file.\n" RESET,argv[4]);
            printf (YELLOW "INFO: For Editing the Tags -> .//a.out -e <modifier> \"New_Value\" <file_name.mp3>\n" RESET);
            return m_failure;
        }

        // Close MP3 file after validation
        fclose (mp3tagData->fp_mp3);
    }

    // Return success after validation
    return m_success;
}

// Function to edit MP3 tag data
Status edit_tag (char* argv[], TagData* mp3tagData)
{
    // Open source MP3 file
    mp3tagData->fp_mp3 = fopen (argv [4], "r");

    // Inform user about temporary file creation
    printf("Creating a temporary file to store the updated data...\n");

    // Create temporary MP3 file
    mp3tagData->fp_temp = fopen ("temp.mp3", "w");

    // Move source file pointer to beginning
    fseek (mp3tagData->fp_mp3,0,SEEK_SET);

    // Move temporary file pointer to beginning
    fseek (mp3tagData->fp_temp,0,SEEK_SET);
        char str [10];    // Buffer to store ID3 header

    // Read 10-byte ID3 header from source file
    fread (str,1,10,mp3tagData->fp_mp3);

    // Copy ID3 header to temporary file
    fwrite (str,1,10,mp3tagData->fp_temp);

    // Array containing supported frame IDs
    char* frame_tag [6] = {"TIT2", "TPE1", "TALB", "TYER", "TCON", "COMM"};

    // Loop through all six MP3 frames
    for (int i=0;i<6;i++)
    {
        // Read frame ID from source file
        fread (str,1,4,mp3tagData->fp_mp3);

        // Copy frame ID to temporary file
        fwrite (str,1,4,mp3tagData->fp_temp);

        // Check whether current frame matches selected frame
        if ((strncmp(mp3tagData->frame_Id,frame_tag [i], 4)) == 0)
        {
            // Copy updated frame data
            if (copy_data (mp3tagData, 1) == m_failure)
            {
                printf (RED "ERROR: Unable to copy the updated Data from Source to temp '.mp3' file.\n" RESET);
                return m_failure;
            }
        }
        else
        {
            // Copy original frame data
            if (copy_data (mp3tagData, 0) == m_failure)
            {
                printf (RED "ERROR: Unable to copy the remaining Data from Source to temp '.mp3' file.\n" RESET);
                return m_failure;
            }
        }
    }

    // Copy remaining audio data after tag section
    if (copy_remaining_data (mp3tagData) == m_failure)
    {
        printf (RED "ERROR: Unable to copy the remaining Data from Source to temp '.mp3' file.\n" RESET);
        return m_failure;
    }

    // Close source file
	fclose(mp3tagData->fp_mp3);

    // Close temporary file
    fclose(mp3tagData->fp_temp);

    // Display file deletion message
    printf("deleting original file ...\n");

    // Delete original MP3 file
    if (remove(argv[4]) != 0)
    {
        printf(RED "ERROR: Unable to delete original file.\n" RESET);
        return m_failure;
    }

    // Display rename message
    printf("Renaming temp file to original file name ...\n");

    // Rename temp file to original filename
    if (rename("temp.mp3", argv[4]) != 0)
    {
        printf(RED "ERROR: Unable to rename temp file.\n" RESET);
        return m_failure;
    }

    // Display success message
    printf("File updated successfully.\n");

    return m_success;
}

// Function to copy frame data
Status copy_data (TagData* mp3tagData, char flag)
{
    // Check whether selected frame needs modification
    if(flag==1)
    {
        uint old_size,new_size;   // Variables to store old and new frame sizes

        // Read original frame size
        fread(&old_size,4,1,mp3tagData->fp_mp3);

        // Pointer used for endian conversion
        char* ptr = (char*) &old_size;

        // Convert frame size from big-endian to little-endian
        for(int i=0;i<2;i++)
        {
            char temp=*(ptr+i);
            *(ptr+i)=*(ptr+4-i-1);
            *(ptr+4-i-1)=temp;
        }

        // Store new frame size
        new_size = mp3tagData->frame_Id_size;

        // Pointer for new frame size conversion
        ptr = (char*) &mp3tagData->frame_Id_size;

        // Convert new size to required byte order
        for(int i=0;i<2;i++)
        {
            char temp=*(ptr+i);
            *(ptr+i)=*(ptr+4-i-1);
            *(ptr+4-i-1)=temp;
        }

        // Write updated frame size to temp file
        fwrite(&mp3tagData->frame_Id_size,4,1,mp3tagData->fp_temp);

        // Read frame flags and encoding bytes
        char f[3];
        fread(f,1,3,mp3tagData->fp_mp3);

        // Copy frame flags and encoding bytes
        fwrite(f,1,3,mp3tagData->fp_temp);

        // Write updated frame value
        fwrite(mp3tagData->frame_Id_value,1,(new_size-1),mp3tagData->fp_temp);

        // Skip old frame content in source file
        fseek(mp3tagData->fp_mp3,(long)(old_size-1),SEEK_CUR);
    }
    else
    {
        uint size;    // Variable to store frame size

        // Read frame size
        fread(&size,4,1,mp3tagData->fp_mp3);

        // Copy frame size to temp file
        fwrite(&size,4,1,mp3tagData->fp_temp);

        // Pointer used for endian conversion
        char* ptr = (char*) &size;

        // Convert size to host byte order
        for(int i=0;i<2;i++)
        {
            char temp=*(ptr+i);
            *(ptr+i)=*(ptr+4-i-1);
            *(ptr+4-i-1)=temp;
        }

        // Read frame flags and encoding bytes
        char f[3];
        fread(f,1,3,mp3tagData->fp_mp3);

        // Copy frame flags and encoding bytes
        fwrite(f,1,3,mp3tagData->fp_temp);

        // Create buffer for frame content
        char str[size-1];

        // Read frame content
        fread(str,1,(size-1),mp3tagData->fp_mp3);

        // Add null terminator
        str[size-1] ='\0';

        // Copy frame content to temp file
        fwrite(str,1,(size-1),mp3tagData->fp_temp);
    }

    return m_success;
}

// Function to copy remaining audio data
Status copy_remaining_data (TagData* mp3tagData)
{
    char ch;    // Variable to store one byte at a time

    // Copy remaining bytes until end of file
    while(fread(&ch,1,1,mp3tagData->fp_mp3))
    {
        fwrite(&ch,1,1,mp3tagData->fp_temp);
    }

    return m_success;
}

// Function to copy updated data back to source file
Status copy_back_to_src (TagData* mp3tagData)
{
    // Display status message
	printf("Copy Data Back to Source:\n");

    // Move source file pointer to beginning
	fseek(mp3tagData->fp_mp3,0,SEEK_SET);

    // Move temp file pointer to beginning
	fseek(mp3tagData->fp_temp,0,SEEK_SET);

	char ch;   // Variable to store one byte

    // Copy entire temp file content to source file
    while (fread(&ch,1,1,mp3tagData->fp_temp))
    {
        fwrite(&ch,1,1,mp3tagData->fp_mp3);
    }

    return m_success;
}