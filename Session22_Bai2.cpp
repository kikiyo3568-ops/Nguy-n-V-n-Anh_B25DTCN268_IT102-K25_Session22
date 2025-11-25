
#include <stdio.h>
#include <string.h>

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phoneNumber[15];
    char email[50];
} Contact;

void trim_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') s[len - 1] = '\0';
}

void inputLine(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    trim_newline(buf);
}

void addContact(Contact a[], int *n) {
    if (*n >= MAX_CONTACTS) {
        printf("Danh sach da day.\n");
        return;
    }
    Contact c;
    inputLine("Nhap ten: ", c.name, sizeof(c.name));
    inputLine("Nhap so dien thoai: ", c.phoneNumber, sizeof(c.phoneNumber));
    inputLine("Nhap email: ", c.email, sizeof(c.email));
    a[*n] = c;
    (*n)++;
    printf("Da them lien he. Tong so: %d\n", *n);
}

void displayContacts(Contact a[], int n) {
    if (n == 0) {
        printf("Chua co lien he.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("Lien he %d:\n", i + 1);
        printf("  Ten: %s\n", a[i].name);
        printf("  SDT: %s\n", a[i].phoneNumber);
        printf("  Email: %s\n", a[i].email);
    }
}

int findByName(Contact a[], int n, const char *name) {
    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].name, name) == 0) return i;
    }
    return -1;
}

void searchContact(Contact a[], int n) {
    char key[50];
    inputLine("Nhap ten can tim: ", key, sizeof(key));
    int idx = findByName(a, n, key);
    if (idx == -1) {
        printf("Khong tim thay lien he.\n");
    } else {
        printf("Tim thay:\n");
        printf("  Ten: %s\n", a[idx].name);
        printf("  SDT: %s\n", a[idx].phoneNumber);
        printf("  Email: %s\n", a[idx].email);
    }
}

void deleteContact(Contact a[], int *n) {
    char key[50];
    inputLine("Nhap ten can xoa: ", key, sizeof(key));
    int idx = findByName(a, *n, key);
    if (idx == -1) {
        printf("Khong tim thay lien he.\n");
        return;
    }
    for (int i = idx; i < *n - 1; i++) a[i] = a[i + 1];
    (*n)--;
    printf("Da xoa. Con lai: %d\n", *n);
}

int main() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    int choice;

    while (1) {
        printf("\n--------- MENU ---------\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        if (scanf("%d", &choice) != 1) {
            getchar();
            continue;
        }
        getchar();

        if (choice == 0) break;
        if (choice == 1) {
            addContact(contacts, &count);
        } else if (choice == 2) {
            displayContacts(contacts, count);
        } else if (choice == 3) {
            searchContact(contacts, count);
        } else if (choice == 4) {
            deleteContact(contacts, &count);
        } else {
            printf("Lua chon khong hop le.\n");
        }
    }
    return 0;
}

