#include <stdio.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // step 1 -> argv[2] must be .bmp
    char *dot = strrchr(argv[2], '.');
    if (dot == NULL || strcmp(dot, ".bmp") != 0)
    {
        printf("ERROR: Stego image must be a .bmp file\n");
        return e_failure;
    }
    decInfo->stego_image_fname = argv[2];

    // step 2 -> argv[3] optional output name
    if (argv[3] != NULL)
    {
        strcpy(decInfo->output_fname, argv[3]);

        // if user typed an extension, remove it (we add the real one later)
        char *d = strrchr(decInfo->output_fname, '.');
        if (d != NULL)
            *d = '\0';
    }
    else
    {
        strcpy(decInfo->output_fname, "decoded");
    }

    return e_success;
}

Status open_stego_file(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;
}

Status skip_bmp_header(FILE *fptr_stego_image)
{
    fseek(fptr_stego_image, 54, SEEK_SET);   // pixels start after 54 bytes
    return e_success;
}

Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char buffer[8];

    for (int i = 0; i < strlen(magic_string); i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        if (decode_byte_from_lsb(buffer) != magic_string[i])
            return e_failure;          // magic doesn't match -> no secret here
    }
    return e_success;
}

Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo)
{
    char buffer[32];

    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    *size = decode_size_from_lsb(buffer);

    if (*size < 0 || *size > 4)        // extn[5] can hold only 4 chars
        return e_failure;
    return e_success;
}

Status decode_secret_file_extn(int extn_size, DecodeInfo *decInfo)
{
    char buffer[8];

    for (int i = 0; i < extn_size; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        decInfo->extn_output_file[i] = decode_byte_from_lsb(buffer);
    }
    decInfo->extn_output_file[extn_size] = '\0';

    // now we know the extension: build final name and open output file
    strcat(decInfo->output_fname, decInfo->extn_output_file);
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");
    if (decInfo->fptr_output == NULL)
    {
        perror("fopen");
        return e_failure;
    }
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];

    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    decInfo->size_output_file = decode_size_from_lsb(buffer);
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;

    for (long i = 0; i < decInfo->size_output_file; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        ch = decode_byte_from_lsb(buffer);
        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }
    return e_success;
}

char decode_byte_from_lsb(char *image_buffer)
{
    char ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch = ch | ((image_buffer[i] & 1) << i);   // take LSB, put at bit i
    }
    return ch;
}

int decode_size_from_lsb(char *image_buffer)
{
    int num = 0;
    for (int i = 0; i < 32; i++)
    {
        num = num | ((image_buffer[i] & 1) << i);
    }
    return num;
}

Status do_decoding(DecodeInfo *decInfo)
{
    int extn_size;

    if (open_stego_file(decInfo) == e_failure)
    {
        printf("ERROR: Opening stego image failed\n");
        return e_failure;
    }
    printf("INFO: Stego image opened\n");

    skip_bmp_header(decInfo->fptr_stego_image);
    printf("INFO: BMP header skipped\n");

    if (decode_magic_string(MAGIC_STRING, decInfo) == e_failure)
    {
        printf("ERROR: Magic string not found. This image has no secret\n");
        return e_failure;
    }
    printf("INFO: Magic string found\n");

    if (decode_secret_file_extn_size(&extn_size, decInfo) == e_failure)
    {
        printf("ERROR: Invalid extension size\n");
        return e_failure;
    }

    if (decode_secret_file_extn(extn_size, decInfo) == e_failure)
    {
        printf("ERROR: Decoding extension failed\n");
        return e_failure;
    }
    printf("INFO: Extension decoded: %s\n", decInfo->extn_output_file);

    decode_secret_file_size(decInfo);
    printf("INFO: Secret size decoded: %ld bytes\n", decInfo->size_output_file);

    decode_secret_file_data(decInfo);
    printf("INFO: Secret saved to %s\n", decInfo->output_fname);

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);

    return e_success;
}
