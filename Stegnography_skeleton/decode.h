#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "common.h"

typedef struct DecodeInfo
{
    char stego_image_fname[30];
    FILE *stego_image_fptr;
    char output_fname[30];
    FILE *secret_fptr;

    char secret_extn[10];
    unsigned long int secret_file_size;

} DecodeInfo;

/* Read and validate Decode args from argv */
Status validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Open image files */
Status open_decode_files(DecodeInfo *decInfo);

/* Skip BMP header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* Decode Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode 1 byte from LSB */
Status decode_byte_from_lsb(char *data, char *buffer_8);

/* Decode 4 bytes from LSB */
Status decode_size_from_lsb(int *data, char *buffer_32);

#endif