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
    int *act_bracelets;

    pthread_mutex_t *mutex_act;
    pthread_mutex_t *mutexes;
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

// STAGE 1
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

// STAGE 2
void *swifties_work(void *arg)
{
    Swiftie *self = arg;

    // We add completed and failed counters there
    int completed = 0;
    int failed = 0;

    while (completed < TARGET_BRACELETS && failed < MAX_FAILED)
    {
        int song_idx = rand_r(&self->seed) % TRACK_COUNT;

        const char *song = TRACKLIST[song_idx]; //...and put its name into string

        char bracelet[strlen(song) + 1];
        int collected = 0;
        bool success = true;

        for (int i = 0; song[i] != '\0'; i++)
        {
            char letter = song[i];
            if (letter == ' ')
            {
                continue;
            }
            
            // Here we lock our operation in a mutex...
            int idx = letter - 'A';
            pthread_mutex_lock(&self->mutexes[idx]);
            if (self->boxes[idx] == 0)
            {
                pthread_mutex_unlock(&self->mutexes[idx]);

                printf("[%d] Swiftie ran out of '%c' while making \"%s\"! Returning beads...\n", self->id, letter, song);
                success = false;
                break;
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
            pthread_mutex_unlock(&self->mutexes[idx]);
        }

        bracelet[collected] = '\0';

        if (success)
        {
            completed++;
            printf("[%d] Swiftie finished bracelet: \"%s\"\n", self->id, bracelet);

            // Increment global counter under mutex
            pthread_mutex_lock(self->mutex_act);    // self->mutex_act IS A POINTER, SO WE DONT AHVE TO ADD & HERE...
            (*self->act_bracelets)++;   //...SO HERE WE ALSO REFERENCE WITH *...
            pthread_mutex_unlock(self->mutex_act);
        }
        else
        {
            failed++;

            // Return collected beads
            for (int j = 0; j < collected; j++)
            {
                int idx = bracelet[j] - 'A';

                pthread_mutex_lock(&self->mutexes[idx]);    //...BUT HERE WE HAVE THE VALUES, BECAUSE THE WHOLE ARRAY IS ONLY THE POINTER, NOT ITS ELEMENTS!!!
                self->boxes[idx]++;
                pthread_mutex_unlock(&self->mutexes[idx]);
            }
        }
    }

    if (failed == MAX_FAILED)
    {
        printf("[%d] I hate it here: Swiftie gave up after %d failed bracelets!\n", self->id, failed);
    }

    return NULL;
}

void stage_2(int s, int b, int *bead_boxes, int *act_bracelets)
{
    Swiftie *swifties = malloc(s * sizeof(Swiftie));
    if (swifties == NULL)
    {
        ERR("malloc");
    }

    // Here we initialize mutexes
    pthread_mutex_t mutex_act;
    pthread_mutex_init(&mutex_act, NULL);

    pthread_mutex_t *mutexes = malloc(26 * sizeof(*mutexes));
    if (mutexes == NULL)
    {
        ERR("malloc");
    }
    for (int i = 0; i < 26; i++)
    {
        check_thread(pthread_mutex_init(&mutexes[i], NULL), "pthread_mutex_init");
    }
    
    for (int i = 0; i < s; i++)
    {
        swifties[i].id = i + 1;
        swifties[i].seed = (unsigned int)time(NULL) + i;
        swifties[i].boxes = bead_boxes;
        swifties[i].act_bracelets = act_bracelets;

        swifties[i].mutex_act = &mutex_act;
        swifties[i].mutexes = mutexes;

        check_thread(pthread_create(&swifties[i].tid, NULL, swifties_work, &swifties[i]), "pthread_create");
    }

    // Here join the threads
    for (int i = 0; i < s; i++)
    {
        check_thread(pthread_join(swifties[i].tid, NULL), "pthread_join");
    }

    // Here destroy the mutexes
    for (int i = 0; i < 26; i++)
    {
        pthread_mutex_destroy(&mutexes[i]);
    }

    pthread_mutex_destroy(&mutex_act);

    // And here free the tables
    free(mutexes);
    free(swifties);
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

    if (s < 1 || b < 1)
    {
        fprintf(stderr, "s and b must be positive\n");
        return EXIT_FAILURE;
    }

    int bead_boxes[26];
    int act_bracelets = 0;

    init_beads(b, bead_boxes);
    print_beads(bead_boxes);

    /*
    print_beads(bead_boxes);
    stage_1(s, b, bead_boxes);
    print_beads(bead_boxes);
    */

    stage_2(s, b, bead_boxes, &act_bracelets);

    printf("Total bracelets completed: %d\n", act_bracelets);
    print_beads(bead_boxes);

    return EXIT_SUCCESS;
}
