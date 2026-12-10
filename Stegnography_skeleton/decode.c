#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "decode.h"

/* Read and validate Decode args from argv */
Status validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (argv[2] != NULL)
    {
        char *ext = strrchr(argv[2], '.');
        if (ext != NULL && strcmp(ext, ".bmp") == 0)
        {
            strcpy(decInfo->stego_image_fname, argv[2]);
        }
        else
        {
            printf("Error: Stego image must be a .bmp file\n");
            return failure;
        }
    }
    else
    {
        printf("Error: Stego image argument missing\n");
        return failure;
    }

    if (argv[3] != NULL)
    {
        strcpy(decInfo->output_fname, argv[3]);
        printf("Output file: %s\n", decInfo->output_fname);
    }
    else
    {
        strcpy(decInfo->output_fname, "output_secret");
        printf("Output file has not mentioned. Creating 'output_secret' as default\n");
    }

    return success;
}

/* Open image files */
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->stego_image_fptr = fopen(decInfo->stego_image_fname, "r");
    if (decInfo->stego_image_fptr == NULL)
    {
        perror("fopen");
        return failure;
    }
    printf("Opened %s\n", decInfo->stego_image_fname);
    return success;
}

/* Skip bmp header */
Status skip_bmp_header(FILE *fptr_stego_image)
{
    if (fseek(fptr_stego_image, 54, SEEK_SET) != 0)
    {
        return failure;
    }
    return success;
}


Status decode_byte_from_lsb(char *data, char *buffer_8)
{
    *data = 0;
    for (int i = 0; i < 8; i++)
    {
        *data = (*data << 1) | (buffer_8[i] & 1);
    }
    return success;
}

/* Decode 4 bytes from LSB */
Status decode_size_from_lsb(int *data, char *buffer_32)
{
    *data = 0;
    for (int i = 0; i < 32; i++)
    {
        *data = (*data << 1) | (buffer_32[i] & 1);
    }
    return success;
}

/* Decode magic string */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    int len = strlen(magic_string);
    char buffer_8[8];
    char ch;

    for (int i = 0; i < len; i++)
    {
        if (fread(buffer_8, 1, 8, decInfo->stego_image_fptr) != 8)
        {
            return failure;
        }
        decode_byte_from_lsb(&ch, buffer_8);
        if (ch != magic_string[i])
        {
            return failure;
        }
    }
    return success;
}

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer_32[32];
    int extn_size;

    if (fread(buffer_32, 1, 32, decInfo->stego_image_fptr) != 32)
    {
        return failure;
    }
    decode_size_from_lsb(&extn_size, buffer_32);

    char buffer_8[8];
    for (int i = 0; i < extn_size; i++)
    {
        if (fread(buffer_8, 1, 8, decInfo->stego_image_fptr) != 8)
        {
            return failure;
        }
        decode_byte_from_lsb(&decInfo->secret_extn[i], buffer_8);
    }
    decInfo->secret_extn[extn_size] = '\0';
    strcat(decInfo->output_fname, decInfo->secret_extn);

    return success;
}

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer_32[32];
    int file_size;

    if (fread(buffer_32, 1, 32, decInfo->stego_image_fptr) != 32)
    {
        return failure;
    }
    decode_size_from_lsb(&file_size, buffer_32);
    decInfo->secret_file_size = file_size;

    return success;
}

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    decInfo->secret_fptr = fopen(decInfo->output_fname, "w");
    if (decInfo->secret_fptr == NULL)
    {
        perror("fopen");
        return failure;
    }

    char buffer_8[8];
    char ch;
    for (unsigned long i = 0; i < decInfo->secret_file_size; i++)
    {
        if (fread(buffer_8, 1, 8, decInfo->stego_image_fptr) != 8)
        {
            fclose(decInfo->secret_fptr);
            return failure;
        }
        decode_byte_from_lsb(&ch, buffer_8);
        fputc(ch, decInfo->secret_fptr);
    }

    fclose(decInfo->secret_fptr);
    return success;
}

/* Do decoding */
Status do_decoding(DecodeInfo *decInfo)
{
    if (open_decode_files(decInfo) == failure)
    {
        return failure;
    }

    if (skip_bmp_header(decInfo->stego_image_fptr) == failure)
    {
        return failure;
    }

    printf("Decoding Magic String Signature...\n");
    if (decode_magic_string(MAGIC_STRING, decInfo) == failure)
    {
        printf("ERROR: Magic string mismatch\n");
        return failure;
    }
    printf("Done\n");

    printf("Decoding secret file extension...\n");
    if (decode_secret_file_extn(decInfo) == failure)
    {
        return failure;
    }
    printf("Done\n");

    printf("Decoding secret file size...\n");
    if (decode_secret_file_size(decInfo) == failure)
    {
        return failure;
    }
    printf("Done\n");

    printf("Decoding secret file data...\n");
    if (decode_secret_file_data(decInfo) == failure)
    {
        return failure;
    }
    printf("Done\n");

    //printf("## Decoding Done Successfully ##\n");

    if (decInfo->stego_image_fptr)
    {
        fclose(decInfo->stego_image_fptr);
    }

    return success;
}