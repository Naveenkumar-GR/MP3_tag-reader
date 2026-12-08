#include "mp3_header.h"

int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
    if( argc == 1 )
    {
	printf("------------------------------------------------------------------------------\n");
	printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
	printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
	printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
	printf("To get help pass like : ./a.out --help\n");
	printf("------------------------------------------------------------------------------\n");
	return 0;
    }

    if( (strcmp(argv[1], "--help") == 0) )
    {
	printf("------------------------------->HELP<-----------------------------------------\n");
	printf("1. -v -> to view mp3 file contents\n");
	printf("2. -e -> to edit mp3 file contents\n");
	printf("\t\t2.1. -t -> to edit song title\n");
	printf("\t\t2.2. -a -> to edit artist name\n");
	printf("\t\t2.3. -A -> to edit album name\n");
	printf("\t\t2.4. -y -> to edit year\n");
	printf("\t\t2.5. -m -> to edit content\n");
	printf("\t\t2.6. -c -> to edit comment\n");
	printf("------------------------------------------------------------------------------\n");
	return 0; 
    }

   if (!strcmp(argv[1], "-v"))
{
    // Check number of arguments
    if (argc != 3)
    {
        printf("ERROR: INVALID ARGUMENTS\n");
        printf("USAGE: ./a.out -v mp3filename\n");
        return 0;
    }

    // Store MP3 filename
    mp3->mp3_filename = argv[2];

    // Check file extension
    char *ext = strrchr(argv[2], '.');

    if (ext == NULL || strcmp(ext, ".mp3") != 0)
    {
        printf("ERROR: Please provide a .mp3 file\n");
        return 0;
    }

    return VIEW;
}
    
    if(!strcmp(argv[1], "-e"))
    {
        // Do the necessary validation
		if(argc != 5)
        {
        printf("------------------------------------------------------------------------------\n");
        printf("ERROR: INVALID ARGUMENTS\n");
        printf("USAGE : ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
        printf("------------------------------------------------------------------------------\n");
        return 0;
        }
     
        //check the editing option
        if (!strcmp(argv[2], "-t"))
    {
        mp3->selected_id = "TIT2";
    }
    else if (!strcmp(argv[2], "-a"))
    {
        mp3->selected_id = "TPE1";
    }
    else if (!strcmp(argv[2], "-A"))
    {
        mp3->selected_id = "TALB";
    }
    else if (!strcmp(argv[2], "-y"))
    {
        mp3->selected_id = "TYER";
    }
    else if (!strcmp(argv[2], "-m"))
    {
        mp3->selected_id = "TCON";
    }
    else if (!strcmp(argv[2], "-c"))
    {
        mp3->selected_id = "COMM";
    }
    else
    {
        printf("ERROR: Invalid tag option\n");
        return 0;
    }

    // Store new text
    mp3->new_text = argv[3];

    // Store MP3 filename
    mp3->mp3_filename = argv[4];

    // Check file extension
    char *ext = strrchr(argv[4], '.');

    if (ext == NULL || strcmp(ext, ".mp3") != 0)
    {
        printf("ERROR: Please provide a .mp3 file\n");
        return 0;
    }
	

	return EDIT;
    }

}


void toggle_endianess(struct MP3 *mp3, int *size)
{
    int a, b, c, d;

    a = (*size >> 24) & 0xFF;
    b = (*size >> 16) & 0xFF;
    c = (*size >> 8) & 0xFF;
    d = (*size) & 0xFF;

    *size = (d << 24) | (c << 16) | (b << 8) | a;
}

