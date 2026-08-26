#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "employees.dat"
#define NAME_LENGTH 50

/*
 * Structure to store employee details
 */
typedef struct {
    int id;
    char name[NAME_LENGTH];
    float basicSalary;
    float allowances;
    float deductions;
    float grossSalary;
    float netSalary;
} Employee;

/* Function prototypes */
void addEmployee(void);
void viewEmployees(void);
void searchEmployeeById(void);
void updateEmployee(void);
void deleteEmployee(void);
void calculateSalary(Employee *emp);
int isEmployeeIdExists(int id);
void clearInputBuffer(void);
int getValidInt(const char *prompt);
float getValidFloat(const char *prompt);

/*
 * Calculates gross and net salary for an employee
 */
void calculateSalary(Employee *emp) {
    emp->grossSalary = emp->basicSalary + emp->allowances;
    emp->netSalary = emp->grossSalary - emp->deductions;
}

/*
 * Clears leftover input from stdin
 */
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard characters */
    }
}

/*
 * Reads and validates integer input
 */
int getValidInt(const char *prompt) {
    int value;
    int status;

    while (1) {
        printf("%s", prompt);
        status = scanf("%d", &value);

        if (status == 1) {
            clearInputBuffer();
            return value;
        }

        printf("Invalid input! Please enter a valid integer.\n");
        clearInputBuffer();
    }
}

/*
 * Reads and validates float input
 */
float getValidFloat(const char *prompt) {
    float value;
    int status;

    while (1) {
        printf("%s", prompt);
        status = scanf("%f", &value);

        if (status == 1) {
            clearInputBuffer();
            if (value < 0) {
                printf("Value cannot be negative. Please try again.\n");
                continue;
            }
            return value;
        }

        printf("Invalid input! Please enter a valid number.\n");
        clearInputBuffer();
    }
}

/*
 * Checks if an employee ID already exists in file
 */
int isEmployeeIdExists(int id) {
    FILE *file = fopen(FILE_NAME, "rb");
    Employee emp;

    if (file == NULL) {
        return 0;
    }

    while (fread(&emp, sizeof(Employee), 1, file) == 1) {
        if (emp.id == id) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

/*
 * Adds a new employee record to file
 */
void addEmployee(void) {
    FILE *file;
    Employee emp;

    printf("\n--- Add Employee ---\n");
    emp.id = getValidInt("Enter Employee ID: ");

    if (emp.id <= 0) {
        printf("Employee ID must be positive.\n");
        return;
    }

    if (isEmployeeIdExists(emp.id)) {
        printf("Employee ID already exists!\n");
        return;
    }

    printf("Enter Employee Name: ");
    if (fgets(emp.name, NAME_LENGTH, stdin) == NULL) {
        printf("Error reading name.\n");
        return;
    }
    emp.name[strcspn(emp.name, "\n")] = '\0';

    if (strlen(emp.name) == 0) {
        printf("Employee name cannot be empty.\n");
        return;
    }

    emp.basicSalary = getValidFloat("Enter Basic Salary: ");
    emp.allowances = getValidFloat("Enter Allowances: ");
    emp.deductions = getValidFloat("Enter Deductions: ");

    calculateSalary(&emp);

    file = fopen(FILE_NAME, "ab");
    if (file == NULL) {
        printf("Unable to open file!\n");
        return;
    }

    if (fwrite(&emp, sizeof(Employee), 1, file) == 1) {
        printf("Employee added successfully.\n");
    } else {
        printf("Failed to write employee data.\n");
    }

    fclose(file);
}

/*
 * Displays all employee records
 */
void viewEmployees(void) {
    FILE *file = fopen(FILE_NAME, "rb");
    Employee emp;
    int found = 0;

    printf("\n--- Employee List ---\n");

    if (file == NULL) {
        printf("No employee records found.\n");
        return;
    }

    printf("%-8s %-20s %-12s %-12s %-12s %-12s %-12s\n",
           "ID", "Name", "Basic", "Allowances", "Deductions", "Gross", "Net");
    printf("-----------------------------------------------------------------------------------------\n");

    while (fread(&emp, sizeof(Employee), 1, file) == 1) {
        printf("%-8d %-20s %-12.2f %-12.2f %-12.2f %-12.2f %-12.2f\n",
               emp.id, emp.name, emp.basicSalary, emp.allowances,
               emp.deductions, emp.grossSalary, emp.netSalary);
        found = 1;
    }

    if (!found) {
        printf("No employee records found.\n");
    }

    fclose(file);
}

/*
 * Searches and displays employee by ID
 */
void searchEmployeeById(void) {
    FILE *file = fopen(FILE_NAME, "rb");
    Employee emp;
    int searchId;
    int found = 0;

    printf("\n--- Search Employee ---\n");

    if (file == NULL) {
        printf("No employee records found.\n");
        return;
    }

    searchId = getValidInt("Enter Employee ID to search: ");

    while (fread(&emp, sizeof(Employee), 1, file) == 1) {
        if (emp.id == searchId) {
            printf("\nEmployee Found:\n");
            printf("ID          : %d\n", emp.id);
            printf("Name        : %s\n", emp.name);
            printf("Basic Salary: %.2f\n", emp.basicSalary);
            printf("Allowances  : %.2f\n", emp.allowances);
            printf("Deductions  : %.2f\n", emp.deductions);
            printf("Gross Salary: %.2f\n", emp.grossSalary);
            printf("Net Salary  : %.2f\n", emp.netSalary);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Employee with ID %d not found.\n", searchId);
    }

    fclose(file);
}

/*
 * Updates an existing employee record
 */
void updateEmployee(void) {
    FILE *file = fopen(FILE_NAME, "rb");
    FILE *tempFile = fopen("temp.dat", "wb");
    Employee emp;
    char oldName[NAME_LENGTH];
    int updateId;
    int found = 0;

    printf("\n--- Update Employee ---\n");

    if (file == NULL || tempFile == NULL) {
        printf("Unable to open file(s).\n");
        if (file != NULL) {
            fclose(file);
        }
        if (tempFile != NULL) {
            fclose(tempFile);
        }
        return;
    }

    updateId = getValidInt("Enter Employee ID to update: ");

    while (fread(&emp, sizeof(Employee), 1, file) == 1) {
        if (emp.id == updateId) {
            found = 1;
            printf("Enter new details for employee ID %d\n", updateId);

            strcpy(oldName, emp.name);

            printf("Enter Employee Name: ");
            if (fgets(emp.name, NAME_LENGTH, stdin) == NULL) {
                printf("Error reading name.\n");
                fclose(file);
                fclose(tempFile);
                remove("temp.dat");
                return;
            }
            emp.name[strcspn(emp.name, "\n")] = '\0';

            if (strlen(emp.name) == 0) {
                printf("Name cannot be empty. Keeping old name.\n");
                strcpy(emp.name, oldName);
            }

            emp.basicSalary = getValidFloat("Enter Basic Salary: ");
            emp.allowances = getValidFloat("Enter Allowances: ");
            emp.deductions = getValidFloat("Enter Deductions: ");
            calculateSalary(&emp);
        }

        fwrite(&emp, sizeof(Employee), 1, tempFile);
    }

    fclose(file);
    fclose(tempFile);

    if (found) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
        printf("Employee record updated successfully.\n");
    } else {
        remove("temp.dat");
        printf("Employee with ID %d not found.\n", updateId);
    }
}

/*
 * Deletes an employee record
 */
void deleteEmployee(void) {
    FILE *file = fopen(FILE_NAME, "rb");
    FILE *tempFile = fopen("temp.dat", "wb");
    Employee emp;
    int deleteId;
    int found = 0;

    printf("\n--- Delete Employee ---\n");

    if (file == NULL || tempFile == NULL) {
        printf("Unable to open file(s).\n");
        if (file != NULL) {
            fclose(file);
        }
        if (tempFile != NULL) {
            fclose(tempFile);
        }
        return;
    }

    deleteId = getValidInt("Enter Employee ID to delete: ");

    while (fread(&emp, sizeof(Employee), 1, file) == 1) {
        if (emp.id == deleteId) {
            found = 1;
            continue;
        }
        fwrite(&emp, sizeof(Employee), 1, tempFile);
    }

    fclose(file);
    fclose(tempFile);

    if (found) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
        printf("Employee record deleted successfully.\n");
    } else {
        remove("temp.dat");
        printf("Employee with ID %d not found.\n", deleteId);
    }
}

int main(void) {
    int choice;

    printf("===========================================\n");
    printf(" Employee Payroll Management System (Admin)\n");
    printf("===========================================\n");

    do {
        printf("\nMenu:\n");
        printf("1. Add Employee\n");
        printf("2. View All Employees\n");
        printf("3. Search Employee by ID\n");
        printf("4. Update Employee Details\n");
        printf("5. Delete Employee Record\n");
        printf("6. Calculate Salary (already included in Add/Update)\n");
        printf("7. Exit\n");

        choice = getValidInt("Enter your choice (1-7): ");

        switch (choice) {
            case 1:
                addEmployee();
                break;
            case 2:
                viewEmployees();
                break;
            case 3:
                searchEmployeeById();
                break;
            case 4:
                updateEmployee();
                break;
            case 5:
                deleteEmployee();
                break;
            case 6:
                printf("Salary is automatically calculated during Add/Update operations.\n");
                break;
            case 7:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please enter a number from 1 to 7.\n");
        }
    } while (choice != 7);

    return 0;
}
