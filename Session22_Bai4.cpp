
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ORDERS 300

typedef struct {
    int ngay;
    int thang;
    int nam;
} Date;

typedef struct {
    char MaDonHang[30];
    char TenKhachHang[100];
    Date NgayDatHang;
    double TongTien;
    char TrangThai[20];
} DonHang;

void trim_newline(char *s){size_t l=strlen(s);if(l>0&&s[l-1]=='\n')s[l-1]='\0';}

void inputLine(const char *p, char *buf, size_t sz){
    printf("%s", p);
    if(fgets(buf, sz, stdin)==NULL){buf[0]='\0';return;}
    trim_newline(buf);
}

int findByCode(DonHang a[], int n, const char *code){
    for(int i=0;i<n;i++) if(strcmp(a[i].MaDonHang, code)==0) return i;
    return -1;
}

void inputDate(Date *d){
    printf("Ngay: "); scanf("%d",&d->ngay); getchar();
    printf("Thang: "); scanf("%d",&d->thang); getchar();
    printf("Nam: "); scanf("%d",&d->nam); getchar();
}

int validStatus(const char *s){
    return strcmp(s,"Dang xu ly")==0 || strcmp(s,"Da giao")==0 || strcmp(s,"Huy")==0;
}

void inputStatus(char *buf, size_t sz){
    while(1){
        inputLine("Trang thai (Dang xu ly/Da giao/Huy): ", buf, sz);
        if(validStatus(buf)) break;
        printf("Trang thai khong hop le.\n");
    }
}

void inputOrder(DonHang *o){
    inputLine("Ma don hang: ", o->MaDonHang, sizeof(o->MaDonHang));
    inputLine("Ten khach hang: ", o->TenKhachHang, sizeof(o->TenKhachHang));
    inputDate(&o->NgayDatHang);
    printf("Tong tien: "); scanf("%lf",&o->TongTien); getchar();
    inputStatus(o->TrangThai, sizeof(o->TrangThai));
}

void printOrder(const DonHang *o, int idx){
    printf("Don hang %d:\n", idx);
    printf("  Ma: %s\n", o->MaDonHang);
    printf("  Ten KH: %s\n", o->TenKhachHang);
    printf("  Ngay dat: %02d/%02d/%04d\n", o->NgayDatHang.ngay, o->NgayDatHang.thang, o->NgayDatHang.nam);
    printf("  Tong tien: %.2f\n", o->TongTien);
    printf("  Trang thai: %s\n", o->TrangThai);
}

void addOrder(DonHang a[], int *n){
    if(*n>=MAX_ORDERS){printf("Danh sach da day.\n");return;}
    DonHang o; inputOrder(&o);
    if(findByCode(a,*n,o.MaDonHang)!=-1){printf("Trung ma don hang.\n");return;}
    a[*n]=o; (*n)++; printf("Da them. Tong: %d\n", *n);
}

void showAll(DonHang a[], int n){
    if(n==0){printf("Danh sach rong.\n");return;}
    for(int i=0;i<n;i++) printOrder(&a[i], i+1);
}

void updateStatusByCode(DonHang a[], int n){
    char code[30]; inputLine("Nhap ma don hang can cap nhat: ", code, sizeof(code));
    int idx=findByCode(a,n,code);
    if(idx==-1){printf("Khong tim thay.\n");return;}
    inputStatus(a[idx].TrangThai, sizeof(a[idx].TrangThai));
    printf("Da cap nhat.\n");
}

void deleteByCode(DonHang a[], int *n){
    char code[30]; inputLine("Nhap ma don hang can xoa: ", code, sizeof(code));
    int idx=findByCode(a,*n,code);
    if(idx==-1){printf("Khong tim thay.\n");return;}
    for(int i=idx;i<*n-1;i++) a[i]=a[i+1];
    (*n)--; printf("Da xoa. Con lai: %d\n", *n);
}

int cmpAsc(const void *p1, const void *p2){
    const DonHang *a=(const DonHang*)p1;
    const DonHang *b=(const DonHang*)p2;
    if(a->TongTien<b->TongTien) return -1;
    if(a->TongTien>b->TongTien) return 1;
    return 0;
}
int cmpDesc(const void *p1, const void *p2){return -cmpAsc(p1,p2);}

void sortByAmount(DonHang a[], int n){
    if(n<=1){printf("Danh sach khong can sap xep.\n");return;}
    int c;
    printf("Chon kieu sap xep: 1-Tang dan, 2-Giam dan: ");
    if(scanf("%d",&c)!=1){getchar();return;}
    getchar();
    if(c==1) qsort(a,n,sizeof(DonHang),cmpAsc);
    else if(c==2) qsort(a,n,sizeof(DonHang),cmpDesc);
    else {printf("Lua chon khong hop le.\n");return;}
    printf("Da sap xep theo tong tien.\n");
}

void searchByCode(DonHang a[], int n){
    char code[30]; inputLine("Nhap ma don hang can tim: ", code, sizeof(code));
    int idx=findByCode(a,n,code);
    if(idx==-1){printf("Khong tim thay.\n");return;}
    printOrder(&a[idx], idx+1);
}

int main(){
    DonHang ds[MAX_ORDERS];
    int n=0, ch;
    while(1){
        printf("\n---------- MENU ----------\n");
        printf("1. Nhap thong tin don hang\n");
        printf("2. Hien thi thong tin don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma don hang\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma don hang\n");
        printf("7. Thoat\n");
        printf("Chon: ");
        if(scanf("%d",&ch)!=1){getchar();continue;}
        getchar();
        if(ch==7) break;
        if(ch==1) addOrder(ds,&n);
        else if(ch==2) showAll(ds,n);
        else if(ch==3) updateStatusByCode(ds,n);
        else if(ch==4) deleteByCode(ds,&n);
        else if(ch==5) sortByAmount(ds,n);
        else if(ch==6) searchByCode(ds,n);
        else printf("Lua chon khong hop le.\n");
    }
    return 0;
}

