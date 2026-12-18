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

// Calculate the total and average of each indicator.
struct Assessment calculateScore(struct Assessment a) {
    a.total = 0;
    for (int i = 0; i < QUESTIONS; i++) a.total += a.score[i];
    a.indicator[0] = (a.score[0]+a.score[1]+a.score[2])/3.0f;
    a.indicator[1] = (a.score[3]+a.score[4]+a.score[5])/3.0f;
    a.indicator[2] = (a.score[6]+a.score[7])/2.0f;
    a.indicator[3] = (a.score[8]+a.score[9])/2.0f;
    return a;
}

const char *category(int total) {
    if (total <= 20) return "Rendah";
    if (total <= 35) return "Sedang";
    return "Tinggi";
}

void viewAnalysis(struct Assessment a) {
    int rank[4] = {0,1,2,3};
    // Bubble sort the indicator indexes, highest first.
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3-i; j++) {
            if (a.indicator[rank[j]] < a.indicator[rank[j+1]]) {
                int temp = rank[j]; rank[j] = rank[j+1]; rank[j+1] = temp;
            }
        }
    }
    printf("\n=== HASIL ASSESSMENT ===\nID: %d\nSkor: %d/50\nKategori: %s\n", a.id, a.total, category(a.total));
    printf("\nUrutan indikator (semakin tinggi skor, semakin besar kesulitan yang kamu laporkan):\n");
    for (int i = 0; i < 4; i++)
        printf("%d. %s: %.2f/5\n", i+1, names[rank[i]], a.indicator[rank[i]]);
    printf("\nSaran Perbaikan Kebiasaan:\n");
    if (a.indicator[rank[0]] < 3.5f) printf("Pertahankan kebiasaan digital yang seimbang.\n");
    else {
        for (int i = 0; i < 4; i++)
            if (a.indicator[i] == a.indicator[rank[0]]) printf("- %s\n", plans[i]);
    }
    printf("Coba terapkan saran ini selama 7 hari, lalu isi assessment kembali.\n");
    printf("Program ini bersifat edukatif, bukan alat diagnosis klinis.\n");
}

// Linear search returns the array index, or -1 if not found.
int searchAssessment(struct Assessment data[], int count, int id) {
    for (int i = 0; i < count; i++) if (data[i].id == id) return i;
    return -1;
}