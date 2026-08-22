#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_MEDICINES 40
#define MAX_MEMBERS 10
#define MAX_CART 20
#define MAX_CUSTOMERS 200

// Constant separator for display purposes
#define SEP "------------------------------------------------------------"

// Separator for inventory display
#define INV_SEP "----------------------------------------------------------------------------------------"

/* One medicine record: id, name, category, price and stock */
struct Medicine
{
    int id;
    char name[30];
    char category[40]; // enlarged to hold descriptive categories
    float price;
    int stock;
};

/* One line item inside a customer's shopping cart */
struct CartItem
{
    int id;
    char name[30];
    float price;
    int quantity;
    float total;
};

/* One predefined membership user: membership number + name */
struct Member
{
    char no[10];
    char name[30];
};

/* One parsed line from sales.txt, used by reports */
struct SaleRecord
{
    int id;
    char name[30];
    int qty;
    float price;
    float total;
    char custName[50];
    char membershipNo[10];
    char date[15];
    char time_[10];
    char payment[20];
};

/* ---------------- Function prototypes ---------------- */

void loadInventory(struct Medicine medicines[], int *count);
void saveInventory(struct Medicine medicines[], int count);
void displayMedicines(struct Medicine medicines[], int n);
void displayInventory(struct Medicine medicines[], int n);
int searchMedicineByID(struct Medicine medicines[], int n, int id);
int searchMedicineByName(struct Medicine medicines[], int n, char name[]);
void searchMedicine(struct Medicine medicines[], int n);
void restockMedicine(struct Medicine medicines[], int n);
void addNewMedicine(struct Medicine medicines[], int *count);

void loadMembers(struct Member members[], int *count);
int checkMembership(struct Member members[], int n, char no[], char outName[]);

void ensureManagerFile(void);
int managerLogin(void);

void purchaseMedicine(struct Medicine medicines[], int n, struct Member members[], int memberCount);
void generateBill(struct CartItem cart[], int cartCount, float subtotal, char customerName[], char membershipNo[], int isMember, char paymentMethod[], int customerID);
void saveReceipt(struct CartItem cart[], int cartCount, float subtotal, float membershipDiscount, float bulkDiscount, float vat, float netPayable, int totalQty, char customerName[], char membershipNo[], char dateStr[], char timeStr[], char paymentMethod[], int customerID);
void logSale(struct CartItem cart[], int cartCount, char customerName[], char membershipNo[], char dateStr[], char timeStr[], char paymentMethod[]);
void getPaymentMethod(char paymentMethod[]);
void getDateTimeStrings(char dateStr[], char timeStr[], char monthYearStr[]);

int readSaleRecord(FILE *fp, struct SaleRecord *rec);

void searchPreviousSales(void);
void returnMedicine(struct Medicine medicines[], int n);
void showDashboard(struct Medicine medicines[], int n);

void customerMenu(struct Medicine medicines[], int n, struct Member members[], int memberCount);
void managerMenu(struct Medicine medicines[], int *count);
void flushInput(void);

int getNextCustomerID(void);

int main()
{
    /* Default medicine list – names are now just the brand name (no parentheses) */
    struct Medicine medicines[MAX_MEDICINES] = {
        {101, "Napa", "Painkiller (Paracetamol 500mg)", 1.20, 300},
        {102, "Napa Extra", "Painkiller (Paracetamol 500mg)", 1.50, 250},
        {103, "Ace", "Painkiller (Paracetamol 500mg)", 1.20, 200},
        {104, "Seclo", "Gastric (Omeprazole 20mg)", 6.00, 150},
        {105, "Sergel", "Gastric (Esomeprazole 40mg)", 7.00, 150},
        {106, "Histacin", "Antihistamine (Diphenhydramine)", 0.80, 200},
        {107, "Fexo", "Antihistamine (Fexofenadine 120mg)", 8.00, 120},
        {108, "Monas", "Allergy/Asthma (Montelukast 10mg)", 12.00, 100},
        {109, "ORS", "Rehydration (Saline)", 6.00, 300},
        {110, "Omidon", "Antiemetic (Domperidone 10mg)", 2.50, 150},
        {111, "Zimax", "Antibiotic (Azithromycin 500mg)", 35.00, 100},
        {112, "Filmet", "Antibiotic (Metronidazole 400mg)", 2.50, 150},
        {113, "Cetirizine", "Antihistamine (Cetirizine 10mg)", 1.00, 200},
        {114, "Napa Syrup", "Painkiller (Paracetamol 120mg/5ml)", 35.00, 60},
        {115, "Providin Ointment", "Antiseptic (Povidone-Iodine 10%)", 45.00, 50},
        {116, "Savlon Liquid", "Antiseptic (Cetrimide 0.5%)", 95.00, 40},
        {117, "Aristozyme Syrup", "Supplement (Digestive Enzymes)", 90.00, 40},
        {118, "Neopa Suppository", "Painkiller (Paracetamol 125mg)", 10.00, 80},
        {119, "Losectil", "Gastric (Omeprazole 20mg)", 6.00, 120},
        {120, "Loratadine", "Antihistamine (Loratadine 10mg)", 2.00, 150}};
    int medicineCount = 20;

    struct Member members[MAX_MEMBERS];
    int memberCount = 0;

    int choice, scanResult;

    loadInventory(medicines, &medicineCount);
    loadMembers(members, &memberCount);
    ensureManagerFile();

    printf("=====================================\n");
    printf("    PHARMACY MANAGEMENT SYSTEM\n");
    printf("          City Pharmacy\n");
    printf("=====================================\n");

    do
    {
        printf("\nMain Menu:\n");
        printf("1. Customer\n");
        printf("2. Manager\n");
        printf("3. Exit\n");
        printf("Enter Choice: ");
        scanResult = scanf("%d", &choice);
        if (scanResult != 1)
        {
            printf("Invalid Menu Choice.\n");
            flushInput();
            choice = 0;
            continue;
        }
        flushInput();

        switch (choice)
        {
        case 1:
            customerMenu(medicines, medicineCount, members, memberCount);
            break;
        case 2:
            if (managerLogin())
            {
                printf("\nLogin successful. Welcome, Manager!\n");
                managerMenu(medicines, &medicineCount);
            }
            else
            {
                printf("\nInvalid username or password. Access denied.\n");
            }
            break;
        case 3:
            printf("\nThank You for Using Pharmacy Management System.\n");
            break;
        default:
            printf("Invalid Menu Choice. Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}

void flushInput(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    { /* discard */
    }
}


/* =========================================================
   CUSTOMER MENU
   ========================================================= */
void customerMenu(struct Medicine medicines[], int n, struct Member members[], int memberCount)
{
    int choice, scanResult;
    int inMenu = 1;

    while (inMenu)
    {
        printf("\n------ Customer Menu ------\n");
        printf("1. Display Medicines\n");
        printf("2. Search Medicine\n");
        printf("3. Purchase Medicine\n");
        printf("4. Back to Main Menu\n");
        printf("Enter Choice: ");
        scanResult = scanf("%d", &choice);
        if (scanResult != 1)
        {
            printf("Invalid Menu Choice.\n");
            flushInput();
            continue;
        }
        flushInput();

        switch (choice)
        {
        case 1:
            displayMedicines(medicines, n);
            break;
        case 2:
            searchMedicine(medicines, n);
            break;
        case 3:
            purchaseMedicine(medicines, n, members, memberCount);
            break;
        case 4:
            inMenu = 0;
            break;
        default:
            printf("Invalid Menu Choice. Please try again.\n");
        }
    }
}

/* =========================================================
   MANAGER MENU
   ========================================================= */
void managerMenu(struct Medicine medicines[], int *count)
{
    int choice, scanResult;
    int inMenu = 1;

    while (inMenu)
    {
        printf("\n------ Manager Menu ------\n");
        printf("1. Restock Medicine\n");
        printf("2. Add New Medicine\n");
        printf("3. View Inventory\n");
        printf("4. Search Previous Sales\n");
        printf("5. Return Medicine\n");
        printf("6. Dashboard\n");
        printf("7. Logout\n");
        printf("Enter Choice: ");
        scanResult = scanf("%d", &choice);
        if (scanResult != 1)
        {
            printf("Invalid Menu Choice.\n");
            flushInput();
            continue;
        }
        flushInput();

        switch (choice)
        {
        case 1:
            restockMedicine(medicines, *count);
            break;
        case 2:
            addNewMedicine(medicines, count);
            break;
        case 3:
            displayInventory(medicines, *count);
            break;
        case 4:
            searchPreviousSales();
            break;
        case 5:
            returnMedicine(medicines, *count);
            break;
        case 6:
            showDashboard(medicines, *count);
            break;
        case 7:
            inMenu = 0;
            printf("Logging out...\n");
            break;
        default:
            printf("Invalid Menu Choice. Please try again.\n");
        }
    }
}

/* =========================================================
   INVENTORY – load / save (category size enlarged to 40)
   ========================================================= */
void loadInventory(struct Medicine medicines[], int *count)
{
    FILE *fp = fopen("inventory.txt", "r");
    int i;

    if (fp == NULL)
    {
        saveInventory(medicines, *count);
        return;
    }

    i = 0;
    while (i < MAX_MEDICINES &&
           fscanf(fp, "%d,%29[^,],%39[^,],%f,%d\n",
                  &medicines[i].id, medicines[i].name, medicines[i].category,
                  &medicines[i].price, &medicines[i].stock) == 5)
    {
        i++;
    }
    fclose(fp);

    if (i > 0)
        *count = i;
}

void saveInventory(struct Medicine medicines[], int count)
{
    FILE *fp = fopen("inventory.txt", "w");
    int i;

    if (fp == NULL)
    {
        printf("Error saving inventory file.\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        fprintf(fp, "%d,%s,%s,%.2f,%d\n",
                medicines[i].id, medicines[i].name, medicines[i].category,
                medicines[i].price, medicines[i].stock);
    }
    fclose(fp);
}

/* =========================================================
   UPDATED displayMedicines – improved spacing for category, price, stock
   ========================================================= */
void displayMedicines(struct Medicine medicines[], int n)
{
    int i;
    printf("\n%-6s %-22s %-40s %-10s %-12s\n", "ID", "Name", "Category", "Price", "Stock");
    printf(INV_SEP "\n");
    for (i = 0; i < n; i++)
    {
        printf("%-6d %-22s %-40s %-10.2f", medicines[i].id, medicines[i].name,
               medicines[i].category, medicines[i].price);
        if (medicines[i].stock == 0)
            printf(" %-12s\n", "Out of Stock");
        else
            printf(" %-12d\n", medicines[i].stock);
    }
}

void displayInventory(struct Medicine medicines[], int n)
{
    printf("\n---- Current Inventory ----\n");
    displayMedicines(medicines, n);
}

int searchMedicineByID(struct Medicine medicines[], int n, int id)
{
    for (int i = 0; i < n; i++)
    {
        if (medicines[i].id == id)
            return i;
    }
    return -1;
}

void toLower(char *s)
{
    while (*s)
    {
        *s = tolower(*s);
        ++s;
    }
}

int searchMedicineByName(struct Medicine medicines[], int n, char name[])
{
    char lowerName[30], lowerMed[30];
    strcpy(lowerName, name);
    toLower(lowerName);

    for (int i = 0; i < n; i++)
    {
        strcpy(lowerMed, medicines[i].name);
        toLower(lowerMed);
        if (strcmp(lowerMed, lowerName) == 0)
            return i;
    }
    return -1;
}

void searchMedicine(struct Medicine medicines[], int n)
{
    int choice, id, index;
    char name[30];

    printf("\nSearch by:\n1. Medicine ID\n2. Medicine Name\nEnter Choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Enter Medicine ID: ");
        scanf("%d", &id);
        index = searchMedicineByID(medicines, n, id);
    }
    else if (choice == 2)
    {
        printf("Enter Medicine Name: ");
        flushInput();
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';
        index = searchMedicineByName(medicines, n, name);
    }
    else
    {
        printf("Invalid Choice.\n");
        return;
    }

    if (index == -1)
    {
        printf("Medicine not found.\n");
    }
    else
    {
        printf("\nID: %d\n", medicines[index].id);
        printf("Name: %s\n", medicines[index].name);
        printf("Category: %s\n", medicines[index].category);
        printf("Price: %.2f\n", medicines[index].price);
        if (medicines[index].stock == 0)
            printf("Stock: Out of Stock\n");
        else
            printf("Stock: %d\n", medicines[index].stock);
    }
}

void restockMedicine(struct Medicine medicines[], int n)
{
    int id, qty, index;
    printf("\nEnter Medicine ID to Restock: ");
    scanf("%d", &id);

    index = searchMedicineByID(medicines, n, id);
    if (index == -1)
    {
        printf("Invalid Medicine ID.\n");
        return;
    }

    printf("Enter Quantity to Add: ");
    scanf("%d", &qty);

    if (qty <= 0)
    {
        printf("Quantity must be positive.\n");
        return;
    }

    medicines[index].stock += qty;
    saveInventory(medicines, n);
    printf("Stock updated. New Stock for %s: %d\n", medicines[index].name, medicines[index].stock);
}

void addNewMedicine(struct Medicine medicines[], int *count)
{
    struct Medicine m;

    if (*count >= MAX_MEDICINES)
    {
        printf("Inventory is full. Cannot add more medicines.\n");
        return;
    }

    printf("\nEnter New Medicine ID: ");
    scanf("%d", &m.id);

    if (searchMedicineByID(medicines, *count, m.id) != -1)
    {
        printf("A medicine with this ID already exists. Use Restock instead.\n");
        return;
    }

    flushInput();
    printf("Enter Medicine Name: ");
    fgets(m.name, sizeof(m.name), stdin);
    m.name[strcspn(m.name, "\n")] = '\0';
    if (strlen(m.name) == 0)
    {
        printf("Medicine name cannot be empty.\n");
        return;
    }

    printf("Enter Category (e.g. Painkiller, Antibiotic, Gastric): ");
    fgets(m.category, sizeof(m.category), stdin);
    m.category[strcspn(m.category, "\n")] = '\0';

    printf("Enter Unit Price: ");
    if (scanf("%f", &m.price) != 1 || m.price < 0)
    {
        printf("Invalid Price.\n");
        return;
    }

    printf("Enter Initial Stock: ");
    if (scanf("%d", &m.stock) != 1 || m.stock < 0)
    {
        printf("Invalid Stock.\n");
        return;
    }
    flushInput();

    medicines[*count] = m;
    (*count)++;
    saveInventory(medicines, *count);
    printf("New medicine \"%s\" added successfully.\n", m.name);
}

/* =========================================================
   MEMBERSHIP
   ========================================================= */
void loadMembers(struct Member members[], int *count)
{
    FILE *fp = fopen("membership.txt", "r");
    int i;

    if (fp == NULL)
    {
        struct Member defaults[] = {
            {"0111", "Saad"},
            {"0222", "Mawa"},
            {"0333", "Abir"},
            {"0444", "Abrar Hasan"}};
        int n = sizeof(defaults) / sizeof(defaults[0]);
        for (i = 0; i < n && i < MAX_MEMBERS; i++)
            members[i] = defaults[i];
        *count = n;

        fp = fopen("membership.txt", "w");
        if (fp != NULL)
        {
            for (i = 0; i < *count; i++)
                fprintf(fp, "%s,%s\n", members[i].no, members[i].name);
            fclose(fp);
        }
        return;
    }

    i = 0;
    while (i < MAX_MEMBERS &&
           fscanf(fp, "%9[^,],%29[^\n]\n", members[i].no, members[i].name) == 2)
    {
        i++;
    }
    fclose(fp);
    *count = i;
}

int checkMembership(struct Member members[], int n, char no[], char outName[])
{
    for (int i = 0; i < n; i++)
    {
        if (strcmp(members[i].no, no) == 0)
        {
            strcpy(outName, members[i].name);
            return 1;
        }
    }
    return 0;
}

/* =========================================================
   MANAGER LOGIN
   ========================================================= */
void ensureManagerFile(void)
{
    FILE *fp = fopen("manager.txt", "r");
    if (fp != NULL)
    {
        fclose(fp);
        return;
    }
    fp = fopen("manager.txt", "w");
    if (fp != NULL)
    {
        fprintf(fp, "admin,admin123\n");
        fclose(fp);
    }
}

int managerLogin(void)
{
    char userInput[30], passInput[30];
    char storedUser[30], storedPass[30];
    FILE *fp;

    printf("\n----- Manager Login -----\n");
    printf("Username: ");
    fgets(userInput, sizeof(userInput), stdin);
    userInput[strcspn(userInput, "\n")] = '\0';

    printf("Password: ");
    fgets(passInput, sizeof(passInput), stdin);
    passInput[strcspn(passInput, "\n")] = '\0';

    fp = fopen("manager.txt", "r");
    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%29[^,],%29[^\n]\n", storedUser, storedPass) == 2)
    {
        if (strcmp(storedUser, userInput) == 0 && strcmp(storedPass, passInput) == 0)
        {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* =========================================================
   PURCHASE / BILLING
   ========================================================= */
int getNextCustomerID(void)
{
    int id = 1;
    FILE *fp = fopen("customer_counter.txt", "r");
    if (fp != NULL)
    {
        fscanf(fp, "%d", &id);
        fclose(fp);
        id++;
    }
    fp = fopen("customer_counter.txt", "w");
    if (fp != NULL)
    {
        fprintf(fp, "%d", id);
        fclose(fp);
    }
    return id;
}

void purchaseMedicine(struct Medicine medicines[], int n, struct Member members[], int memberCount)
{
    struct CartItem cart[MAX_CART];
    int cartCount = 0;
    char customerName[50];
    char membershipNo[10];
    char memberName[30];
    char paymentMethod[20];
    char choice;
    int id, qty, index;
    int idResult, qtyResult;
    float subtotal = 0;
    int isMember = 0;

    printf("\nEnter Customer Name: ");
    do
    {
        fgets(customerName, sizeof(customerName), stdin);
        customerName[strcspn(customerName, "\n")] = '\0';
        if (strlen(customerName) == 0)
            printf("Customer name cannot be empty. \nEnter Customer Name: ");
    } while (strlen(customerName) == 0);

    printf("Enter Membership Number (or 0 if none): ");
    fgets(membershipNo, sizeof(membershipNo), stdin);
    membershipNo[strcspn(membershipNo, "\n")] = '\0';

    if (checkMembership(members, memberCount, membershipNo, memberName))
    {
        isMember = 1;
        printf("Membership verified: Welcome back, %s! (5%% discount applies)\n", memberName);
    }

    do
    {
        do
        {
            printf("\nMedicine ID: ");
            idResult = scanf("%d", &id);
            if (idResult != 1)
            {
                printf("Invalid input.\n");
                flushInput();
                continue;
            }

            index = searchMedicineByID(medicines, n, id);
            if (index == -1)
            {
                printf("Invalid Medicine ID. Try again.\n");
                continue;
            }

            printf("Quantity: ");
            qtyResult = scanf("%d", &qty);
            if (qtyResult != 1)
            {
                printf("Invalid input.\n");
                flushInput();
                continue;
            }

            if (qty <= 0)
            {
                printf("Quantity must be greater than zero.\n");
                continue;
            }
            if (qty > medicines[index].stock)
            {
                printf("Quantity exceeds available stock (%d). Try again.\n", medicines[index].stock);
                continue;
            }
            break;
        } while (1);

        if (cartCount < MAX_CART)
        {
            cart[cartCount].id = medicines[index].id;
            strcpy(cart[cartCount].name, medicines[index].name);
            cart[cartCount].price = medicines[index].price;
            cart[cartCount].quantity = qty;
            cart[cartCount].total = qty * medicines[index].price;
            subtotal += cart[cartCount].total;
            cartCount++;
            medicines[index].stock -= qty;
        }
        else
        {
            printf("Cart is full.\n");
        }

        printf("Do you want to buy more? (Y/N): ");
        scanf(" %c", &choice);
    } while (choice == 'Y' || choice == 'y');

    if (cartCount == 0)
    {
        printf("No medicines purchased.\n");
        return;
    }

    saveInventory(medicines, n);
    getPaymentMethod(paymentMethod);
    int customerID = getNextCustomerID();
    generateBill(cart, cartCount, subtotal, customerName, membershipNo, isMember, paymentMethod, customerID);
}

void getPaymentMethod(char paymentMethod[])
{
    int opt;
    printf("\nSelect Payment Method:\n1. Cash\n2. Card\n3. Mobile Banking (bKash/Nagad/Rocket)\nEnter Choice: ");
    if (scanf("%d", &opt) != 1)
    {
        flushInput();
        opt = 1;
    }
    else
    {
        flushInput();
    }

    if (opt == 2)
        strcpy(paymentMethod, "Card");
    else if (opt == 3)
        strcpy(paymentMethod, "Mobile Banking");
    else
        strcpy(paymentMethod, "Cash");
}

void generateBill(struct CartItem cart[], int cartCount, float subtotal, char customerName[], char membershipNo[], int isMember, char paymentMethod[], int customerID)
{
    int i, totalQty = 0;
    float discount = 0, vat = 0, netPayable = 0;
    float membershipDiscount = 0, bulkDiscount = 0;
    char dateStr[15], timeStr[10], monthYearStr[10];

    getDateTimeStrings(dateStr, timeStr, monthYearStr);

    if (isMember)
        membershipDiscount = subtotal * 0.05;
    if (subtotal > 5000)
        bulkDiscount = subtotal * 0.10;
    discount = membershipDiscount + bulkDiscount;
    vat = (subtotal - discount) * 0.05;
    netPayable = subtotal - discount + vat;

    printf("\n" SEP "\n");
    printf("                         RECEIPT\n");
    printf(SEP "\n");
    printf("Shop Name: City Pharmacy\n");
    printf("Customer Name: %s\n", customerName);
    printf("Membership No: %s\n", membershipNo);
    printf("Customer ID: %d\n", customerID);
    printf("Date: %s  Time: %s\n", dateStr, timeStr);
    printf(SEP "\n");
    printf("%-15s %5s %10s %10s\n", "Medicine", "Qty", "Price", "Total");

    for (i = 0; i < cartCount; i++)
    {
        printf("%-15s %5d %10.2f %10.2f\n", cart[i].name, cart[i].quantity, cart[i].price, cart[i].total);
        totalQty += cart[i].quantity;
    }

    printf(SEP "\n");
    printf("Total Quantity: %d\n", totalQty);
    printf("Subtotal: %.2f\n", subtotal);
    if (membershipDiscount > 0)
        printf("Membership Discount (5%%): %.2f\n", membershipDiscount);
    if (bulkDiscount > 0)
        printf("Bulk Discount (10%%): %.2f\n", bulkDiscount);
    printf("VAT (5%%): %.2f\n", vat);
    printf("Net Payable: %.2f\n", netPayable);
    printf("Payment Method: %s\n", paymentMethod);
    printf(SEP "\n");

    saveReceipt(cart, cartCount, subtotal, membershipDiscount, bulkDiscount, vat, netPayable, totalQty, customerName, membershipNo, dateStr, timeStr, paymentMethod, customerID);
    logSale(cart, cartCount, customerName, membershipNo, dateStr, timeStr, paymentMethod);
}

void saveReceipt(struct CartItem cart[], int cartCount, float subtotal, float membershipDiscount, float bulkDiscount, float vat, float netPayable, int totalQty, char customerName[], char membershipNo[], char dateStr[], char timeStr[], char paymentMethod[], int customerID)
{
    char filename[80];
    sprintf(filename, "Receipt_%d.txt", customerID);

    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error saving receipt.\n");
        return;
    }

    fprintf(fp, SEP "\n");
    fprintf(fp, "                         RECEIPT\n");
    fprintf(fp, SEP "\n");
    fprintf(fp, "Shop Name: City Pharmacy\n");
    fprintf(fp, "Customer Name: %s\n", customerName);
    fprintf(fp, "Membership No: %s\n", membershipNo);
    fprintf(fp, "Customer ID: %d\n", customerID);
    fprintf(fp, "Date: %s  Time: %s\n", dateStr, timeStr);
    fprintf(fp, SEP "\n");
    fprintf(fp, "%-15s %5s %10s %10s\n", "Medicine", "Qty", "Price", "Total");

    for (int i = 0; i < cartCount; i++)
    {
        fprintf(fp, "%-15s %5d %10.2f %10.2f\n", cart[i].name, cart[i].quantity, cart[i].price, cart[i].total);
    }

    fprintf(fp, SEP "\n");
    fprintf(fp, "Total Quantity: %d\n", totalQty);
    fprintf(fp, "Subtotal: %.2f\n", subtotal);
    if (membershipDiscount > 0)
        fprintf(fp, "Membership Discount (5%%): %.2f\n", membershipDiscount);
    if (bulkDiscount > 0)
        fprintf(fp, "Bulk Discount (10%%): %.2f\n", bulkDiscount);
    fprintf(fp, "VAT (5%%): %.2f\n", vat);
    fprintf(fp, "Net Payable: %.2f\n", netPayable);
    fprintf(fp, "Payment Method: %s\n", paymentMethod);
    fprintf(fp, SEP "\n");

    fclose(fp);
    printf("Receipt saved to %s\n", filename);
}

void logSale(struct CartItem cart[], int cartCount, char customerName[], char membershipNo[], char dateStr[], char timeStr[], char paymentMethod[])
{
    FILE *fp = fopen("sales.txt", "a");
    char nameCopy[50];
    int i;

    if (fp == NULL)
    {
        printf("Error saving sales record.\n");
        return;
    }

    strcpy(nameCopy, customerName);
    for (i = 0; nameCopy[i] != '\0'; i++)
    {
        if (nameCopy[i] == ' ')
            nameCopy[i] = '_';
    }

    for (i = 0; i < cartCount; i++)
    {
        fprintf(fp, "%d,%s,%d,%.2f,%.2f,%s,%s,%s,%s,%s\n",
                cart[i].id, cart[i].name, cart[i].quantity, cart[i].price, cart[i].total,
                nameCopy, membershipNo, dateStr, timeStr, paymentMethod);
    }
    fclose(fp);
}

void getDateTimeStrings(char dateStr[], char timeStr[], char monthYearStr[])
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    sprintf(dateStr, "%02d-%02d-%04d", t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);
    sprintf(timeStr, "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);
    sprintf(monthYearStr, "%02d-%04d", t->tm_mon + 1, t->tm_year + 1900);
}

/* =========================================================
   SALES.TXT READING HELPER
   ========================================================= */
int readSaleRecord(FILE *fp, struct SaleRecord *rec)
{
    char line[300];
    int fields;

    if (fgets(line, sizeof(line), fp) == NULL)
        return 0;

    fields = sscanf(line, "%d,%29[^,],%d,%f,%f,%49[^,],%9[^,],%14[^,],%9[^,],%19[^\n]",
                    &rec->id, rec->name, &rec->qty, &rec->price, &rec->total,
                    rec->custName, rec->membershipNo, rec->date, rec->time_, rec->payment);

    return fields == 10;
}

static void underscoresToSpaces(char *s)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == '_')
            s[i] = ' ';
    }
}

/* =========================================================
   MANAGER REPORTS
   ========================================================= */
void searchPreviousSales(void)
{
    FILE *fp;
    struct SaleRecord rec;
    int opt, matches = 0;
    char keyword[50];
    char displayName[50];

    printf("\nSearch invoices by:\n1. Date (DD-MM-YYYY)\n2. Customer Name\nEnter Choice: ");
    if (scanf("%d", &opt) != 1)
    {
        flushInput();
        printf("Invalid input.\n");
        return;
    }
    flushInput();

    if (opt == 1)
        printf("Enter Date (DD-MM-YYYY): ");
    else if (opt == 2)
        printf("Enter Customer Name: ");
    else
    {
        printf("Invalid Choice.\n");
        return;
    }

    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';
    if (opt == 2)
    {
        for (int i = 0; keyword[i] != '\0'; i++)
        {
            if (keyword[i] == ' ')
                keyword[i] = '_';
        }
    }

    fp = fopen("sales.txt", "r");
    if (fp == NULL)
    {
        printf("No sales have been recorded yet.\n");
        return;
    }

    printf("\n----- Matching Sales -----\n");
    printf("%-15s %5s %10s %-14s %-10s %s\n", "Medicine", "Qty", "Total", "Customer", "Date", "Payment");
    while (readSaleRecord(fp, &rec))
    {
        int isMatch = 0;
        if (opt == 1 && strcmp(rec.date, keyword) == 0)
            isMatch = 1;
        if (opt == 2 && strstr(rec.custName, keyword) != NULL)
            isMatch = 1;

        if (isMatch)
        {
            strcpy(displayName, rec.custName);
            underscoresToSpaces(displayName);
            printf("%-15s %5d %10.2f %-14s %-10s %s\n",
                   rec.name, rec.qty, rec.total, displayName, rec.date, rec.payment);
            matches++;
        }
    }
    fclose(fp);

    if (matches == 0)
        printf("No matching sales found.\n");
}

void returnMedicine(struct Medicine medicines[], int n)
{
    FILE *fp;
    struct SaleRecord rec;
    char customerName[50];
    int medId, qty, index;
    int soldQty = 0;

    printf("\nEnter Customer Name (as on the receipt): ");
    fgets(customerName, sizeof(customerName), stdin);
    customerName[strcspn(customerName, "\n")] = '\0';
    for (int i = 0; customerName[i] != '\0'; i++)
    {
        if (customerName[i] == ' ')
            customerName[i] = '_';
    }

    printf("Enter Medicine ID to return: ");
    if (scanf("%d", &medId) != 1)
    {
        flushInput();
        printf("Invalid Medicine ID.\n");
        return;
    }
    flushInput();

    index = searchMedicineByID(medicines, n, medId);
    if (index == -1)
    {
        printf("Invalid Medicine ID. No such medicine in inventory.\n");
        return;
    }

    fp = fopen("sales.txt", "r");
    if (fp == NULL)
    {
        printf("No sales have been recorded yet.\n");
        return;
    }
    while (readSaleRecord(fp, &rec))
    {
        if (rec.id == medId && strcmp(rec.custName, customerName) == 0)
        {
            soldQty += rec.qty;
        }
    }
    fclose(fp);

    if (soldQty == 0)
    {
        printf("No matching purchase found for that customer and medicine.\n");
        return;
    }

    printf("Total quantity previously sold to this customer: %d\n", soldQty);
    printf("Enter Quantity to Return: ");
    if (scanf("%d", &qty) != 1)
    {
        flushInput();
        printf("Invalid Quantity.\n");
        return;
    }
    flushInput();

    if (qty <= 0 || qty > soldQty)
    {
        printf("Invalid Quantity. Must be between 1 and %d.\n", soldQty);
        return;
    }

    medicines[index].stock += qty;
    saveInventory(medicines, n);

    char dateStr[15], timeStr[10], monthYearStr[10];
    getDateTimeStrings(dateStr, timeStr, monthYearStr);
    FILE *fpRet = fopen("returns.txt", "a");
    if (fpRet != NULL)
    {
        fprintf(fpRet, "%d,%s,%d,%s,%s,%s\n", medId, medicines[index].name, qty, customerName, dateStr, timeStr);
        fclose(fpRet);
    }

    printf("Return processed. %d unit(s) of \"%s\" restocked.\n", qty, medicines[index].name);
}

void showDashboard(struct Medicine medicines[], int n)
{
    FILE *fp;
    struct SaleRecord rec;
    int soldQty[MAX_MEDICINES] = {0};
    char custNames[MAX_CUSTOMERS][50];
    float custTotals[MAX_CUSTOMERS];
    int custCount = 0;
    float todaySales = 0, monthSales = 0;
    int todayLines = 0, monthLines = 0;
    char todayDate[15], todayTime[10], todayMonthYear[10];
    int i, index, found, bestIndex, topCustIndex;
    char topCustName[50];

    getDateTimeStrings(todayDate, todayTime, todayMonthYear);

    fp = fopen("sales.txt", "r");
    if (fp != NULL)
    {
        while (readSaleRecord(fp, &rec))
        {
            index = searchMedicineByID(medicines, n, rec.id);
            if (index != -1)
                soldQty[index] += rec.qty;

            found = 0;
            for (i = 0; i < custCount; i++)
            {
                if (strcmp(custNames[i], rec.custName) == 0)
                {
                    custTotals[i] += rec.total;
                    found = 1;
                    break;
                }
            }
            if (!found && custCount < MAX_CUSTOMERS)
            {
                strcpy(custNames[custCount], rec.custName);
                custTotals[custCount] = rec.total;
                custCount++;
            }

            if (strcmp(rec.date, todayDate) == 0)
            {
                todaySales += rec.total;
                todayLines++;
            }
            if (strncmp(rec.date + 3, todayMonthYear, 7) == 0)
            {
                monthSales += rec.total;
                monthLines++;
            }
        }
        fclose(fp);
    }

    bestIndex = -1;
    for (i = 0; i < n; i++)
    {
        if (bestIndex == -1 || soldQty[i] > soldQty[bestIndex])
            bestIndex = i;
    }

    topCustIndex = -1;
    for (i = 0; i < custCount; i++)
    {
        if (topCustIndex == -1 || custTotals[i] > custTotals[topCustIndex])
            topCustIndex = i;
    }
    if (topCustIndex != -1)
    {
        strcpy(topCustName, custNames[topCustIndex]);
        underscoresToSpaces(topCustName);
    }

    printf("\n" SEP "\n");
    printf("                         DASHBOARD\n");
    printf(SEP "\n");
    printf("Shop Name: City Pharmacy\n");
    printf("Date: %s  Time: %s\n", todayDate, todayTime);
    printf(SEP "\n");
    printf("                         SALES REPORT\n");
    printf(SEP "\n");
    printf("%-22s %s\n", "Best Selling Medicine:",
           (bestIndex != -1 && soldQty[bestIndex] > 0) ? medicines[bestIndex].name : "No sales yet");
    if (bestIndex != -1 && soldQty[bestIndex] > 0)
        printf("%-22s %d unit(s)\n", "Units Sold:", soldQty[bestIndex]);
    printf("%-22s %s\n", "Top Customer:", (topCustIndex != -1) ? topCustName : "No sales yet");
    if (topCustIndex != -1)
        printf("%-22s %.2f\n", "Total Spent:", custTotals[topCustIndex]);
    printf(SEP "\n");
    printf("Today's Sales   : %.2f  (%d item(s))\n", todaySales, todayLines);
    printf("This Month Sales: %.2f  (%d item(s))\n", monthSales, monthLines);
    printf(SEP "\n");
    printf("                         INVENTORY SNAPSHOT\n");
    printf(SEP "\n");
    printf("%-22s %10s\n", "Medicine", "Stock");
    for (i = 0; i < n; i++)
    {
        if (medicines[i].stock == 0)
            printf("%-22s %10s\n", medicines[i].name, "Out of Stock");
        else
            printf("%-22s %10d\n", medicines[i].name, medicines[i].stock);
    }
}