#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdarg.h>
#include "mp3.h"
#define RED       "\033[31m"  //define a macro name for colors
#define RESET     "\033[0m"
#define GREEN     "\033[32m"
#define BBLUE     "\033[94m"
#define BCYAN     "\033[96m"
#define BMAGENTA  "\033[95m"
#define ORANGE    "\033[38;5;208m"

void big_to_little(void *ptr,int size); //function prototype

int view(char *filename)
{
    FILE *fptr;
    if((fptr = fopen(filename,"r")) == NULL)    //check file is present or not.
    {
        printf(ORANGE "File not found.\n" RESET);
        return 0;
    }
    char header[4];     //declare a buffer of 4 bytes.
    fread(header,3,1,fptr);     //read first 3 bytes from the file and store it in buffer.
    header[3] = '\0';       //add NULL character at the end.
    // printf("%s\n",header);
    if(strcmp(header,"ID3") != 0)   //check if ID3 is present or not in the first 3 bytes.
    {
        printf(ORANGE "The current file is not a MP3 file.\n" RESET);   //if not print error message and terminate the program.
        return 0;
    }
    char version[2];    //declare a buffer of 2 bytes.
    fread(version,2,1,fptr);    //read next 2 bytes from the file and store it in buffer.
    if(version[0] != 3)     //check if the version is 3 or not.
    {
        printf(ORANGE "Wrong version.\n" RESET);
        return 0;
    }
    fseek(fptr,5,SEEK_CUR);     //skip the next 5 bytes.
    printf("**********************************************************************\n");
    printf(BMAGENTA "\t\t\tMP3 TAG DETAILS\n" RESET);
    printf("**********************************************************************\n");
    for(int j=0;j<6;j++)       //run loop 6 times.
    {
        char frame_header[5];   //declare a buffer of 5 bytes.
        fread(frame_header,4,1,fptr);   //read next 4 bytes from the file and store it in buffer.
        frame_header[4] = '\0';     //add NULL character at the end.
        int size;   
        fread(&size,4,1,fptr);  //read next 4 bytes from the file and store it in size.
        big_to_little(&size,4); //convert the data.
        fseek(fptr,2,SEEK_CUR); //skip the next 2 bytes.
        char content[size];     //declare a character buffer.
        fread(content,size,1,fptr);     //read size times from the file and store it in character buffer.

        if(strcmp(frame_header,"TIT2") == 0)    //check if current frame id is title. if yes run loop and print the title character by character.
        {
            printf("Title           :       ");
            for(int i=0;i<size;i++)
            {
                printf("%c",content[i]);
            }
            printf("\n");
        }
        
        else if(strcmp(frame_header,"TPE1") == 0)   //check if current frame id is artist name. if yes run loop and print the artist name 
                                                    //character by character.
        {
            printf("Artist Name     :       ");
            for(int i=0;i<size;i++)
            {
                printf("%c",content[i]);
            }
            printf("\n");
        }
        
        else if(strcmp(frame_header,"TALB") == 0)   //check if current frame id is album. if yes run loop and print the album character by character.
        {
            printf("Album           :       ");
            for(int i=0;i<size;i++)
            {
                printf("%c",content[i]);
            }
            printf("\n");
        }

        else if(strcmp(frame_header,"TYER") == 0)   //check if current frame id is year. if yes run loop and print the year character by character.
        {
            printf("Year            :       ");
            for(int i=0;i<size;i++)
            {
                printf("%c",content[i]);
            }
            printf("\n");
        }

        else if(strcmp(frame_header,"TCON") == 0)   //check if current frame id is content type. if yes run loop and print the content type
                                                    // character by character.
        {
            printf("Content type    :       ");
            for(int i=0;i<size;i++)
            {
                printf("%c",content[i]);
            }
            printf("\n");
        }

        else if(strcmp(frame_header,"COMM") == 0)   //check if current frame id is composer. if yes run loop and print the composer
                                                    // character by character.
        {
            printf("Composer        :       ");
            for(int i=0;i<size;i++)
            {
                printf("%c",content[i]);
            }
            printf("\n");
        }
    }
    printf("\n**********************************************************************\n");
    fclose(fptr);       //close file pointer.
}
void big_to_little(void *ptr,int size)
{
    char *swap=(char *)ptr;  //typecasting 
    for(int i=0;i<size/2;i++)  //run loop for swapping.
    {
        char temp = swap[i];
        swap[i] = swap[size-i-1];
        swap[size-i-1] = temp;
    }
}