#ifndef REPLACE_H
#define REPLACE_H

#include <stdio.h>

// Copies in to out, changing every "x = <old_value>;" to "x = <new_value>;".
// Returns the number of lines changed.
int replace_value(FILE *in, FILE *out, const char *old_value, const char *new_value);

#endif
