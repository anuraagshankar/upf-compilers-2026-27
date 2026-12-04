/*
 * Compilers
 * Input example code: Define simple .c and .h files to test your processing
 * File name: input.c
 * Additional files: input-example.h
 */
#include "input-example.h"

int main(int argc, char**argv) {

    int i;

    //printf("I am in main function \n");
    ofile = stdout; // default is stdout
    ofile = fopen( PRINTDESTFILE, "w");
    if(ofile == NULL)
        printf("Problem creating %s\n", PRINTDESTFILE);

    errfile = stdout; // default is stdout
    errfile = fopen( PRINTERRORFILE, "w");
    if(errfile == NULL)
        printf("Problem creating %s\n", PRINTERRORFILE);

    // Prints at most N arguments
    fprintf(ofile, "Arguments (PRINTERROR is ON):\n");
    for (i = 0; i < argc && i < N; i++) {
        fprintf(ofile, "%i: %s\n", i, argv[i]);
#ifdef PRINTWARNING
        if (PRINTWARNING == ON)
            fprintf(errfile, "warning print example %s \n", argv[i]);
#endif
#ifdef DEBUG
        printf("debug: argument %d\n", i);
#endif
    }

    fclose(ofile);
    fclose(errfile);

    return 0;
}
