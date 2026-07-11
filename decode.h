#ifndef DECODE_H          // This line checks whether DECODE_H is not defined
#define DECODE_H          // This line defines DECODE_H to avoid multiple inclusion

#include <stdio.h>        // This header file is used for file handling functions
#include "types.h"       // This header file contains user defined types

typedef struct _DecodeInfo   // This structure stores all decoding related information
{
    char *stego_image_fname;     // This pointer stores the stego image file name
    FILE *fptr_stego_image;      // This file pointer is used to access stego image file
 
    char output_fname[100];      // This array stores the output file name
    FILE *fptr_output;           // This file pointer is used to create output file

    int  extn_size;              // This variable stores the size of file extension
    char extn[MAX_FILE_SUFFIX];  // This array stores the decoded file extension

    long file_size;              // This variable stores the decoded secret file size

    char magic[MAX_MAGIC_LEN];   // This array stores the decoded magic string

} DecodeInfo;                   // This creates alias name for structure

/* Functions */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo); // This function validates decode command line arguments
Status open_decode_files(DecodeInfo *decInfo);                           // This function opens required files for decoding
Status do_decoding(DecodeInfo *decInfo);                                 // This function performs complete decoding process

/* Helpers */
void decode_byte_from_lsb(char *data, FILE *fptr);       // This function decodes one byte from LSB bits
void decode_int_from_lsb_int(int *data, FILE *fptr);     // This function decodes integer value from LSB bits
void decode_int_from_lsb_long(long *data, FILE *fptr);   // This function decodes long value from LSB bits
void remove_extn(char *fname);                           // This function removes extension from file name

#endif                     // This line ends the header guard