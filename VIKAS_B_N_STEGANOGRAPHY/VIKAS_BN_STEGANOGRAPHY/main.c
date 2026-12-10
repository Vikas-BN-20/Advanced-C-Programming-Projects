
/* 

NAME : VIKAS B N 
DATE : 20/10/2026 TO 27/10/2026
PROJECT 3 : Steganography using LSB technique
DESCRIPTION : This is a C program that implements a simple steganography technique to hide and retrieve secret data within BMP images. 
              The program supports both encoding (hiding) and decoding (retrieving) operations. 
              It uses the least significant bit (LSB) method to embed the secret data into the pixel values of the BMP image.

*/




#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("Usage:\n");
        printf("  Encode: %s -e <source.bmp> <secret_file> [output.bmp]\n", argv[0]);
        printf("  Decode: %s -d <stego.bmp> [output_name]\n", argv[0]);
        return 1;
    }

    OperationType op = check_operation_type(argv[1]);

    if (op == e_encode)
    {
        if (argc < 4)
        {
            printf("Usage: %s -e <source.bmp> <secret_file> [output.bmp]\n", argv[0]);
            return 1;
        }

        EncodeInfo encInfo;

        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("ERROR: Invalid arguments\n");
            return 1;
        }
        printf("INFO: Arguments validated\n");

        if (do_encoding(&encInfo) == e_failure)
        {
            printf("ERROR: Encoding failed\n");
            return 1;
        }
        printf("INFO: Encoding completed successfully\n");
    }
    else if (op == e_decode)
    {
        DecodeInfo decInfo;

        if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("ERROR: Invalid arguments\n");
            return 1;
        }
        printf("INFO: Arguments validated\n");

        if (do_decoding(&decInfo) == e_failure)
        {
            printf("ERROR: Decoding failed\n");
            return 1;
        }
        printf("INFO: Decoding completed successfully\n");
    }
    else
    {
        printf("ERROR: Use -e for encode or -d for decode\n");
        return 1;
    }

    return 0;
}

OperationType check_operation_type(char *symbol)
{
    if (strcmp(symbol, "-e") == 0)
        return e_encode;

    if (strcmp(symbol, "-d") == 0)
        return e_decode;

    return e_unsupported;
}




/* 

gcc main.c encode.c decode.c -o a.out or gcc *.c 

./a.out -e beautiful.bmp secret.txt stego.bmp

./a.out -d stego.bmp

cat decoded.txt 

*/


