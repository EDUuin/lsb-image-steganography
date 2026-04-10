#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"

Status read_and_validate_decode_args (DecodeInfo *decInfo, char *argv[])
{
    if (strcmp((argv[2] + (strlen(argv[2])-4)), ".bmp")) {                 // validating steged file is .bmp
        printf(RED"ERROR: The image file should be .bmp file.\n"RESET);
        return e_failure;
    }
    else {
        decInfo->stego_image_fname = argv[2];                              // storing file name in structure
    }
    return e_success;    
}

Status decode_open_files (DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");    // opening steged file

    if (decInfo->fptr_stego_image == NULL) {                               // open file checking
    	perror("fopen");
    	fprintf(stderr, RED"ERROR: Unable to open file %s\n"RESET, decInfo->stego_image_fname);
        return e_failure;
    }
    printf("INFO: Opened %s\n", decInfo->stego_image_fname);
    return e_success;
}

unsigned char decode_byte_from_lsb(DecodeInfo *decInfo, unsigned char *buffer)
{
    unsigned char ch = 0;
    fread(buffer, 8, 1, decInfo->fptr_stego_image);                        // reading bytes from steged img and storing in buffer(of each byte)
    for(int j = 0; j < 8; j++) 
        ch = (ch << 1) | (buffer[j] & 1);                                  // decoding lsb of buffer and storing decoded 8 bits in 1 char var
    return ch;
}

long decode_size_from_lsb(DecodeInfo *decInfo, unsigned char *buffer)
{
    long size = 0;
    fread(buffer, 32, 1, decInfo->fptr_stego_image);                       // reading bytes from steged img and storing in buffer(for size)
    for(int i = 0; i < 32; i++) 
        size = (size << 1) | (buffer[i] & 1);                              // decoding lsb of buffer and storing decoded 32 bits in 1 int var
    return size;
}

Status decode_magic_string (DecodeInfo *decInfo, char* magic)
{
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);                        // set file pointer to 54th byte
    unsigned char arr[8], search[30] = {0};
    int i, n = strlen(magic);                                              // get length of entered magic string
    for(i = 0; i < n; i++) {
        search[i] = decode_byte_from_lsb(decInfo, arr);                    // decoding magic_string char by char
    }
    if (strcmp(magic, search)) {                                           // compare give and decode magic string are saame
        printf(RED"ERROR: Magic String not matching\n"RESET);
        return e_failure;
    }
    return e_success;
}

Status decode_file_extn_size (DecodeInfo *decInfo)
{
    unsigned char arr[32];
    decInfo->output_fextn_size = decode_size_from_lsb(decInfo, arr);       // decode size of extention
    return e_success;
}

Status decode_file_extn (DecodeInfo *decInfo, char* argv[])
{
    unsigned char arr[8], search[20] = {0};                                // search[] is to store extn from decode 
    int j;
    for(j = 0; j < decInfo->output_fextn_size; j++) {
        search[j] = decode_byte_from_lsb(decInfo, arr);                    // decode file extention from stged img
    }
    search[j] = '\0';
    printf(MAGENTA"INFO: Decoded file extension is %s\n"RESET,search);
    printf("INFO: Done\n");

    char temp[30];
    if (argv[3] != NULL) {                                                 // checking for 4th argument
        strcpy(temp,argv[3]);                             
        char *name = strtok(temp, ".");                                    // strtok return address store into a pointer 
        if (name != NULL) {                                                // checking strtok not returning NULL address
            strcat(name, search);                                          // merge name and extension
            strcpy(decInfo->sub_name, name);                               // copy to structure member
            decInfo->output_fname = decInfo->sub_name;                     // copy name to structure file name pointer
        }
        else {                                                             // if strtok returns NULL
            char file_name[50] = "decoded";                                // else take default file name
            strcat(file_name, search);                                     // concatinate name and extn
            strcpy(decInfo->sub_name, file_name);                          // copy file name to a structure arr
            decInfo->output_fname = decInfo->sub_name;                     // copy name to structure file name pointer
            printf(YELLOW"INFO: Output File not mentioned. Creating %s as default.\n"RESET,decInfo->output_fname);
        }
    }
    else {
        char file_name[50] = "decoded";                                    // else take default file name
        strcat(file_name, search);                                         // concatinate name and extn
        strcpy(decInfo->sub_name, file_name);                              // copy file name to a structure arr
        decInfo->output_fname = decInfo->sub_name;                         // copy name to structure file name pointer
        printf(YELLOW"INFO: Output File not mentioned. Creating %s as default.\n"RESET,decInfo->output_fname);
    }

    decInfo->fptr_output = fopen(decInfo->output_fname, "w");              // open output file with write mode
    if (decInfo->fptr_output == NULL) {
    	perror("fopen");
    	fprintf(stderr, RED"ERROR: Unable to open file %s\n"RESET, decInfo->output_fname);
    	return e_failure;
    }
    printf("INFO: Opened %s.\n",decInfo->output_fname);
    return e_success;
}

Status decode_secret_data_size (DecodeInfo *decInfo)
{
    unsigned char arr[32];
    decInfo->output_fsize = decode_size_from_lsb(decInfo, arr);            // decode secret data size from steged img
    printf(MAGENTA"INFO: Size of secret file is %ld\n"RESET,decInfo->output_fsize);
    return e_success;
}

Status decode_data_from_image (DecodeInfo *decInfo, long data_size)
{
    unsigned char arr[8], ch;
    for(int j = 0; j < data_size; j++) {
        ch = decode_byte_from_lsb(decInfo, arr);                           // decoding char from steged img and storing in a variable
        if (fwrite(&ch, 1, 1, decInfo->fptr_output) != 1)  {               // writing the stored char to output file
            printf(RED"ERROR: Failed to read RGB Data from stego file.\n"RESET);
            return e_failure;
        }
    }
    return e_success;
}