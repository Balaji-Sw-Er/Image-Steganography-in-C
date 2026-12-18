Image-Steganography-in-C
LSB-based image steganography application developed in C to hide and extract secret files within BMP images using bitwise operations and binary file handling.

Image Steganography Using C

Project Overview

Image Steganography is a command-line application developed using C programming to hide and retrieve secret information within BMP images using the Least Significant Bit (LSB) technique.

The application embeds secret data into the image without noticeable visual changes and allows the original information to be recovered through decoding.

## Objectives

- Understand bit-level data manipulation.
- Implement LSB encoding and decoding.
- Work with binary files and BMP image formats.
- Improve low-level programming and problem-solving skills.

## Key Features

- Secret file encoding and decoding
- LSB-based data hiding
- Image capacity validation
- Magic string verification
- Automatic file extension recovery
- Secret file size extraction
- Command-line argument validation
- Error handling
- Makefile-based compilation

## System Architecture

```mermaid
flowchart TD
    A[Original BMP Image] --> C[Capacity Validation]
    B[Secret File] --> C
    C --> D[LSB Encoding]
    D --> E[Stego Image]
    E --> F[Magic String Verification]
    F --> G[LSB Decoding]
    G --> H[Recovered Secret File]
```

## Working Principle

The Least Significant Bit technique embeds secret information by modifying the least significant bit of each image data byte.

Since one secret byte contains 8 bits, eight image data bytes are required to encode one secret byte.

Example:

    Original image byte : 10110110
    Secret bit          : 1
    Modified image byte : 10110111

This modification causes minimal changes to the visual appearance of the image.

## Encoding Process

1. Validate command-line arguments.
2. Open the original image and secret file.
3. Check the available image capacity.
4. Copy the BMP header.
5. Encode the magic string.
6. Encode the secret file extension size and extension.
7. Encode the secret file size.
8. Encode the secret file data.
9. Copy the remaining image data.
10. Generate the stego image.

## Decoding Process

1. Open the encoded BMP image.
2. Skip the BMP header.
3. Decode and verify the magic string.
4. Extract the secret file extension size and extension.
5. Extract the secret file size.
6. Decode the hidden information.
7. Reconstruct the original secret file.

## Technologies Used

- C Programming
- Bitwise Operations
- Pointers and Structures
- Binary File Handling
- Command-Line Arguments
- GCC Compiler
- Makefile
- Linux / WSL
- Git and GitHub

## Project Structure

    Image-Steganography-in-C/
    ├── test_encode.c
    ├── encode.c
    ├── encode.h
    ├── decode.c
    ├── decode.h
    ├── common.h
    ├── types.h
    ├── beautiful.bmp
    ├── secret.txt
    ├── stego.bmp
    ├── Makefile
    ├── .gitignore
    └── README.md

## Compilation

Compile using Makefile:

```bash
make
```

Alternatively, compile using GCC:

```bash
gcc *.c -o steganography
```

## Execution

### Encoding

```bash
./steganography -e beautiful.bmp secret.txt stego.bmp
```

### Decoding

```bash
./steganography -d stego.bmp output
```

### Data Integrity Verification

```bash
cmp secret.txt output.txt
```

If no differences are reported, the original and recovered files are identical.

### Clean Build

```bash
make clean
```

## Skills Gained

- Low-level C programming
- Bit-level data manipulation
- Binary file processing
- Modular programming
- Input validation and error handling
- Debugging and problem-solving
- Linux-based development
- Build automation

## Limitations

- Supports compatible BMP image formats.
- Encoding capacity depends on the image size.
- Image modification may destroy hidden information.
- Steganography hides information but does not encrypt it.

## Future Enhancements

- Support for additional image formats
- Encryption before encoding
- Password-based protection
- Graphical user interface

## Author

**Balaji M**

Electronics and Communication Engineering Graduate

Embedded Systems Enthusiast

Developed as part of Embedded Systems training at Emertxe Information Technologies.

GitHub: [Balaji-Sw-Er](https://github.com/Balaji-Sw-Er)
