# MP3 Tag Reader using C

## Overview

Developed an MP3 Tag Reader and Editor application in C to read and modify metadata information stored in MP3 files using the ID3 tag format. The application extracts details such as Title, Artist, Album, Year, Content Type, and Composer through binary file processing. It also supports editing and updating these metadata fields directly within the MP3 file.

## Features

- View MP3 metadata information
- Edit song title
- Edit artist name
- Edit album name
- Edit year
- Edit content type (genre)
- Edit composer
- Command Line Argument support
- Help menu for user guidance
- Binary file processing using ID3 tags

## Technologies & Concepts Used

- C Programming
- File Handling
- Binary File Processing
- ID3 Tag Format
- Command Line Arguments
- String Manipulation
- Structures
- Functions

## Project Structure

.
├── main.c
├── view.c
├── edit_title.c
├── edit_artist.c
├── edit_album.c
├── edit_year.c
├── edit_content.c
├── edit_composer.c
├── animation.c
├── mp3.h
└── sample.mp3

## How It Works

The application reads MP3 metadata by accessing ID3 frames directly from the binary file.

Supported Frames:

- TIT2 → Title
- TPE1 → Artist
- TALB → Album
- TYER → Year
- TCON → Content Type
- TCOM → Composer

The program uses file operations such as fopen(), fread(), fwrite(), and fseek() to locate, read, and modify metadata frames.

## How to Run

### Compile

gcc *.c -o mp3_tag_reader

### View MP3 Tags

./mp3_tag_reader -v song.mp3

### Edit MP3 Tags

Edit Title:

./mp3_tag_reader -e -t "New Title" song.mp3

Edit Artist:

./mp3_tag_reader -e -a "New Artist" song.mp3

Edit Album:

./mp3_tag_reader -e -A "New Album" song.mp3

Edit Year:

./mp3_tag_reader -e -y "2026" song.mp3

Edit Content Type:

./mp3_tag_reader -e -c "Pop" song.mp3

Edit Composer:

./mp3_tag_reader -e -C "Composer Name" song.mp3

### Help

./mp3_tag_reader --help
