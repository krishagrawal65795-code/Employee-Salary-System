#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 100

typedef struct {
    int id;
    char name[50];
    char department[30];
    double salary;
} Employee;

/* Function Prototypes */
void loadSampleData(Employee emp[], int *count);
void addEmployee(Employee emp[], int *count);
void displayEmployees(const Employee emp[], int count, const char *title);
void swap(Employee *a, Employee *b);

/* Quick Sort Functions */
int partition(Employee emp[], int low, int high, int ascending);
void quickSort(Employee emp[], int low, int high, int ascending);

/* Heap Sort Functions */
void heapify(Employee emp[], int n, int i, int ascending);
void heapSort(Employee emp[], int n, int ascending);

/* Analytics & Search Functions */
void showTopK(const Employee emp[], int count, int k);
void searchById(const Employee emp[], int count, int targetId);

int main() {
    Employee employees[MAX_EMPLOYEES];
    int count = 0;
    int choice, order, k, searchId;

    /* Pre-load sample records for immediate testing */
    loadSampleData(employees, &count);

    while (1) {
        printf("\n====================================================\n");
        printf("          EMPLOYEE SALARY RANKING SYSTEM            \n");
        printf("  Krish Agrawal | Roll No: 25EACAD048 | Sec: AI&DS  \n");
        printf("====================================================\n");
        printf("1. Add New Employee Record\n");
        printf("2. Display All Employees (Current Order)\n");
        printf("3. Rank Employees using Quick Sort\n");
        printf("4. Rank Employees using Heap Sort\n");
        printf("5. View Top-K Highest Paid Employees\n");
        printf("6. Search Employee by ID\n");
        printf("0. Exit\n");
        printf("----------------------------------------------------\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // Clear invalid input buffer
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                addEmployee(employees, &count);
                break;

            case 2:
                displayEmployees(employees, count, "CURRENT EMPLOYEE RECORDS");
                break;

            case 3:
                if (count == 0) {
                    printf("No records available to sort.\n");
                    break;
                }
                printf("Select Ranking Order (1 = Highest to Lowest, 2 = Lowest to Highest): ");
                scanf("%d", &order);
                quickSort(employees, 0, count - 1, (order == 2));
                displayEmployees(employees, count, "RANKED BY QUICK SORT");
                break;

            case 4:
                if (count == 0) {
                    printf("No records available to sort.\n");
                    break;
                }
                printf("Select Ranking Order (1 = Highest to Lowest, 2 = Lowest to Highest): ");
                scanf("%d", &order);
                heapSort(employees, count, (order == 2));
                displayEmployees(employees, count, "RANKED BY HEAP SORT");
                break;

            case 5:
                if (count == 0) {
                    printf("No records available.\n");
                    break;
                }
                printf("Enter K (number of top earners to view): ");
                scanf("%d", &k);
                /* Sort descending using Heap Sort to guarantee O(n log n) worst-case */
                heapSort(employees, count, 0);
                showTopK(employees, count, k);
                break;

            case 6:
                printf("Enter Employee ID to search: ");
                scanf("%d", &searchId);
                searchById(employees, count, searchId);
                break;

            case 0:
                printf("Exiting Employee Salary Ranking System. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}

/* Pre-populates array with realistic employee data */
void loadSampleData(Employee emp[], int *count) {
    Employee initial[] = {
        {101, "Aarav Sharma",   "AI Research",  95000.00},
        {102, "Priya Verma",    "Data Science", 112000.00},
        {103, "Rohan Mehta",    "Backend Dev",  78000.00},
        {104, "Sneha Gupta",    "Cloud Ops",    105000.00},
        {105, "Vikram Rathore", "Security",     88500.00},
        {106, "Ananya Joshi",   "ML Ops",       124000.00}
    };
    int n = sizeof(initial) / sizeof(initial[0]);
    for (int i = 0; i < n; i++) {
        emp[i] = initial[i];
    }
    *count = n;
}

/* Inserts a new employee into the array */
void addEmployee(Employee emp[], int *count) {
    if (*count >= MAX_EMPLOYEES) {
        printf("Database full! Cannot add more than %d employees.\n", MAX_EMPLOYEES);
        return;
    }

    Employee newEmp;
    printf("Enter Employee ID: ");
    scanf("%d", &newEmp.id);

    /* Check for duplicate ID */
    for (int i = 0; i < *count; i++) {
        if (emp[i].id == newEmp.id) {
            printf("Error: Employee ID %d already exists.\n", newEmp.id);
            return;
        }
    }

    while (getchar() != '\n'); // Flush newline
    printf("Enter Employee Name: ");
    fgets(newEmp.name, sizeof(newEmp.name), stdin);
    newEmp.name[strcspn(newEmp.name, "\n")] = '\0';

    printf("Enter Department: ");
    fgets(newEmp.department, sizeof(newEmp.department), stdin);
    newEmp.department[strcspn(newEmp.department, "\n")] = '\0';

    printf("Enter Annual Salary (INR): ");
    scanf("%lf", &newEmp.salary);

    emp[*count] = newEmp;
    (*count)++;
    printf("Employee added successfully!\n");
}

/* Displays formatted employee table with Rank column */
void displayEmployees(const Employee emp[], int count, const char *title) {
    if (count == 0) {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\n--- %s ---\n", title);
    printf("%-6s %-8s %-20s %-16s %-12s\n", "Rank", "ID", "Name", "Department", "Salary (INR)");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-6d %-8d %-20s %-16s %-12.2f\n",
               i + 1, emp[i].id, emp[i].name, emp[i].department, emp[i].salary);
    }
    printf("--------------------------------------------------------------------\n");
}

void swap(Employee *a, Employee *b) {
    Employee temp = *a;
    *a = *b;
    *b = temp;
}

/* ==================== QUICK SORT IMPLEMENTATION ==================== */

int partition(Employee emp[], int low, int high, int ascending) {
    double pivot = emp[high].salary;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        int condition = ascending ? (emp[j].salary <= pivot) : (emp[j].salary >= pivot);
        if (condition) {
            i++;
            swap(&emp[i], &emp[j]);
        }
    }
    swap(&emp[i + 1], &emp[high]);
    return i + 1;
}

void quickSort(Employee emp[], int low, int high, int ascending) {
    if (low < high) {
        int pi = partition(emp, low, high, ascending);
        quickSort(emp, low, pi - 1, ascending);
        quickSort(emp, pi + 1, high, ascending);
    }
}

/* ==================== HEAP SORT IMPLEMENTATION ==================== */

void heapify(Employee emp[], int n, int i, int ascending) {
    int extreme = i; // Largest for ascending (Max-Heap), Smallest for descending (Min-Heap)
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (ascending) {
        if (left < n && emp[left].salary > emp[extreme].salary)
            extreme = left;
        if (right < n && emp[right].salary > emp[extreme].salary)
            extreme = right;
    } else {
        if (left < n && emp[left].salary < emp[extreme].salary)
            extreme = left;
        if (right < n && emp[right].salary < emp[extreme].salary)
            extreme = right;
    }

    if (extreme != i) {
        swap(&emp[i], &emp[extreme]);
        heapify(emp, n, extreme, ascending);
    }
}

void heapSort(Employee emp[], int n, int ascending) {
    /* Step 1: Build Heap (rearrange array) */
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(emp, n, i, ascending);
    }

    /* Step 2: Extract elements one by one from heap */
    for (int i = n - 1; i > 0; i--) {
        swap(&emp[0], &emp[i]);
        heapify(emp, i, 0, ascending);
    }
}

/* ==================== ANALYTICS & SEARCH ==================== */

void showTopK(const Employee emp[], int count, int k) {
    if (k <= 0) {
        printf("Invalid value for K.\n");
        return;
    }
    if (k > count) k = count;

    char header[64];
    snprintf(header, sizeof(header), "TOP %d HIGHEST PAID EMPLOYEES", k);
    displayEmployees(emp, k, header);
}

void searchById(const Employee emp[], int count, int targetId) {
    for (int i = 0; i < count; i++) {
        if (emp[i].id == targetId) {
            printf("\nEmployee Found (Current Position/Rank #%d):\n", i + 1);
            printf("ID: %d | Name: %s | Dept: %s | Salary: INR %.2f\n",
                   emp[i].id, emp[i].name, emp[i].department, emp[i].salary);
            return;
        }
    }
    printf("Employee with ID %d not found.\n", targetId);
}