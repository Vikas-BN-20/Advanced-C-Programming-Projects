#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>

#include "types.h"

/* Structure to store info needed for decoding */
typedef struct _DecodeInfo
{
    /* Stego Image info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output (decoded secret) file info */
    char output_fname[100];     // name without extension, then extension added
    FILE *fptr_output;
    char extn_output_file[5];   // ".txt"
    long size_output_file;

} DecodeInfo;

/* Read and validate decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Open stego image */
Status open_stego_file(DecodeInfo *decInfo);

/* Skip the 54 byte BMP header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* Decode magic string and compare */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Decode extension size */
Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo);

/* Decode extension */
Status decode_secret_file_extn(int extn_size, DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data and write to output file */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Get 1 byte from 8 image bytes */
char decode_byte_from_lsb(char *image_buffer);

/* Get a 32 bit number from 32 image bytes */
int decode_size_from_lsb(char *image_buffer);

#endif
