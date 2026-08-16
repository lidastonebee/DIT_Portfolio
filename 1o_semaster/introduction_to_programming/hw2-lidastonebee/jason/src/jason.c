/* File: jason.c */
/* Author: Amaryllis Papoutsa */
/* Description: This program simulates a chatbot. In the extract mode, 
it accepts a jason file and exports the information from the "json.choices[0].message.content" 
if this exist. In the bot mode it repeatedly asks the user 
"> What would you like to know?" until the user sends End-of-File (EOF). 
The program answer the questions from a series of random responses available to neurolib.c.*/

#include <stdio.h> /* Header file for the functions: printf, fprintf, fscanf, fopen, fclose. */
#include <stdlib.h> /* Header file for the function: malloc, free. */
#include <string.h> /* Header file for the function: strcmp, strstr, strlen, strchr. */
#include <time.h>   /* Header file for functions: srand, time. */

// Include the neurolib.h file where fake_response is defined
#include "neurolib.h"  // Always make sure neurolib.c and neurolib.h are properly linked.

#define MAX_INPUT_LENGTH 256

// Declare fake_response if there's no header file
char *fake_response();

// Function to replace "\n" with an actual newline character.
void replace_newlines_with_real_newlines(char *str) {
    // *src is to read (run through) the string and *dst to copy the new formating string
    char *src = str, *dst = str;
    while (*src) { // While the pointer point to a character and is no the NULL byte
        if (*src == '\\' && *(src + 1) == 'n') { // if we found the escape sequence '\n', first the '\' and second the 'n'
            *dst++ = '\n';  // Replace '\n' with an actual newline 
            src += 2; // Move the pointer by 2 positions to skip the "\n"
        } else {
            *dst++ = *src++;  // Copy the current character to the destination
        }
    }
    *dst = '\0';  // Null-terminate the string
    // We have add 1 to the *dst after each change and now we add the NULL byte, marking the end of the string
}

// Function to extract the question and answer from a JSON response.
// Returns 1 if the JSON is malformed, 0 if successful.
int extract_question_and_answer(const char *json_response) {
    // Check if the JSON contains the "choices" field
    // For the whole fuction we need pointers to point at specific strings, if they are found
    char *choices_start = strstr(json_response, "\"choices\":"); // strstr to find a string
    if (choices_start != NULL) {
        // The pointer now point after the string "choices":
        choices_start += strlen("\"choices\":"); 

        // Check if the "choices" field is an array
        // Use strchr to find the opening '['
        char *open_bracket = strchr(choices_start, '['); // strchr to find a character 
        if (open_bracket != NULL) {
            char *choice_start = open_bracket + 1; // Skip the '['

            // Search for the first object in the "choices" array using strchr for '{'
            while ((choice_start = strchr(choice_start, '{')) != NULL) {
                // Find the "message" field using strstr
                char *message_start = strstr(choice_start, "\"message\":");
                if (message_start != NULL) {
                    message_start += strlen("\"message\":");

                    // If the "content" field exists inside the message
                    char *content_start = strstr(message_start, "\"content\":");
                    if (content_start != NULL) {
                        content_start += strlen("\"content\":");

                        // Skip over any spaces and quotation marks
                        while (*content_start == ' ' || *content_start == '"') {
                            content_start++; // Move to the next character
                        }

                        // Find the end of the answer (the closing quotation mark) using strchr
                        char *content_end = strchr(content_start, '"');
                        if (content_end != NULL) {
                            size_t content_length = content_end - content_start;
                            // Allocating the necessary memory with malloc
                            char *answer = (char *)malloc(content_length + 1); // We also include the NULL byte (\0)
                            if (answer == NULL) { // When the malloc failed
                                fprintf(stderr, "Memory allocation failed.\n");
                                return 1;
                            }
                            if (answer) {
                                strncpy(answer, content_start, content_length); // Copy the content
                                answer[content_length] = '\0'; // Null-terminate the answer string

                                // Replace "\n" with actual newlines in the answer
                                replace_newlines_with_real_newlines(answer);

                                // Display the answer on the console
                                printf("%s\n", answer);
                                free(answer);  // Free the allocated memory for the answer
                                return 0; // Return 0 if the process was successful
                            }
                        }
                    }
                }
                choice_start++; // Move to the next choice
            }
        }
    }

    // If we reach here, the JSON is malformed
    fprintf(stderr, "Not an accepted JSON!\n");
    return 1; // Return 1 if the JSON is invalid
}


// Function to read the content of a JSON file
char* read_file(const char *filename) {
    FILE *file = fopen(filename, "r"); // We want to read the file 
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;  // Return NULL if the file cannot be opened
    }

    // Get the size of the file
    fseek(file, 0, SEEK_END); // Go to the end of the file
    long file_size = ftell(file); // Find the total bytes of the file
    fseek(file, 0, SEEK_SET); // Go to the beginning of the file

    // Allocate memory to store the file content
    char *buffer = (char *)malloc(file_size + 1);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        fclose(file);
        return NULL;  // Return NULL if memory allocation fails
    }

    // Read the content of the file into the buffer
    fread(buffer, 1, file_size, file);
    buffer[file_size] = '\0'; // Null-terminate the string

    fclose(file); // Close the file
    return buffer; // Return the buffer containing the file content
}

/* Function for the chatbot mode, repeatedly asking for user input and responding with random answers. */
void chatbot_mode() {
    char input[MAX_INPUT_LENGTH];  // Buffer for storing user input

    // Initial prompt
    printf("> What would you like to know? ");

    // Loop to keep the conversation going
    while (1) {
        // Get user input
        // fgets stop reading data when finds the '\n'
        if (fgets(input, MAX_INPUT_LENGTH, stdin) == NULL) { 
            if (feof(stdin)) { // Check if we hit EOF (Ctrl+D)
                printf("Terminating\n");
                break;
            } else {
                fprintf(stderr, "Error reading input.\n");
                continue;
            }
        }

        // Remove the newline character from the input (if it exists)
        input[strcspn(input, "\n")] = '\0';  

        // Get a fake response
        char *response_json = fake_response(); // Use the fake_response() from the neurolib.c
        if (response_json == NULL) {
            printf("Sorry, I couldn't generate a response.\n");
            continue;
        }

        // Parse and extract the content from the response
        // Use the same process as in the extract mode
        char *content_start = strstr(response_json, "\"content\":");
        if (content_start) {
            content_start += strlen("\"content\":");
            while (*content_start == ' ' || *content_start == '\"') content_start++;

            char *content_end = strchr(content_start, '\"');
            if (content_end) {
                size_t content_length = content_end - content_start;
                char *answer = (char *)malloc(content_length + 1);

                if (answer) {
                    strncpy(answer, content_start, content_length);
                    answer[content_length] = '\0';
                    printf("%s\n", answer);
                    free(answer);
                } else {
                    fprintf(stderr, "Memory allocation failed.\n");
                }
            } else {
                fprintf(stderr, "Error: Missing end quote for content.\n");
            }
        } else {
            fprintf(stderr, "Error: 'content' not found in response.\n");
        }

        free(response_json); // Free the memory allocated for the response

        // Print the prompt again for further questions
        printf("> What would you like to know? ");
    }
}

/* Main function of the program */
int main(int argc, char **argv) {
    // Check if there's one or two arguments
    if (argc == 3 && strcmp(argv[1], "--extract") == 0) {
        // --extract mode with JSON filename argument
        char *json_response = read_file(argv[2]);
        if (json_response != NULL) {
            int result = extract_question_and_answer(json_response);
            free(json_response);
            return result;
        } else {
            fprintf(stderr, "Failed to read the JSON file\n");
            return 1;
        }
    } 
    else if (argc == 2 && strcmp(argv[1], "--bot") == 0) {
        // --bot mode with no arguments
        chatbot_mode();
        return 0;
    }
    else {
        // Invalid input
        fprintf(stderr, "Usage: ./jason --extract <filename.json> or ./jason --bot\n");
        return 1;
    }
}