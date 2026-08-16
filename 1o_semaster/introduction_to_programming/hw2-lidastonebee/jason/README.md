# Our Chatbot - jason

## Table of Contents
- [Description](#description)
- [Build And Dependencies](#build-and-dependencies)
- [Usage](#usage)
- [Demo](#demo)
- [Technical Details](#technical-details)

## Description

This program simulates a chatbot. In this version of our chatbot we have two different modes. The fisrt one is the extract mode and the second the conversation mode (bot mode). In the extract mode, it accepts a jason file and exports the information from the `json.choices[0].message.content` 
if this field exists. On the other hand, in the bot mode it repeatedly asks the user "> What would you like to know?" until the user sends End-of-File (EOF). The program answer the questions from a series of random responses available to neurolib.c. In our program the user can even interact with a real AI service (if the user buy tokens of course).


## Build And Dependencies

In order to run the project you will need the necessary tools: (1) `gcc` and (2) `libgcc-multilib` so as to compile it in 32-bits systems.
In order to install them in Ubuntu system, you run:
```ssh
apt-get install gcc gcc-multilib
```

In order to compile the project, you run:

```ssh
gcc -Wall -Wextra -Werror -pedantic -c neurolib.c
gcc -Wall -Wextra -Werror -pedantic -c jason.c
gcc -o jason neurolib.o jason.o -lssl -lcrypto
```
because we want first to create two object files, the `neurolib.o` from the `neurolib.c` library and the `jason.o` from the source code `jason.c` with all the necessary fuctions in order to have the expected results, and then to compile them all together to another executable program `jason`.

## Usage

* In order to run the project, we run it with one or two arguments (it depends on the mode that the user want to use). Two examples follow:
```
$ ./jason --extract <filename.json>

$ ./jason --bot 
```
* In the extract mode, if given any file that is not valid JSON, the program should print a corresponding message on stderr.

* If the
program is executed with arguments that do not follow the above predeletion, it must print a corresponding message and returns with exit code `1`.

* In the conversation mode, for interactions with the artificial intelligence system it is mandatory to use the neurolib library (`neurolib.c` and `neurolib.h`). The main goal is to send queries to the artificial intelligence service and get JSON responses.

* The execution of the program should take no more than 1 second.

* The JSON files will be up to 1MB in size.

* The program should have as few memory leaks as possible.


## Demo

Some examples of running the program follow

```ssh
$ ./jason --extract 1.json
Why do programmers always mix up Halloween and Christmas?
Because Oct 31 == Dec 25!

$ echo $?
0
$ ./jason --extract 2.json 2> stderr
$ echo $?
1
$ cat stderr
Not an accepted JSON!
$ ./jason --extract 3.json
A happy thought is picturing yourself surrounded by loved ones, laughing and enjoying each other's company.

real    0m0,013s
user    0m0,007s
sys     0m0,007s
$ ./jason --bot
> What would you like to know? How will the weather be tomorrow?
I’m 99% sure I’m 100% unsure about that.
> What would you like to know? When did the first world war happen?
Funny you should ask – I was just about to Google that myself!
> What would you like to know? Terminating
```

## Technical Details

First in the line is the function that replace `\n` with an actual newline character.
```c
void replace_newlines_with_real_newlines(char *str) {
    char *src = str, *dst = str;
    while (*src) {
        if (*src == '\\' && *(src + 1) == 'n') {
            *dst++ = '\n';
            src += 2; 
        } else {
            *dst++ = *src++;
        }
    }
    *dst = '\0';
}
```
This fuction accepts a pointer that point to the first character of a string (an array of characters) and make the corresponding changes. We have two pointers, one `*src` is to read (run through) the string and the other `*dst` is to copy the new formating string. Then we have a `while` loop that runs while the pointer `*src` point to a character and is no the NULL byte. After, we check for the escape sequence `\n`, first the `\` and second the `n`. If we found it, we replace the escape sequence `\n` with an actual newline in the pointer that point the new formating string and at the same time, we move the pointer `src` by 2 positions to skip the `\n`. If not, we copy the current character to the final string but with pointer and the we move to the next character. In the end, we add the `NULL` byte (`\0`) on the string, marking the end of the string, because before we added `1` to the *dst after each change. 

We continue with one of the most important fuction of the program, the fuction that implement the extract mode.
```c
int extract_question_and_answer(const char *json_response) {
    char *choices_start = strstr(json_response, "\"choices\":");
    if (choices_start != NULL) {
        choices_start += strlen("\"choices\":");
        char *open_bracket = strchr(choices_start, '[');
        if (open_bracket != NULL) {
            char *choice_start = open_bracket + 1;
            while ((choice_start = strchr(choice_start, '{')) != NULL) {
                char *message_start = strstr(choice_start, "\"message\":");
                if (message_start != NULL) {
                    message_start += strlen("\"message\":");
                    char *content_start = strstr(message_start, "\"content\":");
                    if (content_start != NULL) {
                        content_start += strlen("\"content\":");
                        while (*content_start == ' ' || *content_start == '"') {
                            content_start++;
                        }
                        char *content_end = strchr(content_start, '"');
                        if (content_end != NULL) {
                            size_t content_length = content_end - content_start;
                            char *answer = (char *)malloc(content_length + 1);
                            if (answer == NULL) {
                                fprintf(stderr, "Memory allocation failed.\n");
                                return 1;
                            }
                            if (answer) {
                                strncpy(answer, content_start, content_length); 
                                answer[content_length] = '\0'; 
                                replace_newlines_with_real_newlines(answer);
                                printf("%s\n", answer);
                                free(answer);
                                return 0; 
                            }
                        }
                    }
                }
                choice_start++; 
            }
        }
    }
    fprintf(stderr, "Not an accepted JSON!\n");
    return 1;
}
```
This function extracts the question and answer from a given JSON response. It assumes that the JSON structure contains a field called `"choices"`, and inside `"choices"`, there are objects that contain a `"message"`, and within that message, a `"content"`, which is the answer.
Let's explain it step by step.
```c
int extract_question_and_answer(const char *json_response)
```
Firstly the signature of the fuction. The function takes a pointer to a string (`json_response`) that contains the JSON response, and it returns an integer: `1` for errors and `0` for success.
```c
char *choices_start = strstr(json_response, "\"choices\":");
```
The function starts by searching for the substring `"choices":` within the `json_response` string using `strstr`. The `strstr` function is used to find the first occurrence of a substring within a larger string. It returns a pointer to the first character of the substring if it is found; otherwise, it returns `NULL`. So, if the `"choices":` field is found, `choices_start` will point to the start of this substring.
```c
if (choices_start != NULL) {
        choices_start += strlen("\"choices\":");
```
If `"choices":` is found in the JSON, `choices_start` is updated to point to the character immediately after the `"choices":` field, effectively skipping over this part of the string. That's why we need the length of the string `"choices":` and we can easily get it from the fuction `strlen` because this fuction ignores the `NULL` byte (`\0`).
```c
char *open_bracket = strchr(choices_start, '[');
```
The function checks if the `"choices"` field contains an array by searching for the opening bracket `[` using `strchr`. This assumes that the choices are wrapped in square brackets `[]` (as in JSON arrays). The `strchr` fuction is used to find the first occurrence of a character in a string. It returns a pointer to the first occurrence of the character if it is found; otherwise, it returns `NULL`.
```c
if (open_bracket != NULL) {
        char *choice_start = open_bracket + 1;
```
If the opening bracket `[` is found, `choice_start` is updated to point to the first character after `[`. This starts the search for individual objects within the array.
```c
while ((choice_start = strchr(choice_start, '{')) != NULL) {
```
The loop searches for the first `{` character within the choices array. The `strchr` function is used to find the opening curly braces that mark the start of a new object in the JSON array.
```c
char *message_start = strstr(choice_start, "\"message\":");
```
Inside each choice object, the function looks for the `"message":` field using `strstr`. If the `"message":` field is found, `message_start` will point to the beginning of that substring.
```c
if (message_start != NULL) {
    message_start += strlen("\"message\":");
```
If the `"message":` field is found, `message_start` is moved to the character after `"message":`, where the actual message content starts.
```c
char *content_start = strstr(message_start, "\"content\":");
```
The function now searches for the `"content":` field inside the message. If the `"content":` field is found, `content_start` points to the start of the answer content.
```c
if (content_start != NULL) {
    content_start += strlen("\"content\":");
```
If `"content":` is found, `content_start` is updated to point to the actual content, skipping over the `"content":` label.
```c
while (*content_start == ' ' || *content_start == '"') {
    content_start++;
}
```
This part of the code skips any spaces or quotation marks (`"`) that may exist before the actual content starts.
```c
char *content_end = strchr(content_start, '"');
```
The function now searches for the closing quotation mark `"` that marks the end of the content string.
```c
if (content_end != NULL) {
    size_t content_length = content_end - content_start;
    char *answer = (char *)malloc(content_length + 1);
```
If a closing quotation mark is found, the function calculates the length of the content and allocates memory to store it. It uses `malloc` to create a buffer of the appropriate size. We also add `1` because we want to include the terminating byte (`\0`). `size_t` is an unsigned type of data. It is primarily used to store the result of the `sizeof` operator, which gives the size of a data type or object in bytes, and for functions that deal with memory allocation or array indexing.
```c
if (answer == NULL) {
    fprintf(stderr, "Memory allocation failed.\n");
    return 1;
}
```
If memory allocation is failed, the program prints in the `stderr` a corresponding message and returns with exit code `1`.
```c
if (answer) {
    strncpy(answer, content_start, content_length); 
    answer[content_length] = '\0';
```
If memory allocation is successful, the function copies the content from `content_start` to answer using `strncpy`, and null-terminates the string.
```c
replace_newlines_with_real_newlines(answer);
```
The function calls `replace_newlines_with_real_newlines()` to replace the literal `\n` (backslash `n`) with actual newline characters in the answer.
```c
printf("%s\n", answer);
free(answer);  
return 0;
```
The function prints the answer and then frees the allocated memory. It returns `0` to indicate the process was successful.
```c
                    }
                }
                choice_start++; 
            }
        }
    }
```
If no valid choices or messages are found, the loop continues, and the function moves to the next choice in the array.
```c
    fprintf(stderr, "Not an accepted JSON!\n");
    return 1; 
}
```
If no valid answer is found, the function prints an error message to `stderr` and returns `1` to indicate the JSON was malformed.

The fuction that follows is the `read_file` function.
```c
char* read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    char *buffer = (char *)malloc(file_size + 1);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        fclose(file);
        return NULL;
    }
    fread(buffer, 1, file_size, file);
    buffer[file_size] = '\0';

    fclose(file);
    return buffer;
}
```
This function reads the contents of a file and returns it as a string.
Let's explain it step by step.
```c
char* read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }
```
The function opens the file for reading using `fopen`. If the file cannot be opened (e.g., it doesn't exist), it prints an error message and returns `NULL`.
```c
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
```
The function uses `fseek` to move the file pointer to the end of the file, and `ftell` to get the size of the file in bytes. Then, it resets the file pointer to the beginning. The `offset` or in other words the number of bytes to move the file pointer is `0` both of the times because we want to just move the pointer to the beginning or the ending of the file, exactly at this place, depending on the case.
```c
    char *buffer = (char *)malloc(file_size + 1);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        fclose(file);
        return NULL;
    }
```
The function allocates memory to store the contents of the file, including space for the null terminator. If memory allocation fails, it prints an error message and returns `NULL`.
```c
    fread(buffer, 1, file_size, file);
    buffer[file_size] = '\0'; 
```
The function reads the content of the file into the allocated buffer using `fread`, and then null-terminates the string.
```c
    fclose(file); 
    return buffer; 
}
```

Finally, the function closes the file and returns the buffer containing the file content.

At this point we should explain the other most important fuction of the program, `chatbot_mode()` fuction.
```c
void chatbot_mode() {
    char input[MAX_INPUT_LENGTH]; 
    srand((unsigned int)time(NULL));
    printf("> What would you like to know? ");
    while (1) {
        if (fgets(input, sizeof(input), stdin) == NULL) {
            if (feof(stdin)) {
                printf("Terminating\n");
                break;
            } else {
                fprintf(stderr, "Error reading input.\n");
                continue;
            }
        }
        input[strcspn(input, "\n")] = '\0';  
        if (strlen(input) == 0) {
            printf("Terminating\n");
            break;
        }
        char *response_json = fake_response();
        if (response_json != NULL) {
            char *content_start = strstr(response_json, "\"content\":");
            if (content_start != NULL) {
                content_start += strlen("\"content\":");
                while (*content_start == ' ' || *content_start == '"') {
                    content_start++;
                }
                char *content_end = strchr(content_start, '"');
                if (content_end != NULL) {
                    size_t content_length = content_end - content_start;
                    char *answer = (char *)malloc(content_length + 1);
                    if (answer == NULL) {
                                fprintf(stderr, "Memory allocation failed.\n");
                                return 1;
                    }
                    if (answer) {
                        strncpy(answer, content_start, content_length);
                        answer[content_length] = '\0';
                        printf("%s\n", answer);
                        free(answer);
                    }
                }
            }
            free(response_json);
        } else {
            printf("Sorry, I couldn't generate a response.\n");
        }
        printf("> What would you like to know? ");
    }
}
```
This function handles the interaction between the user and a chatbot. The bot repeatedly asks the user for input and generates random responses based on the fake response function (`fake_response()`).
The Breakdown of the fuction follows.
```c
void chatbot_mode() {
    char input[MAX_INPUT_LENGTH];
    srand((unsigned int)time(NULL));
    printf("> What would you like to know? ");
```
`char input[MAX_INPUT_LENGTH];`: Declares a buffer to hold the user input. `MAX_INPUT_LENGTH` is a constant that defines the maximum length of the input.

`srand((unsigned int)time(NULL));`: Seeds the random number generator using the current time. This ensures that the random responses generated by `rand()` will be different each time the program runs. These two fuctions work only if the header file `<time.h>` is included.

Then, through a initial prompt, the bot asks the user, `>What would you like to know?`, indicating that the user can now enter a question or statement.

```c
    
    while (1) {
```

`while (1)`: Starts an infinite loop to keep the conversation going until the user provides an `EOF` signal (Ctrl+D) or a blank input.

```c      
        if (fgets(input, sizeof(input), stdin) == NULL) {
            if (feof(stdin)) {
                printf("Terminating\n");
                break;
            } else {
                fprintf(stderr, "Error reading input.\n");
                continue;
            }
        }
```

`fgets(input, sizeof(input), stdin)`: Reads user input from standard input (keyboard) into the input buffer. It will read at most `sizeof(input) - 1` characters or until a newline or `EOF` is encountered. 

`if (fgets(...) == NULL)`: If `fgets()` returns `NULL`, that means either an error occurred or the user entered an `EOF` (Ctrl+D).
`if (feof(stdin))`: If the end-of-file (`EOF`) is reached, the program prints `Terminating` and breaks out of the loop, ending the chatbot session. For the detection of `EOF` the fuction `feof` is used. This function used to check if the end of a file (`EOF`) has been reached while reading from a file.
        
If there’s any other error, it prints an error message and continues the loop to prompt for input again.
```c
        input[strcspn(input, "\n")] = '\0';  
```
`input[strcspn(input, "\n")] = '\0';`: This removes the newline character (`\n`) that `fgets()` includes in the input string (if the input was shorter than `MAX_INPUT_LENGTH`). `strcspn()` returns the index of the first occurrence of `\n`, and we replace it with the null-terminator (`\0`). More specifically, `strcspn()` is used to find the length of the initial segment of a string that does not contain any characters from a specified set of characters.
```c
        if (strlen(input) == 0) {
            printf("Terminating\n");
            break;
        }
```
In this part we check for an empty input. In other words, if the user enters an empty line (e.g., presses Enter without typing anything), the program prints `Terminating` and breaks out of the loop, ending the conversation.
```c
        char *response_json = fake_response();
```
`char *response_json = fake_response();`: Calls the `fake_response()` function to generate a random response. This function simulates getting a response from the bot (in place of an actual API call). We can have access to this fuction due to the neurolib library (`neurolib.c` and `neurolib.h`).
```c
        if (response_json != NULL) {
            char *content_start = strstr(response_json, "\"content\":");
            if (content_start != NULL) {
                content_start += strlen("\"content\":");
                while (*content_start == ' ' || *content_start == '"') {
                    content_start++;
                }
                char *content_end = strchr(content_start, '"');
                if (content_end != NULL) {
                    size_t content_length = content_end - content_start;
                    char *answer = (char *)malloc(content_length + 1);
                    if (answer == NULL) {
                                fprintf(stderr, "Memory allocation failed.\n");
                                return 1;
                    }
                    if (answer) {
                        strncpy(answer, content_start, content_length);
                        answer[content_length] = '\0';
                        printf("%s\n", answer);
                        free(answer);
                    }
                }
            }
            free(response_json);
        } else {
            printf("Sorry, I couldn't generate a response.\n");
        }
```
Above is code for the response parsing. It is simular to the code we use in the extract mode. Specifically, we have the next steps.

If `fake_response()` successfully returns a response (a JSON-like string), it attempts to find the `"content"` field within the JSON string.

`strstr(response_json, "\"content\":")`: Finds the start of the `"content"` field in the JSON response.

`strchr(content_start, '"')`: Finds the closing quotation mark for the content.

The content between these two markers is copied into a new string answer, which is then printed.

And now about the memory management.

`free(answer);`: Frees the memory allocated for the response string after it’s printed.

`free(response_json);`: Frees the memory allocated for the fake response.
```c
        printf("> What would you like to know? ");
    }
}
```
The program then prints the prompt again, allowing the user to ask another question.

And before adding to the program the fuction `main()`, we should fisrtly include this line:
```c
char *fake_response();
```
in order to declare the `fake_response()` fuction before we use it inside the `main()` fuction. 

Last but not least we should talk about the fuction `main()`.
```c
int main(int argc, char **argv) {
    if (argc == 3 && strcmp(argv[1], "--extract") == 0) {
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
        chatbot_mode();
        return 0;
    }
    else {
        fprintf(stderr, "Usage: ./jason --extract <filename.json> or ./jason --bot\n");
        return 1;
    }
}
```

This is the main entry point of the program, responsible for handling different modes based on the command-line arguments.
Let's see the breakdown of the fuction.

`argc` and `argv`: These are command-line arguments passed to the `main()` function.

`argc` is the number of arguments.

`argv` is an array of strings (arguments).

Mode 1: `--extract <filename.json>`

If the program is run with the `--extract` option followed by a file name, it reads the content of the file and extracts the question and answer from the JSON response.
```c
    if (argc == 3 && strcmp(argv[1], "--extract") == 0) {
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
```
`read_file(argv[2])`: Reads the content of the JSON file specified by the user.

`extract_question_and_answer(json_response)`: Extracts the question and answer from the JSON string.

And of course we should not forget to handl the errors. For this case, if the file reading or extraction fails, an error message is printed.

Mode 2: `--bot`

If the program is run with `--bot`, it enters chatbot mode and starts the conversation.
```c
    else if (argc == 2 && strcmp(argv[1], "--bot") == 0) {
        chatbot_mode();
        return 0;
    }
```
As it concerns the invalid mode, if neither of the above modes is selected, it prints a usage message explaining how to use the program.
```c
    else {
        fprintf(stderr, "Usage: ./jason --extract <filename.json> or ./jason --bot\n");
        return 1;
    }
```

                    

                               

                                

                            

                        

                        

                        

                   

                   

                

               

            

        

      

    