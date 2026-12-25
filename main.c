/* Text File Analyzer: counts characters, words and lines in a text file. */
#include <stdio.h>
#include <ctype.h>
#include <string.h>

/* Holds the results for one file */
typedef struct {
    unsigned long characters, words, lines;
} FileStats;

/* Ask for the file name and remove the trailing newline. Returns 1 on success. */
int readFileName(char name[], int size)
{
    printf("Enter file name: ");
    if (fgets(name, size, stdin) == NULL)
        return 0;
    name[strcspn(name, "\n")] = '\0';
    return 1;
}

/* Read the file one character at a time and count. Returns 1 on success. */
int analyzeFile(const char *name, FileStats *stats)
{
    FILE *fp = fopen(name, "r");
    int ch, last = '\n', inWord = 0;

    if (fp == NULL)
        return 0;

    stats->characters = 0;
    stats->words = 0;
    stats->lines = 0;

    while ((ch = fgetc(fp)) != EOF) {
        stats->characters++;          /* includes spaces and newlines */
        if (ch == '\n')
            stats->lines++;
        if (isspace(ch)) {
            inWord = 0;               /* a space ends the current word */
        } else if (!inWord) {
            stats->words++;           /* first letter of a new word */
            inWord = 1;
        }
        last = ch;
    }

    if (ferror(fp)) {
        fclose(fp);
        return 0;
    }
    if (last != '\n')                 /* count a last line with no newline */
        stats->lines++;

    fclose(fp);
    return 1;
}

/* Print the results */
void displayStats(const FileStats *stats)
{
    printf("\n--- File Analysis ---\n");
    printf("Characters: %lu\n", stats->characters);
    printf("Words: %lu\n", stats->words);
    printf("Lines: %lu\n", stats->lines);
}

int main(void)
{
    char name[256];
    FileStats stats;

    if (!readFileName(name, sizeof name))
        return 1;

    if (!analyzeFile(name, &stats)) {
        printf("Unable to open or read file.\n");
        return 1;
    }

    displayStats(&stats);
    return 0;
}
