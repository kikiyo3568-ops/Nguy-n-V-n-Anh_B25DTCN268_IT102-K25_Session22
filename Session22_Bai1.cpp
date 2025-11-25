
#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

void inputStudent(Student *s) {
    printf("Nhap ten: ");
    fgets(s->name, sizeof(s->name), stdin);
    size_t len = strlen(s->name);
    if (len > 0 && s->name[len - 1] == '\n') s->name[len - 1] = '\0';
    printf("Nhap tuoi: ");
    scanf("%d", &s->age);
    printf("Nhap diem: ");
    scanf("%f", &s->grade);
    getchar();
}

void displayStudents(Student a[], int n) {
    if (n == 0) {
        printf("Chua co du lieu hoc sinh.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("Hoc sinh %d:\n", i + 1);
        printf("  Ten: %s\n", a[i].name);
        printf("  Tuoi: %d\n", a[i].age);
        printf("  Diem: %.2f\n", a[i].grade);
    }
}

float averageGrade(Student a[], int n) {
    if (n == 0) return 0.0f;
    float sum = 0.0f;
    for (int i = 0; i < n; i++) sum += a[i].grade;
    return sum / n;
}

int main() {
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    while (1) {
        printf("\n---------- MENU ----------\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin hoc sinh\n");
        printf("3. Tinh diem trung binh tat ca hoc sinh\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        if (scanf("%d", &choice) != 1) {
            getchar();
            continue;
        }
        getchar();

        if (choice == 0) break;

        if (choice == 1) {
            if (count >= MAX_STUDENTS) {
                printf("Danh sach da day.\n");
                continue;
            }
            inputStudent(&students[count]);
            count++;
            printf("Da them hoc sinh. Tong so: %d\n", count);
        } else if (choice == 2) {
            displayStudents(students, count);
        } else if (choice == 3) {
            float avg = averageGrade(students, count);
            if (count == 0) {
                printf("Chua co du lieu hoc sinh.\n");
            } else {
                printf("Diem trung binh: %.2f\n", avg);
            }
        } else {
            printf("Lua chon khong hop le.\n");
        }
    }

    return 0;
}

