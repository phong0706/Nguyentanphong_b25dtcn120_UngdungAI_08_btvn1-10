#include <stdio.h>
#include <string.h>
#include "student.h"

// Khởi tạo sẵn 3 sinh viên mẫu
void initSampleStudents(Student students[], int *count) {
    *count = 3;

    students[0].id = 1001;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 18;
    strcpy(students[0].className, "IT001");
    students[0].gpa = 3.2f;

    students[1].id = 1002;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 19;
    strcpy(students[1].className, "IT001");
    students[1].gpa = 3.5f;

    students[2].id = 1003;
    strcpy(students[2].name, "Le Van C");
    students[2].age = 18;
    strcpy(students[2].className, "IT002");
    students[2].gpa = 2.8f;
}

void inputStudent(Student *s) {
    printf("Nhap MSSV: ");
    scanf("%d", &s->id);
    getchar(); // bỏ ký tự xuống dòng

    printf("Nhap ho ten: ");
    fgets(s->name, MAX_NAME_LENGTH, stdin);
    s->name[strcspn(s->name, "\n")] = '\0'; // xóa '\n'

    printf("Nhap tuoi: ");
    scanf("%d", &s->age);
    getchar();

    printf("Nhap lop: ");
    fgets(s->className, MAX_CLASS_LENGTH, stdin);
    s->className[strcspn(s->className, "\n")] = '\0';

    printf("Nhap GPA: ");
    scanf("%f", &s->gpa);
}

void printStudent(const Student *s) {
    printf("%-10d %-25s %-5d %-10s %-5.2f\n",
           s->id, s->name, s->age, s->className, s->gpa);
}

/*
 * Ham: addStudent
 * Muc dich:
 *   - Them MOT sinh vien moi vao cuoi danh sach.
 *   - Khong cho phep them khi:
 *       + Danh sach da day (vuot MAX_STUDENTS).
 *       + MSSV bi TRUNG voi mot sinh vien da ton tai.
 *
 * Cac buoc xu ly chinh:
 *   1. Kiem tra so luong hien tai, neu >= MAX_STUDENTS -> thong bao va dung.
 *   2. Goi inputStudent de cho nguoi dung nhap thong tin sinh vien moi vao bien tam.
 *   3. Dung findStudentIndexById de kiem tra MSSV:
 *        - Neu da ton tai -> thong bao "MSSV da ton tai" va KHONG them vao danh sach.
 *        - Neu chua ton tai -> copy sinh vien moi vao vi tri students[*count] va tang *count.
 *
 * Test case goi y:
 *   - Them binh thuong: MSSV moi chua ton tai -> so luong tang len 1, cuoi danh sach la sinh vien moi.
 *   - Them truong hop TRUNG ID: MSSV da co trong danh sach -> khong thay doi so luong,
 *     in thong bao loi.
 */
void addStudent(Student students[], int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("Danh sach da day, khong the them.\n");
        return;
    }

    printf("\n--- Them sinh vien moi ---\n");

    // B1: nhap thong tin vao bien tam de co the kiem tra truoc khi them vao mang chinh
    Student newStudent;
    inputStudent(&newStudent);

    // B2: kiem tra xem MSSV co bi trung khong
    int existedIndex = findStudentIndexById(students, *count, newStudent.id);
    if (existedIndex != -1) {
        printf("MSSV %d da ton tai o vi tri %d, khong the them moi.\n",
               newStudent.id, existedIndex);
        return;
    }

    // B3: neu khong trung -> them vao cuoi danh sach
    students[*count] = newStudent;
    (*count)++;
    printf("Them thanh cong!\n");
}

void printAllStudents(const Student students[], int count) {
    if (count == 0) {
        printf("Danh sach rong.\n");
        return;
    }
    printf("\n%-10s %-25s %-5s %-10s %-5s\n",
           "MSSV", "Ho ten", "Tuoi", "Lop", "GPA");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < count; ++i) {
        printStudent(&students[i]);
    }
}

/*
 * Ham: findStudentIndexById
 * Muc dich:
 *   - Tim vi tri (index) cua sinh vien trong mang theo MSSV (id).
 *   - Neu tim thay -> tra ve chi so (0, 1, 2, ...).
 *   - Neu khong tim thay -> tra ve -1.
 *
 * Tham so:
 *   - students: mang cac sinh vien.
 *   - count   : so luong sinh vien trong mang.
 *   - id      : MSSV can tim.
 */
int findStudentIndexById(const Student students[], int count, int id) {
    for (int i = 0; i < count; ++i) {
        if (students[i].id == id) {
            return i;  // Tim thay -> tra ve index
        }
    }
    return -1;         // Khong tim thay -> tra ve -1
}

void updateStudent(Student students[], int count) {
    if (count == 0) {
        printf("Danh sach rong.\n");
        return;
    }
    int id;
    printf("Nhap MSSV can cap nhat: ");
    scanf("%d", &id);
    getchar();

    int index = findStudentIndexById(students, count, id);
    if (index == -1) {
        printf("Khong tim thay sinh vien co MSSV %d.\n", id);
        return;
    }
    printf("Nhap thong tin moi cho sinh vien (se ghi de):\n");
    inputStudent(&students[index]);
    printf("Cap nhat thanh cong.\n");
}

/*
 * Ham: deleteStudent
 * Muc dich:
 *   - Xoa MOT sinh vien khoi danh sach dua tren MSSV (id) nguoi dung nhap.
 *
 * Cac buoc xu ly chinh:
 *   1. Neu danh sach rong -> thong bao va ket thuc.
 *   2. Nguoi dung nhap MSSV can xoa.
 *   3. Dung findStudentIndexById de tim vi tri:
 *        - Neu khong tim thay -> in "Khong tim thay sinh vien co MSSV ..." va KHONG xoa.
 *        - Neu tim thay -> dich cac phan tu dung sau len mot vi tri de de len vi tri bi xoa,
 *          giam *count di 1.
 *
 * Test case goi y:
 *   - Xoa sinh vien ton tai: danh sach giam 1 phan tu, va khong con MSSV do trong mang.
 *   - Xoa MSSV KHONG ton tai: so luong khong doi, in thong bao "Khong tim thay ...".
 *   - Xoa khi danh sach rong: ngay lap tuc thong bao "Danh sach rong.".
 */
void deleteStudent(Student students[], int *count) {
    if (*count == 0) {
        printf("Danh sach rong.\n");
        return;
    }
    int id;
    printf("Nhap MSSV can xoa: ");
    scanf("%d", &id);
    getchar();

    int index = findStudentIndexById(students, *count, id);
    if (index == -1) {
        printf("Khong tim thay sinh vien co MSSV %d.\n", id);
        return;
    }
    // dich cac phan tu phia sau len mot vi tri de ghi de sinh vien bi xoa
    for (int i = index; i < *count - 1; ++i) {
        students[i] = students[i + 1];
    }
    (*count)--;
    printf("Xoa thanh cong.\n");
}

/*
 * Ham: searchStudent
 * Nhiem vu:
 *   1. Yeu cau nguoi dung NHAP MSSV can tim tu ban phim.
 *   2. Goi ham findStudentIndexById de tra cuu trong mang sinh vien.
 *   3. Neu tim thay:
 *        - In ra day du thong tin sinh vien (MSSV, Ho ten, Tuoi, Lop, GPA).
 *   4. Neu khong tim thay:
 *        - In thong bao "Khong tim thay sinh vien co MSSV ...".
 *
 * Test case goi y:
 *   - ID ton tai:        vi du 1001  -> phai in dung thong tin sinh vien 1001.
 *   - ID khong ton tai:  vi du 9999  -> thong bao "Khong tim thay ...".
 *   - ID am:             vi du -5    -> cung xem nhu khong ton tai -> "Khong tim thay ...".
 */
void searchStudent(const Student students[], int count) {
    if (count == 0) {
        printf("Danh sach rong.\n");
        return;
    }
    int id;
    printf("Nhap MSSV can tim: ");
    scanf("%d", &id);
    getchar();

    int index = findStudentIndexById(students, count, id);
    if (index == -1) {
        printf("Khong tim thay sinh vien co MSSV %d.\n", id);
        return;
    }
    printf("Thong tin sinh vien:\n");
    printf("\n%-10s %-25s %-5s %-10s %-5s\n",
           "MSSV", "Ho ten", "Tuoi", "Lop", "GPA");
    printf("-------------------------------------------------------------\n");
    printStudent(&students[index]);
}

void saveToFile(const char *filename, const Student students[], int count) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Khong mo duoc file de ghi.\n");
        return;
    }
    // ghi so luong truoc
    fprintf(f, "%d\n", count);
    for (int i = 0; i < count; ++i) {
        fprintf(f, "%d;%s;%d;%s;%.2f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].className,
                students[i].gpa);
    }
    fclose(f);
    printf("Luu file thanh cong.\n");
}

int loadFromFile(const char *filename, Student students[], int *count) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Khong mo duoc file de doc.\n");
        return 0;
    }
    int n;
    if (fscanf(f, "%d\n", &n) != 1) {
        printf("File khong dung dinh dang.\n");
        fclose(f);
        return 0;
    }
    if (n > MAX_STUDENTS) {
        printf("So luong trong file vuot qua gioi han (%d).\n", MAX_STUDENTS);
        fclose(f);
        return 0;
    }

    *count = 0;
    while (*count < n &&
           fscanf(f, "%d;%49[^;];%d;%19[^;];%f\n",
                  &students[*count].id,
                  students[*count].name,
                  &students[*count].age,
                  students[*count].className,
                  &students[*count].gpa) == 5) {
        (*count)++;
    }
    fclose(f);
    printf("Doc file thanh cong. So sinh vien: %d\n", *count);
    return 1;
}

// Bài 2: Nhap toi da 5 sinh vien tu ban phim, sau do in ra man hinh
void inputUpToFiveStudents(Student students[], int *count) {
    int n;
    printf("Nhap so luong sinh vien muon nhap (toi da 5): ");
    if (scanf("%d", &n) != 1) {
        printf("Nhap khong hop le.\n");
        // xoa buffer
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        *count = 0;
        return;
    }
    getchar(); // bo ky tu xuong dong con lai

    if (n <= 0) {
        printf("So luong sinh vien phai lon hon 0.\n");
        *count = 0;
        return;
    }
    if (n > 5) {
        printf("Chi cho phep nhap toi da 5 sinh vien. Se lay n = 5.\n");
        n = 5;
    }

    *count = 0;
    for (int i = 0; i < n; ++i) {
        printf("\n--- Nhap thong tin sinh vien thu %d ---\n", i + 1);
        inputStudent(&students[i]);
        (*count)++;
    }

    printf("\n=== Danh sach sinh vien vua nhap ===\n");
    printAllStudents(students, *count);
}

/*
 * Ham: calculateAverageGPA
 * Muc dich:
 *   - Tinh GPA trung binh cua ca lop dua tren danh sach sinh vien.
 *   - Neu danh sach rong (count == 0) -> tra ve 0 va in thong bao.
 *
 * Test case goi y:
 *   - Danh sach 10 sinh vien gia lap, moi sinh vien co GPA khac nhau
 *     -> kiem tra ket qua co dung tong(GPA)/10 hay khong.
 *   - Danh sach rong (count = 0) -> ham tra ve 0, dong thoi in
 *     thong bao "Danh sach rong, khong the tinh GPA trung binh.".
 */
float calculateAverageGPA(const Student students[], int count) {
    if (count == 0) {
        printf("Danh sach rong, khong the tinh GPA trung binh.\n");
        return 0.0f;
    }

    float sum = 0.0f;
    for (int i = 0; i < count; ++i) {
        sum += students[i].gpa;
    }

    float avg = sum / count;
    printf("GPA trung binh cua lop la: %.2f\n", avg);
    return avg;
}

/*
 * Ham: sortStudentsByGPA
 * Muc dich:
 *   - Sap xep danh sach sinh vien theo GPA GIAM DAN (cao -> thap).
 *
 * Thuat toan (selection sort don gian):
 *   - Lap qua tung vi tri i trong mang (tu 0 den count-2):
 *       + Gia su students[i] la sinh vien co GPA lon nhat hien tai.
 *       + Duyet cac phan tu phia sau (j = i+1..count-1),
 *         neu tim duoc sinh vien co GPA lon hon -> ghi nhan lai vi tri maxIndex.
 *       + Sau khi duyet xong, hoan vi students[i] va students[maxIndex].
 *   - Sau vong lap, mang se duoc sap xep giam dan theo GPA.
 *
 * Test case goi y:
 *   - GPA bang nhau: 10 sinh vien co GPA = 8.0 -> sau sap xep thu tu giu nguyen,
 *     chi can kiem tra tat ca van la 8.0.
 *   - GPA tang dan san: 1.0, 2.0, ..., 10.0 -> sau sap xep phai thanh 10.0, 9.0, ..., 1.0.
 *   - GPA ngau nhien: mot mang GPA bat ky -> kiem tra mang sau cung duoc sap xep
 *     theo thu tu giam dan.
 */
void sortStudentsByGPA(Student students[], int count) {
    for (int i = 0; i < count - 1; ++i) {
        int maxIndex = i;
        for (int j = i + 1; j < count; ++j) {
            if (students[j].gpa > students[maxIndex].gpa) {
                maxIndex = j;
            }
        }
        if (maxIndex != i) {
            Student temp = students[i];
            students[i] = students[maxIndex];
            students[maxIndex] = temp;
        }
    }
}

/*
 * Ham: readClassFromFileAndPrint
 * Muc dich:
 *   - Xu ly truong hop co NHIEU lop hoc, moi lop duoc luu o mot file rieng
 *     (vi du: classA.txt, classB.txt, classC.txt).
 *   - Nguoi dung chi can NHAP TEN FILE tu ban phim, ham se:
 *       1. Doc danh sach sinh vien tu file do (dung lai ham loadFromFile co san).
 *       2. In danh sach sinh vien cua lop do ra man hinh.
 *
 * Cac buoc xu ly chinh (co comment chi tiet de de theo doi):
 *   - Buoc 1: Tao mang students tam va bien count de luu so luong doc duoc.
 *   - Buoc 2: Goi loadFromFile(filename, students, &count).
 *             + Neu doc that bai -> thong bao loi va ket thuc.
 *   - Buoc 3: Neu doc thanh cong -> in tieu de "Danh sach sinh vien lop ..."
 *             va goi printAllStudents de in toan bo danh sach.
 *
 * Du lieu gia lap:
 *   - Co the tao 3 file: classA.txt, classB.txt, classC.txt (moi file 2-3 sinh vien)
 *     voi dinh dang giong ham saveToFile:
 *       Dong 1: so luong sinh vien
 *       Moi dong: MSSV;HoTen;Tuoi;Lop;GPA
 */
void readClassFromFileAndPrint(const char *filename) {
    Student students[MAX_STUDENTS];
    int count = 0;

    // Buoc 1: doc du lieu tu file vao mang students
    if (!loadFromFile(filename, students, &count)) {
        // Neu loadFromFile tra ve 0 -> co loi khi doc file
        printf("Khong the doc du lieu lop tu file %s\n", filename);
        return;
    }

    // Buoc 2: In danh sach sinh vien cua lop vua doc duoc
    printf("\nDanh sach sinh vien lop (file: %s):\n", filename);
    printAllStudents(students, count);
}

