#ifndef REPLACE_H
#define REPLACE_H

#include <stdio.h>

// Copies in to out, changing "x = <old_value>;" to "x = <new_value>;" in
// every line. Returns the number of lines changed.
int replace_value(FILE *in, FILE *out, const char *old_value, const char *new_value);

#endif
