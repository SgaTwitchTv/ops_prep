#ifndef TTPD_H
#define TTPD_H

#include <stdio.h>

// Practice substitute for the missing lab header. Times are in milliseconds.
#define MIN_BEAD_TIME 20
#define MAX_BEAD_TIME 80
#define TARGET_BRACELETS 7
#define MAX_FAILED 5
#define CAT_INTERVAL 250
#define CAT_NAP_TIME 100

static const char *const TRACKLIST[] = {
    "FORTNIGHT", "THE TORTURED POETS DEPARTMENT", "MY BOY ONLY BREAKS HIS FAVORITE TOYS",
    "DOWN BAD", "SO LONG LONDON", "BUT DADDY I LOVE HIM", "FRESH OUT THE SLAMMER",
    "FLORIDA", "GUILTY AS SIN", "WHOS AFRAID OF LITTLE OLD ME", "I CAN FIX HIM NO REALLY I CAN",
    "LOML", "I CAN DO IT WITH A BROKEN HEART", "THE SMALLEST MAN WHO EVER LIVED",
    "THE ALCHEMY", "CLARA BOW", "I HATE IT HERE"
};
static const char *const CAT_NAMES[] = {"Meredith", "Olivia", "Benjamin"};

#define TRACK_COUNT ((int)(sizeof TRACKLIST / sizeof TRACKLIST[0]))
#define CAT_COUNT ((int)(sizeof CAT_NAMES / sizeof CAT_NAMES[0]))

static inline void print_beads(const int beads[26])
{
    for (int i = 0; i < 26; ++i)
        printf("%c: %d%c", 'A' + i, beads[i], i == 12 || i == 25 ? '\n' : ' ');
}

#endif
