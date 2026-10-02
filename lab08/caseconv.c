#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[]) {

    //Prints usage parameters
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <upper|lower> <filename>\n", argv[0]);
        return 1;
    }

    //Determins between upper and lower conversion
    int make_upper = 0;
    if (strcmp(argv[1], "upper") == 0) {
        make_upper = 1;
        fprintf(stderr, "Printing in upper case:\n \n");
    } else if (strcmp(argv[1], "lower") == 0) {
        make_upper = 0;
        fprintf(stderr, "Printing in lower case:\n \n");
    } else {
        fprintf(stderr, "Error: mode must be 'upper' or 'lower'\n");
        return 1;
    }

    //Opens file for reading
    int fd = open(argv[2], O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    //File size
    struct stat st;
    if (fstat(fd, &st) < 0) {
        perror("Error getting file size");
        close(fd);
        return 1;
    }

    //Empty file exceptiopn
    if (st.st_size == 0) {
        close(fd);
        return 0;
    }

    size_t size = (size_t)st.st_size;

    //Maps file to mem
    char *addr = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (addr == MAP_FAILED) {
        perror("Error mapping file");
        close(fd);
        return 1;
    }

    //Loops through and converts each character
    for (size_t i = 0; i < size; i++) {
        unsigned char c = (unsigned char)addr[i];
        if (make_upper) {
            putchar(toupper(c));
        } else {
            putchar(tolower(c));
        }
    }

    munmap(addr, size);
    close(fd);

    return 0;
}
