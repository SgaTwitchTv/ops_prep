#define _XOPEN_SOURCE 700

#include <stdio.h>      /* Basic input/output and file streams. */
#include <stdlib.h>     /* Memory allocation, exit, and conversions. */
#include <errno.h>      /* Error codes and errno. */
#include <string.h>     /* String and memory operations. */
#include <time.h>       /* Clocks, time, and nanosleep. */
#include <unistd.h>     /* POSIX system calls, fork, exec, read, write. */
#include <fcntl.h>      /* File descriptors: open and file flags. */
#include <sys/types.h> /* POSIX types such as pid_t. */
#include <sys/stat.h>  /* File information and permissions. */
#include <sys/wait.h>  /* Waiting for child processes. */
#include <signal.h>    /* Signals and process control. */
#include <pthread.h>   /* Threads, mutexes, and condition variables. */
#include <semaphore.h> /* POSIX semaphores. */
#include <stdbool.h>
#include <sys/uio.h>

/* Use after a failed call that sets errno, for example ERR("fork"). */
#define ERR(source)                     \
    do {                                \
        int saved_errno = errno;        \
        fprintf(stderr, "%s:%d: ",       \
                __FILE__, __LINE__);    \
        errno = saved_errno;            \
        perror(source);                 \
        exit(EXIT_FAILURE);             \
    } while (0)


typedef struct
{
    unsigned int size;
    char title[65];
} Book;

// Copying a file
void copia(const char* s1, const char* s2)
{
    // Open file descriptors
    int fd1 = open(s1, O_RDONLY);
    if (fd1 == -1)
    {
        ERR("open");
    }
    int fd2 = open(s2, O_WRONLY | O_CREAT, 0777);
    if (fd2 == -1)
    {
        ERR("open");
    }

    char fbuf[256];

    // a copying loop
    while (true)
    {
        ssize_t readSize = read(fd1, fbuf, 256);

        if (readSize == -1)
         {
            ERR("read");
        }

        if (readSize == 0)
        {
            break;
        }

        ssize_t written = 0;

        while (written < readSize)
        {
            ssize_t n = write(fd2, fbuf + written, readSize - written);

            if (n <= 0)
            {
                ERR("write");
            }

            written += n;
        }
    }

    if (close(fd2) == -1)
    {
        ERR("close");
    }
    if (close(fd1) == -1)
    {
        ERR("close");
    }
}

void writa(const char* path, const char* inp)
{
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1)
    {
        ERR("open");
    }

    // once again, write INPUT to FD, which has length strlen(inp)
    if (write(fd, inp, strlen(inp)) != (ssize_t)strlen(inp))
    {
        ERR("write");
    }

    if (close(fd) == -1)
    {
        ERR("close");
    }
}

void reada(const char* path)
{
    int fd = open(path, O_RDONLY);
    if(fd == -1)
    {
        ERR("open");
    }

    char buffer[256];
    ssize_t bytes;

    while((bytes = read(fd, buffer, sizeof(buffer))) > 0)
    {
    }

    printf("%s\n", buffer);

    if (bytes == -1)
    {
        ERR("read");
    }

    close(fd);
}

void from_bin_to_file(const char* path_from, const char* path_to)
{
    int fdfrom = open(path_from, O_RDONLY);
    if (fdfrom == -1)
    {
        ERR("open");
    }

    // Let's determine the size of the database
    struct stat sb;
    if (fstat(fdfrom, &sb) == -1)
    {
        ERR("fstat");
    }
    // since every element occupies 68 bytes, then we have n records:
    size_t n = sb.st_size / 68;


    // Now we can allocate
    Book *books = malloc(n * sizeof(*books));
    if (books == NULL)
    {
        ERR("malloc");
    }

    struct iovec *buffers = malloc(n * sizeof(*buffers));
    if (buffers == NULL)
    {
        ERR("malloc");
    }

    // In books we store data
    // In buffers we got a table that has information for the OS where to put that data
    for (int i = 0; i < n; i++)
    {
        buffers[i].iov_base = &books[i];
        buffers[i].iov_len = 68;

        books[i].title[64] = '\0';
    }

    // Here we read bytes from the file with readv
    ssize_t bytes = readv(fdfrom, buffers, n);
    if (bytes == -1)
    {
        ERR("readv");
    }
    if (bytes != sb.st_size)
    {
        fprintf(stderr, "Incomplete database read\n");
        exit(EXIT_FAILURE);
    }

    if (close(fdfrom) == -1)
    {
        ERR("close");
    }

    // Here we already got everything ready
    for (size_t i = 0; i < n; i++)
    {
        printf("Size: %u, Title: %s\n", books[i].size, books[i].title);

        books[i].size++;
    }

    int fd_out = open(path_to, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_out == -1)
    {
        ERR("open");
    }
    ssize_t bytes_written = writev(fd_out, buffers, n);

    if (close(fd_out) == -1)
    {
        ERR("close");
    }
    free(books);
    free(buffers);
}

int main(int argc, char *argv[])
{
    if(argc != 3)
    {
        ERR("za malo");
    }

    char* s1 = argv[1];
    //char* s2 = argv[2];
    
    //reada(s1);
    //writa(s1, s2);
    //copia(s1, s2);
    from_bin_to_file(argv[1], argv[2]);

    return EXIT_SUCCESS;
}
