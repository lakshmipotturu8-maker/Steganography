#include <stdio.h>
#include <string.h>
#include "common.h"
#include "encode.h"
#include "decode.h"

Opr_type check_operation(char *option)
{
    if (strcmp(option, "-e") == 0)
    {
        return encode;
    }
    else if (strcmp(option, "-d") == 0)
    {
        return decode;
    }
    return unsupported;
}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        fprintf(stderr, "ERROR: Insufficient arguments.\n");
        fprintf(stderr, "Usage for Encoding: ./stego -e <source.bmp> <secret.txt> [output.bmp]\n");
        fprintf(stderr, "Usage for Decoding: ./stego -d <stego.bmp> [output_file]\n");
        return 1;
    }

    Opr_type opr = check_operation(argv[1]);

    if (opr == encode)
    {
        if (argc < 4)
        {
            fprintf(stderr, "ERROR: Invalid argument count for encoding.\n");
            return 1;
        }
        EncodeInfo encInfo;
        if (validate_encode_args(argv, &encInfo) == success)
        {
            if (do_encoding(&encInfo) == success)
            {
                printf("## Encoding Done Successfully ##\n");
            }
            else
            {
                fprintf(stderr, "ERROR: Encoding failed.\n");
                return 1;
            }
        }
    }
    else if (opr == decode)
    {
        DecodeInfo decInfo;
        if (validate_decode_args(argv, &decInfo) == success)
        {
            if (do_decoding(&decInfo) == success)
            {
                printf("## Decoding Done Successfully ##\n");
            }
            else
            {
                fprintf(stderr, "ERROR: Decoding failed.\n");
                return 1;
            }
        }
    }
    else
    {
        fprintf(stderr, "ERROR: Unsupported operation. Use '-e' for encoding and '-d' for decoding.\n");
        return 1;
    }

    return 0;
}