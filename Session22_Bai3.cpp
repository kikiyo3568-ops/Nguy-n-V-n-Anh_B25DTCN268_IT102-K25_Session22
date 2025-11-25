
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 200

typedef struct {
    int ngay;
    int thang;
    int nam;
} Date;

typedef struct {
    char MaSV[20];
    char HoTen[100];
    Date NgaySinh;
    char DiaChi[120];
    char DienThoai[20];
} SinhVien;

void trim_newline(char *s){size_t l=strlen(s);if(l>0&&s[l-1]=='\n')s[l-1]='\0';}

void inputLine(const char *p, char *buf, size_t sz){
    printf("%s", p);
    if(fgets(buf, sz, stdin)==NULL){buf[0]='\0';return;}
    trim_newline(buf);
}

int findIndexByMa(SinhVien a[], int n, const char *ma){
    for(int i=0;i<n;i++) if(strcmp(a[i].MaSV, ma)==0) return i;
    return -1;
}

void inputDate(Date *d){
    printf("Nhap ngay: "); scanf("%d",&d->ngay); getchar();
    printf("Nhap thang: "); scanf("%d",&d->thang); getchar();
    printf("Nhap nam: "); scanf("%d",&d->nam); getchar();
}

void inputSinhVien(SinhVien *sv){
    inputLine("Ma sinh vien: ", sv->MaSV, sizeof(sv->MaSV));
    inputLine("Ho va ten: ", sv->HoTen, sizeof(sv->HoTen));
    inputDate(&sv->NgaySinh);
    inputLine("Dia chi: ", sv->DiaChi, sizeof(sv->DiaChi));
    inputLine("Dien thoai: ", sv->DienThoai, sizeof(sv->DienThoai));
}

void printSinhVien(const SinhVien *sv, int idx){
    printf("Sinh vien %d:\n", idx);
    printf("  MaSV: %s\n", sv->MaSV);
    printf("  HoTen: %s\n", sv->HoTen);
    printf("  NgaySinh: %02d/%02d/%04d\n", sv->NgaySinh.ngay, sv->NgaySinh.thang, sv->NgaySinh.nam);
    printf("  DiaChi: %s\n", sv->DiaChi);
    printf("  DienThoai: %s\n", sv->DienThoai);
}

void displayAll(SinhVien a[], int n){
    if(n==0){printf("Danh sach rong.\n");return;}
    for(int i=0;i<n;i++) printSinhVien(&a[i], i+1);
}

void addSinhVien(SinhVien a[], int *n){
    if(*n>=MAX){printf("Danh sach da day.\n");return;}
    SinhVien sv; inputSinhVien(&sv);
    if(findIndexByMa(a, *n, sv.MaSV)!=-1){printf("Trung ma sinh vien.\n");return;}
    a[*n]=sv; (*n)++; printf("Da them. Tong: %d\n", *n);
}

void deleteByMa(SinhVien a[], int *n){
    char ma[20]; inputLine("Nhap ma sinh vien can xoa: ", ma, sizeof(ma));
    int idx=findIndexByMa(a, *n, ma);
    if(idx==-1){printf("Khong tim thay.\n");return;}
    for(int i=idx;i<*n-1;i++) a[i]=a[i+1];
    (*n)--; printf("Da xoa. Con lai: %d\n", *n);
}

void updateByMa(SinhVien a[], int n){
    char ma[20]; inputLine("Nhap ma sinh vien can cap nhat: ", ma, sizeof(ma));
    int idx=findIndexByMa(a, n, ma);
    if(idx==-1){printf("Khong tim thay.\n");return;}
    printf("Nhap thong tin moi:\n");
    inputLine("Ho va ten: ", a[idx].HoTen, sizeof(a[idx].HoTen));
    inputDate(&a[idx].NgaySinh);
    inputLine("Dia chi: ", a[idx].DiaChi, sizeof(a[idx].DiaChi));
    inputLine("Dien thoai: ", a[idx].DienThoai, sizeof(a[idx].DienThoai));
    printf("Da cap nhat.\n");
}

int cmpHoTen(const void *p1, const void *p2){
    const SinhVien *a=(const SinhVien*)p1;
    const SinhVien *b=(const SinhVien*)p2;
    return strcmp(a->HoTen, b->HoTen);
}

void sortByHoTen(SinhVien a[], int n){
    if(n<=1){printf("Danh sach khong can sap xep.\n");return;}
    qsort(a, n, sizeof(SinhVien), cmpHoTen);
    printf("Da sap xep theo ho ten (A-Z).\n");
}

void searchByMa(SinhVien a[], int n){
    char ma[20]; inputLine("Nhap ma sinh vien can tim: ", ma, sizeof(ma));
    int idx=findIndexByMa(a, n, ma);
    if(idx==-1){printf("Khong tim thay.\n");return;}
    printSinhVien(&a[idx], idx+1);
}

int main(){
    SinhVien ds[MAX];
    int n=0, ch;

    while(1){
        printf("\n---------- MENU -----------\n");
        printf("1. Nhap thong tin sinh vien\n");
        printf("2. Hien thi thong tin sinh vien\n");
        printf("3. Them sinh vien vao cuoi danh sach\n");
        printf("4. Xoa sinh vien theo ma sinh vien\n");
        printf("5. Cap nhat thong tin sinh vien theo ma sinh vien\n");
        printf("6. Sap xep sinh vien theo ho ten (A-Z)\n");
        printf("7. Tim kiem sinh vien theo ma sinh vien\n");
        printf("8. Thoat\n");
        printf("Chon: ");
        if(scanf("%d",&ch)!=1){getchar();continue;}
        getchar();
        if(ch==8) break;
        if(ch==1){SinhVien sv; inputSinhVien(&sv); printSinhVien(&sv, 1);}
        else if(ch==2){displayAll(ds, n);}
        else if(ch==3){addSinhVien(ds, &n);}
        else if(ch==4){deleteByMa(ds, &n);}
        else if(ch==5){updateByMa(ds, n);}
        else if(ch==6){sortByHoTen(ds, n);}
        else if(ch==7){searchByMa(ds, n);}
        else printf("Lua chon khong hop le.\n");
    }
    return 0;
}

