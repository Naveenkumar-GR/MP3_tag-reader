#include "mp3_header.h"

void edit(struct MP3 *mp3)
{
 char frame_id[5];
 char frame_size[4];
 char flags[2];
 char encoding;
 char buffer[100];

 int old_size, new_size;
 int bytes_read;
 int found;

 /*read the original file*/
 mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");
 if(mp3->org_mp3_fptr == NULL)
 {
     printf("ERROR: Unable to open the file");
     return;        
 }

/*write the temporary write file*/
 mp3->dup_mp3_fptr = fopen("temp.mp3", "wb");
 if(mp3->dup_mp3_fptr == NULL)
 {
     printf("ERROR: Unable to open the file");
    fclose(mp3->org_mp3_fptr);
    return;        
 }

/*read the 10  byte from the header*/
 fread(buffer, 1, 10, mp3->org_mp3_fptr);
 fwrite(buffer, 1, 10, mp3->dup_mp3_fptr);

 //repete the prcess for the 6 times
 for(int i=0;i<6;i++)
 {
   // read the frame id
   bytes_read = fread(frame_id, 1, 4, mp3->org_mp3_fptr);
   if(bytes_read != 4)
   {
       break;
   }
   
   frame_id[4] = '\0';

   //read the frame size
    bytes_read = fread(frame_size, 1, 4, mp3->org_mp3_fptr);
    
    // convert the frame size to integer
    old_size = (((unsigned int)frame_size[0] << 24) | ((unsigned int)frame_size[1] << 16) | ((unsigned int)frame_size[2] << 8) | ((unsigned int)frame_size[3]));    

    //read the flags
    fread(flags, 1, 2, mp3->org_mp3_fptr);
    
    //check the selected frame
    if (strcmp(frame_id, mp3->selected_id) == 0)
    {
        found = 1;

        //caluculate the new size
        new_size = strlen(mp3->new_text) + 1;

        //write the frame id
        fwrite(frame_id, 1, 4, mp3->dup_mp3_fptr);

        //convert the new size into the four bytes
        frame_size[0] = (new_size >> 24) & 0xFF;
        frame_size[1] = (new_size >> 16) & 0xFF;
        frame_size[2] = (new_size >> 8) & 0xFF;
        frame_size[3] = new_size & 0xFF;

        fwrite(frame_size, 1, 4, mp3->dup_mp3_fptr);

        //write the original flages
        fwrite(flags, 1, 2, mp3->dup_mp3_fptr); 

        //write the encodind byte
        encoding = 0;
        fwrite(&encoding, 1, 1, mp3->dup_mp3_fptr);

        //write the new text
        fwrite(mp3->new_text, 1, strlen(mp3->new_text), mp3->dup_mp3_fptr);

        //skip the old frame data
        fseek(mp3->org_mp3_fptr, old_size, SEEK_CUR);
    }
    else
    {
        //copy the original frame id
        fwrite(frame_id, 1, 4, mp3->dup_mp3_fptr);

        //copy the original frame size
        fwrite(frame_size, 1, 4, mp3->dup_mp3_fptr);

        //copy the original flags
        fwrite(flags, 1, 2, mp3->dup_mp3_fptr);

       //copy the original frame data
        while(old_size > 0)
        {
            bytes_read = fread(buffer, 1, old_size > 99 ? 99 : old_size, mp3->org_mp3_fptr);
          if(bytes_read <= 0)
            {
                break;
            }
            fwrite(buffer, 1, bytes_read, mp3->dup_mp3_fptr);
            old_size -= bytes_read;
        }
    }

 }

 //copy the remaining data
 while((bytes_read = fread(buffer, 1, 100, mp3->org_mp3_fptr)) > 0)
 {
     fwrite(buffer, 1, bytes_read, mp3->dup_mp3_fptr);
 }

 fclose(mp3->org_mp3_fptr);
 fclose(mp3->dup_mp3_fptr);

 if(found == 0)
 {
        printf("Error: Selected tag not found\n");
        remove("temp.mp3");
        return;
 }

 //replace the original file 
 if(remove(mp3->mp3_filename) != 0)
 {
     printf("Error: Unable to remove the original file\n");
     return;
 }
 else if(rename("temp.mp3", mp3->mp3_filename) != 0)
 {
     printf("Error: Unable to rename the temporary file\n");
     return;
 }
 else
 {
     printf("Successfully updated the tag\n");
 }

}