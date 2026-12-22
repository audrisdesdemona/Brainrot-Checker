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


// Save to a temporary file first to protect the previous data.
int saveData(struct Assessment data[], int count, int nextID) {
    FILE *fp = fopen("assessment.tmp", "w");
    if (fp == NULL) return 0;
    fprintf(fp, "%d\n", nextID);
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d", data[i].id);
        for (int j = 0; j < QUESTIONS; j++) fprintf(fp, " %d", data[i].score[j]);
        fprintf(fp, "\n");
    }
    int failed = ferror(fp);
    if (fclose(fp) != 0) failed = 1;
    if (failed || rename("assessment.tmp", "assessment.txt") != 0) {
        remove("assessment.tmp"); return 0;
    }
    return 1;
}

// Load answers and recalculate results. Reject invalid stored data.
int loadData(struct Assessment data[], int *nextID) {
    FILE *fp = fopen("assessment.txt", "r");
    if (fp == NULL) return 0;
    int count = 0, id, result;
    if (fscanf(fp, "%d", nextID) != 1 || *nextID < 1 || *nextID > 1000001) { fclose(fp); return -1; }
    while ((result = fscanf(fp, "%d", &id)) == 1) {
        if (count == MAX || id < 1 || id >= *nextID || searchAssessment(data,count,id) != -1) { fclose(fp); return -1; }
        data[count].id = id;
        for (int j = 0; j < QUESTIONS; j++) {
            if (fscanf(fp, "%d", &data[count].score[j]) != 1 || data[count].score[j] < 1 || data[count].score[j] > 5) { fclose(fp); return -1; }
        }
        data[count] = calculateScore(data[count]);
        count++;
    }
    if (result != EOF || ferror(fp)) { fclose(fp); return -1; }
    fclose(fp);
    return count;
}

void viewHistory(struct Assessment data[], int count) {
    if (count == 0) { printf("No assessments yet.\n"); return; }
    printf("\n%-8s %-10s %s\n", "ID", "Score", "Category");
    for (int i = 0; i < count; i++)
        printf("%-8d %-10d %s\n", data[i].id, data[i].total, category(data[i].total));
}

void sortAssessment(struct Assessment data[], int count, int order) {
    struct Assessment sorted[MAX];
    for (int i = 0; i < count; i++) sorted[i] = data[i];
    for (int i = 0; i < count-1; i++) {
        for (int j = 0; j < count-i-1; j++) {
            if ((order == 1 && sorted[j].total > sorted[j+1].total) ||
                (order == 2 && sorted[j].total < sorted[j+1].total)) {
                struct Assessment temp = sorted[j];
                sorted[j] = sorted[j+1]; sorted[j+1] = temp;
            }
        }
    }
    viewHistory(sorted, count);
}


int main(void) {
    struct Assessment data[MAX], old;
    int nextID = 1, menu, id, index, answer, q, order, second;
    int count = loadData(data, &nextID);
    if (count < 0) { printf("Invalid assessment file. Data not changed.\n"); return 1; }
    do {
        printf("\n========================================\nBRAINROT CHECKER\nAssess, Understand, and Improve\n========================================\n");
        printf("1. Start Assessment\n2. View Assessment History\n3. Search Assessment\n4. Update Assessment\n5. Delete Assessment\n6. Sort Assessment Results\n7. Compare Assessment Results\n8. Exit\nChoose menu: ");
        menu = input(1,8);
        switch (menu) {
            case 1: // CREATE
                if (count == MAX || nextID > 1000000) { printf("Storage limit reached.\n"); break; }
                printf("\n1 = Sangat Tidak Setuju\n2 = Tidak Setuju\n3 = Netral\n4 = Setuju\n5 = Sangat Setuju\n");
                data[count].id = nextID;
                for (int i = 0; i < QUESTIONS; i++) {
                    printf("\n%d. %s\nAnswer (1-5): ", i+1, questions[i]);
                    answer = input(1,5);
                    if (answer == -1) return 0;
                    data[count].score[i] = answer;
                }
                data[count] = calculateScore(data[count]);
                if (saveData(data,count+1,nextID+1)) {
                    count++; nextID++; viewAnalysis(data[count-1]); printf("Assessment saved.\n");
                } else printf("Save failed. Assessment not added.\n");
                break;
            case 2: // READ
                viewHistory(data,count);
                break;
            case 3: // SEARCH
            case 4: // UPDATE
            case 5: // DELETE
                if (count == 0) { printf("No assessments yet.\n"); break; }
                printf("Enter assessment ID: "); id = input(1,1000000);
                if (id == -1) return 0;
                index = searchAssessment(data,count,id);
                if (index == -1) { printf("Assessment not found.\n"); break; }
                if (menu == 3) viewAnalysis(data[index]);