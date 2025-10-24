#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Read and validate decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(argv[2] == NULL)
    {
        printf("ERROR: Please provide stego image name\n");
        return e_failure;
    }
    
    if(strstr(argv[2], ".bmp") == NULL)
    {
        printf("ERROR: Stego image should be .bmp file\n");
        return e_failure;
    }
    
    decInfo->stego_image_fname = argv[2];
    decInfo->output_fname = argv[3]; // Can be NULL, will handle in open_files
    
    return e_success;
}

/* Open files for decoding */
Status open_decode_files(DecodeInfo *decInfo)
{
    // Open stego image file in binary mode
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if(decInfo->fptr_stego_image == NULL)
    {
        printf("ERROR: Unable to open stego image file\n");
        return e_failure;
    }
    
    // Set default output file name if not provided
    if(decInfo->output_fname == NULL)
    {
        decInfo->output_fname = "decoded_secret.txt";
    }
    
    // Open output file in text mode
    decInfo->fptr_output = fopen(decInfo->output_fname, "w");
    if(decInfo->fptr_output == NULL)
    {
        printf("ERROR: Unable to open output file\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }
    
    return e_success;
}

/* Decode a byte from LSB of image bytes */
char decode_byte_from_lsb(char *image_buffer)
{
    char data = 0;
    for(int i = 0; i < 8; i++)
    {
        data = (data << 1) | (image_buffer[i] & 1);
    }
    return data;
}

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_string[3];
    
    for(int i = 0; i < strlen(MAGIC_STRING); i++)
    {
        char image_buffer[8];
        fread(image_buffer, 1, 8, decInfo->fptr_stego_image);
        magic_string[i] = decode_byte_from_lsb(image_buffer);
    
    }
    magic_string[2] = '\0';
    
    
    
    if(strcmp(magic_string, MAGIC_STRING) != 0)
    {
        printf("ERROR: Invalid magic string. Not a stego image\n");
        return e_failure;
    }
    
    return e_success;
}

/* Decode file extension size */
Status decode_file_extn_size(DecodeInfo *decInfo)
{
    char image_buffer[8];
    fread(image_buffer, 1, 8, decInfo->fptr_stego_image);
    decInfo->extn_size = decode_byte_from_lsb(image_buffer);
    
    return e_success;
}

/* Decode file extension */
Status decode_file_extn(DecodeInfo *decInfo)
{
    char extn[5];  // Static array to store ".txt" and null terminator
    
    for(int i = 0; i < decInfo->extn_size; i++)
    {
        char image_buffer[8];
        fread(image_buffer, 1, 8, decInfo->fptr_stego_image);
        extn[i] = decode_byte_from_lsb(image_buffer);
    }
    extn[decInfo->extn_size] = '\0';
    
    if(strcmp(extn, ".txt") != 0)
    {
        printf("ERROR: Invalid file extension\n");
        return e_failure;
    }
    
    return e_success;
}

/* Decode file size */
Status decode_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    fread(image_buffer, 1, 32, decInfo->fptr_stego_image);
    
    uint file_size = 0;
    for(int i = 0; i < 32; i++)
    {
        file_size = (file_size << 1) | (image_buffer[i] & 1);
    }
    
    decInfo->secret_file_size = file_size;
    return e_success;
}

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    for(uint i = 0; i < decInfo->secret_file_size; i++)
    {
        char image_buffer[8];
        fread(image_buffer, 1, 8, decInfo->fptr_stego_image);
        char ch = decode_byte_from_lsb(image_buffer);
        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }
    
    return e_success;
}

/* Do decoding */
Status do_decoding(DecodeInfo *decInfo)
{
    printf("INFO: ## Decoding Process Started ##\n");
    
    // Open files
    if(open_decode_files(decInfo) == e_failure)
    {
        printf("ERROR: Opening files failed\n");
        return e_failure;
    }
    printf("INFO: Opened files successfully\n");
    
    // Skip BMP header
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);
    
    // Decode magic string
    if(decode_magic_string(decInfo) == e_failure)
    {
        printf("ERROR: Magic string decoding failed\n");
        return e_failure;
    }
    printf("INFO: Magic string decoded successfully\n");
    
    // Decode file extension size
    if(decode_file_extn_size(decInfo) == e_failure)
    {
        printf("ERROR: Extension size decoding failed\n");
        return e_failure;
    }
    printf("INFO: Extension size decoded successfully\n");
    
    // Decode file extension
    if(decode_file_extn(decInfo) == e_failure)
    {
        printf("ERROR: Extension decoding failed\n");
        return e_failure;
    }
    printf("INFO: Extension decoded successfully\n");
    
    // Decode file size
    if(decode_file_size(decInfo) == e_failure)
    {
        printf("ERROR: File size decoding failed\n");
        return e_failure;
    }
    printf("INFO: File size decoded successfully\n");
    
    // Decode secret file data
    if(decode_secret_file_data(decInfo) == e_failure)
    {
        printf("ERROR: Secret data decoding failed\n");
        return e_failure;
    }
    printf("INFO: Secret data decoded successfully\n");
    
    
    printf("INFO: ## Decoding Process Completed ##\n");
    return e_success;
}