#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 50
#define NAME_LEN 50
#define DEPT_LEN 30
#define ID_LEN 30

typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    int age;
    float gpa;
    char dept[DEPT_LEN];
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;

// Add a new student
void addStudent() {
    if(studentCount >= MAX_STUDENTS) {
        printf("Database full!\n");
        return;
    }

    Student s;

    printf("Enter ID: ");
    fgets(s.id, ID_LEN, stdin);
    s.id[strcspn(s.id, "\n")] = '\0';

    printf("Enter name: ");
    fgets(s.name, NAME_LEN, stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    // Input age, must be positive
    do {
        printf("Enter age: ");
        scanf("%d", &s.age);

        if(s.age <= 0)
            printf("Age must be positive.\n");

    } while(s.age <= 0);

    // Input GPA
    do {
        printf("Enter GPA: ");
        scanf("%f", &s.gpa);

        if(s.gpa < 0.0 || s.gpa > 4.0)
            printf("GPA must be 0-4.\n");

    } while(s.gpa < 0.0 || s.gpa > 4.0);

    getchar();

    printf("Enter department: ");
    fgets(s.dept, DEPT_LEN, stdin);
    s.dept[strcspn(s.dept, "\n")] = '\0';

    students[studentCount++] = s;

    printf("Student added!\n");
}

// Display all students
void displayAllStudents() {
    if(studentCount == 0) {
        printf("No students to show.\n");
        return;
    }

    printf("%-5s %-20s %-5s %-5s %-15s\n",
           "ID", "Name", "Age", "GPA", "Dept");

    for(int i = 0; i < studentCount; i++) {
        printf("%-5s %-20s %-5d %-5.2f %-15s\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa,
               students[i].dept);
    }
}

// Search student by ID
void searchStudent() {
    char id[ID_LEN];
    int found = 0;

    printf("Enter ID to search: ");
    scanf("%s", id);

    for(int i = 0; i < studentCount; i++) {
        if(strcmp(students[i].id, id) == 0) {
            printf("ID: %s\nName: %s\nAge: %d\nGPA: %.2f\nDept: %s\n",
                   students[i].id,
                   students[i].name,
                   students[i].age,
                   students[i].gpa,
                   students[i].dept);

            found = 1;
            break;
        }
    }

    if(!found)
        printf("Student not found.\n");
}

// Update GPA
void updateGPA() {
    char id[ID_LEN];
    int found = 0;
    float newGPA;

    printf("Enter ID to update GPA: ");
    scanf("%s", id);

    for(int i = 0; i < studentCount; i++) {
        if(strcmp(students[i].id, id) == 0) {

            do {
                printf("Enter new GPA: ");
                scanf("%f", &newGPA);

                if(newGPA < 0.0 || newGPA > 4.0)
                    printf("GPA must be 0-4.\n");

            } while(newGPA < 0.0 || newGPA > 4.0);

            students[i].gpa = newGPA;

            printf("GPA updated!\n");

            found = 1;
            break;
        }
    }

    if(!found)
        printf("Student not found.\n");
}

// Calculate average GPA
void calculateAverageGPA() {
    if(studentCount == 0) {
        printf("No students to calculate.\n");
        return;
    }

    float sum = 0;

    for(int i = 0; i < studentCount; i++)
        sum += students[i].gpa;

    printf("Average GPA: %.2f\n", sum / studentCount);
}

// Sort students by GPA descending
void sortStudentsByGPA() {
    for(int i = 0; i < studentCount - 1; i++) {
        for(int j = i + 1; j < studentCount; j++) {

            if(students[i].gpa < students[j].gpa) {
                Student tmp = students[i];
                students[i] = students[j];
                students[j] = tmp;
            }
        }
    }

    printf("Students sorted by GPA.\n");

    displayAllStudents();
}

// Find top student
void findTopStudent() {
    if(studentCount == 0) {
        printf("No students available.\n");
        return;
    }

    int topIndex = 0;

    for(int i = 1; i < studentCount; i++) {
        if(students[i].gpa > students[topIndex].gpa)
            topIndex = i;
    }

    printf("Top student:\nID: %s\nName: %s\nGPA: %.2f\nDept: %s\n",
           students[topIndex].id,
           students[topIndex].name,
           students[topIndex].gpa,
           students[topIndex].dept);
}

// Delete student by ID
void deleteStudent() {
    char id[ID_LEN];
    int found = 0;

    printf("Enter ID to delete: ");
    scanf("%s", id);

    for(int i = 0; i < studentCount; i++) {
        if(strcmp(students[i].id, id) == 0) {

            for(int j = i; j < studentCount - 1; j++)
                students[j] = students[j + 1];

            studentCount--;

            printf("Student deleted!\n");

            found = 1;
            break;
        }
    }

    if(!found)
        printf("Student not found.\n");
}

// Bonus: display students below GPA threshold
void displayBelowGPA() {
    if(studentCount == 0) {
        printf("No students to check.\n");
        return;
    }

    float threshold;

    printf("Enter GPA threshold: ");
    scanf("%f", &threshold);

    int found = 0;

    printf("Students below GPA %.2f:\n", threshold);

    for(int i = 0; i < studentCount; i++) {
        if(students[i].gpa < threshold) {

            printf("%-5s %-20s %-5d %-5.2f %-15s\n",
                   students[i].id,
                   students[i].name,
                   students[i].age,
                   students[i].gpa,
                   students[i].dept);

            found = 1;
        }
    }

    if(!found)
        printf("No students below this GPA.\n");
}

// Menu
void menu() {
    int choice;

    do {
        printf("\n--- Student System ---\n");
        printf("1. Add\n");
        printf("2. Show all\n");
        printf("3. Search\n");
        printf("4. Update GPA\n");
        printf("5. Average GPA\n");
        printf("6. Sort by GPA\n");
        printf("7. Top student\n");
        printf("8. Delete\n");
        printf("9. Display Below GPA\n");
        printf("10. Exit\n");

        printf("Choice: ");
        scanf("%d", &choice);

        getchar();

        switch(choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayAllStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateGPA();
                break;

            case 5:
                calculateAverageGPA();
                break;

            case 6:
                sortStudentsByGPA();
                break;

            case 7:
                findTopStudent();
                break;

            case 8:
                deleteStudent();
                break;

            case 9:
                displayBelowGPA();
                break;

            case 10:
                printf("Bye!\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while(choice != 10);
}

int main() {
    menu();
    return 0;
}
