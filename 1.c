#include <stdio.h>

int main() {
    int a, b, c;

    printf("Masukkan angka 10: ");
    scanf("%d", &a);
    printf("Masukkan angka 2: ");
    scanf("%d", &b);
    printf("Masukkan angka 3: ");
    scanf("%d", &c);

    if (a >= b && a >= c) {
        printf("Angka  terbesae: %d\n", a);
    } else if (b >= a && b >= c) {
        printf("Angka terbesar: %d\n", b);
    } else {
        printf("Angka terbesar: %d\n", c);
    }

    return 0;
}
