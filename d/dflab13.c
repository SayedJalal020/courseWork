#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>

#define handle_error(msg) \
    do { perror(msg); exit(EXIT_FAILURE); } while (0)

int main(int argc, char *argv[])
{
    int in_fd, out_fd;
    struct stat sb;
    size_t filesize;
    char *in_map;
    char *anon_map;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <inputfile> <outputfile>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    in_fd = open(argv[1], O_RDONLY);
    if (in_fd == -1)
        handle_error("open input");

    if (fstat(in_fd, &sb) == -1)
        handle_error("fstat");

    filesize = sb.st_size;
    printf("Input filesize %ld bytes.\n", (long)filesize);

    in_map = mmap(NULL, filesize, PROT_READ, MAP_PRIVATE, in_fd, 0);
    if (in_map == MAP_FAILED)
        handle_error("mmap input");

    anon_map = mmap(NULL, filesize, PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (anon_map == MAP_FAILED)
        handle_error("mmap anonymous");

    memcpy(anon_map, in_map, filesize);

    out_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (out_fd == -1)
        handle_error("open output");

    if (write(out_fd, anon_map, filesize) != filesize)
        handle_error("write");

    munmap(in_map, filesize);
    munmap(anon_map, filesize);
    close(in_fd);
    close(out_fd);

    return 0;
}

