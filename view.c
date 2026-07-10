#include<stdio.h>              // Standard input/output functions
#include"types.h"              // User-defined header for status and operation types
#include"view.h"               // User-defined header for view operations
#include<string.h>             // String handling functions

#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define RESET   "\033[0m"

// Function to identify the operation type from command-line arguments
OperationType check_operation(char*argv[])
{
    // Check for view operation
    if(strcmp(argv[1],"-v")==0)
    {
        return m_view;         // Return view operation
    }
    // Check for edit operation
    else if(strcmp(argv[1],"-e")==0)
    {
        return m_edit;         // Return edit operation
    }
    else
    {
        return m_unsupported;  // Return unsupported operation
    }
}

// Function to validate MP3 file and check ID3 signature
Status read_and_validate_mp3_file(char*argv[], TagInfo* mp3tagInfo)
{
    // Check whether filename is provided
    if(argv[2]==NULL)
    {
        printf(RED "ERROR: Incorrect formate of command Line arguments\n" RESET);
        printf(YELLOW "INFO: ./a.out -v  followed by file name\n" RESET);
        return m_failure;      // Return failure if filename is missing
    }
    else
    {
        // Open MP3 file in read mode
        mp3tagInfo->fp_mp3=fopen(argv[2],"r");

        // Check if file opened successfully
        if(mp3tagInfo->fp_mp3!=NULL)
        {
            char signature[3];    // Buffer to store file signature

            // Read first 3 bytes from file
            fread(signature,1,3,mp3tagInfo->fp_mp3);

            // Compare signature with "ID3"
            if(strncmp(signature,"ID3",3)==0)
            {
                printf(BLUE "--------------------------\n" RESET);
                printf(YELLOW "      version v2.3        \n" RESET);
                printf(BLUE "--------------------------\n" RESET);
            }
            else
            {
                printf(RED "ERROR: The File Signature is not matching with that .mp3 file\n" RESET);
                return m_failure;  // Return failure if signature mismatch
            }
        }
        else
        {
            printf(RED "ERROR: Unable to open the file \"%s\"\n" RESET, argv[2]);
            printf(YELLOW "INFO:  ./a.out -v <file_name.mp3>\n" RESET);
            return m_failure;      // Return failure if file cannot be opened
        }

        // Close MP3 file after validation
        fclose(mp3tagInfo->fp_mp3);
    }

    return m_success;              // Return success
}

// Function to display MP3 tag information
Status view_tag(char*argv[], TagInfo* mp3tagInfo)
{
    // Open MP3 file in read mode
    mp3tagInfo->fp_mp3=fopen(argv[2],"r");

    // Move file pointer to first frame after ID3 header
    fseek(mp3tagInfo->fp_mp3,10L,SEEK_SET);

    // Array containing expected frame IDs
    char* frame_tag[6]={"TIT2","TPE1","TALB","TYER","TCON","COMM"};

    // Array containing tag descriptions
    char* info[6]={"Title name","Artist name","Album","Year","Content type","Composer"};

    char str[5]={0};      // Buffer to store frame ID
    int size;             // Variable to store frame size

    // Loop through all six tags
    for(int i=0;i<6;i++)
    {
        // Read frame ID
        fread(str,4,1,mp3tagInfo->fp_mp3);

        // Add null terminator
        str[4]='\0';

        // Check whether frame ID matches expected tag
        if(strncmp(str,frame_tag[i],4)==0)
        {
            printf("Tag:%s->",str);
        }

        // Read frame size
        fread(&size,4,1,mp3tagInfo->fp_mp3);

        // Create pointer for byte swapping
        char *ptr=(char*)(&size);

        // Convert big-endian size to little-endian
        for(int i=0;i<2;i++)
        {
            char temp=*(ptr+i);            // Store byte temporarily
            *(ptr+i)=*(ptr+4-i-1);         // Swap bytes
            *(ptr+4-i-1)=temp;             // Complete swap
        }

        // Allocate buffer for frame content
        char str[size-1];

        // Skip frame flags and encoding byte
        fseek(mp3tagInfo->fp_mp3,3,SEEK_CUR);

        // Read frame content
        fread(str,sizeof(str),1,mp3tagInfo->fp_mp3);

        // Add null terminator to string
        str[size-1]='\0';

        // Print tag information
        printf("%-15s: %s\n",info[i],str);
    }

    // Print closing line
    printf(BLUE "--------------------------\n" RESET);

    // Close MP3 file
    fclose(mp3tagInfo->fp_mp3);

    return m_success;     // Return success
}