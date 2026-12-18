/*
    NAME: BALAJI M
    DATE: 10/11/2026
    DESCRIPTION: STEGANOGRAPHY - To securely hide secret files within BMP images
                                 using the Least Significant Bit (LSB) technique and retrieve them through decoding.

    SAMPLE INPUT 1: 
          
          COMMAND ->   ./a.out -e beautiful.bmp secret.txt [stego.bmp]
          SECRET TEXT -> My password is BALAJI (EMBD SFTWR Er)
        
    SAMPLE OUTPUT: 
        User selected encoding!
        Validated encoding arguments successfully
        !---------STARTED TO ENCODING---------!
        Opened files successfully
        width = 1024
        height = 768
        capacity is sufficient
        "beautiful.bmp" is suitable for encoding
        Copied header successfully
        Encoding Magic String Successfully
        extn len => 4
        Encoding Secret File Exntension Size Successfully
        Encoding Secret File Exntension Successfully
        Encoding Secret File Size Successfully
        Size -> 38
        Encoding Secret File Data Successfully
        Copied Remaining Data Successfully
        Completed encoding successfully

    SAMPLE INPUT 2:
        COMMAND -> ./a.out -d stego.bmp

    SAMPLE OUTPUT:
        User selected decoding!
        Validated Decoding arguments successfully
        !---------STARTED TO DECODING---------!
        Opened file successfully!
        Skip bmp header successfully
        Decoded Magic String Successfully!
        Enter the Magic String: #*
        Magic String MATCHED Successfully
        Decoded Secret File Extension Size Successfully
        Decoded Secret File Extension Successfully
        FILE EXTENSION => ".txt"
        Opened output file successfully!
        Decoded Secret File Size Successfully
        FILE SIZE => 38
        Decoded Secret File Data Successfully
        Completed decoding successfully!

*/


#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc,char *argv[])
{
    //Encoding part
    if(check_operation_type(argv) == e_encode)
    {
        printf("User selected encoding!\n");
        //Declaration of structure for encoding
        EncodeInfo encoding;
        if(read_and_validate_encode_args(argv,&encoding) == e_success)
        {
            printf("Validated encoding arguments successfully\n");
            printf("!---------STARTED TO ENCODING---------!\n");
            if(do_encoding(&encoding) == e_success)
            {
                printf("Completed encoding successfully\n");
            }
        }
        else
        {
            printf("Failed to encode arguments\n");
            return -1;
        }
        
    }
   
    //Decoding part
    else if(check_operation_type(argv) == e_decode)
    {
        printf("User selected decoding!\n");
        //declaration of structure for decoding
        DecodeInfo decoding;
        if(read_and_validate_decode_args(argv,&decoding) == e_success)
        {
            printf("Validated Decoding arguments successfully\n");
            printf("!---------STARTED TO DECODING---------!\n");
            if(do_decoding(&decoding) == e_success)
            {
                printf("Completed decoding successfully!\n");
            } 
                
        }
        else
        {
            printf("Failed to decode arguments\n");
            return -1;
        }   
        
    }
    else
    {
        printf("Unsupported argument!\nplease pass\n");
        printf("For encoding: ./a.out -e beautiful.bmp secret.txt [stego.bmp]\n");
        printf("For decoding: ./a.out -d stego.bmp [output.txt]\n");
        return -1;
    }
    

    return 0;
}
