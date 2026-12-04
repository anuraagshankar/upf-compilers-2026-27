int main(void) {
    char name[10];
    int total = 007;

    if(total>3)
        total = total + 1;
    else
        total = total * 2;
    while (total > 0) {
        printf("total is big", total);
    }
    return total;
}
