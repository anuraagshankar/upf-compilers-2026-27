/*
 * Replaces the value of x in a C file.
 *
 * Usage:   replace <old value> <new value> <file>.c
 * Example: replace 1 2 input.c     "x = 1;" becomes "x = 2;" in input_out.c
 */
#include <stdio.h>
#include <string.h>
#include "p0_sample/src/replace.h"      // our own module, by its path from the top folder

// Builds the name of the output file from the name of the input file.
// Example: "input.c" becomes "input_out.c"
void get_output_filename(const char *input_name, char *output_name) {
    strcpy(output_name, input_name);

    int length = strlen(output_name);
    output_name[length - 2] = '\0';      // remove ".c"

    strcat(output_name, "_out.c");
}

int main(int argc, char **argv) {
    // argv[0] is the program name, followed by the three arguments
    if (argc != 4 || strlen(argv[3]) < 2) {
        printf("Usage: replace <old value> <new value> <file>.c\n");
        return 1;
    }

    // Open the input file for reading and the output file for writing
    char out_name[256];
    get_output_filename(argv[3], out_name);

    FILE *in = fopen(argv[3], "r");
    if (in == NULL) {
        printf("Error: cannot open %s\n", argv[3]);
        return 1;
    }
    FILE *out = fopen(out_name, "w");
    if (out == NULL) {
        printf("Error: cannot create %s\n", out_name);
        fclose(in);
        return 1;
    }

    // Do the replacement (see src/replace.c) and print the result
    int count = replace_value(in, out, argv[1], argv[2]);
    printf("Replaced: %d\n", count);

    fclose(in);
    fclose(out);
    return 0;
}
