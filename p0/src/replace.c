#include <stdio.h>
#include <string.h>
#include "replace.h"

int replace_value(FILE *in, FILE *out, const char *old_value, const char *new_value) {
    char line[256];         // current line of the input file
    char pattern[64];       // text to look for
    int count = 0;          // number of lines changed

    // Build the pattern, e.g. "x = 1;"
    snprintf(pattern, sizeof(pattern), "x = %s;", old_value);

    // Read the input file line by line
    while (fgets(line, sizeof(line), in) != NULL) {
        // Position of the pattern in the line (NULL if it is not there)
        char *found = strstr(line, pattern);
        if (found != NULL && count == 0) {
            char *rest = found + strlen(pattern);       // text after the pattern
            *found = '\0';                              // line now ends before the pattern
            fprintf(out, "%sx = %s;%s", line, new_value, rest);
            count++;
        } else {
            // Copy the line unchanged
            fputs(line, out);
        }
    }
    return count;
}
