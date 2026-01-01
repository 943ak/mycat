#include <stdio.h>      // Standard I/O functions (printf, perror, snprintf)
#include <string.h>     // String handling functions (strcmp, strlen)
#include <unistd.h>     // POSIX system calls (read, write, close, dup2)
#include <fcntl.h>      // File control options (open flags)
#include <stdlib.h>     // General utilities (exit)
#include <errno.h>      // Error number definitions

#define buffer_size 1024    // Define buffer size for file copying

// Copies data from one file descriptor to another
void copy_fd(int in_fd, int out_fd){
  char buff[buffer_size];   // Buffer to hold read data
  ssize_t bytes;            // Number of bytes read

  // Read from input FD and write to output FD
  while((bytes = read(in_fd, buff, buffer_size)) > 0){
    // Write the same number of bytes to output FD
    if(write(out_fd, buff, bytes) != bytes){
      perror("Write");      // Print write error
      exit(1);              // Exit the Program
    }
  }

  // Check if read failed
  if(bytes < 0){
    perror("Read");         // Print read error
    exit(1);
  }
}

// Prints a file with line numbers
void print_file_numbered(const char *filename){
  int fd = open(filename, O_RDONLY);   // Open file for reading
  if(fd < 0){
    perror(filename);       // Print error if open fails
    exit(1);               // Exit the Program
  }

  char c;                   // Character buffer
  int line = 1;             // Line counter
  int start = 1;            // Flag for start of line

  // Read file character by character
  while(read(fd, &c, 1) == 1){
    if(start){
      char num[32];         // Buffer for line number string
      snprintf(num, sizeof(num), "%6d ", line++); // Format line number
      write(1, num, strlen(num));  // Write line number to stdout
      start = 0;            // Reset line start flag
    }

    write(1, &c, 1);        // Write character to stdout

    if(c == '\n')
      start = 1;             //flag stay on the same location
  }
  close(fd);                // Close the file
}

// Prints a file without line numbers
void print_file(const char *filename){
  int fd = open(filename, O_RDONLY);   // Open file
  if(fd < 0){
    perror(filename);       // Print error if open fails
    exit(1);               // Close the Program
  }
  copy_fd(fd, 1);           // Copy file to stdout
  close(fd);                // Close file
}

int main(int argc, char *argv[]){
  int fd, show_line_number = 0;         // Flag for line numbering

  // If no arguments provided
  if(argc == 1){
    copy_fd(0, 1);          // cat (stdin -> stdout)
    return 0;
  }

  // Check for "-n" option
  // Compare the two strings
  if(strcmp(argv[1], "-n") == 0){
    show_line_number = 1;   // Enable line numbering

    // If only "-n" is provided
    if(2 == argc){
      char c;               // Character buffer
      int line = 1;         // Line counter
      int start = 1;        // Line start flag

      while(read(0, &c, 1) == 1){
        if(start){
          char num[32];     // Buffer for line number
          snprintf(num, sizeof(num), "%6d ", line++);
          write(1, num, strlen(num));
          start = 0;
        }

        write(1, &c, 1);

        if(c == '\n');
          exit(1);           // Exit the Program
      }
      return 0;
    }
  }

  // Loop through command-line arguments
  for(int i = 1; i < argc; i++){
    // Check for input redirection symbol
    if(strcmp(argv[i], "<") == 0){
      if(i + 1 >= argc){
        fprintf(stderr, "mycat: missing file after '<'\n");
        return 1;
      }
      // Open file following "<"
      int fd = open(argv[i + 1], O_RDONLY);
      if(fd < 0){
        perror(argv[i + 1]);
        return 1;
      }
      dup2(fd, 0);            // Redirect stdin to file
      close(fd);
      i++;                    // Skip filename
      continue;
    }

    // Handle redirection overrite
    if(strcmp(argv[i], ">") == 0){
      if(i + 1 >= argc){
       fprintf(stderr, "mycat: missing file after '<'\n");
       return 1;
      }
      // Write, Create, tuncanate
      int fd = open(argv[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0660);
      if(fd < 0){
        perror(argv[i + 1]);
        return 1;
      }
      dup2(fd, 1);        // Redirect stdout
      close(fd);
      i++;
      continue;
    }

    // Handle append redirection
    if(strcmp(argv[i], ">>") == 0){
      if(i + 1 >= argc){
        fprintf(stderr, "mycat: missing file after '>>'\n");
        return 1;
      }

      int fd = open(argv[i + 1], O_RDONLY | O_CREAT | O_APPEND, 0660);
      if(fd < 0){
        perror(argv[i + 1]);
        return 1;
      }
      dup2(fd, 1);          // Redirect stdout
      close(fd);
      i++;
      continue;
   }

    // Print file with or without line numbers
    if(show_line_number)
      print_file_numbered(argv[i]);
    else
      print_file(argv[i]);
  }
  return 0;                 // Exit successfully
}

