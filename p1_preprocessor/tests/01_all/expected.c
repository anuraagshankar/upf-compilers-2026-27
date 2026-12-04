 
 
#ifndef PP_H

 
 
#include <stdio.h>
#include <stdlib.h>




FILE *errfile;  
FILE *ofile;  

#endif

int main(int argc, char**argv) {

    int i;

     
    ofile = stdout;  
    ofile = fopen( "out.txt", "w");
    if(ofile == NULL)
        printf("Problem creating %s\n", "out.txt");

    errfile = stdout;  
    errfile = fopen( "errmsg.txt", "w");
    if(errfile == NULL)
        printf("Problem creating %s\n", "errmsg.txt");

     
    fprintf(ofile, "Arguments (PRINTERROR is ON):\n");
    for (i = 0; i < argc && i < 2; i++) {
        fprintf(ofile, "%i: %s\n", i, argv[i]);
        if (1 == 1)
            fprintf(errfile, "warning print example %s \n", argv[i]);
    }

    fclose(ofile);
    fclose(errfile);

    return 0;
}
