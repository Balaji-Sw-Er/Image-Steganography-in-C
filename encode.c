#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "common.h"
/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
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
    //to get the position of EOF
    fseek(fptr,0,SEEK_END);
    return ftell(fptr);
}


/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    // No failure return e_success
    return e_success;
}

//check capacity of the .bmp file
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image); 
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    //check whether the image has enough capacity to encode a datas of secret information
    if(encInfo->image_capacity > (54 + (2 + 4 + 4 + encInfo->size_secret_file)*8 ) )
        return e_success;
    else
    {
        return e_failure;
    }
    return e_success;
}

//Function to copy BMP header to the stego.BMP
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    fseek(fptr_src_image,0,SEEK_SET);
    char str[54];  
    fread(str,54,1,fptr_src_image);  //read 54 bytes from beautiful.bmp to local variable
    fwrite(str,54,1,fptr_dest_image); //write those 54 bytes header to stego.bmp from local variable
    return e_success;
}

//Funtion to encode Magic string
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    encode_data_to_image(MAGIC_STRING,2,encInfo);
    return e_success;
}

//Function to encode data to image
Status encode_data_to_image(char *data,int size,EncodeInfo *encInfo)
{
    //logic to encode data into the image
    char image_buffer[8]; 
    for(int i = 0;i < size;i++)
    {
        fread(image_buffer,8,1,encInfo->fptr_src_image); //read the data character by character
        encode_byte_to_lsb(data[i],image_buffer); //encode each character 
        fwrite(image_buffer,8,1,encInfo->fptr_stego_image); //write those encoded data into the stego.bmp
    }
    return e_success;
}

//Function to encode byte to lsb
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    //Logic to encode byte to lsb
    for(int i = 0;i < 8;i++)
    {
        image_buffer[i] = ((image_buffer[i]  & (0xFE)) | (data >> (7 - i) & 1));

    }
    return e_success;
}

//Function to enocde size to lsb
Status encode_size_to_lsb(int data, char *image_buffer)
{
    for(int i = 0;i < 32;i++)
    {
        image_buffer[i] = ((image_buffer[i]  & (0xFE)) | (data >> (31 - i) & 1));

    }
    return e_success;
}

Status encode_secret_file_extn_size(int extn_size, EncodeInfo *encInfo)
{
    //encode the extn size into stego.bmp
    char buffer[32];

    //read 32 bytes from beautiful.bmp
    fread(buffer,32,1,encInfo -> fptr_src_image);

    //encode the extn size into the buffer
    encode_size_to_lsb(extn_size,buffer);

    //write the encoded data into stego.bmp
    fwrite(buffer,32,1,encInfo -> fptr_stego_image);
    return e_success;
}

// 
Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
    encode_data_to_image(file_extn , strlen(file_extn),encInfo);
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];

    //read 32 bytes from beautiful.bmp
    fread(buffer,32,1,encInfo -> fptr_src_image);

    //encode the extn size into the buffer
    encode_size_to_lsb(file_size,buffer);

    //write the encoded data into stego.bmp
    fwrite(buffer,32,1,encInfo -> fptr_stego_image);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    //keep the secret file in starting position of file
    rewind(encInfo->fptr_secret);

    printf("Size -> %ld\n",encInfo->size_secret_file);
    //run the loop for secret file size times
    for(int i = 0; i < encInfo->size_secret_file;i++)
    {
        //read 1 byte of secret data
        fread(&ch,1,1,encInfo->fptr_secret);

        //encode the 1 byte secret data from src to dest file
        encode_data_to_image(&ch,1,encInfo);
    }
    return e_success;
    
}

//Funtion to copy the remaining data to the stego.bmp file
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    //logic to copy remaining data till EOF
    char ch;
    while (fread(&ch,1,1,fptr_src) > 0)
    {
        fwrite(&ch,1,1,fptr_dest);
    }
    return e_success;
}



//Function to check operation type (encode or decode)
OperationType check_operation_type(char *argv[])
{ 
    if(strcmp(argv[1],"-e") == 0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }

}

//Funtion to read and validate encode arguments
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //if the third argument contains .bmp extension file, insist it into the structure member src_image_fname
    if(strcmp(strchr(argv[2],'.'),".bmp")== 0)
    {
        encInfo->src_image_fname = argv[2];
        
    }
    else
    {
    
        return e_failure;

    }

    //if the fourth argument contains .txt extension file, insist it into the structure member secret_fname
    if(strcmp(strchr(argv[3],'.'),".txt")== 0)
    {
        encInfo->secret_fname = argv[3];
    }
    else
    {
        return e_failure;

    }

    //if the fifth argument points to NULL, hardcode the file name into the structure member stego_image_fname
    if(argv[4] == NULL)
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    
    else
    {
        encInfo->stego_image_fname = argv[4];
    }
    return e_success;
}

//Funtion to do encoding to the datas
Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_success)
    {
        printf("Opened files successfully\n");
    }
    else
    {
        printf("Failed to open files\n");
        return e_failure;
    }

    //check if beautiful.bmp is sufficient
    if(check_capacity(encInfo) == e_success)
    {
        printf("capacity is sufficient\n");
        printf("\"%s\" is suitable for encoding\n",encInfo -> src_image_fname);
    }
    else
    {
        printf("Capacity is not sufficient\n");
        printf("\"%s\" is not suitable for encoding\n",encInfo -> src_image_fname);
        return e_failure;
    }

    if(copy_bmp_header(encInfo -> fptr_src_image,encInfo->fptr_stego_image) == e_success)
        printf("Copied header successfully\n");
    else
    {
        printf("Failed to copy bmp header\n");
        return e_failure;
    }
    if(encode_magic_string(MAGIC_STRING,encInfo) == e_success)
    {
        printf("Encoding Magic String Successfully\n");
    }
    else
    {
    
        return e_failure;
    }

    //encode the secret file extension size
    char *extn = strstr(encInfo->secret_fname , ".");
    printf("extn len => %ld\n",strlen(extn));
    if(encode_secret_file_extn_size(strlen(extn),encInfo) == e_success)
    {
        printf("Encoding Secret File Exntension Size Successfully\n");
    }
    else
    {
        printf("Failed to encode secret file extension size");
        return e_failure;
    }

    //encode secret file extension
    if(encode_secret_file_extn(extn,encInfo) == e_success)
    {
        printf("Encoding Secret File Exntension Successfully\n");
    }
    else
    {
        printf("Failed to encode secret file extension\n");
        return e_failure;
    }

    //encode secret file size
    if(encode_secret_file_size(encInfo -> size_secret_file,encInfo) == e_success)
    {
        printf("Encoding Secret File Size Successfully\n");
    }
    else
    {
        printf("Failed to encode secret file size\n");
        return e_failure;
    }

    //encode secret file data
    if(encode_secret_file_data(encInfo) == e_success)
    {
        printf("Encoding Secret File Data Successfully\n");
    }
    else
    {
        printf("Failed to encode secret file data\n");
        return e_failure;
    }

    //Copy the remaining image data
    if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
    {
        printf("Copied Remaining Data Successfully\n");
    }
    else
    {
        printf("Failed to copy remaining data\n");
        return e_failure;
    }
    return e_success;


}

