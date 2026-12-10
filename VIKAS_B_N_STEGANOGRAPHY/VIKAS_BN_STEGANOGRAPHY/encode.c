#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    // go to end, ask position (= size), come back to start
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);
    return size;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // step 1 -> argv[2] must end with .bmp
    char *dot = strrchr(argv[2], '.');
    if (dot == NULL || strcmp(dot, ".bmp") != 0)
    {
        printf("ERROR: Source image must be a .bmp file\n");
        return e_failure;
    }
    encInfo->src_image_fname = argv[2];

    // step 2 -> argv[3] must have an extension (max 4 chars like .txt, .c, .sh)
    dot = strrchr(argv[3], '.');
    if (dot == NULL || strlen(dot) > 4)
    {
        printf("ERROR: Secret file needs an extension (max 4 chars, e.g. .txt)\n");
        return e_failure;
    }
    encInfo->secret_fname = argv[3];
    strcpy(encInfo->extn_secret_file, dot);   // store ".txt"

    // step 3 -> argv[4] optional
    if (argv[4] != NULL)
    {
        dot = strrchr(argv[4], '.');
        if (dot == NULL || strcmp(dot, ".bmp") != 0)
        {
            printf("ERROR: Output image must be a .bmp file\n");
            return e_failure;
        }
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);
        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);
        return e_failure;
    }

    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    // step 1
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    // step 2
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    // secret_data[] in the structure holds only 100 bytes
    if (encInfo->size_secret_file > sizeof(encInfo->secret_data))
    {
        printf("ERROR: Secret file too big (max %lu bytes)\n", sizeof(encInfo->secret_data));
        return e_failure;
    }

    // step 3
    uint needed = 16 + 32 + (strlen(encInfo->extn_secret_file) * 8) + 32 + (encInfo->size_secret_file * 8);
    if (encInfo->image_capacity > needed)
        return e_success;

    return e_failure;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];

    rewind(fptr_src_image);
    fread(header, 54, 1, fptr_src_image);
    fwrite(header, 54, 1, fptr_dest_image);

    return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char buffer[8];

    for (int i = 0; i < strlen(magic_string); i++)
    {
        fread(buffer, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i], buffer);
        fwrite(buffer, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}

Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buffer[32];

    fread(buffer, 32, 1, encInfo->fptr_src_image);
    encode_size_to_lsb(size, buffer);
    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);

    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buffer[8];

    for (int i = 0; i < strlen(file_extn); i++)
    {
        fread(buffer, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i], buffer);
        fwrite(buffer, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];

    fread(buffer, 32, 1, encInfo->fptr_src_image);
    encode_size_to_lsb(file_size, buffer);
    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer[8];

    // Move pointer to beginning of secret file
    rewind(encInfo->fptr_secret);

    // step 1 -> read whole secret into secret_data
    fread(encInfo->secret_data, encInfo->size_secret_file, 1, encInfo->fptr_secret);

    for (int i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(buffer, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(encInfo->secret_data[i], buffer);
        fwrite(buffer, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    while(fread(&ch, 1, 1, fptr_src) == 1)   // Read remaining bytes
    {
        fwrite(&ch, 1, 1, fptr_dest);       // Write to destination
    }

    if(ftell(fptr_src) == ftell(fptr_dest))  // Check if both pointers match
    {
        return e_success;
    }
    return e_failure;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        int bit = (data >> i) & 1;                        // get i-th bit of data
        image_buffer[i] = (image_buffer[i] & ~1) | bit;   // clear LSB, put bit
    }
    return e_success;
}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    for (int i = 0; i < 32; i++)
    {
        int bit = (size >> i) & 1;
        imageBuffer[i] = (imageBuffer[i] & ~1) | bit;
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    // step 1
    if (open_files(encInfo) == e_failure)
    {
        printf("ERROR: Opening files failed\n");
        return e_failure;
    }
    printf("INFO: Files opened successfully\n");

    // step 2
    if (check_capacity(encInfo) == e_failure)
    {
        printf("ERROR: Image does not have enough capacity\n");
        return e_failure;
    }
    printf("INFO: Capacity check passed\n");

    // step 3
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Header copy failed\n");
        return e_failure;
    }
    printf("INFO: BMP header copied\n");

    // step 4 to 8
    encode_magic_string(MAGIC_STRING, encInfo);
    encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo);
    encode_secret_file_extn(encInfo->extn_secret_file, encInfo);
    encode_secret_file_size(encInfo->size_secret_file, encInfo);
    encode_secret_file_data(encInfo);
    printf("INFO: Secret data encoded\n");

    // step 9
    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Copying remaining data failed\n");
        return e_failure;
    }
    printf("INFO: Remaining image data copied\n");

    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    return e_success;
}
