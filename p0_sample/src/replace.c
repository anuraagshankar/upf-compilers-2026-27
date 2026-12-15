#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "p0_sample/src/replace.h"

// Returns 1 if c can be part of a name (a letter, a digit or _), 0 otherwise.
static int is_name_char(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

// Writes line to out, with every pattern ("x = <old value>;") changed to
// "x = <new value>;". A pattern at the end of a longer name, as in "max = 1;",
// is not changed. Returns the number of patterns changed.
// static: only used in this file.
static int replace_in_line(const char *line, FILE *out, const char *pattern,
                           const char *new_value) {
    int length = strlen(pattern);
    int replaced = 0;       // number of patterns changed in this line
    int i = 0;              // position in the line

    while (line[i] != '\0') {
        // The pattern starts at position i, and not inside a longer name
        if (strncmp(&line[i], pattern, length) == 0 && (i == 0 || !is_name_char(line[i - 1]))) {
            fprintf(out, "x = %s;", new_value);
            i += length;    // skip the pattern
            replaced++;
        } else {
            fputc(line[i], out);    // copy the character unchanged
            i++;
        }
    }
    return replaced;
}

int replace_value(FILE *in, FILE *out, const char *old_value, const char *new_value) {
    char line[256];         // current line of the input file
    char pattern[64];       // text to look for
    int count = 0;          // number of lines changed

    // Build the pattern, e.g. "x = 1;"
    snprintf(pattern, sizeof(pattern), "x = %s;", old_value);

    // Read the input file line by line
    while (fgets(line, sizeof(line), in) != NULL) {
        if (strstr(line, pattern) != NULL && count == 0) {
            int temp = 5;
            // The line contains the pattern: change it
            int replaced = replace_in_line(line, out, pattern, new_value);
            if (replaced > 0) {
                count++;
            }
        } else {
            // Copy the line unchanged
            fputs(line, out);
        }
    }
    return count;
}
