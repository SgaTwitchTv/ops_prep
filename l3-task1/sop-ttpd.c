#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "ttpd.h"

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
    pthread_t tid;
    int id;
    unsigned int seed;
    int *boxes;
} Swiftie;

void check_thread(int err, const char *name)
{
    if (err != 0)
    {
        errno = err;
        ERR(name);
    }
}

void init_beads(const int b, int *bead_boxes)
{
    for (int i = 0; i < 26; i++)
    {
        bead_boxes[i] = b;
    }
}

void *swiftie_work(void *arg)
{
    Swiftie *self = arg;

    // Choose a song index...
    int song_idx = rand_r(&self->seed) % TRACK_COUNT;
    const char *song = TRACKLIST[song_idx]; //...and put its name into string

    char bracelet[strlen(song) + 1];
    int collected = 0;

    // Now lets iterate
    for (int i = 0; song[i] != '\0'; i++)
    {
        // We go letter by letter
        char letter = song[i]; // Here we take a char...
        if (letter == ' ')
        {
            continue;
        }

        int idx = letter - 'A'; //...and here we convert it into index -> A is 0, Z is 25
        if (self->boxes[idx] == 0)
        {
            continue; // If no beads remaining of that letter then skip that shit
        }

        // The ms time for sleeping...
        int ms = MIN_BEAD_TIME + rand_r(&self->seed) % (MAX_BEAD_TIME - MIN_BEAD_TIME + 1);
        
        struct timespec ts = {
            .tv_sec = ms / 1000,
            .tv_nsec = (ms % 1000) * 1000000L
        };

        nanosleep(&ts, NULL);   //...and here the sleep itself

        self->boxes[idx]--;
        bracelet[collected] = letter;
        collected++;
    }

    // Finally just append the \0 in the end of the bracelet string
    bracelet[collected] = '\0';

    printf("[%ld] Swiftie id: %d finished bracelet of song %s: %s\n", self->tid, self->id, song, bracelet);

    return NULL;
}

void stage_1(int s, int b, int *bead_boxes)
{
    Swiftie swiftie;
    swiftie.id = 1;
    swiftie.seed = (unsigned int)time(NULL);
    swiftie.boxes = bead_boxes;

    check_thread(pthread_create(&swiftie.tid, NULL, swiftie_work, &swiftie), "pthread_create");
    check_thread(pthread_join(swiftie.tid, NULL), "pthread_join");
}

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s s b\n", argv[0]);
        return EXIT_FAILURE;
    }

    int s = atoi(argv[1]);
    int b = atoi(argv[2]);

    int bead_boxes[26];
    int act_bracelets = 0;
    
    init_beads(b, bead_boxes);
    print_beads(bead_boxes);
    stage_1(s, b, bead_boxes);
    print_beads(bead_boxes);

    // TODO: Stage 1
    return EXIT_SUCCESS;
}
