/*Name:- Bhuvaneshwari
Name of the project:- Steganography
Date:- 06/05/2026
Batch Name:- INT_26001B
Description:- Steganography is a technique used to hide secret data inside another file so that the
existence of the data is not visible. In this project, a text file is hidden inside a BMP image using
the Least Significant Bit (LSB) method. The encoding process embeds the secret data, along with a magic
string, into the image by modifying the least significant bits of pixel values.
The decoding process retrieves the hidden data using the same magic string for verification. 
This method ensures secure and invisible data transmission without noticeable changes to the image.

*/



#include <stdio.h>          // Standard input/output functions
#include "encode.h"         // Header file for encoding functions
#include "types.h"          // Header file for custom data types
#include <string.h>         // String handling functions
#include "decode.h"         // Header file for decoding functions

// Color macros for terminal output
#define RED     "\033[1;91m"
#define GREEN   "\033[1;92m"
#define YELLOW  "\033[1;93m"
#define RESET   "\033[0m"

int main(int argc, char *argv[])
{
    // Check if minimum required arguments are provided
    if(argc < 3)
    {
        printf(RED "Invalid arguments\n" RESET); // Print error message
        printf("For encode  : ./a.out -e input.bmp secret.txt\n"); // Usage for encoding
        printf("For decode  : ./a.out -d stego.bmp\n"); // Usage for decoding
        return e_failure; // Return failure
    }

    // Check if user selected encoding operation
    if(check_operation_type(argv) == e_encode)
    {
        printf(YELLOW "You chose encoding\n" RESET); // Print encoding selection

        EncodeInfo encInfo; // Declare structure for encoding information

        // Validate encoding arguments
        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf(GREEN "Read and validate successful\n" RESET); // Success message

            // Perform encoding
            if(do_encoding(&encInfo) == e_success)
            {
                printf(GREEN "Encoding successful\n" RESET); // Encoding success message
                return e_success; // Return success
            }
        }
        else
        {
            printf(RED "Read and validate failed\n" RESET); // Validation failed
        }
        return e_failure; // Return failure if encoding fails
    }

    // Check if user selected decoding operation
    else if(check_operation_type(argv) == e_decode)
    {
        printf(YELLOW "You chose decoding\n" RESET); // Print decoding selection

        DecodeInfo decInfo; // Declare structure for decoding information

        // Validate decoding arguments
        if(read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf(GREEN "Read and validate successful\n" RESET); // Success message

            // Perform decoding
            if(do_decoding(&decInfo) == e_success)
            {
                printf(GREEN "Decoding successful\n" RESET); // Decoding success message
            }
            else
            {
                printf(RED "Decoding failed\n" RESET); // Decoding failure message
            }
        }
        else
        {
            printf(RED "Invalid decode arguments\n" RESET); // Invalid arguments message
        }

        return e_success; // Return success (program completed)
    }

    // If option is neither encode nor decode
    else
    {
        printf(RED "Invalid option\n" RESET); // Print error message
        return e_failure; // Return failure
    }
}

// Function to check operation type based on user input
OperationType check_operation_type(char *argv[])
{
    // Check if user entered "-e" for encoding
    if(strcmp(argv[1], "-e") == 0)
        return e_encode; // Return encode operation

    // Check if user entered "-d" for decoding
    else if(strcmp(argv[1], "-d") == 0)
        return e_decode; // Return decode operation

    // If input is neither "-e" nor "-d"
    else
        return e_unsupported; // Return unsupported operation
}