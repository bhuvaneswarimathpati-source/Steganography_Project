#include <stdio.h>          // Standard I/O functions
#include <string.h>         // String handling functions
#include "decode.h"         // User-defined header for decoding

// Color macros for terminal output
#define RED     "\033[1;91m"
#define GREEN   "\033[1;92m"
#define YELLOW  "\033[1;93m"
#define RESET   "\033[0m"

/* Validate arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // Check if input file exists and has .bmp extension
    if (argv[2] && strstr(argv[2], ".bmp") != NULL)
    {
        decInfo->stego_image_fname = argv[2]; // Store stego image filename
    }
    else
    {
        printf(RED "Invalid stego image file\n" RESET); // Error message
        return e_failure; // Return failure
    }

    // Check if output filename is provided
    if (argv[3] != NULL)
        strcpy(decInfo->output_fname, argv[3]); // Copy given output filename
    else
        strcpy(decInfo->output_fname, "decoded"); // Default filename

    return e_success; // Return success
}

/* Open file */
Status open_decode_files(DecodeInfo *decInfo)
{
    // Open stego image in binary read mode
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    // Check if file opening failed
    if (decInfo->fptr_stego_image == NULL)
    {
        printf(RED "Unable to open stego image\n" RESET); // Error message
        return e_failure; // Return failure
    }

    printf(GREEN "Stego image file opened successfully\n" RESET); // Success message
    return e_success; // Return success
}

/* Remove extension */
void remove_extn(char *fname)
{
    char *dot = strrchr(fname, '.'); // Find last occurrence of '.'

    if (dot != NULL)
        *dot = '\0'; // Replace '.' with null terminator to remove extension

    // If filename becomes empty
    if (fname[0] == '\0')
        strcpy(fname, "decoded"); // Assign default name
}

/* MAIN DECODING */
Status do_decoding(DecodeInfo *decInfo)
{
    // Print decoding start message
    printf(YELLOW "<<<<------------------------Decoding Started------------------>>>>\n" RESET);

    // Open required files
    if (open_decode_files(decInfo) == e_failure)
        return e_failure; // Stop if file opening fails

    remove_extn(decInfo->output_fname); // Remove extension from output filename

    fseek(decInfo->fptr_stego_image, 54, SEEK_SET); // Skip BMP header (54 bytes)

    printf("Enter magic string: "); // Ask user for magic string
    scanf(" %[^\n]", decInfo->magic); // Read magic string

    char decoded_magic[MAX_MAGIC_LEN]; // Buffer to store decoded magic string

    // Decode magic string from image
    for (int i = 0; i < (int)strlen(decInfo->magic); i++)
    {
        decode_byte_from_lsb(&decoded_magic[i], decInfo->fptr_stego_image); // Decode each byte
    }
    decoded_magic[strlen(decInfo->magic)] = '\0'; // Null terminate string

    // Compare entered and decoded magic strings
    if (strcmp(decoded_magic, decInfo->magic) != 0)
    {
        printf(RED "Magic string mismatch\n" RESET); // Error message
        fclose(decInfo->fptr_stego_image); // Close file
        return e_failure; // Return failure
    }

    printf(GREEN "Magic string matched\n" RESET); // Success message

    /* Decode extension size */
    decode_int_from_lsb_int(&decInfo->extn_size, decInfo->fptr_stego_image); // Decode extension size
    printf("Decoded extn size = %d\n", decInfo->extn_size); // Print size

    /* Decode extension */
    for (int i = 0; i < decInfo->extn_size; i++)
    {
        decode_byte_from_lsb(&decInfo->extn[i], decInfo->fptr_stego_image); // Decode extension chars
    }
    decInfo->extn[decInfo->extn_size] = '\0'; // Null terminate extension

    printf("Extension decoded: %s\n", decInfo->extn); // Print extension

    strcat(decInfo->output_fname, decInfo->extn); // Append extension to output filename
    printf("Output file created : %s\n", decInfo->output_fname); // Print output filename

    /* Open output file */
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb"); // Open output file in write mode

    // Check if file creation failed
    if (decInfo->fptr_output == NULL)
    {
        printf(RED "Output file creation failed\n" RESET); // Error message
        fclose(decInfo->fptr_stego_image); // Close input file
        return e_failure; // Return failure
    }

    /* Decode file size */
    decode_int_from_lsb_long(&decInfo->file_size, decInfo->fptr_stego_image); // Decode file size
    printf("Decoded file size = %ld\n", decInfo->file_size); // Print file size

    /* Decode data */
    char ch; // Variable to store decoded byte
    for (long i = 0; i < decInfo->file_size; i++)
    {
        decode_byte_from_lsb(&ch, decInfo->fptr_stego_image); // Decode byte
        fputc(ch, decInfo->fptr_output); // Write byte to output file
    }

    printf(GREEN "Decoding completed successfully\n" RESET); // Success message

    fclose(decInfo->fptr_stego_image); // Close input file
    fclose(decInfo->fptr_output); // Close output file

    return e_success; // Return success
}

/* ================= HELPER FUNCTIONS ================= */

/* Decode one byte */
void decode_byte_from_lsb(char *data, FILE *fptr)
{
    char buffer[8]; // Buffer to store 8 bytes
    fread(buffer, 8, 1, fptr); // Read 8 bytes from file

    char ch = 0; // Initialize character

    // Extract LSB from each byte
    for (int i = 0; i < 8; i++)
    {
        ch |= (buffer[i] & 1) << (7 - i); // Combine bits to form character
    }

    *data = ch; // Store decoded character
}

/* Decode int */
void decode_int_from_lsb_int(int *data, FILE *fptr)
{
    char buffer[32]; // Buffer for 32 bytes
    fread(buffer, 32, 1, fptr); // Read 32 bytes

    int value = 0; // Initialize integer

    // Extract LSB bits to form integer
    for (int i = 0; i < 32; i++)
    {
        value |= (buffer[i] & 1) << (31 - i);
    }

    *data = value; // Store decoded integer
}

/* Decode long */
void decode_int_from_lsb_long(long *data, FILE *fptr)
{
    char buffer[32]; // Buffer for 32 bytes
    fread(buffer, 32, 1, fptr); // Read 32 bytes

    long value = 0; // Initialize long

    // Extract LSB bits to form long value
    for (int i = 0; i < 32; i++)
    {
        value |= (long)(buffer[i] & 1) << (31 - i);
    }

    *data = value; // Store decoded long
}