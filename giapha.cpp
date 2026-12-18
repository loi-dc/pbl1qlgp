#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Mau sac terminal
#define R     "\033[0m"       // Mac dinh
#define DO    "\033[1;91m"    // Do sang
#define VANG  "\033[1;93m"    // Vang sang 
#define LA    "\033[1;92m"    // Xanh la sang
#define DUONG "\033[1;94m"    // Xanh duong
#define TIM   "\033[1;95m"    // Tim sang (Hong)
#define TRANG "\033[1;97m"    // Trang sang
#define MO    "\033[1;96m"    // Xanh ngoc sang (Cyan)

#define MAX        200
#define FILE_DATA "data.dat"

// 
typedef struct Node {
    char ten[50];
    char gioitinh[10];   // "nam" hoac "nu"
    int namsinh;         
    int nammat;          
    struct Node *con;    
    struct Node *em;    
    struct Node *cha;    
} Node;
    
Node *ds[MAX];
int   n   = 0;
Node *goc = NULL;

void xoa_stdin() { int c; while ((c = getchar()) != '\n' && c != EOF); }
void xoa_newline(char *s) { s[strcspn(s, "\n")] = 0; }

void in_dong(char ch, int len, const char *mau) {
    printf("%s", mau);
    for (int i = 0; i < len; i++) putchar(ch);
    printf(R "\n");
}

void in_giua(const char *text, int width, const char *mau) {
    int w = 0;
    for (int i = 0; text[i]; ) {
        unsigned char c = (unsigned char)text[i];
        int b = (c >= 0xF0) ? 4 : (c >= 0xE0) ? 3 : (c >= 0x80) ? 2 : 1;
        w += (c >= 0xF0) ? 2 : 1;
        i += b;
    }
    for (int i = 0; i < (width - w) / 2; i++) putchar(' ');
    printf("%s%s" R "\n", mau, text);
}

void in_banner() {
    in_giua("TRUONG DAI HOC BACH KHOA", 80, MO);
    in_giua("KHOA CONG NGHE THONG TIN", 80, MO);
    in_giua("============== o0o ==============", 80, TRANG);
    printf("\n\n");

    in_giua("DO AN LAP TRINH TINH TOAN", 80, VANG);
    printf("\n");
    in_giua("DE TAI: CHUONG TRINH QUAN LY GIA PHA", 80, LA);
    printf("\n\n");

    printf(TRANG "                   Nguoi huong dan     : ThS. TRAN HO THUY TIEN\n" R);
    printf(TRANG "                   Sinh vien thuc hien : Le Nguyen Bao Nguyen\n" R);
    printf(TRANG "                                         Le Duc Loi\n" R);
    printf(TRANG "                   Lop                 : 25Nh11\n" R);
    printf("\n");

    in_giua("Da Nang, 06/2026", 80, VANG);
    in_giua("--------------------------------------------------", 80, MO);
    printf("\n");
}

// Thong bao ngan
void ok (const char *s) { printf(LA    "  [V] %s\n" R, s); }
void loi(const char *s) { printf(DO    "  [X] %s\n" R, s); }
void tt (const char *s) { printf(DUONG "  [i] %s\n" R, s); }
void kq (const char *s) { printf(VANG  "  [>] %s\n" R, s); }

// cac thao tac tren cay
Node *tao(char ten[], char gt[], int namsinh, int nammat) {
    Node *p = (Node*)malloc(sizeof(Node));
    strcpy(p->ten, ten);
    strcpy(p->gioitinh, gt);
    p->namsinh = namsinh;
    p->nammat = nammat;
    p->con = p->em = p->cha = NULL;
    return p;
}

void them_con(Node *parent, Node *child) {
    child->cha = parent;
    if (!parent->con) { parent->con = child; return; }
    Node *t = parent->con;
    while (t->em) t = t->em;
    t->em = child;
}

Node *tim(char ten[]) {
    for (int i = 0; i < n; i++)
        if (!strcmp(ds[i]->ten, ten)) return ds[i];
    return NULL;
}

int thu_tu(Node *p) {
    if (!p->cha) return 0;
    Node *t = p->cha->con; int i = 0;
    while (t) { if (t == p) return i; i++; t = t->em; }
    return -1;
}

int so_con(Node *p) {
    int c = 0; Node *t = p->con;
    while (t) { c++; t = t->em; }
    return c;
}

//doc file
void doc_file() {
    for (int i = 0; i < n; i++) free(ds[i]);
    n = 0; goc = NULL;
    FILE *f = fopen(FILE_DATA, "r");
    if (!f) { loi("Khong mo duoc data.dat"); return; }
    
    char ten[50], gt[10], cha[50];
    int ns, nm;
    
    while (fscanf(f, " %[^,], %[^,], %d, %d, %[^\n]", ten, gt, &ns, &nm, cha) == 5) //doc chuoi cho toi dau , [^,]     
        ds[n++] = tao(ten, gt, ns, nm);
        
    rewind(f);
    
    while (fscanf(f, " %[^,], %[^,], %d, %d, %[^\n]", ten, gt, &ns, &nm, cha) == 5) {
        Node *c = tim(ten);
        if (!strcmp(cha,"NULL")) goc = c;
        else { Node *p = tim(cha); if (p) them_con(p, c); }
    }
    fclose(f);
}

//hthi gia pha
void in_cay(Node *p, int cap, int cot[]) {
    if (!p) return;

    for (int i = 0; i < cap; i++) {
        if (i == cap - 1)
            printf(MO " |--- " R);
        else if (cot[i])
            printf(MO " |    " R);
        else
            printf("      ");
    }

    const char *mau =
        strcmp(p->gioitinh, "nam") == 0 ? TRANG : VANG;

    printf("%s%s\n" R, mau, p->ten);

    Node *child = p->con;
    while (child) {
        cot[cap] = (child->em != NULL); // còn anh em phía dưới?
        in_cay(child, cap + 1, cot);
        child = child->em;
    }
}

//tim quhe giua 2 nguoi
void quan_he(Node *a, Node *b) {
    if (!a || !b) { loi("Khong tim thay nguoi!"); return; }
    if (a == b)   { tt("Day la cung mot nguoi."); return; }
    char msg[200];

    if (b->cha == a) { snprintf(msg,sizeof(msg),"%s la %s cua %s", a->ten, "CHA", b->ten); kq(msg); return; }
    if (a->cha == b) { snprintf(msg,sizeof(msg),"%s la CON cua %s", a->ten, b->ten); kq(msg); return; }
    if (b->cha && b->cha->cha == a) { snprintf(msg,sizeof(msg),"%s la %s cua %s", a->ten, "ONG", b->ten); kq(msg); return; }
    if (a->cha && a->cha->cha == b) { snprintf(msg,sizeof(msg),"%s la CHAU cua %s", a->ten, b->ten); kq(msg); return; }
        // Ong co / Ba co
    if (b->cha && b->cha->cha && b->cha->cha->cha == a) {
        snprintf(msg, sizeof(msg), "%s la %s cua %s",
                 a->ten,
                 strcmp(a->gioitinh, "nam") == 0 ? "ONG CO" : "BA CO",
                 b->ten);
        kq(msg);
        return;
    }

    // Chau cua ong co / ba co
    if (a->cha && a->cha->cha && a->cha->cha->cha == b) {
        snprintf(msg, sizeof(msg), "%s la CHAU cua %s",
                 a->ten, b->ten);
        kq(msg);
        return;
    }

    // Anh/em cua ong -> ong / ba
    if (b->cha && b->cha->cha && b->cha->cha->cha &&
        a->cha == b->cha->cha->cha &&
        a != b->cha->cha) {

        snprintf(msg, sizeof(msg), "%s la %s cua %s",
                 a->ten,
                 strcmp(a->gioitinh, "nam") == 0 ? "ONG" : "BA",
                 b->ten);
        kq(msg);
        return;
    }

    if (a->cha && a->cha == b->cha) {
        int ta = thu_tu(a), tb = thu_tu(b);
        if (ta < tb) snprintf(msg,sizeof(msg),"%s la %s cua %s", a->ten, strcmp(a->gioitinh,"nam")?"CHI":"ANH", b->ten);
        else         snprintf(msg,sizeof(msg),"%s la EM cua %s", a->ten, b->ten);
        kq(msg); return;
    }
    if (b->cha && a->cha && a->cha == b->cha->cha && a != b->cha) {
        int ta = thu_tu(a), tp = thu_tu(b->cha);
        if (!strcmp(a->gioitinh,"nam")) snprintf(msg,sizeof(msg),"%s la %s cua %s", a->ten, ta<tp?"BAC":"CHU", b->ten);
        else                            snprintf(msg,sizeof(msg),"%s la CO cua %s", a->ten, b->ten);
        kq(msg); return;
    }
    if (a->cha && b->cha && b->cha == a->cha->cha && b != a->cha) {
        snprintf(msg,sizeof(msg),"%s la CHAU cua %s", a->ten, b->ten); kq(msg); return;
    }
    tt("Khong co quan he gan.");
}

//tim nguoi theo quan he
void tim_quan_he(Node *p, char rel[]) {
    if (!p) { loi("Khong tim thay nguoi!"); return; }
    int found = 0;
    
    if (!strcmp(rel, "cha")) {
        if (p->cha && !strcmp(p->cha->gioitinh, "nam")) { kq(p->cha->ten); found = 1; }
    } else if (!strcmp(rel,"con")) {
        for (Node *t = p->con; t; t = t->em) { kq(t->ten); found = 1; }
    } else if (!strcmp(rel,"ong") || !strcmp(rel,"ba")) {
        if (p->cha && p->cha->cha) { kq(p->cha->cha->ten); found = 1; }
    } else if (!strcmp(rel,"chau")) {
        for (Node *c = p->con; c; c = c->em)
            for (Node *g = c->con; g; g = g->em) { kq(g->ten); found = 1; }
    } else if (!strcmp(rel,"anh") || !strcmp(rel,"chi") || !strcmp(rel,"em")) {
        if (!p->cha) goto cuoi;
        int op = thu_tu(p);
        for (Node *t = p->cha->con; t; t = t->em) {
            if (t == p) continue;
            int ot = thu_tu(t);
            if ((!strcmp(rel,"anh") && !strcmp(t->gioitinh,"nam") && ot<op) ||
                (!strcmp(rel,"chi") && !strcmp(t->gioitinh,"nu")  && ot<op) ||
                (!strcmp(rel,"em")  && ot>op))
                { kq(t->ten); found = 1; }
        }
    } else if (!strcmp(rel,"chu") || !strcmp(rel,"bac") || !strcmp(rel,"co")) {
        if (!p->cha || !p->cha->cha) goto cuoi;
        int op = thu_tu(p->cha);
        for (Node *t = p->cha->cha->con; t; t = t->em) {
            if (t == p->cha) continue;
            int ot = thu_tu(t);
            if ((!strcmp(rel,"chu") && !strcmp(t->gioitinh,"nam") && ot>op) ||
                (!strcmp(rel,"bac") && !strcmp(t->gioitinh,"nam") && ot<op) ||
                (!strcmp(rel,"co")  && !strcmp(t->gioitinh,"nu")))
                { kq(t->ten); found = 1; }
        }
    } else { loi("Quan he khong hop le!"); return; }

cuoi:
    if (!found) tt("Khong tim thay ai.");
}

// tim kiem
void tim_kiem() {
    char kw[50];
    printf(DUONG "  Nhap ten (co the nhap mot phan): " R);
    fgets(kw, 50, stdin); xoa_newline(kw);
    int found = 0;
    in_dong('-', 60, MO);
    for (int i = 0; i < n; i++) {
        if (!strstr(ds[i]->ten, kw)) continue;
        const char *mau = strcmp(ds[i]->gioitinh,"nam") ? TRANG : VANG;
        
        char thoigian[50];
        if (ds[i]->nammat == 0) snprintf(thoigian, sizeof(thoigian), "%d - Nay", ds[i]->namsinh);
        else snprintf(thoigian, sizeof(thoigian), "%d - %d", ds[i]->namsinh, ds[i]->nammat);

        printf("  %s%s" R MO " | %s | %s | %d con", mau, ds[i]->ten, ds[i]->gioitinh, thoigian, so_con(ds[i]));
        if (ds[i]->cha) printf(" | cha: %s", ds[i]->cha->ten);
        printf(R "\n"); found++;
    }
    if (!found) tt("Khong tim thay ai.");
    in_dong('-', 60, MO);
}

//thong ke
void thong_ke() {
    int nam = 0, nu = 0;
    for (int i = 0; i < n; i++) {
        if (!strcmp(ds[i]->gioitinh,"nam")) nam++; else nu++;
    }
    in_dong('=', 45, MO);
    printf(TRANG "  Tong so  : " VANG  "%d\n" R, n);
    printf(TRANG "  Nam      : " TRANG "%d\n" R, nam);
    printf(TRANG  "  Nu       : " TRANG  "%d\n" R, nu);
    if (goc) printf(TRANG "  Goc      : " TRANG "%s\n" R, goc->ten);
    in_dong('=', 45, MO);
}


void in_menu() {
    printf("\n");
    printf(MO "+------------------------------------------------+\n" R);
    printf(MO "|" VANG "                 MENU CHUC NANG                 " MO "|\n" R);
    printf(MO "+------------------------------------------------+\n" R);
    printf(MO "|" TRANG " [" DO "1" TRANG "] In cay gia pha                             " MO "|\n" R);
    printf(MO "|" TRANG " [" DO "2" TRANG "] Xac dinh quan he giua 2 nguoi              " MO "|\n" R);
    printf(MO "|" TRANG " [" DO "3" TRANG "] Tim nguoi theo quan he                     " MO "|\n" R);
    printf(MO "|" TRANG " [" DO "4" TRANG "] Tim kiem theo ten                          " MO "|\n" R);
    printf(MO "|" TRANG " [" DO "5" TRANG "] Thong ke                                   " MO "|\n" R);
    printf(MO "|" TRANG " [" DO "0" TRANG "] Thoat                                      " MO "|\n" R);
    printf(MO "+------------------------------------------------+\n" R);
    printf(VANG "  Lua chon: " R);
}

int main() {
    doc_file();
    in_banner();
    int chon;
    char a[50], b[50], rel[50]; 
    do {
        in_menu();
        if (scanf("%d", &chon) != 1) {
            loi("Vui long nhap so!");
            xoa_stdin();
            continue;
        }
        xoa_stdin();
        printf("\n");
        switch (chon) {
        case 1:
        {
			int cot[100] = {0};
		    if (goc)
		        in_cay(goc, 0, cot);
		    else
		        loi("Gia pha dang trong!");	
        	break;
    	}
        case 2:
            printf(DUONG "  Ten A: " R); fgets(a, 50, stdin); xoa_newline(a);
            printf(DUONG "  Ten B: " R); fgets(b, 50, stdin); xoa_newline(b);
            quan_he(tim(a), tim(b)); break;
        case 3:
            printf(DUONG "  Ten: " R);    fgets(a,   50, stdin); xoa_newline(a);
            printf(DUONG "  Quan he (cha/con/ong/ba/chau/anh/chi/em/chu/bac/co): " R);
            fgets(rel, 50, stdin); xoa_newline(rel);
            tim_quan_he(tim(a), rel); break;
        case 4: 
            tim_kiem(); break;
        case 5: 
            thong_ke(); break;
        case 0:
            in_dong('=', 45, MO);
            printf(LA "  Tam biet! \n" R);
            in_dong('=', 45, MO); break;
        default: loi("Lua chon khong hop le!");
        }
    } while (chon != 0);
    return 0;
}