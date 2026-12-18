#include <stdio.h>

#define MAX 100
#define QUESTIONS 10

struct Assessment {
    int id;
    int score[QUESTIONS];
    int total;
    float indicator[4];
};

const char questions[QUESTIONS][200] = {
    "Saya sulit mempertahankan fokus saat mengerjakan sesuatu.",
    "Perhatian saya mudah teralihkan setelah menonton video pendek.",
    "Saya sulit berkonsentrasi dalam waktu yang lama.",
    "Saya kesulitan berhenti scrolling meski sudah berniat untuk berhenti.",
    "Saya sering membuka aplikasi video pendek tanpa tujuan tertentu.",
    "Saya sulit mengontrol keinginan membuka video pendek.",
    "Saya sering menghabiskan waktu lebih lama dari yang direncanakan untuk scrolling.",
    "Saya terus menonton video berikutnya meskipun sebenarnya sadar sudah menghabiskan banyak waktu.",
    "Saya merasa cepat bosan ketika melakukan kegiatan yang tidak melibatkan konten digital.",
    "Saya sering mencari video pendek saat sedang merasa bosan."
};
const char names[4][40] = {"Kesulitan Fokus", "Kesulitan Kontrol Diri", "Kebiasaan Scrolling", "Kebosanan"};
const char plans[4][150] = {
    "Coba belajar selama 25 menit tanpa menggunakan HP.",
    "Atur batas waktu penggunaan aplikasi dan matikan notifikasi yang tidak diperlukan.",
    "Tentukan kapan akan berhenti scrolling sebelum membuka aplikasi.",
    "Saat bosan, pilih kegiatan menyenangkan yang tidak melibatkan layar."
};

// Read an integer and reject invalid input. -1 means end of input.
int input(int min, int max) {
    int value, ch, valid, result;
    while (1) {
        result = scanf("%d", &value);
        if (result == EOF) return -1;
        valid = result == 1;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            if (ch != ' ' && ch != '\t' && ch != '\r') valid = 0;
        }
        if (valid && value >= min && value <= max) return value;
        if (ch == EOF) return -1;
        printf("Invalid input. Enter %d-%d: ", min, max);
    }
}