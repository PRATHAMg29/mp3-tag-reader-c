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

void big_to_little(void *ptr,int size); //function prototype

int edit_year(char *new_year,char *filename)
{
    int i=0,count=0;
    while(new_year[i])  //check if user entered only digits for year. if not, print error message and terminate program.
    {
        if(!isdigit(new_year[i]))
        {
            printf(ORANGE "Enter only digits for year.\n" RESET);
            return 0;
        }
        count++;
        i++;
    }
    if(count !=4)   //check if number of characters in year if 4 or not. if not, print error message and terminate program.
    {
        printf(ORANGE "Year should have 4 digits.\n" RESET);
        return 0;
    }
    FILE *src_fptr;    //source file pointer.
    FILE *dest_fptr;    //destination file pointer.
    if((src_fptr = fopen(filename,"rb")) == NULL)    //open source file in read mode. if file not present, print error message and terminate program.
    {
        printf(ORANGE "File not found.\n" RESET);
        return 0;
    }
    if((dest_fptr = fopen("backup.mp3","wb")) == NULL)   //open destination file in write mode. if file not present print error message and terminate program.
    {
        printf("File not found.\n");
        return 0;
    }
    char buffer[10];    //declare a buffer of 10 bytes.
    fread(buffer,10,1,src_fptr);    //read the first 10 bytes from source file.
    fwrite(buffer,10,1,dest_fptr);  //write the first 10 bytes into destination file.
    for(int i=0;i<6;i++)    //run loop.
    {
        char frame_header[5];   //declare another buffer of 5 bytes.
        fread(frame_header,4,1,src_fptr);   //read the next 4 bytes from source file.
        frame_header[4] = '\0';     //add NULL character at end.
        if(strcmp(frame_header,"TYER") == 0)    //check if the frame id is for year or not.
        {
            fwrite(frame_header,4,1,dest_fptr);     //if yes, then write the 4 bytes frame id into destination file.
            int old_size;   //declare variable for old size.
            int new_size = strlen(new_year);    //calculate size of new year string and store in a variable.
            int new = new_size;     //store a copy of the size.
            fread(&old_size,4,1,src_fptr);  //read old frame size from source file.
            big_to_little(&old_size,4);     //convert old size from big endian to little endian.
            big_to_little(&new_size,4);     //convert new size to big endian format.
            fwrite(&new_size,4,1,dest_fptr);    //write the new size to destination file.
            int flag[2];    //declare a buffer of 2 bytes for frame flags.
            fread(flag,2,1,src_fptr);   //read flags from source file.
            fwrite(flag,2,1,dest_fptr); //write flags into destination file.
            fwrite(new_year,new,1,dest_fptr);   //write the updated year string into destination file.
            fseek(src_fptr,old_size,SEEK_CUR);  //skip old year data in source file.
        }
        else
        {
            fwrite(frame_header,4,1,dest_fptr);     //if not, then write the 4 bytes frame id into destination file.
            int old_size;   //declare variable for old size.
            fread(&old_size,4,1,src_fptr);  //read old frame size from source file.
            fwrite(&old_size,4,1,dest_fptr);    //write same old frame size into destination file.
            big_to_little(&old_size,4);     //convert size to little endian format.
            int flag[2];    //declare a buffer of 2 bytes for frame flags.
            fread(flag,2,1,src_fptr);   //read flags from source file.
            fwrite(flag,2,1,dest_fptr); //write flags into destination file.
            char content[old_size];     //declare buffer to store frame data.
            fread(content,old_size,1,src_fptr);     //read the frame content from source file.
            fwrite(content,old_size,1,dest_fptr);   //write the frame content unchanged into destination file.
        }
    }
    //copy the remaining data from the source file to destination file character by character.
    unsigned char ch;
    while(fread(&ch,1,1,src_fptr) != 0)  
    {
        fwrite(&ch,1,1,dest_fptr);
    }
    fclose(src_fptr);       //close source file pointer.
    fclose(dest_fptr);      //close destination file pointer.
    remove(filename);       //delete the source file
    rename("backup.mp3",filename);  //rename the destination file.
    return 1;
}