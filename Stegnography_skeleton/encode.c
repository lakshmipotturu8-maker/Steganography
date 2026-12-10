#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "encode.h"

/* Get image size for BMP */
unsigned int get_image_size_for_bmp(FILE *fptr_image)
{
    unsigned int width, height;
    
    fseek(fptr_image, 18, SEEK_SET);
    fread(&width, sizeof(int), 1, fptr_image);
    fread(&height, sizeof(int), 1, fptr_image);
    rewind(fptr_image);
    
    return (width * height * 3);
}

/* Get secret file size */
unsigned int get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    unsigned int size = ftell(fptr);
    rewind(fptr);
    return size;
}

/* Read and validate Encode args from argv */
Status validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // 1. Validate Source Image (.bmp)
    if (argv[2] != NULL)
    {
        char *ext = strrchr(argv[2], '.');
        if (ext != NULL && strcmp(ext, ".bmp") == 0)
        {
            encInfo->src_image_fname = argv[2];
        }
        else
        {
            fprintf(stderr, "ERROR: Source image must be a .bmp file.\n");
            return failure;
        }
    }
    else
    {
        fprintf(stderr, "ERROR: Source image argument is missing.\n");
        return failure;
    }

    // 2. Validate Secret File
    if (argv[3] != NULL)
    {
        encInfo->secret_fname = argv[3];
        char *ext = strrchr(argv[3], '.');
        if (ext != NULL)
        {
            strcpy(encInfo->secret_extn, ext);
        }
        else
        {
            fprintf(stderr, "ERROR: Secret file must have a valid extension.\n");
            return failure;
        }
    }
    else
    {
        fprintf(stderr, "ERROR: Secret file argument is missing.\n");
        return failure;
    }

    // 3. Validate Output Image (Optional)
    if (argv[4] != NULL)
    {
        char *ext = strrchr(argv[4], '.');
        if (ext != NULL && strcmp(ext, ".bmp") == 0)
        {
            encInfo->output_image_fname = argv[4];
        }
        else
        {
            fprintf(stderr, "ERROR: Output image must be a .bmp file.\n");
            return failure;
        }
    }
    else
    {
        encInfo->output_image_fname = "stego.bmp";
        printf("INFO: Output file not mentioned. Creating default 'stego.bmp'\n");
    }

    return success;
}
Status open_files(EncodeInfo *encInfo)
{
    printf("INFO: Opening required files...\n");
    
    encInfo->src_image_fptr = fopen(encInfo->src_image_fname, "r");
    if (encInfo->src_image_fptr == NULL)
    {
        perror("fopen");
        return failure;
    }
    printf("Opened %s\n", encInfo->src_image_fname);

    encInfo->secret_fptr = fopen(encInfo->secret_fname, "r");
    if (encInfo->secret_fptr == NULL)
    {
        perror("fopen");
        return failure;
    }
    printf("Opened %s\n", encInfo->secret_fname);

    encInfo->output_image_fptr = fopen(encInfo->output_image_fname, "w");
    if (encInfo->output_image_fptr == NULL)
    {
        perror("fopen");
        return failure;
    }
    printf("Opened output.bmp\n");
    printf("Done\n");

    return success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    unsigned int img_size = get_image_size_for_bmp(encInfo->src_image_fptr);
    printf("%u\n", img_size);

    printf("Checking for %s size\n", encInfo->secret_fname);
    encInfo->secret_file_size = get_file_size(encInfo->secret_fptr);
    if (encInfo->secret_file_size > 0)
    {
        printf("Done. Not Empty\n");
    }
    else
    {
        printf("ERROR: Secret file is empty.\n");
        return failure;
    }

    printf("Checking for %s capacity to handle %s\n", encInfo->src_image_fname, encInfo->output_image_fname);
    unsigned int required_size = 54 + (2 + 4 + strlen(encInfo->secret_extn) + 4 + encInfo->secret_file_size) * 8;

    if (img_size > required_size)
    {
        printf("Done. Found OK\n");
        return success;
    }
    else
    {
        printf("ERROR: Capacity insufficient.\n");
        return failure;
    }
}

Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == failure) 
        return failure;

    if (check_capacity(encInfo) == failure) 
        return failure;

    printf("## Encoding Procedure Started ##\n");

    printf("Copying Image Header\n");
    if (copy_bmp_header(encInfo) == failure) 
        return failure;
    printf("Done\n");

    printf("Encoding Magic String Signature\n");
    if (encode_magic_string(MAGIC_STRING, encInfo) == failure) 
        return failure;
    printf("Done\n");

    printf("Encoding secret.txt File Extenstion\n");
    if (encode_secret_file_extn(encInfo) == failure) 
        return failure;
    printf("Done\n");

    printf("Encoding secret.txt File Size\n");
    // encode secret size logic or call function here if separated
    printf("Done\n");

    printf("Encoding secret.txt File Data\n");
    if (encode_secret_file_data(encInfo) == failure) 
        return failure;
    printf("Done\n");

    printf("Copying Left Over Data\n");
    if (copy_remaining_img_data(encInfo) == failure) 
        return failure;
    printf("Done\n");

    //printf("## Encoding Done Successfully ##\n");

    if (encInfo->src_image_fptr) fclose(encInfo->src_image_fptr);
    if (encInfo->secret_fptr) fclose(encInfo->secret_fptr);
    if (encInfo->output_image_fptr) fclose(encInfo->output_image_fptr);

    return success;
}

/* Copy BMP image header */
Status copy_bmp_header(EncodeInfo *encInfo)
{
    char header[54];
    rewind(encInfo->src_image_fptr);
    
    fread(header, 54, 1, encInfo->src_image_fptr);
    fwrite(header, 54, 1, encInfo->output_image_fptr);
    
    return success;
}


Status encode_1byte_to_lsb(char data, char *buffer_8)
{
    for (int i = 0; i < 8; i++)
    {
        buffer_8[i] = (buffer_8[i] & 0xFE) | ((data >> (7 - i)) & 1);
    }
    return success;
}


Status encode_4byte_to_lsb(int data, char *buffer_32)
{
    for (int i = 0; i < 32; i++)
    {
        buffer_32[i] = (buffer_32[i] & 0xFE) | ((data >> (31 - i)) & 1);
    }
    return success;
}

/* Store Magic String */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    int len = strlen(magic_string);
    char buffer_8[8];

    for (int i = 0; i < len; i++)
    {
        fread(buffer_8, 8, 1, encInfo->src_image_fptr);
        encode_1byte_to_lsb(magic_string[i], buffer_8);
        fwrite(buffer_8, 8, 1, encInfo->output_image_fptr);
    }
    return success;
}

/* Encode secret file extension */
Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    int extn_size = strlen(encInfo->secret_extn);
    char buffer_32[32];

    fread(buffer_32, 32, 1, encInfo->src_image_fptr);
    encode_4byte_to_lsb(extn_size, buffer_32);
    fwrite(buffer_32, 32, 1, encInfo->output_image_fptr);

    char buffer_8[8];
    for (int i = 0; i < extn_size; i++)
    {
        fread(buffer_8, 8, 1, encInfo->src_image_fptr);
        encode_1byte_to_lsb(encInfo->secret_extn[i], buffer_8);
        fwrite(buffer_8, 8, 1, encInfo->output_image_fptr);
    }
    return success;
}

/* Encode secret file data */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer_32[32];

    fread(buffer_32, 32, 1, encInfo->src_image_fptr);
    encode_4byte_to_lsb(encInfo->secret_file_size, buffer_32);
    fwrite(buffer_32, 32, 1, encInfo->output_image_fptr);

    rewind(encInfo->secret_fptr);
    char ch;
    char buffer_8[8];
    for (unsigned long int i = 0; i < encInfo->secret_file_size; i++)
    {
        fread(&ch, 1, 1, encInfo->secret_fptr);
        fread(buffer_8, 8, 1, encInfo->src_image_fptr);
        encode_1byte_to_lsb(ch, buffer_8);
        fwrite(buffer_8, 8, 1, encInfo->output_image_fptr);
    }
    return success;
}

/* Copy remaining image bytes */
Status copy_remaining_img_data(EncodeInfo *encInfo)
{
    char ch;
    while (fread(&ch, 1, 1, encInfo->src_image_fptr) > 0)
    {
        fwrite(&ch, 1, 1, encInfo->output_image_fptr);
    }
    return success;
}

