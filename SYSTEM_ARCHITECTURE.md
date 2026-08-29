# Pharmacy Management System - Complete Architecture Diagram

## 🏗️ Overall System Architecture

```mermaid
graph TB
    subgraph SYSTEM["🏪 PHARMACY MANAGEMENT SYSTEM"]
        subgraph CORE["📦 CORE SYSTEM"]
            MAIN["🎯 main()"]
            INIT["⚙️ Initialization<br/>Load all data from files"]
            MENU["📋 Main Menu Loop<br/>Customer/Manager/Exit"]
        end
        
        subgraph CUST_MODULE["👥 CUSTOMER MODULE"]
            CUST_MENU["customerMenu()"]
            DISPLAY["displayMedicines()"]
            SEARCH_MED["searchMedicine()"]
            PURCHASE["purchaseMedicine()"]
        end
        
        subgraph MGR_MODULE["👨‍💼 MANAGER MODULE"]
            MGR_MENU["managerMenu()"]
            AUTH["managerLogin()"]
            RESTOCK["restockMedicine()"]
            ADD_MED["addNewMedicine()"]
            VIEW_INV["displayInventory()"]
            SEARCH_SALES["searchPreviousSales()"]
            RETURN["returnMedicine()"]
            DASHBOARD["showDashboard()"]
        end
        
        subgraph BILL_MODULE["💳 BILLING & PAYMENT"]
            GEN_BILL["generateBill()"]
            SAVE_REC["saveReceipt()"]
            LOG_SALE["logSale()"]
            PAYMENT["getPaymentMethod()"]
        end
        
        subgraph DATA_MODULE["💾 DATA MANAGEMENT"]
            LOAD_INV["loadInventory()"]
            SAVE_INV["saveInventory()"]
            LOAD_MEM["loadMembers()"]
            CHECK_MEM["checkMembership()"]
            READ_SALES["readSaleRecord()"]
        end
        
        subgraph UTIL_MODULE["🔧 UTILITIES"]
            FLUSH["flushInput()"]
            SEARCH_ID["searchMedicineByID()"]
            SEARCH_NAME["searchMedicineByName()"]
            GET_TIME["getDateTimeStrings()"]
            UNDER_SPACE["underscoresToSpaces()"]
            GET_CUST_ID["getNextCustomerID()"]
        end
    end
    
    MAIN --> INIT
    INIT --> LOAD_INV
    INIT --> LOAD_MEM
    INIT --> MENU
    
    MENU --> CUST_MENU
    MENU --> AUTH
    AUTH --> MGR_MENU
    
    CUST_MENU --> DISPLAY
    CUST_MENU --> SEARCH_MED
    CUST_MENU --> PURCHASE
    
    DISPLAY --> SEARCH_ID
    SEARCH_MED --> SEARCH_ID
    SEARCH_MED --> SEARCH_NAME
    
    PURCHASE --> CHECK_MEM
    PURCHASE --> SEARCH_ID
    PURCHASE --> GEN_BILL
    PURCHASE --> SAVE_INV
    
    GEN_BILL --> SAVE_REC
    GEN_BILL --> LOG_SALE
    GEN_BILL --> PAYMENT
    GEN_BILL --> GET_TIME
    
    MGR_MENU --> RESTOCK
    MGR_MENU --> ADD_MED
    MGR_MENU --> VIEW_INV
    MGR_MENU --> SEARCH_SALES
    MGR_MENU --> RETURN
    MGR_MENU --> DASHBOARD
    
    RESTOCK --> SAVE_INV
    ADD_MED --> SAVE_INV
    RETURN --> READ_SALES
    RETURN --> SAVE_INV
    SEARCH_SALES --> READ_SALES
    DASHBOARD --> READ_SALES
    
    style SYSTEM fill:#E8F4F8,stroke:#000,stroke-width:3px
    style CORE fill:#FFE4B5,stroke:#000,stroke-width:2px
    style CUST_MODULE fill:#FFD700,stroke:#000,stroke-width:2px
    style MGR_MODULE fill:#87CEEB,stroke:#000,stroke-width:2px
    style BILL_MODULE fill:#98FB98,stroke:#000,stroke-width:2px
    style DATA_MODULE fill:#DDA0DD,stroke:#000,stroke-width:2px
    style UTIL_MODULE fill:#F0E68C,stroke:#000,stroke-width:2px
```

---

## 📊 Data Structures & Schema

```mermaid
graph LR
    subgraph STRUCTS["📦 DATA STRUCTURES"]
        MED["<b>Medicine</b><br/>id: int<br/>name: char[30]<br/>category: char[40]<br/>price: float<br/>stock: int"]
        
        CART["<b>CartItem</b><br/>id: int<br/>name: char[30]<br/>price: float<br/>quantity: int<br/>total: float"]
        
        MEM["<b>Member</b><br/>no: char[10]<br/>name: char[30]"]
        
        SALE["<b>SaleRecord</b><br/>id: int<br/>name: char[30]<br/>qty: int<br/>price: float<br/>total: float<br/>custName: char[50]<br/>membershipNo: char[10]<br/>date: char[15]<br/>time_: char[10]<br/>payment: char[20]"]
    end
    
    subgraph FILES["💾 FILE STORAGE"]
        INV_FILE["📄 inventory.txt<br/>Persists: medicines[]"]
        MEM_FILE["📄 membership.txt<br/>Persists: members[]"]
        MGR_FILE["📄 manager.txt<br/>Persists: login credentials"]
        SALES_FILE["📄 sales.txt<br/>Persists: all transactions"]
        REC_FILE["📄 Receipt_*.txt<br/>Individual receipts"]
        RET_FILE["📄 returns.txt<br/>Return records"]
        CUST_FILE["📄 customer_counter.txt<br/>Next customer ID"]
    end
    
    MED --> INV_FILE
    CART --> SALES_FILE
    CART --> REC_FILE
    MEM --> MEM_FILE
    SALE --> SALES_FILE
    
    style STRUCTS fill:#E6E6FA,stroke:#000,stroke-width:2px
    style FILES fill:#FFB6C6,stroke:#000,stroke-width:2px
    style MED fill:#87CEEB
    style CART fill:#FFD700
    style MEM fill:#90EE90
    style SALE fill:#FFA500
```

---

## 🔄 Function Call Dependencies

```mermaid
graph TD
    MAIN["main()"]
    
    subgraph INIT_PHASE["🔄 Initialization Phase"]
        LOAD_INV["loadInventory()"]
        LOAD_MEM["loadMembers()"]
        ENSURE_MGR["ensureManagerFile()"]
    end
    
    subgraph CUST_PHASE["👥 Customer Flow"]
        CUST_MENU["customerMenu()"]
        DISP_MED["displayMedicines()"]
        SEARCH_MED["searchMedicine()"]
        SEARCH_ID["searchMedicineByID()"]
        SEARCH_NAME["searchMedicineByName()"]
        PURCHASE["purchaseMedicine()"]
        CHECK_MEM["checkMembership()"]
        BILL["generateBill()"]
        SAVE_REC["saveReceipt()"]
        LOG_SALE["logSale()"]
        PAYMENT["getPaymentMethod()"]
        GET_TIME["getDateTimeStrings()"]
    end
    
    subgraph MGR_PHASE["👨‍💼 Manager Flow"]
        LOGIN["managerLogin()"]
        MGR_MENU["managerMenu()"]
        RESTOCK["restockMedicine()"]
        ADD_MED["addNewMedicine()"]
        VIEW_INV["displayInventory()"]
        SEARCH_SALES["searchPreviousSales()"]
        RETURN["returnMedicine()"]
        DASHBOARD["showDashboard()"]
        READ_SALES["readSaleRecord()"]
        UNDER_SPACE["underscoresToSpaces()"]
    end
    
    subgraph SUPPORT["🔧 Support Functions"]
        SAVE_INV["saveInventory()"]
        FLUSH["flushInput()"]
        GET_CUST_ID["getNextCustomerID()"]
        TO_LOWER["toLower()"]
    end
    
    MAIN --> INIT_PHASE
    MAIN --> CUST_PHASE
    MAIN --> MGR_PHASE
    
    LOAD_INV --> SAVE_INV
    
    CUST_MENU --> DISP_MED
    CUST_MENU --> SEARCH_MED
    CUST_MENU --> PURCHASE
    
    DISP_MED --> SEARCH_ID
    SEARCH_MED --> SEARCH_ID
    SEARCH_MED --> SEARCH_NAME
    SEARCH_NAME --> TO_LOWER
    
    PURCHASE --> CHECK_MEM
    PURCHASE --> SEARCH_ID
    PURCHASE --> SAVE_INV
    PURCHASE --> GET_TIME
    PURCHASE --> PAYMENT
    PURCHASE --> BILL
    PURCHASE --> GET_CUST_ID
    
    BILL --> GET_TIME
    BILL --> SAVE_REC
    BILL --> LOG_SALE
    
    LOGIN --> FLUSH
    
    MGR_MENU --> RESTOCK
    MGR_MENU --> ADD_MED
    MGR_MENU --> VIEW_INV
    MGR_MENU --> SEARCH_SALES
    MGR_MENU --> RETURN
    MGR_MENU --> DASHBOARD
    
    RESTOCK --> SEARCH_ID
    RESTOCK --> SAVE_INV
    
    ADD_MED --> SEARCH_ID
    ADD_MED --> SAVE_INV
    
    VIEW_INV --> DISP_MED
    
    SEARCH_SALES --> READ_SALES
    SEARCH_SALES --> UNDER_SPACE
    
    RETURN --> SEARCH_ID
    RETURN --> READ_SALES
    RETURN --> SAVE_INV
    RETURN --> GET_TIME
    
    DASHBOARD --> READ_SALES
    DASHBOARD --> SEARCH_ID
    DASHBOARD --> GET_TIME
    DASHBOARD --> UNDER_SPACE
    
    style INIT_PHASE fill:#E8F4F8,stroke:#000,stroke-width:2px
    style CUST_PHASE fill:#FFD700,stroke:#000,stroke-width:2px
    style MGR_PHASE fill:#87CEEB,stroke:#000,stroke-width:2px
    style SUPPORT fill:#F0E68C,stroke:#000,stroke-width:2px
```

---

## 👥 Customer Transaction Flow

```mermaid
graph TD
    A["👤 Customer Starts<br/>Purchase Process"]
    
    A --> B["Enter Name"]
    B --> C["Enter/Verify<br/>Membership No"]
    
    C --> D{Member<br/>Found?}
    D -->|Yes| E["✅ Apply 5%<br/>Membership Discount"]
    D -->|No| F["No Discount<br/>Continue"]
    
    E --> G["🛍️ Shopping Loop"]
    F --> G
    
    G --> H["Enter Medicine ID"]
    H --> I["searchMedicineByID()"]
    I --> J{Found?}
    J -->|No| K["❌ Invalid ID<br/>Retry"]
    K --> H
    
    J -->|Yes| L["Enter Quantity"]
    L --> M{Valid &<br/>In Stock?}
    M -->|No| N["❌ Error<br/>Retry"]
    N --> L
    
    M -->|Yes| O["Add to Cart<br/>Deduct from Stock"]
    O --> P["saveInventory()"]
    
    P --> Q{"Buy<br/>More?"}
    Q -->|Yes| H
    Q -->|No| R["Proceed to Checkout"]
    
    R --> S["generateBill()"]
    S --> T["Calculate Subtotal"]
    T --> U["Apply Discounts<br/>- Membership 5%<br/>- Bulk 10% if >5000"]
    U --> V["Calculate VAT 5%"]
    V --> W["Net = Sub - Disc + VAT"]
    
    W --> X["getPaymentMethod()"]
    X --> Y{Payment<br/>Method}
    Y -->|1| Z1["💰 Cash"]
    Y -->|2| Z2["💳 Card"]
    Y -->|3| Z3["📱 Mobile Banking"]
    
    Z1 --> AA["saveReceipt()"]
    Z2 --> AA
    Z3 --> AA
    
    AA --> AB["logSale()"]
    AB --> AC["Print Receipt<br/>to Console"]
    AC --> AD["✅ Transaction<br/>Complete"]
    
    style A fill:#FFD700,stroke:#000,stroke-width:2px
    style E fill:#90EE90
    style AD fill:#90EE90,stroke:#000,stroke-width:2px
    style K fill:#FF6347
    style N fill:#FF6347
```

---

## 👨‍💼 Manager Dashboard Flow

```mermaid
graph TD
    A["👨‍💼 Manager Entry"]
    
    A --> B["managerLogin()"]
    B --> C{Credentials<br/>Match?}
    C -->|No| D["❌ Access Denied"]
    D --> E["Try Again or Exit"]
    E --> A
    
    C -->|Yes| F["✅ Login Successful"]
    F --> G["managerMenu()"]
    
    G --> H{Choose<br/>Operation}
    
    H -->|1| I["restockMedicine()"]
    H -->|2| J["addNewMedicine()"]
    H -->|3| K["displayInventory()"]
    H -->|4| L["searchPreviousSales()"]
    H -->|5| M["returnMedicine()"]
    H -->|6| N["showDashboard()"]
    H -->|7| O["Logout"]
    
    I --> I1["Search by ID"]
    I1 --> I2["Enter Qty to Add"]
    I2 --> I3["saveInventory()"]
    I3 --> P["Return to Menu"]
    
    J --> J1["Get New Med ID"]
    J1 --> J2["Check if Exists"]
    J2 --> J3{ID Already<br/>Used?}
    J3 -->|Yes| J4["❌ Cannot Add"]
    J4 --> P
    J3 -->|No| J5["Enter Details<br/>Name, Category, Price, Stock"]
    J5 --> J6["saveInventory()"]
    J6 --> P
    
    K --> K1["displayMedicines()"]
    K1 --> P
    
    L --> L1["Search by:<br/>Date or Customer"]
    L1 --> L2["readSaleRecord()"]
    L2 --> L3["Display Matches"]
    L3 --> P
    
    M --> M1["Get Customer Name<br/>& Medicine ID"]
    M1 --> M2["readSaleRecord()"]
    M2 --> M3["Calculate Return Qty"]
    M3 --> M4["Restore to Inventory"]
    M4 --> M5["saveInventory()"]
    M5 --> P
    
    N --> N1["readSaleRecord()"]
    N1 --> N2["Aggregate Data"]
    N2 --> N3["Calculate KPIs:<br/>- Best Seller<br/>- Top Customer<br/>- Today Sales<br/>- Month Sales"]
    N3 --> N4["Display Report<br/>+ Inventory Snapshot"]
    N4 --> P
    
    P --> Q{Continue?}
    Q -->|Yes| G
    Q -->|No| O
    
    style A fill:#87CEEB,stroke:#000,stroke-width:2px
    style F fill:#90EE90
    style H fill:#FFA500,stroke:#000,stroke-width:2px
    style N4 fill:#90EE90
```

---

## 📁 File I/O Operations Map

```mermaid
graph LR
    subgraph INPUT["📥 INPUT"]
        INV_IN["inventory.txt"]
        MEM_IN["membership.txt"]
        MGR_IN["manager.txt"]
        SALES_IN["sales.txt"]
        CUST_COUNTER["customer_counter.txt"]
    end
    
    subgraph OPERATIONS["⚙️ OPERATIONS"]
        LOAD_INV["loadInventory()"]
        SAVE_INV["saveInventory()"]
        LOAD_MEM["loadMembers()"]
        READ_SALES["readSaleRecord()"]
        SAVE_REC["saveReceipt()"]
        LOG_SALE["logSale()"]
        GET_CUST_ID["getNextCustomerID()"]
    end
    
    subgraph OUTPUT["📤 OUTPUT"]
        INV_OUT["inventory.txt"]
        REC_OUT["Receipt_*.txt"]
        SALES_OUT["sales.txt"]
        RET_OUT["returns.txt"]
        CUST_COUNTER_OUT["customer_counter.txt"]
    end
    
    subgraph MEMORY["🧠 MEMORY"]
        MED_ARR["medicines[]<br/>40 items max"]
        MEM_ARR["members[]<br/>10 items max"]
        CART_ARR["cart[]<br/>20 items max"]
    end
    
    INV_IN --> LOAD_INV
    MEM_IN --> LOAD_MEM
    CUST_COUNTER --> GET_CUST_ID
    SALES_IN --> READ_SALES
    
    LOAD_INV --> MED_ARR
    LOAD_MEM --> MEM_ARR
    
    MED_ARR --> SAVE_INV
    CART_ARR --> LOG_SALE
    CART_ARR --> SAVE_REC
    
    SAVE_INV --> INV_OUT
    SAVE_REC --> REC_OUT
    LOG_SALE --> SALES_OUT
    GET_CUST_ID --> CUST_COUNTER_OUT
    
    style INPUT fill:#E0E0E0,stroke:#000,stroke-width:2px
    style OPERATIONS fill:#FFD700,stroke:#000,stroke-width:2px
    style OUTPUT fill:#90EE90,stroke:#000,stroke-width:2px
    style MEMORY fill:#87CEEB,stroke:#000,stroke-width:2px
```

---

## 🔍 Validation & Error Handling

```mermaid
graph TD
    A["User Input"]
    
    A --> B{Input<br/>Type?}
    
    B -->|Integer| C{"scanf()<br/>Success?"}
    B -->|String| D{"fgets()<br/>Success?"}
    
    C -->|No| E["flushInput()"]
    D -->|No| E
    
    E --> F["Display Error<br/>Invalid Input"]
    F --> G["Retry Input"]
    G --> A
    
    C -->|Yes| H["Parse Data"]
    D -->|Yes| H
    
    H --> I{Business<br/>Logic Valid?}
    
    I -->|Medicine ID| J{"searchMedicineByID()<br/>Found?"}
    J -->|No| K["❌ Invalid Medicine ID"]
    K --> G
    J -->|Yes| L["✅ Continue"]
    
    I -->|Quantity| M{"Stock >= Qty?"}
    M -->|No| N["❌ Exceeds Stock"]
    N --> G
    M -->|Yes| L
    
    I -->|Membership| O{"checkMembership()<br/>Found?"}
    O -->|No| P["❌ Member Not Found"]
    O -->|Yes| L
    
    I -->|Price| Q{"price >= 0?"}
    Q -->|No| R["❌ Invalid Price"]
    R --> G
    Q -->|Yes| L
    
    I -->|File Op| S{"fopen()<br/>Success?"}
    S -->|No| T["❌ File Error"]
    T --> U["Continue with<br/>Defaults"]
    S -->|Yes| L
    
    L --> V["Process Operation"]
    
    style A fill:#FFD700
    style K fill:#FF6347
    style N fill:#FF6347
    style P fill:#FFB6C6
    style R fill:#FF6347
    style T fill:#FF4500
    style V fill:#90EE90,stroke:#000,stroke-width:2px
```

---

## 💰 Billing & Discount Calculation

```mermaid
graph TD
    A["generateBill()"]
    
    A --> B["Calculate Subtotal<br/>Sum of all items"]
    
    B --> C{Customer<br/>Member?}
    
    C -->|Yes| D["membershipDiscount<br/>= Subtotal × 0.05"]
    C -->|No| E["membershipDiscount<br/>= 0"]
    
    D --> F{Subtotal<br/>> 5000?}
    E --> F
    
    F -->|Yes| G["bulkDiscount<br/>= Subtotal × 0.10"]
    F -->|No| H["bulkDiscount<br/>= 0"]
    
    G --> I["Total Discount<br/>= membershipDiscount<br/>+ bulkDiscount"]
    H --> I
    
    I --> J["Discounted Subtotal<br/>= Subtotal - Discount"]
    
    J --> K["VAT 5%<br/>= Discounted Subtotal × 0.05"]
    
    K --> L["Net Payable<br/>= Discounted Subtotal + VAT"]
    
    L --> M["getPaymentMethod()"]
    
    M --> N{Payment<br/>Method}
    
    N -->|Cash| O["💰 Cash Payment"]
    N -->|Card| P["💳 Card Payment"]
    N -->|Mobile| Q["📱 Mobile Banking"]
    
    O --> R["saveReceipt()"]
    P --> R
    Q --> R
    
    R --> S["Display Receipt<br/>Console Output"]
    
    S --> T["logSale()"]
    
    T --> U["saveReceipt()"]
    
    U --> V["✅ Transaction<br/>Complete"]
    
    style A fill:#FFA500,stroke:#000,stroke-width:2px
    style V fill:#90EE90,stroke:#000,stroke-width:2px
    style D fill:#FFD700
    style G fill:#FFD700
    style I fill:#87CEEB
    style K fill:#87CEEB
    style L fill:#87CEEB
```

---

## 🔐 Authentication & Authorization

```mermaid
graph TD
    A["Main Menu"]
    
    A --> B{User<br/>Choice}
    
    B -->|Customer| C["🟢 Direct Access<br/>No Authentication"]
    
    B -->|Manager| D["🔒 Authentication<br/>Required"]
    
    C --> C1["customerMenu()"]
    
    D --> E["managerLogin()"]
    
    E --> F["ensureManagerFile()"]
    
    F --> G{manager.txt<br/>Exists?}
    
    G -->|No| H["Create Default<br/>admin/admin123"]
    G -->|Yes| I["File Exists"]
    
    H --> J["Prompt for Credentials"]
    I --> J
    
    J --> K["Read Username<br/>& Password"]
    
    K --> L["fopen(manager.txt)"]
    
    L --> M{File Open<br/>Success?}
    
    M -->|No| N["❌ Return 0<br/>Access Denied"]
    
    M -->|Yes| O["Read Each Line<br/>Parse User,Pass"]
    
    O --> P{Credentials<br/>Match?}
    
    P -->|No| Q["Next Entry"]
    Q --> O
    
    P -->|Yes| R["✅ Return 1<br/>Access Granted"]
    
    N --> S["Return to Main Menu"]
    R --> T["managerMenu()"]
    
    C1 --> U["Customer Features"]
    T --> V["Manager Features"]
    
    style C fill:#90EE90,stroke:#000,stroke-width:2px
    style D fill:#FFB6C6,stroke:#000,stroke-width:2px
    style R fill:#90EE90
    style N fill:#FF6347
```

---

## 📊 Search & Query Operations

```mermaid
graph TD
    subgraph SEARCH["🔍 Search Functions"]
        A["searchMedicineByID()"]
        B["searchMedicineByName()"]
        C["readSaleRecord()"]
    end
    
    subgraph SCENARIOS["Search Scenarios"]
        S1["Search by Medicine ID"]
        S2["Search by Medicine Name"]
        S3["Search Sales by Date"]
        S4["Search Sales by Customer"]
    end
    
    subgraph OPERATIONS["Associated Operations"]
        O1["Display Medicines"]
        O2["Purchase (Validate)"]
        O3["Restock (Find Med)"]
        O4["Search Previous Sales"]
        O5["Dashboard Analytics"]
        O6["Return Medicine"]
    end
    
    S1 --> A
    S2 --> B
    S3 --> C
    S4 --> C
    
    A --> O1
    A --> O2
    A --> O3
    
    B --> O1
    B --> O2
    
    C --> O4
    C --> O5
    C --> O6
    
    A --> IMPL_A["for loop<br/>Linear Search<br/>O(n)"]
    B --> IMPL_B["Case-Insensitive<br/>Exact Match<br/>toLower()"]
    C --> IMPL_C["Parse CSV<br/>sscanf()"]
    
    style SEARCH fill:#87CEEB,stroke:#000,stroke-width:2px
    style SCENARIOS fill:#FFD700,stroke:#000,stroke-width:2px
    style OPERATIONS fill:#90EE90,stroke:#000,stroke-width:2px
```

---

## 🗂️ Complete Module Interaction

```mermaid
graph TB
    subgraph MAIN_SYS["PHARMACY MANAGEMENT SYSTEM"]
        subgraph L1["Level 1: Main Entry"]
            MAIN["main()"]
        end
        
        subgraph L2["Level 2: Core Control"]
            CUST_M["customerMenu()"]
            MGR_M["managerMenu()"]
            AUTH["managerLogin()"]
        end
        
        subgraph L3["Level 3: Business Logic"]
            subgraph CUST_OPS["Customer Operations"]
                DISP["displayMedicines()"]
                SEARCH["searchMedicine()"]
                PURCH["purchaseMedicine()"]
            end
            
            subgraph MGR_OPS["Manager Operations"]
                RESTOCK["restockMedicine()"]
                ADD["addNewMedicine()"]
                SRCH_SALES["searchPreviousSales()"]
                RET["returnMedicine()"]
                DASH["showDashboard()"]
            end
        end
        
        subgraph L4["Level 4: Transaction Management"]
            BILL["generateBill()"]
            SAVE_R["saveReceipt()"]
            LOG["logSale()"]
            PAYMENT["getPaymentMethod()"]
        end
        
        subgraph L5["Level 5: Data Access"]
            LOAD_I["loadInventory()"]
            SAVE_I["saveInventory()"]
            LOAD_M["loadMembers()"]
            CHECK_M["checkMembership()"]
            READ_S["readSaleRecord()"]
        end
        
        subgraph L6["Level 6: Utilities"]
            SEARCH_ID["searchMedicineByID()"]
            SEARCH_NAME["searchMedicineByName()"]
            FLUSH["flushInput()"]
            TIME["getDateTimeStrings()"]
            LOWER["toLower()"]
            SPACE["underscoresToSpaces()"]
            ID["getNextCustomerID()"]
        end
        
        subgraph DATA["Data Storage"]
            MED["medicines[]"]
            MEM["members[]"]
            CART["cart[]"]
            SALES["sales.txt"]
            INV["inventory.txt"]
            M_FILE["membership.txt"]
        end
    end
    
    MAIN --> CUST_M
    MAIN --> AUTH
    AUTH --> MGR_M
    
    CUST_M --> DISP
    CUST_M --> SEARCH
    CUST_M --> PURCH
    
    MGR_M --> RESTOCK
    MGR_M --> ADD
    MGR_M --> SRCH_SALES
    MGR_M --> RET
    MGR_M --> DASH
    
    DISP --> SEARCH_ID
    SEARCH --> SEARCH_ID
    SEARCH --> SEARCH_NAME
    
    PURCH --> BILL
    BILL --> SAVE_R
    BILL --> LOG
    
    RESTOCK --> SAVE_I
    ADD --> SAVE_I
    SRCH_SALES --> READ_S
    RET --> READ_S
    DASH --> READ_S
    
    SEARCH_NAME --> LOWER
    SRCH_SALES --> SPACE
    DASH --> SPACE
    
    LOAD_I --> MED
    LOAD_M --> MEM
    SAVE_I --> INV
    READ_S --> SALES
    LOG --> SALES
    
    style MAIN_SYS fill:#E8F4F8,stroke:#000,stroke-width:3px
    style L1 fill:#FFE4B5,stroke:#000,stroke-width:2px
    style L2 fill:#FFD700,stroke:#000,stroke-width:2px
    style L3 fill:#87CEEB,stroke:#000,stroke-width:2px
    style L4 fill:#98FB98,stroke:#000,stroke-width:2px
    style L5 fill:#DDA0DD,stroke:#000,stroke-width:2px
    style L6 fill:#F0E68C,stroke:#000,stroke-width:2px
    style DATA fill:#FFB6C6,stroke:#000,stroke-width:2px
```

---

## 📈 State Machine - Complete System Lifecycle

```mermaid
stateDiagram-v2
    [*] --> START: Program Launch
    
    START --> INIT: Load Files
    
    INIT --> LOAD_INV: Load Inventory
    LOAD_INV --> LOAD_MEM: Load Members
    LOAD_MEM --> ENSURE_MGR: Setup Manager
    ENSURE_MGR --> MAIN_MENU: Ready
    
    MAIN_MENU --> CUSTOMER: Choice 1
    MAIN_MENU --> MANAGER: Choice 2
    MAIN_MENU --> EXIT: Choice 3
    
    CUSTOMER --> CUST_MENU: Enter Customer
    CUST_MENU --> DISPLAY: Option 1
    CUST_MENU --> SEARCH: Option 2
    CUST_MENU --> PURCHASE: Option 3
    CUST_MENU --> BACK_CUST: Option 4
    
    DISPLAY --> CUST_MENU: Return
    SEARCH --> CUST_MENU: Return
    PURCHASE --> SHOPPING: Shopping Loop
    
    SHOPPING --> ADD_ITEMS: Add to Cart
    ADD_ITEMS --> MORE_ITEMS: Buy More?
    MORE_ITEMS --> SHOPPING: Yes
    MORE_ITEMS --> CHECKOUT: No
    
    CHECKOUT --> CALC_BILL: Calculate Bill
    CALC_BILL --> APPLY_DISCOUNT: Apply Discount
    APPLY_DISCOUNT --> CALC_VAT: Calculate VAT
    CALC_VAT --> PAYMENT: Select Payment
    PAYMENT --> SAVE_RECEIPT: Save Receipt
    SAVE_RECEIPT --> LOG_SALE: Log Sale
    LOG_SALE --> UPDATE_INV: Update Inventory
    UPDATE_INV --> PURCHASE_DONE: Purchase Complete
    
    PURCHASE_DONE --> CUST_MENU: Return
    BACK_CUST --> MAIN_MENU: Back
    
    MANAGER --> LOGIN: Require Auth
    state LOGIN_CHECK <<choice>>
    LOGIN --> LOGIN_CHECK: Credentials OK?
    LOGIN_CHECK --> LOGIN_FAIL: No
    LOGIN_CHECK --> MGR_MENU: Yes
    
    LOGIN_FAIL --> LOGIN: Retry
    
    MGR_MENU --> RESTOCK: Option 1
    MGR_MENU --> ADD_MED: Option 2
    MGR_MENU --> VIEW_INV: Option 3
    MGR_MENU --> SEARCH_SALES: Option 4
    MGR_MENU --> RETURN: Option 5
    MGR_MENU --> DASHBOARD: Option 6
    MGR_MENU --> LOGOUT: Option 7
    
    RESTOCK --> MGR_MENU: Done
    ADD_MED --> MGR_MENU: Done
    VIEW_INV --> MGR_MENU: Done
    SEARCH_SALES --> MGR_MENU: Done
    RETURN --> MGR_MENU: Done
    DASHBOARD --> MGR_MENU: Done
    
    LOGOUT --> MAIN_MENU: Logged Out
    
    EXIT --> CLEANUP: Save All Data
    CLEANUP --> END: Program End
    
    END --> [*]
```

---

## 💡 Key Features Matrix

```mermaid
graph TB
    subgraph FEATURES["✨ SYSTEM FEATURES"]
        F1["🛍️ Product Catalog<br/>Browse & Search<br/>by ID or Name"]
        
        F2["🛒 Shopping Cart<br/>Add Items<br/>Quantity Validation<br/>Stock Management"]
        
        F3["💳 Billing System<br/>Automatic Calculation<br/>Multiple Discount Types<br/>VAT Computation"]
        
        F4["👤 Membership<br/>5% Member Discount<br/>Welcome Messages<br/>Verification"]
        
        F5["📋 Receipt System<br/>Console Display<br/>File Storage<br/>Unique ID per Receipt"]
        
        F6["📊 Sales Analytics<br/>Best Sellers<br/>Top Customers<br/>Daily/Monthly Sales"]
        
        F7["📦 Inventory Mgmt<br/>Add Medicines<br/>Restock Items<br/>View Stock Levels"]
        
        F8["🔄 Return Processing<br/>Customer Returns<br/>Stock Restoration<br/>Return Logging"]
        
        F9["💾 Data Persistence<br/>File-based Storage<br/>CSV Format<br/>Automatic Loading"]
        
        F10["🔐 Manager Auth<br/>Login System<br/>Credential Storage<br/>Access Control"]
        
        F11["💰 Payment Options<br/>Cash<br/>Card<br/>Mobile Banking"]
        
        F12["🎯 Error Handling<br/>Input Validation<br/>File Checks<br/>User Guidance"]
    end
    
    F1 --> CAT["Category Browsing<br/>Price Display<br/>Stock Levels"]
    F2 --> CART["Dynamic Cart<br/>Real-time Updates<br/>Quantity Checks"]
    F3 --> BILL["Smart Calculation<br/>Multiple Discounts<br/>VAT Inclusion"]
    F4 --> MEM["Loyalty Program<br/>Member Benefits<br/>Welcome System"]
    F5 --> REC["Professional Format<br/>Receipt Tracking<br/>File Archive"]
    F6 --> DASH["KPI Dashboard<br/>Sales Tracking<br/>Inventory Status"]
    F7 --> INV["Stock Control<br/>Medicine Database<br/>Quick Operations"]
    F8 --> RET["Easy Returns<br/>Stock Balance<br/>Audit Trail"]
    F9 --> DATA["Reliable Storage<br/>Data Recovery<br/>File Management"]
    F10 --> AUTH["Secure Access<br/>Manager Role<br/>Protected Ops"]
    F11 --> PAY["Flexible Payment<br/>Payment Tracking<br/>Transaction Log"]
    F12 --> ERR["User-Friendly<br/>Error Messages<br/>Data Validation"]
    
    style FEATURES fill:#E8F4F8,stroke:#000,stroke-width:2px
    style F1 fill:#FFD700
    style F2 fill:#FFD700
    style F3 fill:#87CEEB
    style F4 fill:#90EE90
    style F5 fill:#FFA500
    style F6 fill:#DDA0DD
    style F7 fill:#87CEEB
    style F8 fill:#FFB6C6
    style F9 fill:#F0E68C
    style F10 fill:#FFB6C6
    style F11 fill:#90EE90
    style F12 fill:#FF6347
```

---

## 🖥️ Whole Application Overview (UI / Screen Map)

```mermaid
graph TD
    START(["PHARMACY MANAGEMENT SYSTEM<br/>City Pharmacy"])
    START --> MAINUI["🏠 MAIN MENU<br/>1. Customer<br/>2. Manager<br/>3. Exit"]

    MAINUI -->|"1"| CUSTUI
    MAINUI -->|"2"| LOGINUI
    MAINUI -->|"3"| EXITUI["👋 Exit Screen<br/>Thank You for Using<br/>Pharmacy Management System."]

    subgraph CUST_FLOW["👥 CUSTOMER JOURNEY"]
        CUSTUI["CUSTOMER MENU<br/>1. Display Medicines<br/>2. Search Medicine<br/>3. Purchase Medicine<br/>4. Back to Main Menu"]

        CUSTUI -->|"1"| DISPUI["📋 Medicine Catalogue<br/>ID | Name | Category<br/>Price | Stock"]
        CUSTUI -->|"2"| SEARCHUI["🔍 Search Medicine<br/>By ID or exact Name"]
        CUSTUI -->|"3"| NAMEUI["🧍 Enter Customer Name"]

        NAMEUI --> MEMBERUI["🎫 Enter Membership No<br/>or 0 for none"]
        MEMBERUI --> ADDITEMUI["🛒 Add Item Screen<br/>Enter Medicine ID → Qty"]
        ADDITEMUI --> MOREUI{"Buy More?"}
        MOREUI -->|"Yes"| ADDITEMUI
        MOREUI -->|"No"| PAYUI["💳 Select Payment<br/>Cash | Card | Mobile Banking"]
        PAYUI --> RECEIPTUI["🧾 Receipt Screen<br/>Items, Discounts, VAT,<br/>Net Payable"]

        DISPUI -.->|"back"| CUSTUI
        SEARCHUI -.->|"back"| CUSTUI
        RECEIPTUI -.->|"back"| CUSTUI
    end
    CUSTUI -->|"4"| MAINUI

    subgraph MGR_FLOW["👨‍💼 MANAGER JOURNEY"]
        LOGINUI["🔐 MANAGER LOGIN<br/>Username: ____<br/>Password: ____"]
        LOGINUI -->|"Correct creds"| MGRUI["MANAGER MENU<br/>1. Restock<br/>2. Add New Medicine<br/>3. View Inventory<br/>4. Search Previous Sales<br/>5. Return Medicine<br/>6. Dashboard<br/>7. Logout"]

        MGRUI -->|"1"| R1["📥 Enter Medicine ID<br/>to Restock"]
        R1 --> R2["📥 Enter Quantity to Add"]
        R2 -.->|"back"| MGRUI

        MGRUI -->|"2"| A1["➕ Enter New Medicine ID"]
        A1 --> A2["➕ Enter Name, Category,<br/>Price, Stock"]
        A2 -.->|"back"| MGRUI

        MGRUI -->|"3"| INVUI["📦 Inventory View<br/>Full list + stock levels"]
        INVUI -.->|"back"| MGRUI

        MGRUI -->|"4"| S1["🔎 Choose Search Type<br/>Date or Customer Name"]
        S1 --> S2["🔎 Enter Value<br/>→ Show Matching Sales"]
        S2 -.->|"back"| MGRUI

        MGRUI -->|"5"| RT1["↩️ Enter Customer Name<br/>+ Medicine ID"]
        RT1 --> RT2["↩️ Enter Quantity<br/>to Return"]
        RT2 -.->|"back"| MGRUI

        MGRUI -->|"6"| DASHUI["📊 Dashboard<br/>Best Seller, Top Customer,<br/>Today/Month Sales, Stock"]
        DASHUI -.->|"back"| MGRUI
    end
    LOGINUI -->|"Wrong creds"| MAINUI
    MGRUI -->|"7"| MAINUI

    style START fill:#90EE90,stroke:#000,stroke-width:2px
    style MAINUI fill:#87CEEB,stroke:#000,stroke-width:3px
    style CUST_FLOW fill:#FFFBEA,stroke:#DAA520,stroke-width:2px
    style MGR_FLOW fill:#EAF4FF,stroke:#4682B4,stroke-width:2px
    style CUSTUI fill:#FFD700,stroke:#000,stroke-width:2px
    style LOGINUI fill:#FFB6C6,stroke:#000,stroke-width:2px
    style MGRUI fill:#87CEEB,stroke:#000,stroke-width:2px
    style EXITUI fill:#FFB6C6,stroke:#000,stroke-width:2px
    style RECEIPTUI fill:#00CED1,stroke:#000,stroke-width:2px
    style MOREUI fill:#FFA500,stroke:#000,stroke-width:2px
```

---

## 🎯 System Summary

| Component | Count | Purpose |
|-----------|-------|---------|
| **Data Structures** | 4 | Medicine, CartItem, Member, SaleRecord |
| **Main Functions** | 26+ | Core logic & operations |
| **Menu Levels** | 3 | Main, Customer, Manager |
| **File Types** | 7 | Storage & persistence |
| **Max Capacity** | - | 40 medicines, 10 members, 20 cart, 200 customers |
| **Discount Types** | 2 | Membership (5%), Bulk (10%) |
| **Payment Methods** | 3 | Cash, Card, Mobile Banking |
| **Search Types** | 3 | By ID, By Name, By Date/Customer |

---

**Last Updated**: 2026-08-29  
**System Status**: ✅ Fully Functional  
**Architecture**: Modular with clear separation of concerns

