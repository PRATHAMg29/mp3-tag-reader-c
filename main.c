/*
DESCRIPTION:
The MP3 Tag Reader project is a C program that reads the metadata information present inside an MP3 file using the ID3 tag format. 
The program reads the title, artist, album, year, and genre of the song by reading the binary structure of the file using file handling 
functions like fread, fwrite, and fseek. The project covers concepts like binary file processing, byte order, and string processing.

 1)-> view() -> Displays MP3 tag details such as song title, artist, album, year, composer, genre, and composer.
 2)-> edit() -> Modifies MP3 tag details including song title, artist, album, year, composer, genre, and composer.
 */


#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<stdarg.h>
#include "mp3.h"
#define RED       "\033[31m"  //define a macro name for colors
#define RESET     "\033[0m"
#define GREEN     "\033[32m"
#define BBLUE     "\033[94m"
#define BCYAN     "\033[96m"
#define BMAGENTA  "\033[95m"
#define ORANGE    "\033[38;5;208m"

int main(int argc,char *argv[])
{
    if(argc == 1)   //if argument count is 1, display the following message and terminate the program.
    {
        printf(ORANGE "1. Enter -v after ./a.out to view the MP3 details.\n" RESET);
        printf(BBLUE "2. Enter -e and tag aruments after ./a.out to edit the MP3 details.\n" RESET);
        printf(BMAGENTA "3. Enter --help for help.\n" RESET);
        return 0;
    }
    if(strcmp(argv[1],"--help") ==0 )   //if second argument is help then display following message.
    {
        if(argc == 2)
        {
            printf("******************************************************************\n");
            printf(BMAGENTA "\t\t\tMP3 TAG READER HELP\n" RESET);
            printf("******************************************************************\n");
            printf("Options:\n");
            printf("   1) -v <filename>\t\t         View MP3 tag information \n");
            printf("   2) -e <tag> <text> <filename>         Edit MP3 tag information\n\n");
            printf("Tag options for editing : \n");
            printf("\t '-t' -> Edit title\n");
            printf("\t '-a' -> Edit artist\n");
            printf("\t '-A' -> Edit album\n");
            printf("\t '-y' -> Edit year\n");
            printf("\t '-c' -> Edit content type\n");
            printf("\t '-C' -> Edit composer\n");
            printf("Examples : \n");
            printf("  View tag : \n\t./a.out -v filename.mp3\n\n");
            printf("  Edit title : \n\t./a.out -e -t filename.mp3\n\n");
            printf("  Edit year : \n\t./a.out -e -y filename.mp3\n\n");
            printf("******************************************************************\n");
        }
        else
        {
        printf(ORANGE "Invalid command line arguments.\n" RESET);   //else print error message and terminate program.
        }
    }
    else if((strcmp(argv[1],"-help") == 0) || (strcmp(argv[1],"help") == 0))
    {
        printf("Invalid tag.\nType --help.\n");
    }
    else if(strcmp(argv[1],"-v") == 0)  //check if second argument is -v. 
    {
        if(argc<3)  //if argument count is less than 3. print error message and terminate program.
        {
            printf(ORANGE "Enter the .mp3 filename after '-v' to view the details\n" RESET);
            return 0;
        }
        if(argc>3)  //if argument count is more than 3. print error message and terminate program.
        {
            printf(ORANGE "Enter only the .mp3 filename after '-v' to view the details\n" RESET);
            return 0;
        }
        char *dot = strchr(argv[2],'.');    //use strchr to find the '.' character.
        if(dot == NULL || strcmp(dot,".mp3") != 0)  //check if .mp3 extension is present or not.
        {
            printf(ORANGE "Enter a filename with .mp3 extension only.\n" RESET);
            return 0;
        }
        else
        {
            view(argv[2]);  //if all validation passes. call the view function.
        }
    }
    else if(strcmp(argv[1],"-e") == 0)  //check if second argument is -e.
    {
        if(argc!=5)     //if argument count is not equal to 5. print error message and terminate program.
        {
            printf(ORANGE "Invalid number of arguments.\n" RESET);
            return 0;
        }
        char *dot = strchr(argv[4],'.');    //use strchr to find the '.' character.
        if(dot == NULL || strcmp(dot,".mp3") != 0)  //check if .mp3 extension is present or not.
        {
            printf(ORANGE "Enter a filename with .mp3 extension only.\n" RESET);
            return 0;
        }
        if(strcmp(argv[2],"-t") == 0)   //check if 3rd argument is -t. if yes check argument count and call the edit title function.
        {
            if(argc == 5)
            {
                int result = edit_title(argv[3],argv[4]); 
                if(result!=0)
                {
                loading_animation("Changing Title...");
                printf(GREEN "Title changed to %s\n" RESET,argv[3]);
                }
            }
            else
            {
                printf(ORANGE "Invalid number of arguments.\n" RESET);  //else print error message and terminate program.
                return 0;
            }
        }
        else if(strcmp(argv[2],"-a") == 0)  //check if 3rd argument is -a. if yes check argument count and call the edit artist function.
        {
            if(argc == 5)
            {
                int result = edit_artist(argv[3],argv[4]);
                if(result!=0)
                {
                loading_animation("Changing artist name...");
                printf(GREEN "Artist name changed to %s\n" RESET,argv[3]);
                }
            }
            else
            {
                printf(ORANGE "Invalid number of arguments.\n" RESET);  //else print error message and terminate program.
                return 0;
            }
        }
        else if(strcmp(argv[2],"-A") == 0)  //check if 3rd argument is -A. if yes check argument count and call the edit album function.
        {
            if(argc == 5)
            {
                int result = edit_album(argv[3],argv[4]);
                if(result != 0)
                {
                loading_animation("Changing album name...");
                printf(GREEN "Album name changed to %s\n" RESET,argv[3]);
                }
            }
            else
            {
                printf(ORANGE "Invalid number of arguments.\n" RESET);  //else print error message and terminate program.
                return 0;
            }
        }
        else if(strcmp(argv[2],"-y") == 0)  //check if 3rd argument is -y. if yes check argument count and call the edit year function.
        {
            if(argc == 5)
            {
                int result = edit_year(argv[3],argv[4]);
                if(result != 0)
                {
                loading_animation("Changing year...");
                printf(GREEN "Year changed to %s\n" RESET,argv[3]);
                }
            }
            else
            {
                printf(ORANGE "Invalid number of arguments.\n" RESET);  //else print error message and terminate program.
                return 0;
            }
        }
        else if(strcmp(argv[2],"-c") == 0)  //check if 3rd argument is -c. if yes check argument count and call the edit content function.
        {
            if(argc == 5)
            {
                int result = edit_content_type(argv[3],argv[4]);
                if(result != 0)
                {
                loading_animation("Changing content type...");
                printf(GREEN "Content type changed to %s\n" RESET,argv[3]);
                }
            }
            else
            {
                printf(ORANGE "Invalid number of arguments.\n" RESET);  //else print error message and terminate program.
                return 0;
            }
        }
        else if(strcmp(argv[2],"-C") == 0)  //check if 3rd argument is -C. if yes check argument count and call the edit composer function.
        {
            if(argc == 5)
            {
                int result = edit_composer(argv[3],argv[4]);
                if(result != 0)
                {
                loading_animation("Changing composer...");
                printf(GREEN "Composer changed to %s\n" RESET,argv[3]);
                }
            }
            else
            {
                printf(ORANGE "Invalid number of arguments.\n" RESET);  //else print error message and terminate program.
                return 0;
            }
        }
        else
        {
            printf(ORANGE "Invalid tag argument for edit option.\n" RESET);     //else print error message and terminate program.
            return 0;
        }
    }
    
}