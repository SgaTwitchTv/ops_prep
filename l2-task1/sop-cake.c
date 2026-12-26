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

bool file_exists (char *filename) 
{
    struct stat   buffer;   
    return (stat (filename, &buffer) == 0);
}

void init_recipe(const char* path)
{
    if (file_exists(path))
    {
        int fd = open(path, O_RDONLY);
        if (fd == -1)
        {
            ERR("open");
        }

        struct stat sb;
        if (fstat(fd, &sb) == -1)
        {
            ERR("fstat");
        }

        if (sb.st_size != 2048)
        {
            ERR("This book is not a recipe!\n");
        }

        close(fd);
    }
    else
    {
        int fd = open(path, O_RDWR | O_CREAT, 0644);
        if (fd == -1)
        {
            ERR("open");
        }
        
        for (int i = 0; i < 32; i++)
        {
            for (int j = 0; j < 63; j++)
            {
                if (write(fd, " ", 1) != 1)
                {
                    ERR("write");
                }
            }

            if (write(fd, "\n", 1) != 1)
            {
                ERR("write");
            }
        }

        close(fd);
    }

}

int main(int argc, char **argv)
{
    if (argc < 3 || argc > 2 + MAX_TOWERS) 
    {
        fprintf(stderr, "Usage: %s recipe tower1 [tower2 ... tower5]\n", argv[0]);
        return EXIT_FAILURE;
    }

    init_recipe(argv[1]);

    // Stage 1: Prepare the recipe and echo one FIFO until EOF.
    // Stage 2: Reassemble messages and save valid steps.
    // Stage 3: Monitor multiple towers with poll.
    // Stage 4: Clean the mapped recipe and report the results.
    fprintf(stderr, "Starter only. Implement stage 1 first.\n");
    return EXIT_FAILURE;
}
