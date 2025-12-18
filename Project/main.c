#include <stdio.h>
#include <stdlib.h>
#include "student.h"

void printMenu() {
    printf("\n===== CHUONG TRINH QUAN LY SINH VIEN =====\n");
    printf("1. Them sinh vien\n");
    printf("2. Hien thi danh sach sinh vien\n");
    printf("3. Tim kiem sinh vien theo MSSV\n");
    printf("4. Cap nhat thong tin sinh vien\n");
    printf("5. Xoa sinh vien\n");
    printf("6. Luu danh sach ra file\n");
    printf("7. Doc danh sach tu file\n");
    printf("8. Nhap toi da 5 sinh vien va in danh sach (bai 2)\n");
    printf("0. Thoat\n");
    printf("==========================================\n");
    printf("Nhap lua chon: ");
}

int main() {
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;
    const char *filename = "students.txt";

    // Khởi tạo sẵn 3 sinh viên mẫu và in ra màn hình
    initSampleStudents(students, &count);
    printf("\n=== Danh sach 3 sinh vien khoi tao san ===\n");
    printAllStudents(students, count);

    do {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Nhap khong hop le!\n");
            // xoa buffer
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }
        getchar(); // bỏ ký tự xuống dòng

        switch (choice) {
            case 1:
                addStudent(students, &count);
                break;
            case 2:
                printAllStudents(students, count);
                break;
            case 3:
                searchStudent(students, count);
                break;
            case 4:
                updateStudent(students, count);
                break;
            case 5:
                deleteStudent(students, &count);
                break;
            case 6:
                saveToFile(filename, students, count);
                break;
            case 7:
                loadFromFile(filename, students, &count);
                break;
            case 8:
                inputUpToFiveStudents(students, &count);
                break;
            case 0:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le, vui long nhap lai.\n");
        }
    } while (choice != 0);

    return 0;
}


