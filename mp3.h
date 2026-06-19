#ifndef MP3_H
#define MP3_H

int view(char *filename);
int edit_title(char *new_title,char *filename);
int edit_artist(char *new_artist,char *filename);
int edit_album(char *new_album,char *filename);
int edit_year(char *new_year,char *filename);
int edit_content_type(char *new_content,char *filename);
int edit_composer(char *new_composer,char *filename);
void loading_animation(const char *message); 


#endif