#include "mp3_header.h"

void view(struct MP3 *mp3)
{  
    //open the mp3 file 
    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");
    if(mp3->org_mp3_fptr == NULL)
    {
        printf("ERROR: Unable to open the file");
        return;
    }

    //Move the file pointer
    fseek(mp3->org_mp3_fptr, 10, SEEK_SET);

    //call the function to print the tag data
    print_tag_data(mp3->org_mp3_fptr);

    //close the function
    fclose(mp3->org_mp3_fptr);
}

void print_tag_data(FILE * org_mp3_fptr)
{
    char frame_id[5];
    char frame_size[4];
    char tag_data[100];

    int size;
    int bytes_read;

    for(int i=0;i<6;i++)
    {
        //read the 4 byte frame id
        bytes_read = fread(frame_id, 1, 4, org_mp3_fptr);
        if(bytes_read != 4)
        {
            break;
        }

        frame_id[4] = '\0';

        //read the 4 byte frame size
        bytes_read = fread(frame_size, 1, 4, org_mp3_fptr);
        if(bytes_read != 4)
        {
            break;
        }

        //convert the frame size to integer
        size = (((unsigned char)frame_size[0] << 24) | ((unsigned char)frame_size[1] << 16) | ((unsigned char)frame_size[2] << 8) | ((unsigned char)frame_size[3]));
        
        //skip the flags and encodeing the area
        fseek(org_mp3_fptr, 2, SEEK_CUR);

        fgetc(org_mp3_fptr); //skip the encoding 1-byte

        //read the 99 byte text data
        int read_size = size-1;

        if(read_size > 99)
        {
            read_size = 99;
        }
        if(read_size < 0)
        {
            read_size = 0;
        }
        bytes_read = fread(tag_data, 1, read_size, org_mp3_fptr);
        
        //add a null charecter at the end of the string
        tag_data[read_size] = '\0';

        //Display the tag data
        printf("%-10s : %s\n", frame_id, tag_data);

        //skip the remaining data
        if(size-1 > bytes_read)
        {
            fseek(org_mp3_fptr, size-1-bytes_read, SEEK_CUR);
        }
    }
}