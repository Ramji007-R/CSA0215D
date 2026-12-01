
#ifndef EVENT_H
#define EVENT_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE 256
#define MAX_SRC 16
#define MAX_TYPE 16
#define MAX_MSG 128
#define TS_LEN 19
#define LOG_FILE "campus_events.log"
#define NUM_TYPES 4

static const char *TYPE_NAMES[NUM_TYPES] = {
    "INFO", "WARNING", "ERROR", "ACCESS"
};

typedef struct {
    int id;
    char src[MAX_SRC];
    char ts[TS_LEN + 1];
    char type[MAX_TYPE];
    char msg[MAX_MSG];
} Event;

static inline int type_index(const char *t) {
    for (int i = 0; i < NUM_TYPES; i++) {
        if (strcmp(t, TYPE_NAMES[i]) == 0)
            return i;
    }
    return -1;
}

static inline int valid_ts(const char *s) {
    if (strlen(s) != TS_LEN)
        return 0;

    for (int i = 0; i < TS_LEN; i++) {
        if (i == 4 || i == 7) {
            if (s[i] != '-') return 0;
        }
        else if (i == 10) {
            if (s[i] != ' ') return 0;
        }
        else if (i == 13 || i == 16) {
            if (s[i] != ':') return 0;
        }
        else if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }
    return 1;
}

static inline int parse_event(const char *line, Event *e) {
    char buf[MAX_LINE];

    if (strlen(line) >= MAX_LINE)
        return 0;

    strcpy(buf, line);
    buf[strcspn(buf, "\r\n")] = '\0';

    char *f[5];
    int n = 0;
    char *p = buf;

    while (n < 4) {
        char *bar = strchr(p, '|');

        if (bar == NULL)
            return 0;

        *bar = '\0';
        f[n++] = p;
        p = bar + 1;
    }

    f[4] = p;

    char *end;
    long id = strtol(f[0], &end, 10);

    if (*f[0] == '\0' || *end != '\0' || id <= 0)
        return 0;

    if (*f[1] == '\0' || strlen(f[1]) >= MAX_SRC)
        return 0;

    if (!valid_ts(f[2]))
        return 0;

    if (type_index(f[3]) < 0)
        return 0;

    if (strlen(f[4]) >= MAX_MSG)
        return 0;

    e->id = (int)id;

    strcpy(e->src, f[1]);
    strcpy(e->ts, f[2]);
    strcpy(e->type, f[3]);
    strcpy(e->msg, f[4]);

    return 1;
}

static inline void format_event(
    const Event *e, char *out, size_t n
) {
    snprintf(out, n, "%d|%s|%s|%s|%s\n",
             e->id, e->src, e->ts, e->type, e->msg);
}

#endif
