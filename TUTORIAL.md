# Pharmacy Management System - Complete Code Tutorial

## Table of Contents
1. [Overview](#overview)
2. [Data Structures](#data-structures)
3. [Key Functions Explained](#key-functions-explained)
4. [Program Flow](#program-flow)
5. [Core Concepts](#core-concepts)

---

## Overview

The Pharmacy Management System is a C-based console application that manages:
- **Inventory** (medicines, stock levels, pricing)
- **Customer Purchases** (billing, discounts, receipts)
- **Membership System** (customer loyalty with discounts)
- **Sales Reports** (tracking transactions and analytics)
- **Manager Operations** (restocking, returns, dashboard analytics)

The system uses **file I/O** to persist data across sessions and provides separate interfaces for customers and managers with authentication.

---

## Data Structures

### 1. **Medicine Structure**
```c
struct Medicine {
    int id;              // Unique medicine identifier (e.g., 101)
    char name[30];       // Medicine name (e.g., "Napa")
    char category[40];   // Category/type (e.g., "Painkiller")
    float price;         // Unit price
    int stock;           // Quantity available
};
```
**Why?** This groups related medicine information together, making it easy to manage inventory as an array of medicines.

---

### 2. **CartItem Structure**
```c
struct CartItem {
    int id;              // Medicine ID
    char name[30];       // Medicine name
    float price;         // Unit price at time of purchase
    int quantity;        // Items bought
    float total;         // quantity × price
};
```
**Why?** Represents items in a customer's shopping cart before checkout. Separate from Medicine struct because price might change, and we need quantity tracking.

---

### 3. **Member Structure**
```c
struct Member {
    char no[10];         // Membership number (e.g., "0111")
    char name[30];       // Member's name
};
```
**Why?** Simple lookup table for membership verification. Allows quick discount application for registered customers.

---

### 4. **SaleRecord Structure**
```c
struct SaleRecord {
    int id;                      // Medicine ID
    char name[30];               // Medicine name
    int qty;                     // Quantity sold
    float price;                 // Unit price
    float total;                 // qty × price
    char custName[50];           // Customer name
    char membershipNo[10];       // Membership number (if any)
    char date[15];               // Date sold (DD-MM-YYYY)
    char time_[10];              // Time sold (HH:MM:SS)
    char payment[20];            // Payment method
};
```
**Why?** Records historical sales data for reporting and searching. Enables managers to query sales by date or customer.

---

## Key Functions Explained

### **A. File I/O Functions**

#### 1. `loadInventory()` - Load Medicine Data from File
```c
void loadInventory(struct Medicine medicines[], int *count)
{
    FILE *fp = fopen("inventory.txt", "r");
    int i;

    // If file doesn't exist, save default inventory and return
    if (fp == NULL) {
        saveInventory(medicines, *count);
        return;
    }

    i = 0;
    // Read up to MAX_MEDICINES records from file
    while (i < MAX_MEDICINES &&
           fscanf(fp, "%d,%29[^,],%39[^,],%f,%d\n",
                  &medicines[i].id, medicines[i].name, medicines[i].category,
                  &medicines[i].price, &medicines[i].stock) == 5)
    {
        i++;
    }
    fclose(fp);

    // Update count only if we loaded records
    if (i > 0)
        *count = i;
}
```

**How it works:**
1. Opens `inventory.txt` in read mode
2. If file doesn't exist, it creates one with default data
3. **`fscanf()` Format Breakdown:**
   - `%d` = reads integer (medicine ID)
   - `%29[^,]` = reads up to 29 chars until a comma (medicine name)
   - `%39[^,]` = reads up to 39 chars until a comma (category)
   - `%f` = reads float (price)
   - `%d` = reads integer (stock)
   - `\n` = expects newline after each record
4. Stops when it reaches max medicines or end of file
5. Updates the count pointer with actual records loaded

**Why use this pattern?**
- `[^,]` means "match anything EXCEPT comma", so we read until the comma separator
- The counts (29, 39) match the buffer sizes minus 1 (for null terminator) to prevent overflow
- Returns only if `fscanf` returns exactly 5 (all fields read successfully)

---

#### 2. `saveInventory()` - Write Medicine Data to File
```c
void saveInventory(struct Medicine medicines[], int count)
{
    FILE *fp = fopen("inventory.txt", "w");  // "w" = write mode (overwrites file)
    int i;

    if (fp == NULL) {
        printf("Error saving inventory file.\n");
        return;
    }

    // Loop through all medicines and write each to file
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%s,%.2f,%d\n",
                medicines[i].id, medicines[i].name, medicines[i].category,
                medicines[i].price, medicines[i].stock);
    }
    fclose(fp);
}
```

**How it works:**
1. Opens file in write mode (`"w"`) - this **erases** previous contents
2. Checks if file opened successfully
3. **Loop:** `for (i = 0; i < count; i++)`
   - Iterates through all medicines from index 0 to count-1
   - **Why this pattern?** `i++` increments after each iteration
   - Continues until `i` reaches `count`
4. `fprintf()` writes formatted data:
   - `%.2f` = float with 2 decimal places (e.g., 1.20)
   - Comma separates fields (CSV format)
   - `\n` adds newline after each record
5. Closes file to ensure data is written to disk

**Why comma-separated format?**
- Easy to read/debug
- Standard CSV format
- Simple to parse with `fscanf()`

---

### **B. Search Functions**

#### 1. `searchMedicineByID()` - Find Medicine by ID
```c
int searchMedicineByID(struct Medicine medicines[], int n, int id)
{
    // Linear search: check each medicine until we find the ID
    for (int i = 0; i < n; i++) {
        if (medicines[i].id == id)
            return i;  // Return array index (position)
    }
    return -1;  // Return -1 if not found (standard error convention)
}
```

**How it works:**
- **Loop:** `for (int i = 0; i < n; i++)`
  - Starts at i = 0, continues while i < n
  - Increments i by 1 each iteration
- **Condition:** `if (medicines[i].id == id)`
  - Compares current medicine's ID with search target
  - If match found, returns the index immediately (exits function)
- Returns -1 if loop completes without finding ID

**Why return index instead of the struct?**
- Index allows the caller to modify the medicine (e.g., restock it)
- Standard practice in C arrays
- Caller can access: `medicines[index].stock`, etc.

---

#### 2. `searchMedicineByName()` - Find Medicine by Name (Case-Insensitive)
```c
int searchMedicineByName(struct Medicine medicines[], int n, char name[])
{
    char lowerName[30], lowerMed[30];
    strcpy(lowerName, name);      // Copy input to temporary buffer
    toLower(lowerName);            // Convert input to lowercase

    // Search through medicines
    for (int i = 0; i < n; i++) {
        strcpy(lowerMed, medicines[i].name);  // Copy medicine name
        toLower(lowerMed);                     // Convert to lowercase
        if (strcmp(lowerMed, lowerName) == 0) // Case-insensitive comparison
            return i;
    }
    return -1;  // Not found
}

// Helper function: Convert string to lowercase
void toLower(char *s)
{
    while (*s) {  // Continue while not null terminator
        *s = tolower(*s);  // Convert character to lowercase
        ++s;  // Move to next character (pointer increment)
    }
}
```

**How it works:**
1. **Why convert to lowercase?**
   - Allows matching "Napa", "NAPA", "napa" all as the same
   - Otherwise, `strcmp("Napa", "napa")` returns non-zero (not equal)

2. **`strcpy(destination, source)`**
   - Copies string from source to destination
   - We copy to temporary buffers to avoid modifying original data

3. **`toLower()` function:**
   - `while (*s)` = loop while pointer doesn't point to null terminator '\0'
   - `tolower(*s)` = standard C library function that converts char to lowercase
   - `++s` = increment pointer to move to next character
   - This modifies the string in-place

4. **`strcmp(str1, str2)`**
   - Returns 0 if strings are equal
   - Returns non-zero if different
   - We check `== 0` for equality

---

### **C. Membership Functions**

#### 1. `loadMembers()` - Load or Initialize Membership Data
```c
void loadMembers(struct Member members[], int *count)
{
    FILE *fp = fopen("membership.txt", "r");
    int i;

    // If file doesn't exist, create with default members
    if (fp == NULL) {
        struct Member defaults[] = {
            {"0111", "Saad"},
            {"0222", "Mawa"},
            {"0333", "Abir"},
            {"0444", "Abrar Hasan"}
        };
        int n = sizeof(defaults) / sizeof(defaults[0]);  // Calculate array size
        
        // Copy defaults to members array
        for (i = 0; i < n && i < MAX_MEMBERS; i++)
            members[i] = defaults[i];
        *count = n;

        // Save to file for future use
        fp = fopen("membership.txt", "w");
        if (fp != NULL) {
            for (i = 0; i < *count; i++)
                fprintf(fp, "%s,%s\n", members[i].no, members[i].name);
            fclose(fp);
        }
        return;
    }

    // File exists, read members from it
    i = 0;
    while (i < MAX_MEMBERS &&
           fscanf(fp, "%9[^,],%29[^\n]\n", members[i].no, members[i].name) == 2) {
        i++;
    }
    fclose(fp);
    *count = i;
}
```

**How it works:**
1. **First-time setup:** If membership.txt doesn't exist:
   - Creates default members array
   - `sizeof(defaults) / sizeof(defaults[0])` = count of array elements
     - `sizeof(defaults)` = total bytes of array
     - `sizeof(defaults[0])` = bytes of one element
     - Division gives number of elements
   - Writes defaults to file so they persist

2. **Subsequent runs:** Reads from membership.txt

3. **fscanf format:**
   - `%9[^,]` = reads up to 9 chars until comma (membership number)
   - `%29[^\n]` = reads up to 29 chars until newline (name)

---

#### 2. `checkMembership()` - Verify if Customer is Member
```c
int checkMembership(struct Member members[], int n, char no[], char outName[])
{
    // Linear search for membership number
    for (int i = 0; i < n; i++) {
        if (strcmp(members[i].no, no) == 0) {
            strcpy(outName, members[i].name);  // Return member's name via pointer
            return 1;  // Membership verified
        }
    }
    return 0;  // Not a member
}
```

**How it works:**
1. **Loop:** Searches through all members
2. **Comparison:** `strcmp(members[i].no, no) == 0`
   - Compares stored membership number with input
3. **Output parameter:** `strcpy(outName, members[i].name)`
   - Copies member's name into the outName buffer
   - This is how we return data via pointer (C doesn't support returning multiple values)
4. **Return values:**
   - `1` = member found
   - `0` = not a member

**Why use output parameter?**
- C functions return one value, but we need two (name + verification result)
- We return the verification status (1/0) and pass the name back via pointer

---

### **D. Manager Authentication**

#### 1. `managerLogin()` - Authenticate Manager
```c
int managerLogin(void)
{
    char userInput[30], passInput[30];
    char storedUser[30], storedPass[30];
    FILE *fp;

    printf("\n----- Manager Login -----\n");
    printf("Username: ");
    fgets(userInput, sizeof(userInput), stdin);  // Read username with spaces
    userInput[strcspn(userInput, "\n")] = '\0';  // Remove newline

    printf("Password: ");
    fgets(passInput, sizeof(passInput), stdin);
    passInput[strcspn(passInput, "\n")] = '\0';  // Remove newline

    fp = fopen("manager.txt", "r");
    if (fp == NULL)
        return 0;  // File doesn't exist, login fails

    // Check credentials against stored records
    while (fscanf(fp, "%29[^,],%29[^\n]\n", storedUser, storedPass) == 2) {
        if (strcmp(storedUser, userInput) == 0 && strcmp(storedPass, passInput) == 0) {
            fclose(fp);
            return 1;  // Credentials match
        }
    }
    fclose(fp);
    return 0;  // No matching credentials found
}
```

**How it works:**
1. **Input handling:**
   - `fgets()` reads entire line including spaces (unlike `scanf()`)
   - `strcspn(userInput, "\n")` finds position of newline character
   - Setting that position to '\0' removes the newline

2. **Comparison logic:**
   - Reads each line from manager.txt
   - Checks if BOTH username AND password match
   - Uses `&&` (AND operator) - both conditions must be true
   - Returns 1 (success) immediately if match found
   - Returns 0 if loop ends without match

---

### **E. Purchase & Billing Functions**

#### 1. `purchaseMedicine()` - Main Purchase Flow
```c
void purchaseMedicine(struct Medicine medicines[], int n, 
                     struct Member members[], int memberCount)
{
    struct CartItem cart[MAX_CART];  // Shopping cart (max 20 items)
    int cartCount = 0;
    char customerName[50];
    char membershipNo[10];
    char memberName[30];
    char paymentMethod[20];
    char choice;
    int id, qty, index;
    int idResult, qtyResult;
    float subtotal = 0;
    int isMember = 0;  // Flag: 1 if member, 0 if not

    // Get customer name (must not be empty)
    printf("\nEnter Customer Name: ");
    do {
        fgets(customerName, sizeof(customerName), stdin);
        customerName[strcspn(customerName, "\n")] = '\0';
        if (strlen(customerName) == 0)
            printf("Customer name cannot be empty. \nEnter Customer Name: ");
    } while (strlen(customerName) == 0);

    // Ask for membership number
    printf("Enter Membership Number (or 0 if none): ");
    fgets(membershipNo, sizeof(membershipNo), stdin);
    membershipNo[strcspn(membershipNo, "\n")] = '\0';

    // Verify membership and set discount flag
    if (checkMembership(members, memberCount, membershipNo, memberName)) {
        isMember = 1;
        printf("Membership verified: Welcome back, %s! (5%% discount applies)\n", memberName);
    }

    // Main shopping loop: Add items to cart
    do {
        do {
            // Get medicine ID
            printf("\nMedicine ID: ");
            idResult = scanf("%d", &id);
            if (idResult != 1) {  // Invalid input
                printf("Invalid input.\n");
                flushInput();
                continue;
            }

            // Search for medicine
            index = searchMedicineByID(medicines, n, id);
            if (index == -1) {  // ID not found
                printf("Invalid Medicine ID. Try again.\n");
                continue;
            }

            // Get quantity
            printf("Quantity: ");
            qtyResult = scanf("%d", &qty);
            if (qtyResult != 1) {  // Invalid input
                printf("Invalid input.\n");
                flushInput();
                continue;
            }

            // Validate quantity
            if (qty <= 0) {
                printf("Quantity must be greater than zero.\n");
                continue;
            }
            if (qty > medicines[index].stock) {
                printf("Quantity exceeds available stock (%d). Try again.\n", 
                       medicines[index].stock);
                continue;
            }
            break;  // Exit inner loop if all validations pass
        } while (1);  // Infinite loop until valid input

        // Add to cart if space available
        if (cartCount < MAX_CART) {
            cart[cartCount].id = medicines[index].id;
            strcpy(cart[cartCount].name, medicines[index].name);
            cart[cartCount].price = medicines[index].price;
            cart[cartCount].quantity = qty;
            cart[cartCount].total = qty * medicines[index].price;
            subtotal += cart[cartCount].total;
            cartCount++;
            medicines[index].stock -= qty;  // Deduct from inventory
        } else {
            printf("Cart is full.\n");
        }

        // Ask if customer wants to buy more
        printf("Do you want to buy more? (Y/N): ");
        scanf(" %c", &choice);
    } while (choice == 'Y' || choice == 'y');

    // Exit if nothing purchased
    if (cartCount == 0) {
        printf("No medicines purchased.\n");
        return;
    }

    // Finalize purchase
    saveInventory(medicines, n);
    getPaymentMethod(paymentMethod);
    int customerID = getNextCustomerID();
    generateBill(cart, cartCount, subtotal, customerName, membershipNo, 
                 isMember, paymentMethod, customerID);
}
```

**How it works - Step by step:**

1. **Customer name validation (do-while loop):**
   ```c
   do {
       fgets(customerName, sizeof(customerName), stdin);
       customerName[strcspn(customerName, "\n")] = '\0';
       if (strlen(customerName) == 0)
           printf("Please enter a name: ");
   } while (strlen(customerName) == 0);
   ```
   - **Why do-while?** We want to ask at least once, even before checking
   - **Continues while** strlen() == 0 (empty string)
   - **Why check?** Prevents invalid bills for nameless customers

2. **Membership verification:**
   - `checkMembership()` returns 1 if found, stores name in memberName
   - Sets `isMember` flag for discount calculation later

3. **Shopping cart loop (outer do-while):**
   ```c
   do {
       // Inner loop for input validation
       do { ... } while (1);
       
       // Add to cart
       // Ask if continue shopping
   } while (choice == 'Y' || choice == 'y');
   ```
   - **Outer loop:** Continues until user enters 'N' or 'n'
   - **Inner loop:** `while (1)` is infinite - exits only via `break`

4. **Input validation (inner do-while):**
   - **Why separate loop?** To retry if input is invalid
   - Checks:
     - Is input a number? (`scanf` returns 1 if successful)
     - Does medicine exist? (searchMedicineByID returns -1 if not)
     - Is quantity positive? (qty > 0)
     - Is quantity available? (qty <= stock)
   - **Breaks only when all validations pass**

5. **Cart management:**
   - Copies medicine data to cart item
   - Calculates total: `qty × price`
   - Adds to subtotal: `subtotal += cart[cartCount].total`
   - **Important:** Deducts from inventory: `medicines[index].stock -= qty`
   - Increments cartCount for next item

6. **Final steps:**
   - Saves updated inventory to file
   - Gets payment method
   - Assigns unique customer ID
   - Generates and displays bill

---

#### 2. `generateBill()` - Calculate Discounts and Display Bill
```c
void generateBill(struct CartItem cart[], int cartCount, float subtotal,
                  char customerName[], char membershipNo[], int isMember,
                  char paymentMethod[], int customerID)
{
    int i, totalQty = 0;
    float discount = 0, vat = 0, netPayable = 0;
    float membershipDiscount = 0, bulkDiscount = 0;
    char dateStr[15], timeStr[10], monthYearStr[10];

    getDateTimeStrings(dateStr, timeStr, monthYearStr);

    // Calculate membership discount (5% for members)
    if (isMember)
        membershipDiscount = subtotal * 0.05;

    // Calculate bulk discount (10% if purchase > 5000)
    if (subtotal > 5000)
        bulkDiscount = subtotal * 0.10;

    // Total discount is sum of both
    discount = membershipDiscount + bulkDiscount;

    // Calculate VAT on discounted amount (5%)
    vat = (subtotal - discount) * 0.05;

    // Final amount to pay
    netPayable = subtotal - discount + vat;

    // Display receipt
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

    // List each item in cart
    for (i = 0; i < cartCount; i++) {
        printf("%-15s %5d %10.2f %10.2f\n", cart[i].name, cart[i].quantity, 
               cart[i].price, cart[i].total);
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

    // Save receipt to file and log sale
    saveReceipt(cart, cartCount, subtotal, membershipDiscount, bulkDiscount, 
                vat, netPayable, totalQty, customerName, membershipNo, 
                dateStr, timeStr, paymentMethod, customerID);
    logSale(cart, cartCount, customerName, membershipNo, dateStr, timeStr, 
            paymentMethod);
}
```

**Discount calculation logic:**

```
Membership Discount = 5% if customer is member
Bulk Discount = 10% if subtotal > 5000
Total Discount = Membership + Bulk

VAT = 5% of (Subtotal - Total Discount)
Net Payable = Subtotal - Total Discount + VAT
```

**Example:**
- Subtotal: 100
- Member: Yes → 5% = 5
- Bulk: No (100 < 5000) → 0
- Total discount: 5
- After discount: 95
- VAT (5% of 95): 4.75
- **Net Payable: 95 - 5 + 4.75 = 94.75** ❌
- **Correct: 100 - 5 + 4.75 = 99.75** ✓

The formula shows the discount is subtracted, then VAT added.

---

#### 3. `logSale()` - Record Sale to File
```c
void logSale(struct CartItem cart[], int cartCount, char customerName[], 
             char membershipNo[], char dateStr[], char timeStr[], 
             char paymentMethod[])
{
    FILE *fp = fopen("sales.txt", "a");  // "a" = append mode
    char nameCopy[50];
    int i;

    if (fp == NULL) {
        printf("Error saving sales record.\n");
        return;
    }

    strcpy(nameCopy, customerName);
    // Replace spaces with underscores (for CSV parsing)
    for (i = 0; nameCopy[i] != '\0'; i++) {
        if (nameCopy[i] == ' ')
            nameCopy[i] = '_';
    }

    // Write each cart item as a separate sales record
    for (i = 0; i < cartCount; i++) {
        fprintf(fp, "%d,%s,%d,%.2f,%.2f,%s,%s,%s,%s,%s\n",
                cart[i].id, cart[i].name, cart[i].quantity, cart[i].price, 
                cart[i].total, nameCopy, membershipNo, dateStr, timeStr, 
                paymentMethod);
    }
    fclose(fp);
}
```

**How it works:**

1. **File mode "a" (append):**
   - Opens file in append mode
   - **Doesn't erase previous contents** (unlike "w")
   - New data is added to end of file

2. **Space to underscore conversion:**
   ```c
   for (i = 0; nameCopy[i] != '\0'; i++) {
       if (nameCopy[i] == ' ')
           nameCopy[i] = '_';
   }
   ```
   - **Why?** CSV format uses commas as delimiters
   - Spaces in names cause parsing issues
   - Underscores preserve readability without breaking CSV

3. **Loop through cart items:**
   - Each item gets its own record
   - If customer bought 3 medicines, 3 lines are written

---

### **F. Search and Reporting Functions**

#### 1. `searchPreviousSales()` - Find Sales by Date or Customer
```c
void searchPreviousSales(void)
{
    FILE *fp;
    struct SaleRecord rec;
    int opt, matches = 0;
    char keyword[50];
    char displayName[50];

    printf("\nSearch invoices by:\n1. Date (DD-MM-YYYY)\n2. Customer Name\nEnter Choice: ");
    if (scanf("%d", &opt) != 1) {
        flushInput();
        printf("Invalid input.\n");
        return;
    }
    flushInput();

    if (opt == 1)
        printf("Enter Date (DD-MM-YYYY): ");
    else if (opt == 2)
        printf("Enter Customer Name: ");
    else {
        printf("Invalid Choice.\n");
        return;
    }

    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    // If searching by name, convert spaces to underscores (to match file format)
    if (opt == 2) {
        for (int i = 0; keyword[i] != '\0'; i++) {
            if (keyword[i] == ' ')
                keyword[i] = '_';
        }
    }

    fp = fopen("sales.txt", "r");
    if (fp == NULL) {
        printf("No sales have been recorded yet.\n");
        return;
    }

    printf("\n----- Matching Sales -----\n");
    printf("%-15s %5s %10s %-14s %-10s %s\n", "Medicine", "Qty", "Total", 
           "Customer", "Date", "Payment");
    
    // Read each sale record and check if it matches
    while (readSaleRecord(fp, &rec)) {
        int isMatch = 0;
        
        // Check if this record matches search criteria
        if (opt == 1 && strcmp(rec.date, keyword) == 0)
            isMatch = 1;
        if (opt == 2 && strstr(rec.custName, keyword) != NULL)
            isMatch = 1;

        if (isMatch) {
            strcpy(displayName, rec.custName);
            underscoresToSpaces(displayName);  // Convert back to spaces for display
            printf("%-15s %5d %10.2f %-14s %-10s %s\n",
                   rec.name, rec.qty, rec.total, displayName, rec.date, rec.payment);
            matches++;
        }
    }
    fclose(fp);

    if (matches == 0)
        printf("No matching sales found.\n");
}
```

**How it works:**

1. **Search type selection:**
   - Option 1: Search by exact date match
   - Option 2: Search by customer name (partial match allowed)

2. **String transformation:**
   - For name search, convert spaces to underscores
   - This matches the format stored in sales.txt

3. **String matching functions:**
   - **`strcmp(str1, str2) == 0`**: Exact match (for dates)
   - **`strstr(haystack, needle) != NULL`**: Partial match (for names)
     - `strstr()` returns pointer to first occurrence or NULL if not found
     - Used here to allow "Saad Hasan" to match search "Saad"

4. **Output transformation:**
   - Convert underscores back to spaces for display
   - Makes output human-readable

---

#### 2. `showDashboard()` - Display Analytics
```c
void showDashboard(struct Medicine medicines[], int n)
{
    FILE *fp;
    struct SaleRecord rec;
    int soldQty[MAX_MEDICINES] = {0};  // Track sold qty for each medicine
    char custNames[MAX_CUSTOMERS][50];  // Track customer names
    float custTotals[MAX_CUSTOMERS];    // Track customer spending
    int custCount = 0;
    float todaySales = 0, monthSales = 0;
    int todayLines = 0, monthLines = 0;
    char todayDate[15], todayTime[10], todayMonthYear[10];
    int i, index, found, bestIndex, topCustIndex;
    char topCustName[50];

    getDateTimeStrings(todayDate, todayTime, todayMonthYear);

    fp = fopen("sales.txt", "r");
    if (fp != NULL) {
        // Read all sales records and aggregate data
        while (readSaleRecord(fp, &rec)) {
            // Track quantity sold per medicine
            index = searchMedicineByID(medicines, n, rec.id);
            if (index != -1)
                soldQty[index] += rec.qty;

            // Track customer spending
            found = 0;
            for (i = 0; i < custCount; i++) {
                if (strcmp(custNames[i], rec.custName) == 0) {
                    custTotals[i] += rec.total;
                    found = 1;
                    break;
                }
            }
            if (!found && custCount < MAX_CUSTOMERS) {
                strcpy(custNames[custCount], rec.custName);
                custTotals[custCount] = rec.total;
                custCount++;
            }

            // Track today's sales
            if (strcmp(rec.date, todayDate) == 0) {
                todaySales += rec.total;
                todayLines++;
            }

            // Track this month's sales
            if (strncmp(rec.date + 3, todayMonthYear, 7) == 0) {
                monthSales += rec.total;
                monthLines++;
            }
        }
        fclose(fp);
    }

    // Find best-selling medicine
    bestIndex = -1;
    for (i = 0; i < n; i++) {
        if (bestIndex == -1 || soldQty[i] > soldQty[bestIndex])
            bestIndex = i;
    }

    // Find top customer by spending
    topCustIndex = -1;
    for (i = 0; i < custCount; i++) {
        if (topCustIndex == -1 || custTotals[i] > custTotals[topCustIndex])
            topCustIndex = i;
    }
    if (topCustIndex != -1) {
        strcpy(topCustName, custNames[topCustIndex]);
        underscoresToSpaces(topCustName);
    }

    // Display dashboard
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
    for (i = 0; i < n; i++) {
        if (medicines[i].stock == 0)
            printf("%-22s %10s\n", medicines[i].name, "Out of Stock");
        else
            printf("%-22s %10d\n", medicines[i].name, medicines[i].stock);
    }
}
```

**How it works:**

1. **Data aggregation (while loop):**
   - Reads ALL sales records from file
   - **Accumulates** quantities and totals:
     - `soldQty[index] += rec.qty` - adds to medicine's total
     - `custTotals[i] += rec.total` - adds to customer's total

2. **Customer deduplication:**
   ```c
   found = 0;
   for (i = 0; i < custCount; i++) {
       if (strcmp(custNames[i], rec.custName) == 0) {
           custTotals[i] += rec.total;
           found = 1;
           break;  // Exit loop once found
       }
   }
   if (!found && custCount < MAX_CUSTOMERS) {
       // Add as new customer
   }
   ```
   - Checks if customer already tracked
   - If found, adds to existing total and breaks
   - If not found and space available, creates new entry

3. **Date filtering:**
   - **Today:** `strcmp(rec.date, todayDate) == 0` - exact match
   - **This month:** `strncmp(rec.date + 3, todayMonthYear, 7) == 0`
     - `rec.date + 3` skips first 3 chars (day): "01-" in "01-08-2026"
     - Compares remaining "08-2026" with today's month-year

4. **Finding maximums:**
   ```c
   bestIndex = -1;
   for (i = 0; i < n; i++) {
       if (bestIndex == -1 || soldQty[i] > soldQty[bestIndex])
           bestIndex = i;
   }
   ```
   - Initializes to -1 (no record yet)
   - Iterates through all, updates if current > previous best
   - On first iteration: `bestIndex == -1` is true, so sets bestIndex = 0
   - Subsequent iterations compare values

---

### **G. Input/Output Utility Functions**

#### 1. `flushInput()` - Clear Input Buffer
```c
void flushInput(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}
```

**Why is this needed?**
- When `scanf("%d", &num)` reads a number, the newline stays in buffer
- Next `fgets()` reads this leftover newline immediately
- This causes input to skip prompts or read empty strings

**How it works:**
- Reads characters one by one with `getchar()`
- Continues while character is NOT newline AND NOT EOF
- Discards all characters until newline is found

**Example problem:**
```c
scanf("%d", &id);          // User types: 101<Enter>
// Buffer still has: \n

fgets(name, 30, stdin);    // Reads empty line: ""
```

**Solution:**
```c
scanf("%d", &id);
flushInput();              // Clears \n
fgets(name, 30, stdin);    // Now reads actual name
```

---

#### 2. `getDateTimeStrings()` - Get Current Date/Time
```c
void getDateTimeStrings(char dateStr[], char timeStr[], char monthYearStr[])
{
    time_t now = time(NULL);                    // Get current time (seconds since 1970)
    struct tm *t = localtime(&now);             // Convert to local time structure

    sprintf(dateStr, "%02d-%02d-%04d", 
            t->tm_mday,         // Day (1-31)
            t->tm_mon + 1,      // Month (0-11, so add 1)
            t->tm_year + 1900); // Years since 1900, so add 1900

    sprintf(timeStr, "%02d:%02d:%02d", 
            t->tm_hour,         // Hour (0-23)
            t->tm_min,          // Minutes (0-59)
            t->tm_sec);         // Seconds (0-59)

    sprintf(monthYearStr, "%02d-%04d", 
            t->tm_mon + 1,      // Month
            t->tm_year + 1900); // Year
}
```

**How it works:**

1. **`time_t now = time(NULL)`**
   - Gets current time as seconds since Jan 1, 1970 (Unix epoch)
   - Returns a number like 1725000000

2. **`struct tm *t = localtime(&now)`**
   - Converts Unix timestamp to human-readable structure
   - `struct tm` contains:
     - `tm_mday`: day of month (1-31)
     - `tm_mon`: month (0-11, **0 = January**)
     - `tm_year`: years since 1900 (**not 2000**)
     - `tm_hour`, `tm_min`, `tm_sec`: time components

3. **`sprintf()` format:**
   - Same as `printf()` but writes to string instead of console
   - `%02d` = integer with 0-padding to 2 digits
     - `%d` would write "5", `%02d` writes "05"
   - `%04d` = 0-padding to 4 digits for year

4. **Why adjustments?**
   - `tm_mon + 1`: Month is 0-indexed, users expect 1-12
   - `tm_year + 1900`: Seconds since 1900, users expect 2026

---

## Core Concepts

### **1. Pointers and Output Parameters**

```c
void loadInventory(struct Medicine medicines[], int *count)
                                                      ↑
                                          Pointer to int
```

**Why use pointers?**
- C functions return ONE value
- To modify data in caller's scope, use pointers
- `*count = i` modifies the original variable in main()

---

### **2. Character Arrays as Strings**

```c
char name[30];           // Buffer for up to 29 chars + null terminator
fgets(name, 30, stdin);  // Read up to 29 chars
name[strcspn(name, "\n")] = '\0';  // Remove newline
```

**Why `strcspn()`?**
- `fgets()` includes the newline in the buffer
- `strcspn(str, delim)` returns position of first delimiter
- Setting that position to '\0' truncates the string

---

### **3. File I/O Modes**

| Mode | Purpose | Behavior |
|------|---------|----------|
| `"r"` | Read | Fails if file doesn't exist |
| `"w"` | Write | **Erases file** if exists, creates if not |
| `"a"` | Append | Creates file if not exists, adds to end |

**Best practices:**
- Always check `if (fp == NULL)` after `fopen()`
- Always call `fclose()` to ensure data is written

---

### **4. Flags and State Management**

```c
int isMember = 0;  // Flag: tracks membership status

if (checkMembership(...)) {
    isMember = 1;  // Set flag
}

if (isMember)
    membershipDiscount = subtotal * 0.05;  // Use flag for logic
```

**Why?**
- Simplifies conditions later
- Easier to pass to other functions
- Clear intent in code

---

### **5. Loop Patterns**

**Pattern 1: Validation Loop (inner)**
```c
do {
    // Ask for input
    // Validate
} while (invalid);  // Repeat if invalid
```

**Pattern 2: Selection Loop (outer)**
```c
do {
    // Do something
    // Ask user if continue
} while (user_wants_to_continue);  // Repeat while true
```

**Pattern 3: Search Loop**
```c
for (int i = 0; i < n; i++) {
    if (condition) {
        return i;  // Exit immediately when found
    }
}
return -1;  // Return error code if not found
```

---

### **6. Array Initialization**

**Default inventory:**
```c
struct Medicine medicines[MAX_MEDICINES] = {
    {101, "Napa", "Painkiller (Paracetamol 500mg)", 1.20, 300},
    {102, "Napa Extra", "Painkiller (Paracetamol 500mg)", 1.50, 250},
    // ... more items
};
int medicineCount = 20;  // Manually set
```

**Why separate count?**
- Array size is fixed at compile time (MAX_MEDICINES = 40)
- Actual count varies (starts at 20, grows when adding medicines)
- `medicineCount` tracks how many are actually in use

---

## Program Flow Diagram

```
┌─────────────────────────────────────┐
│      MAIN MENU                      │
│  1. Customer   2. Manager  3. Exit  │
└────────┬────────────────┬───────────┘
         │                │
         ▼                ▼
    ┌──────────┐    ┌─────────────┐
    │ CUSTOMER │    │   MANAGER   │
    └────┬─────┘    └──────┬──────┘
         │                 │
    ┌────┴──────┬──┐   ┌────┴──────────┬──┐
    │            │  │   │               │  │
   1)         2) 3)│4)  1)            2) 3)│...
Display    Search Buy   Restock      Add    View
Medicines  Medicines   Inventory    New Med Inven

    │
    ├─→ generateBill()
    │   ├─→ Calculate discounts
    │   ├─→ Print receipt (console)
    │   └─→ saveReceipt() + logSale()
    │
    └─→ Save to file

Manager can:
- View sales reports (searchPreviousSales)
- Process returns (returnMedicine)
- View analytics (showDashboard)
```

---

# Complete Visual Guide to All Pointer Uses in pharmacy.c

I'll break down every pointer use with detailed diagrams and explanations.

---

## 1. **ARRAY PARAMETER POINTERS** (Most Common)

### Concept Visualization:

```
Array is stored in memory:
┌────────┬────────┬────────┬────────┐
│ Med[0] │ Med[1] │ Med[2] │ Med[3] │
└────────┴────────┴────────┴────────┘
  ^
  └── medicines (pointer to first element)

When you pass medicines[] to a function, it passes the POINTER,
not the entire array.
```

### Example 1: Loading Medicines (Lines 290-313)

```c
// FUNCTION DEFINITION
void loadInventory(struct Medicine medicines[], int *count)
//                 ↑ Pointer to array    ↑ Pointer to int
{
    FILE *fp = fopen("inventory.txt", "r");
    int i;

    if (fp == NULL)
    {
        saveInventory(medicines, *count);  // *count dereferences the pointer
        return;
    }

    i = 0;
    while (i < MAX_MEDICINES &&
           fscanf(fp, "%d,%29[^,],%39[^,],%f,%d\n",
                  &medicines[i].id,           // Address of struct member
                  medicines[i].name,          // Array (char*) in struct
                  medicines[i].category,      // Array (char*) in struct
                  &medicines[i].price,        // Address of float
                  &medicines[i].stock) == 5)  // Address of int
    {
        i++;
    }
    fclose(fp);

    if (i > 0)
        *count = i;  // Dereference: modify caller's count variable
}
```

### HOW IT WORKS (Memory Diagram):

```
MAIN FUNCTION:
┌─────────────────────────────────────────┐
│  int medicineCount = 20                 │
│  Location in memory: 0x1000             │
└─────────────────────────────────────────┘
                    ↓
            &medicineCount = 0x1000

FUNCTION CALL:
loadInventory(medicines, &medicineCount);
              ↓              ↓
            pointer1       pointer2
         (to array)      (to int)

INSIDE FUNCTION:
void loadInventory(struct Medicine medicines[], int *count)
{
    // medicines = pointer to first element (value: 0x2000)
    // count = pointer to medicineCount (value: 0x1000)
    
    medicines[i].id  →  Read/write memory at (0x2000 + i*sizeof(Medicine))
    *count = i       →  Write to memory at 0x1000
}

RESULT:
medicineCount (0x1000) now contains the new value
```

---

## 2. **POINTER TO INT - OUTPUT PARAMETERS**

### Visual: How to Return Multiple Values

```
Normal function: can only return ONE value
    int loadData() { return count; }

With pointers: can modify variables in caller's scope
    void loadData(int *count) { *count = 100; }

POINTER ALLOWS CALLBACK TO CALLER'S MEMORY
```

### Example 2: Modifying Count (Lines 513-515)

```c
void addNewMedicine(struct Medicine medicines[], int *count)
{
    // ... validation code ...
    
    medicines[*count] = m;      // Use dereferenced pointer as array index
    //         ↑
    //    *count = the VALUE that count points to
    //    If count points to medicineCount (which is 20),
    //    then medicines[*count] = medicines[20]
    
    (*count)++;                 // Increment the value pointed to
    //         ↑
    //    Parentheses required: increment the VALUE, not the pointer itself
    //    Without (): count++ would increment the pointer address
}
```

### Memory Timeline:

```
BEFORE CALL:
medicine array:  [Med0] [Med1] [Med2] ... [Med19]
medicineCount:   20
                 ↑ index 20 is empty

CALL: addNewMedicine(medicines, &medicineCount)
count pointer → 0x1000 (address of medicineCount)
medicines pointer → 0x2000 (address of med[0])

INSIDE FUNCTION:
*count = 20  (dereference to get value)
medicines[*count] = medicines[20] = m
(*count)++ → medicineCount becomes 21

AFTER:
medicine array:  [Med0] [Med1] ... [Med19] [MedNEW]
medicineCount:   21
```

---

## 3. **FILE POINTERS**

### Concept:

```c
FILE *fp = fopen("filename.txt", "r");
//   ↑ Pointer to FILE structure
//     Contains: file handle, position, buffer, etc.

// FILE is defined in <stdio.h> something like:
struct FILE {
    int fd;           // file descriptor
    unsigned char *ptr; // current position pointer
    int cnt;          // characters remaining
    // ... more internal fields
};
```

### Example 3: File Operations (Lines 292-313)

```c
void loadInventory(struct Medicine medicines[], int *count)
{
    FILE *fp = fopen("inventory.txt", "r");
    //   ↑ Allocates FILE structure on heap
    //     fp holds the ADDRESS of this structure
    
    if (fp == NULL)  // fopen returns NULL on failure
    {
        saveInventory(medicines, *count);
        return;
    }

    // fscanf uses FILE* to know which file to read from
    fscanf(fp, "%d,%29[^,],...",
           &medicines[i].id, ...);
    //     ↑
    //     fp tells fscanf to read from "inventory.txt"
    //     & gets address of variable to store data

    fclose(fp);  // Close file, deallocate FILE structure
    //     ↑
    //     Must pass the pointer to know which file to close
}
```

### Memory Layout:

```
HEAP:
┌─────────────────────────┐
│   FILE structure        │
│  ├─ fd: 3               │  (file descriptor)
│  ├─ buffer: 0x5000      │  (internal read buffer)
│  ├─ position: 100       │  (bytes read so far)
│  └─ mode: "r"           │  (read mode)
└─────────────────────────┘
        ↑
        │ address: 0x4000
        │
STACK:
┌──────────────────┐
│ fp = 0x4000      │  (holds address of FILE)
└──────────────────┘

fopen("inventory.txt", "r") → allocates FILE → returns 0x4000
fp = 0x4000
```

---

## 4. **STRING POINTERS (char arrays)**

### Visualization:

```
char name[30];  →  Array of 30 chars
                    └─ Decays to char* (pointer to first char)

Memory:
┌────┬────┬────┬────┬────┐
│'N' │'a' │'p' │'a' │'\0'│
└────┴────┴────┴────┴────┘
 ↑                    ↑
 └── name            └─ null terminator
     (pointer to first char)
```

### Example 4: String Functions (Lines 380-387)

```c
int searchMedicineByName(struct Medicine medicines[], int n, char name[])
//                                                        ↑
//                                                   char* (string pointer)
{
    char lowerName[30], lowerMed[30];
    strcpy(lowerName, name);
    //     ↑                  ↑
    //     destination       source (both are char*)
    //     Copies: 'N','a','m','e','\0' byte by byte
    
    toLower(lowerName);
    //      ↑
    //      Pointer to string
}

void toLower(char *s)
//              ↑
//              Pointer to first character
{
    while (*s)  // Dereference: read current character
    {
        *s = tolower(*s);  // Modify character at current address
        ++s;               // Move pointer to next character
    }
}
```

### Character-by-Character Processing:

```
Initial: s → | 'N' | 'a' | 'p' | 'a' | '\0' |

Iteration 1:
*s = tolower(*s)  → 'N' becomes 'n'
s → | 'n' | 'a' | 'p' | 'a' | '\0' |
++s (move to next)

Iteration 2:
*s = tolower(*s)  → 'a' stays 'a'
s → | 'n' | 'a' | 'p' | 'a' | '\0' |
++s (move to next)

... continues until *s == '\0' (null terminator)
```

---

## 5. **STRUCT POINTER WITH -> OPERATOR**

### Concept:

```
struct tm *t;          // Pointer to struct tm
*t.field  =  WRONG (tries to dereference field, not struct)
(*t).field = CORRECT (dereference struct first, then access field)
t->field  = CORRECT (syntactic sugar for above)
```

### Example 5: Time Structure (Lines 889-897)

```c
void getDateTimeStrings(char dateStr[], char timeStr[], char monthYearStr[])
{
    time_t now = time(NULL);
    //     ↑    Long integer representing seconds since epoch
    
    struct tm *t = localtime(&now);
    //         ↑
    //         Pointer to struct tm (allocated inside localtime)
    //         struct tm contains: tm_year, tm_mon, tm_mday, etc.
    
    // Accessing fields via pointer:
    sprintf(dateStr, "%02d-%02d-%04d",
            t->tm_mday,        // t->field = (*t).field
            t->tm_mon + 1,     // Months are 0-11 internally
            t->tm_year + 1900);// Years since 1900

    sprintf(timeStr, "%02d:%02d:%02d",
            t->tm_hour,
            t->tm_min,
            t->tm_sec);
}
```

### Memory Layout:

```
HEAP (allocated by localtime):
┌────────────────────┐
│  struct tm         │
│  ├─ tm_sec: 45     │
│  ├─ tm_min: 30     │
│  ├─ tm_hour: 14    │
│  ├─ tm_mday: 31    │
│  ├─ tm_mon: 7      │ (August is month 7)
│  ├─ tm_year: 126   │ (2026 - 1900)
│  └─ ...            │
└────────────────────┘
        ↑ address: 0x6000

STACK:
┌──────────────────────────┐
│ t = 0x6000               │  (points to struct tm)
└──────────────────────────┘

Access via pointer:
t->tm_year           → Read from address 0x6000 + offset_of_tm_year
(*t).tm_year         → Same thing (dereference + access)
```

---

## 6. **ADDRESS-OF OPERATOR (&)**

### Visualization:

```
int x = 5;
&x = address where x is stored (let's say 0x1000)

Passing to function:
func(&x)  → Passes 0x1000 (the address)
func(x)   → Passes 5 (the value)

Inside function expecting int*:
void func(int *ptr) {
    *ptr   → value at 0x1000 (which is 5)
    ptr    → 0x1000
    &*ptr  → 0x1000 (same as ptr)
}
```

### Example 6: Taking Addresses (Lines 129-130, 145, 442, 625)

```c
// Line 129-130:
loadInventory(medicines, &medicineCount);
//                        ↑
//                   Address of medicineCount
//                   medicineCount is stored at 0x1000
//                   &medicineCount = 0x1000

scanf("%d", &choice);
//           ↑
//      Address where to store input

scanf("%d", &id);
//           ↑
//      Address where to store medicine ID

fscanf(fp, "%d", &id);
//              ↑
//         Address of int variable
```

### Timeline:

```
CALL STACK:
┌──────────────────────┐
│ choice = ?           │  (uninitialized)
│ Address: 0x1000      │
└──────────────────────┘

scanf("%d", &choice)
       ↓
Waits for user input: 1
       ↓
Writes to address 0x1000
       ↓
STACK AFTER:
┌──────────────────────┐
│ choice = 1           │
│ Address: 0x1000      │
└──────────────────────┘
```

---

## 7. **POINTER ARITHMETIC (Array Indexing)**

### Concept:

```
medicines[i]  →  *(medicines + i)

medicines = 0x2000  (address of medicines[0])
i = 5

medicines + i = 0x2000 + (5 * sizeof(struct Medicine))
              = 0x2000 + (5 * 128 bytes)
              = 0x2000 + 640
              = 0x2280

*(0x2280)  = dereference = medicines[5]
```

### Example 7: Pointer Arithmetic (Lines 304, 513, 715)

```c
// Line 304-305 in loadInventory:
fscanf(fp, "...",
       &medicines[i].id,      // Address of medicines[i].id
       medicines[i].name,     // Same as &medicines[i].name[0]
       ...);

// Line 513 in addNewMedicine:
medicines[*count] = m;
//       ↑
//  Dereference count first to get value,
//  then index into medicines array

// Line 715 in purchaseMedicine:
cart[cartCount].id = medicines[index].id;
//   ↑                        ↑
//   Index into cart array    Index into medicines array
//   (pointer arithmetic)     (pointer arithmetic)
```

### Memory Calculation:

```
struct Medicine = 30 + 40 + 4 + 4 + 4 = 82 bytes (approx 128 with alignment)

medicines array at 0x2000:
┌─────────────────────────────────────────┐
│  medicines[0] (0x2000 to 0x2080)        │
├─────────────────────────────────────────┤
│  medicines[1] (0x2080 to 0x2100)        │
├─────────────────────────────────────────┤
│  medicines[2] (0x2100 to 0x2180)        │
├─────────────────────────────────────────┤
│  medicines[3] (0x2180 to 0x2200)        │
└─────────────────────────────────────────┘

medicines[2].id:
   medicines + 2  →  0x2000 + (2 * 128) = 0x2100
   &medicines[2].id  →  0x2100 + 0 = 0x2100
   
fscanf writes to 0x2100
```

---

## 8. **STRUCT MEMBER ARRAYS (Implicit Pointers)**

### Concept:

```c
struct Medicine {
    int id;
    char name[30];      // Array INSIDE struct
    char category[40];  // Array INSIDE struct
    float price;
    int stock;
};

When you write:
    fprintf(fp, "%s", medicines[i].name);
    //                              ↑
    //                        name array
    //                        Decays to char* (first element)
```

### Example 8: Struct Member Arrays (Lines 328-330)

```c
fprintf(fp, "%d,%s,%s,%.2f,%d\n",
        medicines[i].id,
        medicines[i].name,              // char[30] → char*
        medicines[i].category,          // char[40] → char*
        medicines[i].price,
        medicines[i].stock);

// fprintf needs char* for %s
// medicines[i].name is char[30]
// When passed to fprintf, it decays to char* (pointer to 'N' in "Napa")

Memory:
medicines[i] struct:
┌────────────────┬──────────────────────────────────────┬──────────────────────────────────────────┬───────┬──────┐
│ id: 101 (int)  │ name[30]: "Napa\0" → pointer here →  │ category[40]: "Painkiller..." →         │ price │ stock│
└────────────────┴──────────────────────────────────────┴──────────────────────────────────────────┴───────┴──────┘
                 ↑ address 0x2010
                 This is passed to fprintf as char*
```

---

## 9. **COMPLETE FLOW EXAMPLE**

### Full execution path from lines 129-164:

```c
int main() {
    struct Medicine medicines[MAX_MEDICINES] = { ... };
    int medicineCount = 20;
    
    // STEP 1: Call with pointers
    loadInventory(medicines, &medicineCount);
    //            ↓               ↓
    //        pointer1         pointer2
    //        0x2000           0x1000
    
    // At this point, medicineCount might be different
    // (loaded from file)
    
    // STEP 2: In managerMenu, pointer to count
    if (managerLogin()) {
        managerMenu(medicines, &medicineCount);
        //          ↓               ↓
        //      pointer1         pointer2
    }
}

void managerMenu(struct Medicine medicines[], int *count)
{
    // count points to medicineCount in main (0x1000)
    
    switch(choice) {
        case 2:
            addNewMedicine(medicines, count);
            //                          ↑
            //                   Same pointer (0x1000)
            //                   Points to medicineCount
}

void addNewMedicine(struct Medicine medicines[], int *count)
{
    // Check capacity
    if (*count >= MAX_MEDICINES)
    //  ^
    //  Dereference to read current count
    {
        return;
    }
    
    // Add medicine at medicines[*count]
    medicines[*count] = m;
    //         ^
    //    Value of *count used as index
    
    // Increment count
    (*count)++;
    //   ↑
    //   Increment the VALUE, not the pointer
```

### Memory Timeline:

```
BEFORE loadInventory:
┌─────────────────────────────────┐
│ medicineCount = 20              │  Address: 0x1000
└─────────────────────────────────┘

INSIDE loadInventory (count points to 0x1000):
Read from file, parse 50 records
Set: *count = 50
     ↓
Write 50 to address 0x1000

AFTER loadInventory:
┌─────────────────────────────────┐
│ medicineCount = 50              │  Address: 0x1000
└─────────────────────────────────┘

INSIDE managerMenu (addNewMedicine with count = 0x1000):
*count = 50
medicines[*count] = medicines[50] = m
(*count)++  →  medicineCount becomes 51

AFTER addNewMedicine:
┌─────────────────────────────────┐
│ medicineCount = 51              │  Address: 0x1000
└─────────────────────────────────┘
```

---

## 10. **SCANF WITH POINTERS** - Critical

### How scanf Works:

```c
scanf("%d", &choice);
//      ↑   ↑
//      |   └─ ADDRESS where to store
//      └────────  Format specifier

scanf needs the ADDRESS because it MODIFIES the variable

Without &:
    scanf("%d", choice);  ← WRONG! choice is an int (value), not address

With &:
    scanf("%d", &choice); ← CORRECT! &choice is the address
```

### Example 9: Multiple scanf uses

```c
// Line 145
scanResult = scanf("%d", &choice);
//                        ↑
//                   Gets address of choice
//                   scanf writes user input to that address

// Line 404
scanf("%d", &id);
//           ↑
//      Address of id variable

// Line 442, 452, 625
scanf("%d", &id);
scanf("%d", &qty);
fscanf(fp, "%d", &id);
//                ↑
//            All use & to get address
```

### Execution:

```
USER ENTERS: 101

scanf("%d", &choice)
       ↓
Read from input: "101"
       ↓
Parse as integer: 101
       ↓
Write to address &choice
       ↓
MEMORY:
┌──────────────┐
│ choice = 101 │
└──────────────┘
```

---

## SUMMARY TABLE: All Pointer Uses

| Line | Pointer Type | Usage | Memory Effect |
|------|--------------|-------|----------------|
| 129 | `struct Medicine*` | Array param | Pass reference to array |
| 129 | `int*` | Output param | Pass address of medicineCount |
| 145, 399, 404 | `int*` | scanf target | Write to variable's address |
| 292, 317, 522 | `FILE*` | File handle | Points to FILE structure |
| 304 | `struct Medicine*` | Array index | `medicines[i].id` accesses memory |
| 368 | `char*` | String param | Pointer to character array |
| 370-373 | `char*` | String iteration | Dereference and advance pointer |
| 513 | `int*` | Dereference | `medicines[*count]` uses dereferenced value |
| 514 | `int*` | Dereference+modify | `(*count)++` increments pointed value |
| 892 | `struct tm*` | Struct access | `t->tm_mday` accesses via pointer |
| 909 | `struct SaleRecord*` | Struct output param | `&rec->id` for sscanf |

Each pointer serves a specific purpose in managing data flow and modifications across function boundaries.


## Summary: Why This Architecture?

1. **Structures** - Organize related data (Medicine, CartItem, etc.)
2. **Pointers** - Allow functions to modify caller's data
3. **File I/O** - Persist data across program sessions
4. **Loops** - Handle repetitive tasks and input validation
5. **Functions** - Separate concerns (search, purchase, billing, reporting)
6. **Flags** - Track state (isMember, isMatch, etc.)
7. **Arrays** - Store collections (medicines, carts, members, sales)

This modular design makes the system:
- **Maintainable** - Easy to fix bugs in specific functions
- **Scalable** - Can add new features without restructuring
- **Testable** - Each function can be tested independently
- **Readable** - Clear function names explain what each does

