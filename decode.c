#include <stdio.h>
#include "decode.h"
#include "types.h"
#include<string.h>
#include "common.h"

//Function to read and validate decode arguments
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //if the third argument contains .bmp extension file, insist it into the structure member stego_image_fname
    if(strcmp(strchr(argv[2],'.'),".bmp") == 0)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }
    //if the fourth argument points to NULL, initialize the structure member output_fname with output file name
    if(argv[3] == NULL)
    {
        strcpy(decInfo->output_fname,"output");
    }
    else
    {
        strcpy(decInfo->output_fname,argv[3]);
    }

    return e_success;
}

//Function to open the stego image file through file pointer
Status open_filesD(DecodeInfo *decInfo)
{
    // Src Image file
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    // Do Error handling
    if (decInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

    	return e_failure;
    }
    return e_success;
}

//Funtion to skip the bmp header
Status skip_bmp_header(FILE *fptr_stego_image)
{
    //Make the file pointer to pointing to position 54 from beginning 
    if(fseek(fptr_stego_image,54,SEEK_SET) == 0)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
    
}

//Funtion to decode magic string from stego image
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char buffer[8]; 
    char result[3];
    char user_magic_string[3];
    //Run a loop for number of characters to be decoded for magic string
    for(int i = 0;i < 2;i++)
    {
        //read 8 bytes from stego image to local char array
        fread(buffer,1,8,decInfo->fptr_stego_image);
        result[i] = decode_lsb_to_byte(buffer); //store the decoded char into the local array 
    }
    result[2] = '\0'; //terminate the char array with null character
    if(strcmp(result,magic_string) == 0)
    {
        printf("Decoded Magic String Successfully!\n");
        //Logic to check whether the user entered the correct magic string are not
        int num = 3;
        //Logic to give the user with 3 chances to match the magic string
        for(int i = 1;i <= 3;i++)
        {
            
            printf("Enter the Magic String: ");
            scanf("%s",user_magic_string);
            if(strcmp(result,user_magic_string) == 0)
            {
                return e_success;
            }
            printf("Incorrect magic string\n");
            if((num-i) > 1)
            {
                printf("%d chances are left\n",num-i);
            }
            else if((num - i ) >= 1)
            {
                printf("%d chance is left\n",num-i);
            }
            else
            {
                printf("<----------No More chances are there!!!------->\n");
            }
            
        }
        return e_failure;

    }
    else
    {
        printf("Failed to decode magic string\n");
        return e_failure;
    }
  
    

}

//Funtion to decode lsb to byte
char decode_lsb_to_byte(char *image_buffer)
{
    unsigned char data = 0;
    //Logic to retrieve lsb from 8 bytes 
    for(int i = 0; i < 8; i++)
    {
        //store the character into the local character
        data = (data << 1) | (image_buffer[i] & 1);
    }

    return data;
}

//Function to decode secret file extension size
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];
    unsigned int extn = 0;
    //Read 32 bytes to the local array
    fread(buffer,8,4,decInfo->fptr_stego_image);
    for(int i = 0; i < 32;i++)
    {
        extn = (extn << 1) | (buffer[i] & 1);
    }

    // Store the decoded secret file extension size.
    decInfo->extn_size = extn;
    return e_success;

}

//Function to decode the secret file extension from the stego image.
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];
    //Read 8 image bytes for each extension character.
    for(int i = 0; i < decInfo->extn_size;i++)
    {
        fread(buffer,8,1,decInfo->fptr_stego_image);

        //Decode one character using the LSB of the image bytes.
        decInfo->extn_secret_file[i] = decode_lsb_to_byte(buffer);

    }
    //Append the null character to terminate the extension string.
    decInfo->extn_secret_file[decInfo->extn_size] = '\0';
    return e_success;

}

//Funtion to open the output file
Status open_files_output(DecodeInfo *decInfo)
{
    //concatenate the extension to the output file
    strcat(decInfo->output_fname,decInfo->extn_secret_file);
    //printf("%s\n",decInfo->output_fname);
    decInfo->fptr_output = fopen(decInfo->output_fname, "w");
    // Do Error handling
    if (decInfo->fptr_output == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->output_fname);

    	return e_failure;
    }
    // No failure return e_success
    return e_success;

} 

//Function to decode the secret file size from the stego image.
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];
    unsigned int extn = 0;
    //Read 32 image bytes containing the encoded file size.
    fread(buffer,1,32,decInfo->fptr_stego_image);

    //Extract the LSB from each byte to reconstruct the 32-bit file size.
    for(int i = 0; i < 32;i++)
    {
        extn = (extn << 1) | (buffer[i] & 1);
    }
    //Store the decoded file size in the structure
    decInfo->file_size = extn;
    return e_success;

}

//Function to decode the secret file data from the stego image.
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char result[decInfo->file_size + 1];
    //Read 8 image bytes to decode each secret file byte.
    for(int i = 0;i < decInfo->file_size;i++)
    {
        fread(buffer,8,1,decInfo->fptr_stego_image);
        //Decode one byte using the LSB technique.
        result[i] = decode_lsb_to_byte(buffer);
    }
    //Add null terminator to mark the end of the decoded data.
    result[decInfo->file_size] = '\0';
    //Write the decoded data into the output file.
    fwrite(result,1,decInfo->file_size,decInfo->fptr_output);
    return e_success;
}


//Function to perform the complete decoding process.
Status do_decoding(DecodeInfo *decInfo)
{
    //Open the stego image file.
    if(open_filesD(decInfo) == e_success)
    {
        printf("Opened file successfully!\n");

    }else
    {
        printf("Can't open files\n");
        return e_failure;
    }

    //Skip the BMP header to reach the image pixel data.
    if(skip_bmp_header(decInfo->fptr_stego_image) == e_success)
    {
        printf("Skip bmp header successfully\n");
    }
    else
    {
        printf("Failed to skip bmp header\n");
        return e_failure;
    }

    //Decode and validate the magic string.
    if(decode_magic_string(MAGIC_STRING,decInfo) == e_success)
    {
        printf("Magic String MATCHED Successfully\n");   
        
    }
    else
    {
        return e_failure;
    }

    //Decode the size of the secret file extension.
    if(decode_secret_file_extn_size(decInfo) == e_success)
    {
        printf("Decoded Secret File Extension Size Successfully\n");
    }
    else
    {
        return e_failure;
    }

    //Decode the secret file extension.
    if(decode_secret_file_extn(decInfo) == e_success)
    {
        printf("Decoded Secret File Extension Successfully\n");
        printf("FILE EXTENSION => \"%s\"\n",decInfo->extn_secret_file);
    }
    else
    {
        return e_failure;
    }

    //Open the output file
    if(open_files_output(decInfo) == e_success)
    {
        printf("Opened output file successfully!\n");

    }
    else
    {
        printf("Can't open files\n");
        return e_failure;
    }

    //Decode the size of secret file
    if(decode_secret_file_size(decInfo) == e_success)
    {
        
        printf("Decoded Secret File Size Successfully\n");
        printf("FILE SIZE => %ld\n",decInfo->file_size);
    }
    else
    {
        return e_failure;
    }

    //Decode the secret file data.
    if(decode_secret_file_data(decInfo) == e_success)
    {
        printf("Decoded Secret File Data Successfully\n");
    }
    else
    {
        return e_failure;
    }
    return e_success;



}