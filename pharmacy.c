#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MEDICINES 100
#define MAX_CART 30
#define MAX_MEMBERS 20
#define NAME_LEN 60
#define CATEGORY_LEN 30
#define LINE_LEN 512

#define MEDICINES_FILE "medicines.txt"
#define MEMBERS_FILE "membership.txt"
#define MANAGER_FILE "manager.txt"
#define SALES_FILE "sales.txt"
#define INVOICES_FILE "invoices.txt"
#define RETURNS_FILE "returns.txt"
#define COUNTER_FILE "invoice_counter.txt"

typedef struct
{
    int id;
    char name[NAME_LEN];
    char category[CATEGORY_LEN];
    float price;
    int stock;
} Medicine;

typedef struct
{
    int id;
    char name[NAME_LEN];
    float price;
    int quantity;
    float total;
} CartItem;

typedef struct
{
    char number[20];
    char name[NAME_LEN];
} Member;

Medicine medicines[MAX_MEDICINES];
Member members[MAX_MEMBERS];
int medicineCount = 0;
int memberCount = 0;
char loggedInManager[NAME_LEN] = "";

void clearInput(void)
{
    int character;
    while ((character = getchar()) != '\n' && character != EOF)
    {
    }
}

void removeNewline(char text[])
{
    text[strcspn(text, "\r\n")] = '\0';
}

void getDateTime(char date[], char timeText[])
{
    time_t currentTime = time(NULL);
    struct tm *local = localtime(&currentTime);

    strftime(date, 20, "%Y-%m-%d", local);
    strftime(timeText, 20, "%H:%M:%S", local);
}

void showHeader(void)
{
    printf("\n========================================\n");
    printf("          CITY PHARMACY SYSTEM\n");
    printf("========================================\n");
}

int medicineIndexById(int id)
{
    for (int i = 0; i < medicineCount; i++)
    {
        if (medicines[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

int medicineIndexByName(const char name[])
{
    for (int i = 0; i < medicineCount; i++)
    {
        if (strstr(medicines[i].name, name) != NULL)
        {
            return i;
        }
    }
    return -1;
}

void saveMedicines(void)
{
    FILE *file = fopen(MEDICINES_FILE, "w");
    if (file == NULL)
    {
        printf("Could not save the medicine file.\n");
        return;
    }

    for (int i = 0; i < medicineCount; i++)
    {
        fprintf(file, "%d|%s|%s|%.2f|%d\n", medicines[i].id, medicines[i].name,
                medicines[i].category, medicines[i].price, medicines[i].stock);
    }
    fclose(file);
}

void loadMedicines(void)
{
    FILE *file = fopen(MEDICINES_FILE, "r");
    medicineCount = 0;

    if (file == NULL)
    {
        Medicine defaults[] = {
            {101, "Napa (Paracetamol 500mg)", "Painkiller", 1.20f, 300},
            {102, "Napa Extra (Para+Caffeine)", "Painkiller", 1.50f, 250},
            {103, "Ace (Paracetamol 500mg)", "Painkiller", 1.20f, 200},
            {104, "Seclo (Omeprazole 20mg)", "Gastric", 6.00f, 150},
            {105, "Sergel (Esomeprazole 20mg)", "Gastric", 7.00f, 150},
            {106, "Histacin (Chlorpheniramine)", "Antihistamine", 0.80f, 200},
            {107, "Fexo (Fexofenadine 120mg)", "Antihistamine", 8.00f, 120},
            {108, "Monas (Montelukast 10mg)", "Allergy/Asthma", 12.00f, 100},
            {109, "ORS (Oral Saline)", "Rehydration", 6.00f, 300},
            {110, "Omidon (Domperidone 10mg)", "Antiemetic", 2.50f, 150},
            {111, "Zimax (Azithromycin 500mg)", "Antibiotic", 35.00f, 100},
            {112, "Filmet (Metronidazole 400mg)", "Antibiotic", 2.50f, 150},
            {113, "Cetrizin (Cetirizine 10mg)", "Antihistamine", 1.00f, 200},
            {114, "Napa Syrup (Paracetamol Syrup)", "Painkiller", 35.00f, 60},
            {115, "Providin Ointment (Antiseptic)", "Antiseptic", 45.00f, 50},
            {116, "Savlon Antiseptic Liquid", "Antiseptic", 95.00f, 40},
            {117, "Aristozyme Syrup (Appetite)", "Supplement", 90.00f, 40},
            {118, "Neopa Suppository", "Painkiller", 10.00f, 80},
            {119, "Losectil (Omeprazole 20mg)", "Gastric", 6.00f, 120},
            {120, "Antihist (Loratadine 10mg)", "Antihistamine", 2.00f, 150}};

        medicineCount = (int)(sizeof(defaults) / sizeof(defaults[0]));
        for (int i = 0; i < medicineCount; i++)
        {
            medicines[i] = defaults[i];
        }
        saveMedicines();
        return;
    }

    char line[LINE_LEN];
    while (medicineCount < MAX_MEDICINES && fgets(line, sizeof(line), file) != NULL)
    {
        Medicine medicine;
        if (sscanf(line, "%d|%59[^|]|%29[^|]|%f|%d", &medicine.id, medicine.name,
                   medicine.category, &medicine.price, &medicine.stock) == 5)
        {
            medicines[medicineCount++] = medicine;
        }
    }
    fclose(file);
}

void loadMembers(void)
{
    FILE *file = fopen(MEMBERS_FILE, "r");
    memberCount = 0;

    if (file == NULL)
    {
        Member defaults[] = {{"1001", "Saad"}, {"1002", "Mawa"}, {"1003", "Abir"}, {"1004", "Abrar Hasan"}};
        memberCount = (int)(sizeof(defaults) / sizeof(defaults[0]));
        for (int i = 0; i < memberCount; i++)
        {
            members[i] = defaults[i];
        }

        file = fopen(MEMBERS_FILE, "w");
        if (file != NULL)
        {
            for (int i = 0; i < memberCount; i++)
            {
                fprintf(file, "%s|%s\n", members[i].number, members[i].name);
            }
            fclose(file);
        }
        return;
    }

    char line[LINE_LEN];
    while (memberCount < MAX_MEMBERS && fgets(line, sizeof(line), file) != NULL)
    {
        Member member;
        if (sscanf(line, "%19[^|]|%59[^\n]", member.number, member.name) == 2)
        {
            members[memberCount++] = member;
        }
    }
    fclose(file);
}

void createManagerFile(void)
{
    FILE *file = fopen(MANAGER_FILE, "r");
    if (file != NULL)
    {
        fclose(file);
        return;
    }

    file = fopen(MANAGER_FILE, "w");
    if (file != NULL)
    {
        fprintf(file, "admin|admin123\n");
        fclose(file);
    }
}

int managerLogin(void)
{
    char username[NAME_LEN];
    char password[NAME_LEN];
    char line[LINE_LEN];
    char storedUsername[NAME_LEN];
    char storedPassword[NAME_LEN];
    FILE *file;

    createManagerFile();
    printf("\n----- Manager Login -----\nUsername: ");
    fgets(username, sizeof(username), stdin);
    removeNewline(username);
    printf("Password: ");
    fgets(password, sizeof(password), stdin);
    removeNewline(password);

    file = fopen(MANAGER_FILE, "r");
    if (file == NULL)
    {
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (sscanf(line, "%59[^|]|%59[^\n]", storedUsername, storedPassword) == 2 &&
            strcmp(username, storedUsername) == 0 && strcmp(password, storedPassword) == 0)
        {
            strcpy(loggedInManager, username);
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

int nextInvoiceNumber(void)
{
    FILE *file = fopen(COUNTER_FILE, "r");
    int number = 1001;

    if (file != NULL)
    {
        fscanf(file, "%d", &number);
        fclose(file);
    }

    file = fopen(COUNTER_FILE, "w");
    if (file != NULL)
    {
        fprintf(file, "%d\n", number + 1);
        fclose(file);
    }
    return number;
}

void displayMedicines(void)
{
    printf("\n%-5s %-32s %-16s %-10s %-10s\n", "ID", "Name", "Category", "Price", "Stock");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < medicineCount; i++)
    {
        printf("%-5d %-32s %-16s %-10.2f ", medicines[i].id, medicines[i].name,
               medicines[i].category, medicines[i].price);
        if (medicines[i].stock == 0)
        {
            printf("Out of Stock\n");
        }
        else
        {
            printf("%-10d\n", medicines[i].stock);
        }
    }
}

void searchMedicine(void)
{
    int choice;
    printf("\nSearch by:\n1. Medicine ID\n2. Medicine Name\nEnter Choice: ");
    if (scanf("%d", &choice) != 1)
    {
        clearInput();
        printf("Invalid input.\n");
        return;
    }
    clearInput();

    int index = -1;
    if (choice == 1)
    {
        int id;
        printf("Enter Medicine ID: ");
        if (scanf("%d", &id) == 1)
        {
            index = medicineIndexById(id);
        }
        clearInput();
    }
    else if (choice == 2)
    {
        char name[NAME_LEN];
        printf("Enter Medicine Name or part of name: ");
        fgets(name, sizeof(name), stdin);
        removeNewline(name);
        index = medicineIndexByName(name);
    }
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    if (index == -1)
    {
        printf("Medicine not found.\n");
        return;
    }
    printf("\nID: %d\nName: %s\nCategory: %s\nPrice: %.2f\nStock: %d\n",
           medicines[index].id, medicines[index].name, medicines[index].category,
           medicines[index].price, medicines[index].stock);
}

int memberIndexByNumber(const char number[])
{
    for (int i = 0; i < memberCount; i++)
    {
        if (strcmp(members[i].number, number) == 0)
        {
            return i;
        }
    }
    return -1;
}

void choosePayment(char payment[])
{
    int choice;
    printf("\nPayment Method:\n1. Cash\n2. Card\n3. Mobile Banking\nEnter Choice: ");
    if (scanf("%d", &choice) != 1)
    {
        clearInput();
        choice = 1;
    }
    else
    {
        clearInput();
    }

    if (choice == 2)
        strcpy(payment, "Card");
    else if (choice == 3)
        strcpy(payment, "Mobile Banking");
    else
        strcpy(payment, "Cash");
}

void writeReceipt(int invoiceNumber, const char customer[], const char membership[],
                  CartItem cart[], int cartCount, float subtotal, float discount,
                  float vat, float payable, const char payment[], const char date[],
                  const char timeText[])
{
    char filename[80];
    sprintf(filename, "Receipt_%d.txt", invoiceNumber);
    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("Could not save receipt.\n");
        return;
    }

    fprintf(file, "------------- CITY PHARMACY -------------\n");
    fprintf(file, "Invoice: %d\nDate: %s %s\nCustomer: %s\n", invoiceNumber, date, timeText, customer);
    fprintf(file, "Membership: %s\nPayment: %s\n", membership[0] ? membership : "None", payment);
    fprintf(file, "------------------------------------------\n");
    for (int i = 0; i < cartCount; i++)
    {
        fprintf(file, "%s | %d x %.2f = %.2f\n", cart[i].name, cart[i].quantity,
                cart[i].price, cart[i].total);
    }
    fprintf(file, "------------------------------------------\n");
    fprintf(file, "Subtotal: %.2f\nDiscount: %.2f\nVAT: %.2f\nNet Payable: %.2f\n",
            subtotal, discount, vat, payable);
    fclose(file);
    printf("Receipt saved to %s\n", filename);
}

void logSale(int invoiceNumber, const char date[], const char timeText[], const char customer[],
             const char membership[], CartItem cart[], int cartCount, float subtotal,
             float discount, float vat, float payable, const char payment[])
{
    FILE *sales = fopen(SALES_FILE, "a");
    if (sales != NULL)
    {
        for (int i = 0; i < cartCount; i++)
        {
            fprintf(sales, "%d|%s|%s|%s|%s|%d|%s|%d|%.2f|%.2f|%s\n", invoiceNumber,
                    date, timeText, customer, membership, cart[i].id, cart[i].name,
                    cart[i].quantity, cart[i].price, cart[i].total, payment);
        }
        fclose(sales);
    }

    FILE *invoices = fopen(INVOICES_FILE, "a");
    if (invoices != NULL)
    {
        fprintf(invoices, "%d|%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n", invoiceNumber,
                date, timeText, customer, membership, subtotal, discount, vat, payable, payment);
        fclose(invoices);
    }
}

void purchaseMedicine(void)
{
    char customer[NAME_LEN];
    char membership[20] = "";
    CartItem cart[MAX_CART];
    int cartCount = 0;
    char more = 'Y';

    printf("\nCustomer Name: ");
    fgets(customer, sizeof(customer), stdin);
    removeNewline(customer);
    while (strlen(customer) == 0)
    {
        printf("Customer name cannot be empty. Try again: ");
        fgets(customer, sizeof(customer), stdin);
        removeNewline(customer);
    }

    printf("Membership Number (blank if none): ");
    fgets(membership, sizeof(membership), stdin);
    removeNewline(membership);

    int member = memberIndexByNumber(membership) != -1;
    if (strlen(membership) > 0 && !member)
    {
        printf("Membership number not found. No membership discount will apply.\n");
        membership[0] = '\0';
    }

    while ((more == 'Y' || more == 'y') && cartCount < MAX_CART)
    {
        int id, quantity;
        printf("\nMedicine ID: ");
        if (scanf("%d", &id) != 1)
        {
            clearInput();
            printf("Invalid medicine ID.\n");
            continue;
        }
        int index = medicineIndexById(id);
        if (index == -1)
        {
            clearInput();
            printf("Medicine not found.\n");
            continue;
        }

        printf("Quantity: ");
        if (scanf("%d", &quantity) != 1 || quantity <= 0 || quantity > medicines[index].stock)
        {
            clearInput();
            printf("Invalid quantity or insufficient stock.\n");
            continue;
        }
        clearInput();

        int cartIndex = -1;
        for (int i = 0; i < cartCount; i++)
        {
            if (cart[i].id == id)
                cartIndex = i;
        }

        if (cartIndex == -1)
        {
            cartIndex = cartCount++;
            cart[cartIndex].id = id;
            strcpy(cart[cartIndex].name, medicines[index].name);
            cart[cartIndex].price = medicines[index].price;
            cart[cartIndex].quantity = 0;
        }
        cart[cartIndex].quantity += quantity;
        cart[cartIndex].total = cart[cartIndex].quantity * cart[cartIndex].price;
        medicines[index].stock -= quantity;

        printf("Buy another medicine? (Y/N): ");
        scanf(" %c", &more);
        clearInput();
    }

    if (cartCount == 0)
    {
        printf("No items purchased.\n");
        return;
    }

    float subtotal = 0.0f;
    int totalQuantity = 0;
    for (int i = 0; i < cartCount; i++)
    {
        subtotal += cart[i].total;
        totalQuantity += cart[i].quantity;
    }

    float discount = 0.0f;
    if (member)
        discount += subtotal * 0.05f;
    if (subtotal > 5000.0f)
        discount += subtotal * 0.10f;
    float vat = (subtotal - discount) * 0.05f;
    float payable = subtotal - discount + vat;

    char payment[20];
    char date[20], timeText[20];
    choosePayment(payment);
    getDateTime(date, timeText);
    int invoiceNumber = nextInvoiceNumber();

    printf("\n------------- RECEIPT -------------\n");
    for (int i = 0; i < cartCount; i++)
        printf("%s | %d x %.2f = %.2f\n", cart[i].name, cart[i].quantity, cart[i].price, cart[i].total);
    printf("Total Quantity: %d\nSubtotal: %.2f\nDiscount: %.2f\nVAT: %.2f\nNet Payable: %.2f\n",
           totalQuantity, subtotal, discount, vat, payable);

    saveMedicines();
    writeReceipt(invoiceNumber, customer, membership, cart, cartCount, subtotal, discount,
                 vat, payable, payment, date, timeText);
    logSale(invoiceNumber, date, timeText, customer, membership, cart, cartCount,
            subtotal, discount, vat, payable, payment);
}

void customerMenu(void)
{
    int choice;
    do
    {
        printf("\n------ Customer Menu ------\n");
        printf("1. Display Medicines\n2. Search Medicine\n3. Purchase Medicine\n4. Back\nChoice: ");
        if (scanf("%d", &choice) != 1)
        {
            clearInput();
            choice = 0;
        }
        clearInput();

        switch (choice)
        {
        case 1:
            displayMedicines();
            break;
        case 2:
            searchMedicine();
            break;
        case 3:
            purchaseMedicine();
            break;
        case 4:
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 4);
}

void viewInventory(void)
{
    displayMedicines();
}

void restockMedicine(void)
{
    int id, quantity;
    printf("\nMedicine ID to restock: ");
    if (scanf("%d", &id) != 1)
    {
        clearInput();
        printf("Invalid ID.\n");
        return;
    }
    int index = medicineIndexById(id);
    printf("Quantity to add: ");
    if (scanf("%d", &quantity) != 1 || quantity <= 0 || index == -1)
    {
        clearInput();
        printf("Invalid medicine or quantity.\n");
        return;
    }
    clearInput();
    medicines[index].stock += quantity;
    saveMedicines();
    printf("Stock updated.\n");
}

void addNewMedicine(void)
{
    if (medicineCount >= MAX_MEDICINES)
    {
        printf("Inventory is full.\n");
        return;
    }

    Medicine medicine;
    printf("\nNew Medicine ID: ");
    if (scanf("%d", &medicine.id) != 1 || medicineIndexById(medicine.id) != -1)
    {
        clearInput();
        printf("Invalid or duplicate ID.\n");
        return;
    }
    clearInput();
    printf("Medicine Name: ");
    fgets(medicine.name, sizeof(medicine.name), stdin);
    removeNewline(medicine.name);
    printf("Category: ");
    fgets(medicine.category, sizeof(medicine.category), stdin);
    removeNewline(medicine.category);
    printf("Unit Price: ");
    if (scanf("%f", &medicine.price) != 1 || medicine.price < 0)
    {
        clearInput();
        printf("Invalid price.\n");
        return;
    }
    printf("Initial Stock: ");
    if (scanf("%d", &medicine.stock) != 1 || medicine.stock < 0)
    {
        clearInput();
        printf("Invalid stock.\n");
        return;
    }
    clearInput();

    medicines[medicineCount++] = medicine;
    saveMedicines();
    printf("Medicine added successfully.\n");
}

void topSellingMedicine(void)
{
    int sold[MAX_MEDICINES] = {0};
    FILE *file = fopen(SALES_FILE, "r");
    char line[LINE_LEN];

    if (file == NULL)
    {
        printf("No sales data yet.\n");
        return;
    }
    while (fgets(line, sizeof(line), file) != NULL)
    {
        int invoice, id, quantity;
        char date[20], timeText[20], customer[NAME_LEN], membership[20], name[NAME_LEN], payment[20];
        float price, total;
        if (sscanf(line, "%d|%19[^|]|%19[^|]|%59[^|]|%19[^|]|%d|%59[^|]|%d|%f|%f|%19[^\n]",
                   &invoice, date, timeText, customer, membership, &id, name, &quantity,
                   &price, &total, payment) == 11)
        {
            int index = medicineIndexById(id);
            if (index != -1)
                sold[index] += quantity;
        }
    }
    fclose(file);

    int best = -1;
    for (int i = 0; i < medicineCount; i++)
    {
        if (best == -1 || sold[i] > sold[best])
            best = i;
    }
    if (best != -1 && sold[best] > 0)
        printf("Best Selling Medicine: %s (%d units)\n", medicines[best].name, sold[best]);
    else
        printf("No sales data yet.\n");
}

void topCustomer(void)
{
    char names[MAX_MEMBERS][NAME_LEN];
    float totals[MAX_MEMBERS] = {0};
    int visits[MAX_MEMBERS] = {0};
    int count = 0;
    FILE *file = fopen(INVOICES_FILE, "r");
    char line[LINE_LEN];

    if (file == NULL)
    {
        printf("No invoice data yet.\n");
        return;
    }
    while (fgets(line, sizeof(line), file) != NULL)
    {
        int invoice;
        char date[20], timeText[20], customer[NAME_LEN], membership[20], payment[20];
        float subtotal, discount, vat, payable;
        if (sscanf(line, "%d|%19[^|]|%19[^|]|%59[^|]|%19[^|]|%f|%f|%f|%f|%19[^\n]",
                   &invoice, date, timeText, customer, membership, &subtotal, &discount,
                   &vat, &payable, payment) != 10)
            continue;

        int index = -1;
        for (int i = 0; i < count; i++)
            if (strcmp(names[i], customer) == 0)
                index = i;
        if (index == -1 && count < MAX_MEMBERS)
        {
            index = count++;
            strcpy(names[index], customer);
        }
        if (index != -1)
        {
            totals[index] += payable;
            visits[index]++;
        }
    }
    fclose(file);

    int best = -1;
    for (int i = 0; i < count; i++)
        if (best == -1 || totals[i] > totals[best])
            best = i;
    if (best == -1)
        printf("No invoice data yet.\n");
    else
        printf("Top Customer: %s - %.2f BDT across %d visit(s)\n", names[best], totals[best], visits[best]);
}

void salesByPeriod(int monthOnly)
{
    char today[20], timeText[20], prefix[8];
    getDateTime(today, timeText);
    strncpy(prefix, today, 7);
    prefix[7] = '\0';
    FILE *file = fopen(INVOICES_FILE, "r");
    char line[LINE_LEN];
    float total = 0.0f;
    int count = 0;

    if (file == NULL)
    {
        printf("No invoice data yet.\n");
        return;
    }
    while (fgets(line, sizeof(line), file) != NULL)
    {
        int invoice;
        char date[20], saleTime[20], customer[NAME_LEN], membership[20], payment[20];
        float subtotal, discount, vat, payable;
        if (sscanf(line, "%d|%19[^|]|%19[^|]|%59[^|]|%19[^|]|%f|%f|%f|%f|%19[^\n]",
                   &invoice, date, saleTime, customer, membership, &subtotal, &discount,
                   &vat, &payable, payment) != 10)
            continue;
        if ((monthOnly && strncmp(date, prefix, 7) == 0) || (!monthOnly && strcmp(date, today) == 0))
        {
            total += payable;
            count++;
            if (!monthOnly)
                printf("Invoice #%d | %s | %.2f BDT\n", invoice, customer, payable);
        }
    }
    fclose(file);
    printf("%s invoices: %d\n%s sales: %.2f BDT\n", monthOnly ? "Monthly" : "Today's",
           count, monthOnly ? "Monthly" : "Today's", total);
}

void searchSales(void)
{
    int choice;
    char keyword[NAME_LEN];
    FILE *file = fopen(INVOICES_FILE, "r");
    char line[LINE_LEN];

    if (file == NULL)
    {
        printf("No invoice data yet.\n");
        return;
    }
    printf("\nSearch by:\n1. Date\n2. Customer Name\nChoice: ");
    if (scanf("%d", &choice) != 1)
    {
        clearInput();
        fclose(file);
        return;
    }
    clearInput();
    printf("Search term: ");
    fgets(keyword, sizeof(keyword), stdin);
    removeNewline(keyword);

    int found = 0;
    while (fgets(line, sizeof(line), file) != NULL)
    {
        int invoice;
        char date[20], saleTime[20], customer[NAME_LEN], membership[20], payment[20];
        float subtotal, discount, vat, payable;
        if (sscanf(line, "%d|%19[^|]|%19[^|]|%59[^|]|%19[^|]|%f|%f|%f|%f|%19[^\n]",
                   &invoice, date, saleTime, customer, membership, &subtotal, &discount,
                   &vat, &payable, payment) != 10)
            continue;
        if ((choice == 1 && strcmp(date, keyword) == 0) ||
            (choice == 2 && strstr(customer, keyword) != NULL))
        {
            printf("Invoice #%d | %s %s | %s | %.2f BDT | %s\n", invoice, date, saleTime,
                   customer, payable, payment);
            found = 1;
        }
    }
    fclose(file);
    if (!found)
        printf("No matching sales found.\n");
}

void returnMedicine(void)
{
    int invoiceNumber, medicineId, quantity;
    printf("\nInvoice Number: ");
    if (scanf("%d", &invoiceNumber) != 1)
    {
        clearInput();
        return;
    }
    printf("Medicine ID: ");
    if (scanf("%d", &medicineId) != 1)
    {
        clearInput();
        return;
    }
    int index = medicineIndexById(medicineId);
    if (index == -1)
    {
        clearInput();
        printf("Medicine not found.\n");
        return;
    }

    FILE *sales = fopen(SALES_FILE, "r");
    char line[LINE_LEN];
    int soldQuantity = -1;
    if (sales != NULL)
    {
        while (fgets(line, sizeof(line), sales) != NULL)
        {
            int invoice, id, saleQuantity;
            char date[20], saleTime[20], customer[NAME_LEN], membership[20], name[NAME_LEN], payment[20];
            float price, total;
            if (sscanf(line, "%d|%19[^|]|%19[^|]|%59[^|]|%19[^|]|%d|%59[^|]|%d|%f|%f|%19[^\n]",
                       &invoice, date, saleTime, customer, membership, &id, name,
                       &saleQuantity, &price, &total, payment) == 11 &&
                invoice == invoiceNumber && id == medicineId)
            {
                soldQuantity = saleQuantity;
                break;
            }
        }
        fclose(sales);
    }

    if (soldQuantity < 0)
    {
        printf("Medicine was not found on that invoice.\n");
        return;
    }
    printf("Quantity originally sold: %d\nQuantity to return: ", soldQuantity);
    if (scanf("%d", &quantity) != 1 || quantity <= 0 || quantity > soldQuantity)
    {
        clearInput();
        printf("Invalid return quantity.\n");
        return;
    }
    clearInput();

    medicines[index].stock += quantity;
    saveMedicines();
    char date[20], timeText[20];
    getDateTime(date, timeText);
    FILE *returns = fopen(RETURNS_FILE, "a");
    if (returns != NULL)
    {
        fprintf(returns, "%d|%s|%s|%d|%s|%d\n", invoiceNumber, date, timeText,
                medicineId, medicines[index].name, quantity);
        fclose(returns);
    }
    printf("Return completed and stock updated.\n");
}

void dashboard(void)
{
    int totalStock = 0;
    int outOfStock = 0;
    int maximumStock = 1;
    for (int i = 0; i < medicineCount; i++)
    {
        totalStock += medicines[i].stock;
        if (medicines[i].stock == 0)
            outOfStock++;
        if (medicines[i].stock > maximumStock)
            maximumStock = medicines[i].stock;
    }

    printf("\n============= ASCII DASHBOARD =============\n");
    printf("Medicines: %d | Stock units: %d | Out of stock: %d\n", medicineCount, totalStock, outOfStock);
    for (int i = 0; i < medicineCount; i++)
    {
        int barLength = medicines[i].stock * 30 / maximumStock;
        printf("%-32s %4d ", medicines[i].name, medicines[i].stock);
        for (int bar = 0; bar < barLength; bar++)
            putchar('#');
        putchar('\n');
    }
    printf("============================================\n");
    salesByPeriod(0);
}

void managerMenu(void)
{
    int choice;
    do
    {
        printf("\n------ Manager Menu (%s) ------\n", loggedInManager);
        printf("1. Top Selling Medicine\n2. Top Customer\n3. Today's Sales\n4. Monthly Sales\n");
        printf("5. Restock Medicine\n6. Add New Medicine\n7. View Inventory\n");
        printf("8. Search Previous Sales\n9. Return Medicine\n10. ASCII Dashboard\n11. Logout\nChoice: ");
        if (scanf("%d", &choice) != 1)
        {
            clearInput();
            choice = 0;
        }
        clearInput();

        switch (choice)
        {
        case 1:
            topSellingMedicine();
            break;
        case 2:
            topCustomer();
            break;
        case 3:
            salesByPeriod(0);
            break;
        case 4:
            salesByPeriod(1);
            break;
        case 5:
            restockMedicine();
            break;
        case 6:
            addNewMedicine();
            break;
        case 7:
            viewInventory();
            break;
        case 8:
            searchSales();
            break;
        case 9:
            returnMedicine();
            break;
        case 10:
            dashboard();
            break;
        case 11:
            printf("Logging out.\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 11);
}

int main(void)
{
    loadMedicines();
    loadMembers();
    createManagerFile();

    int choice;
    do
    {
        showHeader();
        printf("1. Customer\n2. Manager\n3. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
        {
            clearInput();
            choice = 0;
        }
        clearInput();

        if (choice == 1)
        {
            customerMenu();
        }
        else if (choice == 2)
        {
            if (managerLogin())
                managerMenu();
            else
                printf("Invalid username or password.\n");
        }
        else if (choice != 3)
        {
            printf("Invalid choice.\n");
        }
    } while (choice != 3);

    printf("Thank you for using City Pharmacy.\n");
    return 0;
}
