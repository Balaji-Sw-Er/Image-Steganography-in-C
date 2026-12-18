#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types


#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 5

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *stego_image_fname;
    FILE *fptr_stego_image;
    int extn_size;
    char extn_secret_file[MAX_FILE_SUFFIX];

    /* Secret File Info */
    char output_fname[30];
    FILE *fptr_output;
    long int file_size;

} DecodeInfo;


/* Encoding function prototype */

/* Check operation type */
OperationType check_operation_type(char *argv[]);



/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);


/* Perform the encoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p */
Status open_filesD(DecodeInfo *decInfo);
/* Get file pointers for o/p files */
Status open_files_output(DecodeInfo *decInfo);

/* Copy bmp image header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* Store Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Encode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);
/* Encode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Encode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Encode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Encode function, which does the real encoding */
Status decode_image_to_data(char *data, int size,DecodeInfo *decInfo);

/* Encode a byte into LSB of image data array */
char decode_lsb_to_byte(char *image_buffer);

/* Encode a size into LSB of image data array*/
int decode_lsb_to_int(char *image_buffer);


#endif
