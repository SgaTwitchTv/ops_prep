#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdbool.h>

#define ERR(source)                     \
    do {                                \
        int saved_errno = errno;        \
        fprintf(stderr, "%s:%d: ",       \
                __FILE__, __LINE__);    \
        errno = saved_errno;            \
        perror(source);                 \
        exit(EXIT_FAILURE);             \
    } while (0)

enum { STEPS = 32, LINE_BYTES = 64, MAX_TOWERS = 5 };

/* init change v2*/
bool file_exists (const char *filename) 
{
    struct stat   buffer;   
    return (stat (filename, &buffer) == 0);
}

int init_recipe(const char* path)
{
    if (file_exists(path))
    {
        int fd = open(path, O_RDWR);
        if (fd == -1)
        {
            ERR("open");
        }

        off_t size = lseek(fd, 0, SEEK_END);
        if (size == (off_t)-1)
        {
            ERR("lseek");
        }

        if (size != 2048)
        {
            fprintf(stderr, "This book is not a recipe!\n");
            exit(EXIT_FAILURE);
        }

        return fd;
    }
    else
    {
        int fd = open(path, O_RDWR | O_CREAT, 0644);
        if (fd == -1)
        {
            ERR("open");
        }

        char line[64];
        memset(line, ' ', 63);
        line[63] = '\n';
        
        for (int i = 0; i < 32; i++)
        {
            if (write(fd, line, LINE_BYTES) != LINE_BYTES)
            {
                ERR("write");
            }
        }

        return fd;
    }
}

int open_granny(const char* path)
{
    struct stat sb;
    if (stat(path, &sb) == -1 || !S_ISFIFO(sb.st_mode))
    {
        fprintf(stderr, "There is no granny in %s\n", path);
        exit(EXIT_FAILURE);
    }
    
    int fd = open(path, O_RDONLY);
    if (fd == -1)
    {
        ERR("open");
    }

    return fd;
}

void receive_from_granny(int fd)
{
    size_t capacity = 256;
    char *buffer = malloc(capacity);
    if (buffer == NULL)
    {
        ERR("malloc");
    }

    while (true)
    {
        ssize_t bytes = read(fd, buffer, capacity);
        if (bytes == -1)
        {
            if (errno == EINTR)
            {
                continue;
            }

            ERR("read");
        }

        if (bytes == 0)
        {
            break;
        }

        if (write(STDOUT_FILENO, buffer, bytes) == -1)
        {
            ERR("write");
        }
    }

    free(buffer);
}

int main(int argc, char **argv)
{
    if (argc < 3 || argc > 2 + MAX_TOWERS) 
    {
        fprintf(stderr, "Usage: %s recipe tower1 [tower2 ... tower5]\n", argv[0]);
        return EXIT_FAILURE;
    }

    int recipe_fd = init_recipe(argv[1]);

    int granny_fd = open_granny(argv[2]);

    receive_from_granny(granny_fd);

    if (close(granny_fd) == -1)
    {
        ERR("close");
    }

    if (close(recipe_fd) == -1)
    {
        ERR("close");
    }

    // Stage 1: Prepare the recipe and echo one FIFO until EOF.
    // Stage 2: Reassemble messages and save valid steps.
    // Stage 3: Monitor multiple towers with poll.
    // Stage 4: Clean the mapped recipe and report the results.
    return EXIT_SUCCESS;
}
