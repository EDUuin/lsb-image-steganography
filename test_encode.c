#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include "common.h"

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;

    int operation;
    if(argc > 2)
    {
        operation = check_operation_type(argv);
        if (operation == 2) {
            printf(RED"ERROR: Operation type not supported.\n"RESET);
            printf(CYAN"Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
            printf("Decoding: ./a.out -d <.bmp file> [output file]\n"RESET);
            return 0;
        }
    }
    else
    {
        printf(RED"ERROR: Insufficient arguments passed.\n"RESET);
        printf(CYAN"Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
        printf("Decoding: ./a.out -d <.bmp file> [output file]\n"RESET);
        return 0;
    }

    /////*  ENCODING OPERATION *//////
    if (!operation && argc > 3)                                        // if operation is e_encode and argument count > 3
    {
        printf(CYAN"\nINFO: ## Encoding Procedure Started ##\n"RESET);

        /* READ & VALIDATION of File */
        if (read_and_validate_encode_args(argv, &encInfo)) {           // on failure it will give 0 ie e_failure
            return 0;
        }

        /* OPENING FILE */
        printf("INFO: Opening required files\n");
        if (open_files (&encInfo))                                     // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* CHECKING CAPACITY */
        printf("INFO: Checking for %s size\n",encInfo.secret_fname);
        if (check_capacity (&encInfo))                                 // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* COPYING IMAGE HEADER*/
        printf("INFO: Copying Image Header\n");
        if (copy_bmp_header (encInfo.fptr_src_image, encInfo.fptr_stego_image))  // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* ENCODING MAGIC STRING */
        printf("INFO: Encoding Magic String Signature\n");
        if (encode_magic_string (MAGIC_STRING, &encInfo))              // on failure it will give 0 ie e_failure
            return 0;
        else {
            printf(MAGENTA"INFO: Magic String is : %s\n"RESET,MAGIC_STRING);
            printf("INFO: Done\n");
        }

        /* ENCODING FILE EXTENSION SIZE */
        printf("INFO: Encoding %s File Extension Size\n",encInfo.secret_fname);
        if (encode_secret_file_extn_size(&encInfo))                    // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* ENCODING FILE EXTENSION */
        printf("INFO: Encoding %s File Extension\n",encInfo.secret_fname);
        if (encode_secret_file_extn(&encInfo))                         // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* ENCODING FILE SIZE */
        printf("INFO: Encoding %s File Size\n",encInfo.secret_fname);
        // rewind(encInfo.fptr_secret);
        if (encode_secret_file_size(encInfo.size_secret_file, &encInfo))  // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* ENCODING FILE DATA */
        printf("INFO: Encoding %s File Data\n",encInfo.secret_fname);
        // rewind (encInfo.fptr_secret);
        if (encode_data_to_image (encInfo.fptr_secret, &encInfo))      // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* COPING REMAINING DATA */
        printf("INFO: Copy Left Over Data\n");
         if (copy_remaining_img_data (encInfo.fptr_src_image, encInfo.fptr_stego_image))  // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* ENCODING OPERATION COMPLETED */
        printf(GREEN"INFO: ##  Encoding Done Successfully ##\n\n"RESET);

        fclose(encInfo.fptr_src_image);                                // closing source file 
        fclose(encInfo.fptr_secret);                                   // closing secret file
        fclose(encInfo.fptr_stego_image);                              // closing output file
    }

    /////*  DECODING OPERATION *//////
    else if (operation && argc > 2)
    {
        printf(CYAN"\nINFO: ## Decoding Procedure Started ##\n"RESET);

        /* READ & VALIDATION */
        if(read_and_validate_decode_args(&decInfo, argv)) {
            printf(RED"ERROR: failed to read/validate.\n"RESET);
            return 0;
        }
        
        /* FILE OPENING */
        printf("INFO: Opening required files\n");
        if (decode_open_files(&decInfo))                                   // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* DECODING MAGIC STRING */
        printf("INFO: Decoding Magic String Signature\n");
        char magic[30];
        printf(MAGENTA"Enter MAGIC_STRING : ");
        scanf(" %s",magic);
        printf(RESET);
        if (decode_magic_string (&decInfo, magic))                     // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* DEDCODING OUTPUT FILE EXTENSION SIZE */
        printf("INFO: Decoding Output File Extension\n");
        if (decode_file_extn_size (&decInfo))                          // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* DEDCODING OUTPUT FILE EXTENSION SIZE */
        if (decode_file_extn (&decInfo, argv))                         // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done. Opened all required files\n");

        /* DECODING OUTPUT FILE SIZE */
        printf("INFO: Decoding %s File Size\n",decInfo.output_fname);
        if (decode_secret_data_size (&decInfo))                        // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* DECODING SECRET DATA */
        printf("INFO: Decoding %s File Data\n",decInfo.output_fname);
        if (decode_data_from_image (&decInfo, decInfo.output_fsize))   // on failure it will give 0 ie e_failure
            return 0;
        else
            printf("INFO: Done\n");

        /* DECODING OPERATION COMPLETED */
        printf(GREEN"INFO: ## Decoding Done Successfully ##\n\n"RESET);

        fclose(decInfo.fptr_output);                                   // closing output file 
        fclose(decInfo.fptr_stego_image);                              // closing stego file
    }
    else
    {
        printf(RED"Error: Insufficient arguments passed.\n"RESET);
        printf(CYAN"Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
        printf("Decoding: ./a.out -d <.bmp file> [output file]\n"RESET);
        return 0;
    }
    return 0;
}

/* CHECHING OPERATION TYPE */
OperationType check_operation_type(char *argv[])
{
    if (strcmp("-e", argv[1]) == 0)                                    // check for encode operation
        return e_encode;
    else if (strcmp("-d", argv[1]) == 0)                               // check for decode operation
        return e_decode;
    else 
        return e_unsupported;                                          
}
