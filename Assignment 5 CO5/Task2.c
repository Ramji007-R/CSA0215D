
#include "event.h"
#include <errno.h>

/* Function to display file contents */
static void show_file(const char *title, const char *path) {
    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        perror("fopen(read)");
        return;
    }

    printf("\n---- %s ----\n", title);

    char line[MAX_LINE];
    int n = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        fputs(line, stdout);
        n++;
    }

    printf("---- (%d lines) ----\n", n);

    fclose(fp);
}

int main(void) {

    /* 1. Create a new file using write mode */

    FILE *fp = fopen(LOG_FILE, "w");

    if (fp == NULL) {
        perror("fopen(w)");
        return 1;
    }

    fputs("#ID|SOURCE|TIMESTAMP|TYPE|MESSAGE\n", fp);

    fprintf(fp, "1|LAB01|2026-11-22 08:00:05|INFO|Lab opened\n");

    fprintf(fp, "2|LIB01|2026-11-22 08:15:40|ACCESS|Student 4521 checked out a book\n");

    fclose(fp);

    show_file("BEFORE append", LOG_FILE);


    /* 2. Append a new record using append mode */

    fp = fopen(LOG_FILE, "a");

    if (fp == NULL) {
        perror("fopen(a)");
        return 1;
    }

    fprintf(fp, "3|GATE01|2026-11-22 08:30:10|WARNING|Invalid ID card swiped\n");

    fclose(fp);

    show_file("AFTER append", LOG_FILE);


    /* 3. Demonstrate a+ mode */

    fp = fopen(LOG_FILE, "a+");

    if (fp == NULL) {
        perror("fopen(a+)");
        return 1;
    }

    fprintf(fp, "4|LAB02|2026-11-22 09:01:00|ERROR|Projector failure\n");

    fflush(fp);

    long size = ftell(fp);

    rewind(fp);

    char first[MAX_LINE];

    if (fgets(first, sizeof(first), fp) != NULL) {
        printf("\na+ mode: file size so far = %ld bytes\n", size);
        printf("First line = %s", first);
    }

    fclose(fp);


    /* 4. Error handling demonstration */

    FILE *bad = fopen("no_such_dir/missing.log", "r");

    if (bad == NULL) {
        printf("\nError handling demo -> fopen failed: %s (errno=%d)\n",
               strerror(errno), errno);
    }
    else {
        fclose(bad);
    }


    /* 5. Text and binary file operations */

    Event e = {
        5,
        "LAB01",
        "2026-11-22 09:10:00",
        "INFO",
        "Experiment started"
    };

    char txt[MAX_LINE];

    format_event(&e, txt, sizeof(txt));


    /* Write structure into binary file */

    FILE *b = fopen("events.bin", "wb");

    if (b == NULL) {
        perror("fopen(wb)");
        return 1;
    }

    if (fwrite(&e, sizeof(e), 1, b) != 1) {
        perror("fwrite");
        fclose(b);
        return 1;
    }

    fclose(b);


    /* Read structure from binary file */

    b = fopen("events.bin", "rb");

    if (b == NULL) {
        perror("fopen(rb)");
        return 1;
    }

    fseek(b, 0, SEEK_END);

    long bin_size = ftell(b);

    rewind(b);

    Event back;

    size_t got = fread(&back, sizeof(back), 1, b);

    fclose(b);

    if (got != 1) {
        printf("Binary file read failed.\n");
        return 1;
    }


    /* Display text and binary record details */

    printf("\nText record length : %zu bytes -> %s",
           strlen(txt), txt);

    printf("Binary record length: %ld bytes "
           "(sizeof(Event)=%zu), fread items=%zu, id=%d msg=%s\n",
           bin_size, sizeof(Event), got, back.id, back.msg);


    printf("\nProgram executed successfully!\n");

    return 0;
}
