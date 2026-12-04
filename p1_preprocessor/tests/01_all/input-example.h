/*
 * Compilers
 * Input example code: Define simple .c and .h files to test your processing
 * File name: input-example.h
 * Additional files: input.c
 */
#ifndef PP_H
#define PP_H

// Your pre-processor is not required to include c libraries.
// Just leave the include untouched.
#include <stdio.h>
#include <stdlib.h>

#define ON 1
#define OFF 0

#define PRINTDESTFILE "out.txt"
#define PRINTERRORFILE "errmsg.txt"

#define N 2
#define PRINTWARNING ON
#define PRINTERROR ON

FILE *errfile; // File where to write error messages
FILE *ofile; // File where to write program information

#endif
