#include <stdio.h>

/* Prints a number
   and a message. */
int main(void) {
    int n = 5; // the number
    printf("%d\n", n /* inline */ + 1);
    printf("// and /* are not comments here\n");
    // printf("removed\n");
    return 0; /* one */ /* two */
}
