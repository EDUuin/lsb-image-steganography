#ifndef DECODE_H
#define DECODE_H

#include "types.h"

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output File info */
    long output_fextn_size;
    char sub_name[30];
    char *output_fname;
    FILE *fptr_output;
    long output_fsize;
    
} DecodeInfo;

/* Read and validate Encode arg from argv */
Status read_and_validate_decode_args (DecodeInfo *decInfo, char *argv[]);

/* Get File pointers for steged files */
Status decode_open_files (DecodeInfo *decInfo);

/* Decode a byte from LSB of 8 bytes from steged img */
unsigned char decode_byte_from_lsb (DecodeInfo *decInfo, unsigned char *buffer);

/* Decode a size from LSB of 32 bytes from steged img */
long decode_size_from_lsb (DecodeInfo *decInfo, unsigned char *buffer);

/* Decode magic_string fom steged img and compare with given magic_string */
Status decode_magic_string (DecodeInfo *decInfo, char* magic);

/* Decode file extention size */
Status decode_file_extn_size (DecodeInfo *decInfo);

/* Decode file extention and create output file with the decoded extention */
Status decode_file_extn (DecodeInfo *decInfo, char* argv[]);

/* Decode secret data size */
Status decode_secret_data_size (DecodeInfo *decInfo);

/* Decode secret data from steged image and write it in output file */
Status decode_data_from_image (DecodeInfo *decInfo, long data_size);


#endif