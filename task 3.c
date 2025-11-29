#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Maximum number of employees
#define MAX_EMPLOYEES 100

// Employee structure
struct Employee {
    int id;
    char name[50];
    char department[20];    // IT, HR, Finance, Marketing, Operations
    char designation[20];   // Intern, Junior, Senior, Manager, Director
    float salary;
    int doj_day, doj_month, doj_year; // Date of joining
    char phone[15];
    char email[50];
    int experience;         // Calculated in years
};

// Global array to store employees and count
struct Employee employees[MAX_EMPLOYEES];
int employee_count = 0;

// Function prototypes
void addEmployee();
void showEmployees();
int calculateExperience(int day, int month, int year);
void departmentSalaryStats();
void annualAppraisal();
void searchByDepartment();
void searchByDesignation();
void searchByExperience();
void promotionEligibility();

int main() {
    int choice;

    do {
        printf("\n===== Employee Management System =====\n");
        printf("1. Add Employee\n");
        printf("2. Show All Employees\n");
        printf("3. Department-wise Salary Statistics\n");
        printf("4. Annual Appraisal\n");
        printf("5. Search by Department\n");
        printf("6. Search by Designation\n");
        printf("7. Search by Experience\n");
        printf("8. Promotion Eligibility (>3 years in role)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addEmployee(); break;
            case 2: showEmployees(); break;
            case 3: departmentSalaryStats(); break;
            case 4: annualAppraisal(); break;
            case 5: searchByDepartment(); break;
            case 6: searchByDesignation(); break;
            case 7: searchByExperience(); break;
            case 8: promotionEligibility(); break;
            case 0: printf("Exiting program...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }

    } while(choice != 0);

    return 0;
}

// Function to add a new employee
void addEmployee() {
    if(employee_count >= MAX_EMPLOYEES) {
        printf("Employee limit reached!\n");
        return;
    }

    struct Employee e;
    printf("\nEnter Employee ID: ");
    scanf("%d", &e.id);
    getchar(); // consume newline
    printf("Enter Name: ");
    fgets(e.name, sizeof(e.name), stdin);
    e.name[strcspn(e.name, "\n")] = '\0'; // remove newline
    printf("Enter Department (IT/HR/Finance/Marketing/Operations): ");
    fgets(e.department, sizeof(e.department), stdin);
    e.department[strcspn(e.department, "\n")] = '\0';
    printf("Enter Designation (Intern/Junior/Senior/Manager/Director): ");
    fgets(e.designation, sizeof(e.designation), stdin);
    e.designation[strcspn(e.designation, "\n")] = '\0';
    printf("Enter Salary: ");
    scanf("%f", &e.salary);
    printf("Enter Date of Joining (DD MM YYYY): ");
    scanf("%d %d %d", &e.doj_day, &e.doj_month, &e.doj_year);
    getchar(); // consume newline
    printf("Enter Phone Number: ");
    fgets(e.phone, sizeof(e.phone), stdin);
    e.phone[strcspn(e.phone, "\n")] = '\0';
    printf("Enter Email: ");
    fgets(e.email, sizeof(e.email), stdin);
    e.email[strcspn(e.email, "\n")] = '\0';

    // Calculate experience automatically
    e.experience = calculateExperience(e.doj_day, e.doj_month, e.doj_year);

    // Add to array
    employees[employee_count++] = e;
    printf("Employee added successfully!\n");
}

// Function to show all employees
void showEmployees() {
    if(employee_count == 0) {
        printf("No employees to display.\n");
        return;
    }
	int i;
    printf("\n--- All Employees ---\n");
    for(i = 0; i < employee_count; i++) {
        struct Employee e = employees[i];
        printf("\nID: %d\n", e.id);
        printf("Name: %s\n", e.name);
        printf("Department: %s\n", e.department);
        printf("Designation: %s\n", e.designation);
        printf("Salary: %.2f\n", e.salary);
        printf("Date of Joining: %02d-%02d-%04d\n", e.doj_day, e.doj_month, e.doj_year);
        printf("Phone: %s\n", e.phone);
        printf("Email: %s\n", e.email);
        printf("Experience: %d years\n", e.experience);
    }
}

// Function to calculate experience in years
int calculateExperience(int day, int month, int year) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    int exp = tm.tm_year + 1900 - year; // basic year difference
    if (month > tm.tm_mon + 1 || (month == tm.tm_mon + 1 && day > tm.tm_mday)) {
        exp--; // not completed current year
    }
    return exp;
}

// Function to display department-wise salary statistics
void departmentSalaryStats() {
    if(employee_count == 0) {
        printf("No employees to calculate statistics.\n");
        return;
    }
	int d,i;
    char departments[5][20] = {"IT","HR","Finance","Marketing","Operations"};
    for( d = 0; d < 5; d++) {
        float total = 0, max = 0, min = 1000000;
        int count = 0;
        for(i = 0; i < employee_count; i++) {
            if(strcmp(employees[i].department, departments[d]) == 0) {
                total += employees[i].salary;
                if(employees[i].salary > max) max = employees[i].salary;
                if(employees[i].salary < min) min = employees[i].salary;
                count++;
            }
        }
        if(count > 0) {
            printf("\nDepartment: %s\n", departments[d]);
            printf("Total Salary: %.2f\n", total);
            printf("Average Salary: %.2f\n", total/count);
            printf("Max Salary: %.2f\n", max);
            printf("Min Salary: %.2f\n", min);
        }
    }
}

// Function to apply annual appraisal
void annualAppraisal() {
    if(employee_count == 0) {
        printf("No employees to apply appraisal.\n");
        return;
    }
	int i;
    for( i = 0; i < employee_count; i++) {
        int percent = 5 + rand()%11; // random 5% to 15%
        employees[i].salary += employees[i].salary * percent / 100.0;
    }

    printf("Annual appraisal applied successfully (+5%% to +15%%).\n");
}

// Search employees by department
void searchByDepartment() {
    if(employee_count == 0) {
        printf("No employees to search.\n");
        return;
    }

    char dept[20];
    getchar();
    printf("Enter Department to search: ");
    fgets(dept, sizeof(dept), stdin);
    dept[strcspn(dept, "\n")] = '\0';

    int found = 0 , i;
    for(i = 0; i < employee_count; i++) {
        if(strcmp(employees[i].department, dept) == 0) {
            printf("ID: %d, Name: %s, Designation: %s, Salary: %.2f\n",
                    employees[i].id, employees[i].name, employees[i].designation, employees[i].salary);
            found = 1;
        }
    }
    if(!found) printf("No employees found in %s department.\n", dept);
}

// Search employees by designation
void searchByDesignation() {
    if(employee_count == 0) {
        printf("No employees to search.\n");
        return;
    }

    char des[20];
    getchar();
    printf("Enter Designation to search: ");
    fgets(des, sizeof(des), stdin);
    des[strcspn(des, "\n")] = '\0';

    int found = 0;
    int i;
    for( i = 0; i < employee_count; i++) {
        if(strcmp(employees[i].designation, des) == 0) {
            printf("ID: %d, Name: %s, Department: %s, Salary: %.2f\n",
                    employees[i].id, employees[i].name, employees[i].department, employees[i].salary);
            found = 1;
        }
    }
    if(!found) printf("No employees found with %s designation.\n", des);
}

// Search employees by minimum experience
void searchByExperience() {
    if(employee_count == 0) {
        printf("No employees to search.\n");
        return;
    }

    int exp;
    printf("Enter minimum years of experience: ");
    scanf("%d", &exp);

    int found = 0;
    int i;
    for(i = 0; i < employee_count; i++) {
        if(employees[i].experience >= exp) {
            printf("ID: %d, Name: %s, Department: %s, Designation: %s, Experience: %d years\n",
                    employees[i].id, employees[i].name, employees[i].department, employees[i].designation, employees[i].experience);
            found = 1;
        }
    }
    if(!found) printf("No employees found with >= %d years of experience.\n", exp);
}

// Employees eligible for promotion (>3 years in role)
void promotionEligibility() {
    if(employee_count == 0) {
        printf("No employees to check promotion.\n");
        return;
    }

    int found = 0;
    int i;
    printf("\n--- Employees eligible for promotion (>3 years) ---\n");
    for(i = 0; i < employee_count; i++) {
        if(employees[i].experience > 3) {
            printf("ID: %d, Name: %s, Department: %s, Designation: %s, Experience: %d years\n",
                    employees[i].id, employees[i].name, employees[i].department, employees[i].designation, employees[i].experience);
            found = 1;
        }
    }
    if(!found) printf("No employees eligible for promotion.\n");
}

