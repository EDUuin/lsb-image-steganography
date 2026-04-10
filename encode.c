#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"

/* Function Definitions */

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    fseek(fptr_image, 18, SEEK_SET);                 // Seek to 18th byte

    fread(&width, sizeof(int), 1, fptr_image);       // Read the width (an int)

    fread(&height, sizeof(int), 1, fptr_image);      // Read the height (an int)

    return width * height * 3;                       // Return image capacity
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);                        // seek file pointer to end of file       
    uint size_secret_file = ftell(fptr);             // ftell will give character count at end of file
    rewind(fptr);                                    // point to starting of the file
    return size_secret_file;
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");        // open source bmp file in read mode

    if (encInfo->fptr_src_image == NULL) {                                 // file open validation
    	perror("fopen");
    	fprintf(stderr, RED"ERROR: Unable to open file %s\n"RESET, encInfo->src_image_fname);
    	return e_failure;
    }
    printf("INFO: Opened %s\n",encInfo->src_image_fname);

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");              // open secret file in read mode

    if (encInfo->fptr_secret == NULL) {                                    // file open validation
    	perror("fopen");
    	fprintf(stderr, RED"ERROR: Unable to open file %s\n"RESET, encInfo->secret_fname);
    	return e_failure;
    }
    printf("INFO: Opened %s\n",encInfo->secret_fname);

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");    // open output bmp file in write mode

    if (encInfo->fptr_stego_image == NULL) {                               // file open validation
    	perror("fopen");
    	fprintf(stderr, RED"ERROR: Unable to open file %s\n"RESET, encInfo->stego_image_fname);
    	return e_failure;
    }
    printf("INFO: Opened %s\n", encInfo->stego_image_fname);

    return e_success;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    /* .bmp validation */
    if (strcmp((argv[2] + (strlen(argv[2])-4)), ".bmp")) {                 // check image src file is a bmp file
        printf(RED"ERROR: The image source file should be .bmp file.\n"RESET);
        return e_failure;
    }
    else {
        encInfo->src_image_fname = argv[2];                                // if bmp save the image name in structure  
    }

    /* .txt validation */
    if (!strcmp((argv[3] + (strlen(argv[3])-4)), ".txt")) {                // check secret file is .txt, if yes store file name 
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, ".txt");
    }
    else if (!strcmp((argv[3] + (strlen(argv[3])-3)), ".sh")) {            // check secret file is .sh, if yes store file name
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, ".sh");
    }
    else if (!strcmp((argv[3] + (strlen(argv[3])-2)), ".c")) {             // check secret file is .c, if yes store file name
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, ".c");
    }
    else {
        printf(RED"ERROR: The secrect file should be .txt or.sh or .c file.\n"RESET);
        return e_failure;
    }

    /* output file validation */
    if (argv[4] != NULL) {                                                 // if output file is mentioned
        if (strstr(argv[4], ".bmp") != NULL) {                             // check for .bmp
            if (strcmp(strstr(argv[4], ".bmp"), ".bmp") != 0) {            // check output file extn is .bmp 
                printf(RED"ERROR: The output image file is not a .bmp file.\n"RESET);
                return e_failure;
            }
            encInfo->stego_image_fname = argv[4];                          // if yes save file name to structure
        }
        else {
            printf(RED"ERROR: The output file should be .bmp file.\n"RESET);
            return e_failure;
        }
    }
    else {                                                                 // if o/p file is not mentioned
        printf(YELLOW"INFO: Output File not mentioned. Creating steged_img.bmp as default.\n"RESET);
        encInfo->stego_image_fname = "stego_img.bmp";                      // save default file name
    }
    return e_success;
}

Status check_capacity (EncodeInfo *encInfo)
{
    uint max_capacity = get_image_size_for_bmp (encInfo->fptr_src_image);  // get bmp file size
    uint secret_fs = get_file_size (encInfo->fptr_secret);                 // get secret file size
    encInfo->size_secret_file = secret_fs;                                 // save secret file size to structure 
    if (secret_fs > 0)                                                     // check file is empty or not
        printf("INFO: Done. Not Empty\n");
    else {
        printf(RED"ERROR: File is Empty\n"RESET);
        return e_failure;
    }

    printf("INFO: Checking for %s capacity to handle %s\n",encInfo->src_image_fname,encInfo->secret_fname);
    int capacity = 54 + ((2 + 4 + 4 + 4 + secret_fs) * 8);                 // check the capacity of secret file
    if (capacity < max_capacity)                                           // check bmp file can hold all content in secret file
        return e_success;
    else {
        printf(RED"ERROR: %s content cannot store in %s file\n"RESET,encInfo->secret_fname,encInfo->src_image_fname);
        return e_failure;
    }
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    unsigned char arr[54];
    rewind (fptr_src_image);                                               // rewind source file pointer
        if (fread (arr, 54, 1, fptr_src_image) != 1) {                     // read from file and store to buffer
            printf(RED"ERROR: Failed to read BMP header from source file.\n"RESET);
            return e_failure;
        }
        if (fwrite(arr, 54, 1, fptr_dest_image) != 1) {                    // write to output file from buffer 
            printf(RED"ERROR: Failed to read BMP header to destination file.\n"RESET);
            return e_failure;
        }
    return e_success;
}

Status encode_byte_to_lsb(char data, EncodeInfo *encInfo) 
{
    unsigned char arr[8];
    if (fread(arr, 8, 1, encInfo->fptr_src_image) != 1) {                  // read from file and store to buffer
        printf(RED"ERROR: Failed to read RGB Data from source file.\n"RESET);
        return e_failure;
    }
    for(int j = 0; j < 8; j++) {                                           // to store 8 bit of data to lsb of 8 bytes(ie buffer)
        arr[j] = ((data>>(7-j)) & 1) | (arr[j] & (~1));
    }
    if (fwrite(arr, 8, 1, encInfo->fptr_stego_image) != 1) {               // write encoded byte from buffer to output file
        printf(RED"ERROR: Failed to write Encoded Data to destination file.\n"RESET);
        return e_failure;
    }
    return e_success;
}

Status encode_size_to_lsb(uint data, EncodeInfo *encInfo) 
{
    unsigned char arr[32];
    if (fread(arr, 32, 1, encInfo->fptr_src_image) != 1) {                 // read from file and store to buffer
        printf(RED"ERROR: Failed to read RGB Data from source file.\n"RESET);
        return e_failure;
    }
    for(int j = 0; j < 32; j++) {                                          // to store 32 bit of data to lsb of 8 bytes(ie buffer)
        arr[j] = ((data>>(31-j)) & 1) | (arr[j] & (~1));
    }
    if (fwrite(arr, 32, 1, encInfo->fptr_stego_image) != 1) {              // write encoded byte from buffer to output file
        printf(RED"ERROR: Failed to write Encoded Data to destination file.\n"RESET);
        return e_failure;
    }
    return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    uint n = strlen(magic_string);                                         // get len of magic string
    for(int i = 0; i < n; i++) {                                           // running for magic string len times to encode each char in 8 bytes
        if (encode_byte_to_lsb(magic_string[i], encInfo))
            return e_failure;
    }
    return e_success;
}

Status encode_secret_file_extn_size(EncodeInfo *encInfo)
{
    uint n = strlen(encInfo->extn_secret_file);                            // get len of secret fextn
    if (encode_size_to_lsb(n, encInfo))                                    // encode size of extn to output file
        return e_failure;
    return e_success;
}

Status encode_secret_file_extn (EncodeInfo *encInfo)
{
    char *extension = encInfo->extn_secret_file;
    printf(MAGENTA"INFO: Secret File extention is %s\n"RESET,extension);
    int n = strlen(extension);

    for(int i = 0; i < n; i++) {                                           // encode extention to output file
        if (encode_byte_to_lsb(extension[i], encInfo))
        return e_failure;
    }
    return e_success;
}

Status encode_secret_file_size(long size, EncodeInfo *encInfo)
{
    printf(MAGENTA"INFO: Secret File Character count is %ld\n"RESET,size);
    if (encode_size_to_lsb(size, encInfo))                                 // encode secret file size to output file
        return e_failure;
    return e_success;
}

Status encode_data_to_image (FILE* data, EncodeInfo *encInfo)
{
    for(int i = 0; i < encInfo->size_secret_file; i++)
    {
        unsigned char ch;
        if (fread(&ch, 1, 1, encInfo->fptr_secret)!= 1) {                  // read one by one char from secret file and store in buffer char
            printf(RED"ERROR: Failed to read RGB Data from source file.\n"RESET);
            return e_failure;
        }
        if (encode_byte_to_lsb(ch, encInfo))                               // encode each char in 8 bytes of output file
            return e_failure;
    }
    return e_success;
}

Status copy_remaining_img_data (FILE *fptr_src, FILE *fptr_dest)
{
    unsigned char arr;
    long pos, cap;
    pos = ftell(fptr_src);                                                 // holds current position of file pointer

    fseek(fptr_src, 0, SEEK_END);
    cap = ftell(fptr_src);                                                 // holds end position of file
    
    fseek(fptr_src, pos, SEEK_SET);                                          // make file pointer to current position

    while(pos < cap) {                                                     // till copied remaining all byte
        if (fread(&arr, 1, 1, fptr_src) != 1) {                            // read 1 byte from source img and store in buffer char 
            printf(RED"ERROR: Failed to read RGB Data from source file.\n"RESET);
            return e_failure;
        }
        if (fwrite(&arr, 1, 1, fptr_dest) != 1) {                          // write 1 byte from buffer to output file
            printf(RED"ERROR: Failed to write Encoded Data to destination file.\n"RESET);
            return e_failure;
        }
        pos++;      
    }
    return e_success;
}