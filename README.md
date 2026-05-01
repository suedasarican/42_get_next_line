*This project has been created as part of the 42 curriculum by ssarican.*

# get_next_line

## Description

The get_next_line project is a fundamental part of the 42 curriculum that challenges students to create a function capable of reading a line from a file descriptor. When called in a loop, this function allows you to read an entire text file or standard input, one line at a time. This project is a gateway to understanding static variables in C and mastering manual memory management.

## Instructions

### Compilation

The project should be compiled using the following flags:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

The BUFFER_SIZE can be modified during compilation to test different reading behaviors (e.g., `-D BUFFER_SIZE=1` or `-D BUFFER_SIZE=9999`). If the flag is omitted, the project will use the default value defined in the header file.

## Usage

To integrate this function into your own project, include the header in your source code:

```c
#include "get_next_line.h"
```

Example of a simple loop to read a file:

```c
int fd = open("example.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
close(fd);
```

## Resources

C Documentation: Researching the behavior of read(), malloc(), and free() through man pages.

Peer Learning: Collaborative discussions with fellow students at 42 Istanbul to grasp the persistence of static variables.

AI Tools: I used Gemini as a learning assistant to clarify the logic of static variables and to help debug memory leaks. The AI was used to explain concepts and review my logic; no code was directly copied, ensuring that the final implementation is based on my own understanding.

## Algorithm & Justification

For this project, I implemented a modular algorithm divided into three main stages to ensure the code is clean, follows the Norm, and handles memory efficiently.

## The Process

### read_and_stash

This part handles the actual reading. It uses a loop to call read() until it finds a newline character (\n) or reaches the end of the file. Every chunk read (of BUFFER_SIZE) is joined to a static variable named stash.

### extract_line

Once we have enough data in our stash, this function "slices" the string from the beginning up to the first \n. This slice is what the function returns to the user.

### clean_stash

After returning the line, we can't just throw away the extra characters we might have read. This function updates the stash by removing the line we just returned and keeping only the "leftovers" for the next call.

## Why this approach?

### Static Variables

I used a static variable because read() often fetches more characters than a single line contains. The static variable acts as a "memory" that stays alive between function calls, allowing us to store those extra characters and use them when the function is called again.

### Memory Management

By splitting the logic, I can precisely control when to malloc and free each string. My ft_strjoin is specifically designed to free the old stash after joining it with new data, which is crucial for passing the "No Memory Leak" requirement.

### Reliability

This logic is robust enough to handle various BUFFER_SIZE values and files that don't end with a newline, ensuring a smooth experience during the evaluation.
