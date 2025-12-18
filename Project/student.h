#ifndef STUDENT_H
#define STUDENT_H

#define MAX_NAME_LENGTH 50
#define MAX_CLASS_LENGTH 20
#define MAX_STUDENTS 1000

typedef struct {
    int id;                          // MSSV
    char name[MAX_NAME_LENGTH];      // Họ tên
    int age;                         // Tuổi
    char className[MAX_CLASS_LENGTH];// Lớp
    float gpa;                       // Điểm trung bình
} Student;

// Các hàm thao tác với danh sách sinh viên
void inputStudent(Student *s);
void printStudent(const Student *s);

// Khởi tạo sẵn một số sinh viên mẫu
void initSampleStudents(Student students[], int *count);

void addStudent(Student students[], int *count);
void printAllStudents(const Student students[], int count);
int findStudentIndexById(const Student students[], int count, int id);
void updateStudent(Student students[], int count);
void deleteStudent(Student students[], int *count);
void searchStudent(const Student students[], int count);

// Nhap toi da 5 sinh vien tu ban phim va in danh sach ra man hinh
void inputUpToFiveStudents(Student students[], int *count);

// Tinh GPA trung binh cua lop tu danh sach sinh vien
float calculateAverageGPA(const Student students[], int count);

// Sap xep danh sach sinh vien theo GPA giam dan
void sortStudentsByGPA(Student students[], int count);

// Doc danh sach sinh vien tu mot file lop (vi du: classA.txt) va in ra man hinh
void readClassFromFileAndPrint(const char *filename);

void saveToFile(const char *filename, const Student students[], int count);
int loadFromFile(const char *filename, Student students[], int *count);

#endif // STUDENT_H


