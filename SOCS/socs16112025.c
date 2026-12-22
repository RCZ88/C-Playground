//
// Created by clementzhao on 16/11/2026.
//

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char id[100];
    char name[105];
    int age;
}User;

void printUser(User user, int q) {
    printf("Query #%d:\nID: %s\nName: %s\nAge: %d\n", q, user.id, user.name, user.age);
}
void a() {
    int n;
    scanf("%d", &n);
    User users[n];
    for (int i = 0; i<n; i++) {
        User user = (User){
            .id = "", .name = "", .age = 0
        };
        scanf("%s", user.id);
        scanf(" %100[^\n]", user.name);
        scanf("%d", &user.age);
        users[i] = user;
    }
    int q;
    scanf("%d", &q);
    int indexes[q];
    for (int i = 0; i<q; i++) {
        scanf("%d", &indexes[i]);
        // printf("%d", m);
    }
    for (int i = 0; i<q; i++) {
        printUser(users[indexes[i]-1], i+1);
    }
}


typedef struct {
    char name[11];
    int group;
}Item;


void b() {
    int n;
    scanf("%d", &n);

    for (int i = 0; i<n; i++) {
        int t;
        scanf("%d", &t);
        Item items[20][t];
        int count[20];
        for (int j = 0; j < 20; j++) {
            count[j] = 0;
            for (int k = 0; k < t; k++) {
                items[j][k] = (Item){0};
            }
        }
        for (int j = 0; j<t; j++) {
            Item item = (Item){};
            scanf("%s %d", item.name, &item.group);
            items[item.group-1][count[item.group-1]++] = item;
        }
        printf("Case #%d:\n", i+1);
        for (int j = 0; j<20; j++) {
            if (count[j] == 0)continue;
            printf("Group #%d (%d):\n", j+1, count[j]);
            for (int k = 0; k<count[j]; k++) {
                printf("%s\n", items[j][k].name);
            }
        }
    }
}
typedef struct {
    char momName[101];
    char dadName[101];
    int numOfSibling;
}FamDetails;

typedef struct {
    int id;
    FamDetails famDetails;
}StudentDetails;

typedef struct {
    int numOfStudents;
    int curStudentCount;
    int studentIds[10];
}LecturerDetails;

typedef union Extras{
    StudentDetails studentDetails;
    LecturerDetails lecturerDetails;
}Extras;

typedef struct {
    char code[35];
    char name[35];
    char gender[35];
    Extras extras;
}Base;


Base *students[100];

int recurse(int x) {
    if (x == 0 || x == 1) {
        return x+1;
    }
    if (x % 5 == 0) {
        return x * 2;
    }
    return recurse(x-1) + x + recurse(x-2) + x-2;
}

void printBaseDetails(char type, Base* base) {
    char *name = type == 'l' ? "Dosen" : "Mahasiswa";
    printf("Kode %s: %s\n", name, base->code);
    printf("Nama %s: %s\n", name, base->name);
    printf("Gender %s: %s\n", name, base->gender);
    if (type == 'l') {
        for (int i = 0; i<base->extras.lecturerDetails.numOfStudents; i++) {
            printBaseDetails('s', students[base->extras.lecturerDetails.studentIds[i]]);
        }
    }else {
        printf("Nama Ayah: %s\n", base->extras.studentDetails.famDetails.dadName);
        printf("Nama Ibu: %s\n", base->extras.studentDetails.famDetails.momName);
        printf("Jumlah Saudara Kandung: %d\n", base->extras.studentDetails.famDetails.numOfSibling);
    }
}

void c() {
    int n;
    scanf("%d", &n);
    Base *lecturers[n];
    int curStudentIndex = 0;
    int curLecturerIndex = 0;
    for (int i = 0; i<n; i++) {
        Base *lecturer = malloc(sizeof(Base));
        scanf(" %34[^\n]", lecturer->code);
        scanf(" %34[^\n]", lecturer->name);
        scanf(" %34[^\n]", lecturer->gender);
        scanf("%d", &lecturer->extras.lecturerDetails.numOfStudents);

        lecturer->extras.lecturerDetails.curStudentCount = 0;
        for (int j = 0; j<lecturer->extras.lecturerDetails.numOfStudents; j++) {
            Base *student = malloc(sizeof(Base));
            scanf(" %34[^\n]", student->code);
            scanf(" %34[^\n]", student->name);
            scanf(" %34[^\n]", student->gender);
            scanf(" %100[^\n]", student->extras.studentDetails.famDetails.dadName);
            scanf(" %100[^\n]", student->extras.studentDetails.famDetails.momName);
            scanf("%d", &student->extras.studentDetails.famDetails.numOfSibling);

            lecturer->extras.lecturerDetails.studentIds[lecturer->extras.lecturerDetails.curStudentCount++] = curStudentIndex++;
            student->extras.studentDetails.id = curStudentIndex - 1;
            students[curStudentIndex-1] = student;
        }
        lecturers[curLecturerIndex++] = lecturer;
    }
    int index;
    scanf("%d", &index);
    printBaseDetails('l', lecturers[index-1]);

}

void d() {

}


int main(int argc, char *argv[]) {
    c();
}
