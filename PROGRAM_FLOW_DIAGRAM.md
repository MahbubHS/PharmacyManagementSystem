# Pharmacy Management System - Program Flow Diagram

## Interactive System Architecture

```mermaid
graph TD
    START([System Start]) --> LOAD["⚙️ Initialize<br/>Load: medicines<br/>members<br/>manager creds"]
    LOAD --> MAIN["🏪 MAIN MENU"]
    
    MAIN -->|1| CUST["👥 CUSTOMER INTERFACE"]
    MAIN -->|2| MGR["👨‍💼 MANAGER INTERFACE"]
    MAIN -->|3| EXIT["❌ Exit Program<br/>Save all data"]
    
    EXIT --> END([Program Ends])
    
    style START fill:#90EE90
    style END fill:#FFB6C6
    style MAIN fill:#87CEEB,stroke:#000,stroke-width:3px
    style CUST fill:#FFD700,stroke:#000,stroke-width:2px
    style MGR fill:#87CEEB,stroke:#000,stroke-width:2px
```

---

## Customer Flow - Detailed

```mermaid
graph TD
    CUST["👥 CUSTOMER ENTRY"]
    
    CUST --> P1["Enter Customer Name"]
    P1 --> P2["Enter Membership No<br/>or 0 for none"]
    P2 --> CHECK["✓ Verify Membership"]
    
    CHECK -->|Member Found| MEMBEROK["✅ 5% Discount Applied<br/>Welcome back, [Name]!"]
    CHECK -->|Not Member| NOMEMBER["❌ No membership<br/>Standard pricing"]
    
    MEMBEROK --> SHOP["🛍️ Shopping Loop"]
    NOMEMBER --> SHOP
    
    SHOP --> S1["Display Medicines<br/>ID | Name | Category | Price | Stock"]
    S1 --> S2["Enter Medicine ID"]
    S2 --> S3["Search in Inventory"]
    S3 -->|Found| S4["Enter Quantity"]
    S3 -->|Not Found| ERR1["❌ Invalid ID<br/>Try again"]
    
    ERR1 --> S2
    
    S4 --> VALIDATE["Validate Quantity"]
    VALIDATE -->|Invalid| ERR2["❌ Check stock<br/>or enter positive qty"]
    VALIDATE -->|Valid| ADD["✅ Add to Cart<br/>Deduct from Stock"]
    
    ERR2 --> S4
    
    ADD --> MOREBUY["Buy More?"]
    MOREBUY -->|Yes| S2
    MOREBUY -->|No| BILL["📋 Generate Bill"]
    
    BILL --> B1["Calculate Subtotal"]
    B1 --> B2["Apply Discounts:<br/>Membership 5%<br/>Bulk 10% if >5000"]
    B2 --> B3["Calculate VAT 5%"]
    B3 --> B4["Net Payable =<br/>Subtotal - Discount + VAT"]
    
    B4 --> B5["Select Payment Method<br/>Cash | Card | Check"]
    B5 --> DISPLAY["🧾 Display Receipt<br/>Print to Console"]
    
    DISPLAY --> SAVE["💾 Save Receipt<br/>to receipt file"]
    SAVE --> LOG["📝 Log Sale<br/>to sales.txt"]
    
    LOG --> UPDATEINV["🔄 Update Inventory"]
    UPDATEINV --> CUSTSUCCESS["✅ Purchase Complete"]
    
    CUSTSUCCESS --> CUSTEND["Return to Main Menu"]
    
    style CUST fill:#FFD700,stroke:#000,stroke-width:2px
    style SHOP fill:#FF69B4,stroke:#000,stroke-width:2px
    style BILL fill:#00CED1,stroke:#000,stroke-width:2px
    style MEMBEROK fill:#90EE90
    style NOMEMBER fill:#FFB6C6
    style ERR1 fill:#FF4500
    style ERR2 fill:#FF4500
    style CUSTSUCCESS fill:#90EE90
```

---

## Manager Flow - Detailed

```mermaid
graph TD
    MGR["👨‍💼 MANAGER ENTRY"]
    
    MGR --> AUTH["🔐 Manager Authentication"]
    AUTH --> LOGIN["Enter Username & Password"]
    LOGIN --> AUTHCHECK["Compare with manager.txt"]
    
    AUTHCHECK -->|Credentials Match| AUTOK["✅ Login Successful"]
    AUTHCHECK -->|Invalid| AUTHFAIL["❌ Login Failed<br/>Try again or Exit"]
    
    AUTHFAIL --> MGRMENU{Return?}
    MGRMENU -->|Try Again| LOGIN
    MGRMENU -->|Exit| MGREND["Return to Main Menu"]
    
    AUTOK --> MGRMENU2["📊 MANAGER DASHBOARD"]
    
    MGRMENU2 --> CHOICE{Choose<br/>Operation}
    
    CHOICE -->|Dashboard| M1["📈 View Dashboard"]
    CHOICE -->|Inventory| M2["📦 View Inventory"]
    CHOICE -->|Search Sales| M3["🔍 Search Sales"]
    CHOICE -->|Restock| M4["📥 Restock Medicine"]
    CHOICE -->|Add Medicine| M5["➕ Add New Medicine"]
    CHOICE -->|Process Return| M6["↩️ Process Returns"]
    
    M1 --> D1["Aggregate Sales Data"]
    D1 --> D2["Find Best-Selling Item"]
    D2 --> D3["Find Top Customer"]
    D3 --> D4["Calculate Today's Sales"]
    D4 --> D5["Calculate Month Sales"]
    D5 --> D6["Display All Analytics"]
    D6 --> DASHEND["Return to Menu"]
    
    M3 --> SE1["Select Search Type"]
    SE1 -->|By Date| SE2["Enter Date DD-MM-YYYY"]
    SE1 -->|By Customer| SE3["Enter Customer Name"]
    SE2 --> SE4["Read sales.txt<br/>Match exact date"]
    SE3 --> SE5["Read sales.txt<br/>Partial name match"]
    SE4 --> SE6["Display Matching Records"]
    SE5 --> SE6
    SE6 --> SEARCHEND["Return to Menu"]
    
    M4 --> R1["Enter Medicine ID"]
    R1 --> R2["Search in Inventory"]
    R2 -->|Found| R3["Enter Quantity to Add"]
    R2 -->|Not Found| RERR["❌ Medicine not found"]
    RERR --> R1
    R3 --> R4["Add to Stock"]
    R4 --> R5["💾 Save Updated Inventory"]
    R5 --> RESTOCKEND["✅ Restock Complete"]
    
    M5 --> A1["Enter Medicine ID"]
    A1 --> A2["Check if ID exists"]
    A2 -->|Exists| AERR["❌ ID already used"]
    A2 -->|New| A3["Enter Name, Category,<br/>Price, Stock"]
    AERR --> A1
    A3 --> A4["Create Medicine struct"]
    A4 --> A5["Add to inventory array"]
    A5 --> A6["💾 Save Updated Inventory"]
    A6 --> ADDEND["✅ Medicine Added"]
    
    M6 --> RT1["Enter Sale Record ID"]
    RT1 --> RT2["Search in sales.txt"]
    RT2 -->|Found| RT3["Enter Return Reason"]
    RT2 -->|Not Found| RTERR["❌ Record not found"]
    RTERR --> RT1
    RT3 --> RT4["Remove from Sales Log"]
    RT4 --> RT5["Restore to Inventory"]
    RT5 --> RT6["💾 Update Files"]
    RT6 --> RETURNEND["✅ Return Processed"]
    
    MGREND --> MGRCOMPLETE["Manager Session End"]
    DASHEND --> MGRCOMPLETE
    SEARCHEND --> MGRCOMPLETE
    RESTOCKEND --> MGRCOMPLETE
    ADDEND --> MGRCOMPLETE
    RETURNEND --> MGRCOMPLETE
    
    style MGR fill:#87CEEB,stroke:#000,stroke-width:2px
    style AUTH fill:#FFB6C6,stroke:#000,stroke-width:2px
    style AUTOK fill:#90EE90
    style AUTHFAIL fill:#FF4500
    style MGRMENU2 fill:#87CEEB,stroke:#000,stroke-width:2px
    style CHOICE fill:#FFA500,stroke:#000,stroke-width:2px
    style MGRCOMPLETE fill:#90EE90
```

---

## Data Flow & File Operations

```mermaid
graph TD
    USERINPUT["👤 User Input<br/>Console stdin"]
    DATAFILES["💾 Data Files<br/>on Disk"]
    
    USERINPUT --> MEMORY["🧠 In-Memory Arrays<br/>medicines[], cart[], members[]"]
    DATAFILES --> MEMORY
    
    MEMORY --> FUNCTIONS["⚙️ Core Functions<br/>Search, Calculate, Validate"]
    
    FUNCTIONS --> CONSOLE["🖥️ Console Output<br/>Menus, Receipts, Reports"]
    FUNCTIONS --> MEMORY
    
    MEMORY --> SAVEDFILES["💾 Persisted Files<br/>inventory.txt, sales.txt, receipt.txt"]
    SAVEDFILES --> DATAFILES
    
    style USERINPUT fill:#FFD700
    style MEMORY fill:#87CEEB,stroke:#000,stroke-width:2px
    style FUNCTIONS fill:#FFA500,stroke:#000,stroke-width:2px
    style CONSOLE fill:#90EE90
    style SAVEDFILES fill:#FFB6C6
    style DATAFILES fill:#E6E6FA
```

---

## Database Schema - File Format

```mermaid
graph TD
    subgraph INV["inventory.txt"]
        IV["ID,Name,Category,Price,Stock<br/>101,Napa,Painkiller,1.20,300<br/>102,Napa_Extra,Painkiller,1.50,250"]
    end
    
    subgraph MEM["membership.txt"]
        M["MemberNo,Name<br/>0111,Saad<br/>0222,Mawa"]
    end
    
    subgraph MGR["manager.txt"]
        MG["Username,Password<br/>admin,123456<br/>staff,pass"]
    end
    
    subgraph SAL["sales.txt"]
        SA["ID,Name,Qty,Price,Total,Customer,MemberNo,Date<br/>101,Napa,2,1.20,2.40,Saad,0111,29-08-2026"]
    end
    
    subgraph REC["receipt_*.txt"]
        R["Receipt: Items, Subtotal<br/>Discount, VAT, Total"]
    end
    
    INV --> OPS1["Display Medicines"]
    MEM --> OPS2["Verify Membership"]
    MGR --> OPS3["Authenticate Manager"]
    SAL --> OPS4["Search & Analytics"]
    REC --> OPS5["Customer Records"]
    
    style IV fill:#FFE4B5
    style M fill:#FFE4B5
    style MG fill:#FFE4B5
    style SA fill:#FFE4B5
    style R fill:#FFE4B5
```

---

## Key Functions Call Hierarchy

```mermaid
graph TD
    MAIN["main()"]
    
    MAIN --> INIT["Initialization"]
    INIT --> LOAD1["loadInventory()"]
    INIT --> LOAD2["loadMembers()"]
    
    MAIN --> MENU["Main Menu Loop"]
    
    MENU -->|Customer| CUST_FUNC["purchaseMedicine()"]
    MENU -->|Manager| MGR_FUNC["managerLogin()"]
    
    CUST_FUNC --> CF1A["searchMedicineByID()"]
    CUST_FUNC --> CF1B["searchMedicineByName()"]
    CUST_FUNC --> CF2["checkMembership()"]
    CUST_FUNC --> CF3["generateBill()"]
    
    CF3 --> CF3A["calculateDiscounts()"]
    CF3 --> CF3B["saveReceipt()"]
    CF3 --> CF3C["logSale()"]
    CF3C --> CF3C1["underscoresToSpaces()"]
    
    MGR_FUNC --> MF1["showDashboard()"]
    MGR_FUNC --> MF2["searchPreviousSales()"]
    
    MF1 --> MF1A["readSaleRecord()"]
    MF2 --> MF2A["readSaleRecord()"]
    
    MGR_FUNC --> MF3["restockMedicine()"]
    MGR_FUNC --> MF4["addNewMedicine()"]
    MGR_FUNC --> MF5["processReturn()"]
    
    CF1A --> UTIL["Utility Functions"]
    MF3 --> UTIL
    
    UTIL --> FILES["File I/O<br/>saveInventory()"]
    
    style MAIN fill:#90EE90,stroke:#000,stroke-width:2px
    style CUST_FUNC fill:#FFD700,stroke:#000,stroke-width:2px
    style MGR_FUNC fill:#87CEEB,stroke:#000,stroke-width:2px
    style CF3 fill:#FFA500,stroke:#000,stroke-width:2px
    style UTIL fill:#E6E6FA
    style FILES fill:#FFB6C6
```

---

## State Transitions - Cart to Bill

```mermaid
stateDiagram-v2
    [*] --> Empty: Customer Enters<br/>Purchase Flow
    
    Empty --> Adding: Add Item<br/>✓ Validation Passed
    Empty --> Error: Invalid Item ID<br/>or Quantity
    
    Error --> Empty: Try Again
    
    Adding --> InCart: Item Added<br/>Stock Deducted
    
    InCart --> Adding: Buy More?<br/>YES
    InCart --> Checkout: Buy More?<br/>NO
    
    Checkout --> Discount: Apply Discount<br/>Check Membership<br/>Check Bulk
    
    Discount --> VAT: Calculate VAT
    
    VAT --> Final: Net Payable<br/>= Subtotal - Disc + VAT
    
    Final --> Payment: Select Payment<br/>Cash/Card/Check
    
    Payment --> Receipt: Generate Receipt
    
    Receipt --> Saved: Save Files<br/>inventory.txt<br/>sales.txt<br/>receipt_*.txt
    
    Saved --> Complete: ✅ Purchase<br/>Complete
    
    Complete --> [*]
    
    note right of Adding
        Validation:
        - Medicine exists?
        - Qty positive?
        - Stock available?
    end note
    
    note right of Discount
        Membership: 5%
        Bulk (>5000): 10%
    end note
    
    note right of Final
        Formula:
        Net = (Sub - Disc) + VAT
        VAT = 5% of (Sub - Disc)
    end note
```

---

## Error Handling Flow

```mermaid
graph TD
    USER["User Input"]
    
    USER --> ERR1{Input<br/>Valid?}
    ERR1 -->|No| E1["scanf/fgets<br/>failed"]
    ERR1 -->|Yes| ERR2
    
    E1 --> FLUSH["flushInput()"]
    FLUSH --> RETRY1["Display Error<br/>Retry Prompt"]
    RETRY1 --> USER
    
    ERR2{Business<br/>Logic<br/>Valid?}
    
    ERR2 -->|ID Not Found| E2["searchMedicineByID()<br/>returns -1"]
    ERR2 -->|Qty Exceeds Stock| E3["qty > medicines[i].stock"]
    ERR2 -->|Member Not Found| E4["checkMembership()<br/>returns 0"]
    ERR2 -->|File Missing| E5["fopen returns NULL"]
    
    E2 --> MSG1["❌ Invalid Medicine ID"]
    E3 --> MSG2["❌ Qty exceeds stock"]
    E4 --> MSG3["❌ Member not found"]
    E5 --> MSG4["❌ Data file missing"]
    
    MSG1 --> RETRY2["Continue Loop"]
    MSG2 --> RETRY2
    MSG3 --> CONTINUE["Continue Program"]
    MSG4 --> RECOVER["Try Default Data"]
    
    RETRY2 --> USER
    CONTINUE --> PROCEED["Next Step"]
    
    style E1 fill:#FF4500
    style E2 fill:#FF4500
    style E3 fill:#FF4500
    style E4 fill:#FFB6C6
    style E5 fill:#FF6347
    style RETRY2 fill:#FFD700
```

---

## Complete System Lifecycle

```mermaid
graph TD
    A["🚀 Program Start"]
    B["Load Data Files"]
    C["Initialize Arrays<br/>in Memory"]
    D["Display Main Menu"]
    E{User Choice}
    
    A --> B
    B --> C
    C --> D
    D --> E
    
    E -->|1: Customer| F["Customer Interface"]
    E -->|2: Manager| G["Manager Interface"]
    E -->|3: Exit| H["Save All Data"]
    
    F --> F1["Browse/Search<br/>Medicines"]
    F1 --> F2["Add Items<br/>to Cart"]
    F2 --> F3{Continue<br/>Shopping?}
    F3 -->|Yes| F1
    F3 -->|No| F4["Checkout & Bill"]
    F4 --> F5["Save Receipt<br/>& Log Sale"]
    F5 --> F6["Update Inventory<br/>File"]
    F6 --> F7["Return to Main Menu"]
    F7 --> E
    
    G --> G1["Login<br/>Verify Creds"]
    G1 --> G2{Auth<br/>Success?}
    G2 -->|No| G3["Retry or Return"]
    G3 --> D
    G2 -->|Yes| G4["Manager Menu"]
    G4 --> G5{Choose<br/>Operation}
    G5 -->|Dashboard| G6["Display Analytics"]
    G5 -->|Search| G7["Query Sales"]
    G5 -->|Restock| G8["Add Stock"]
    G5 -->|Add Med| G9["Create Medicine"]
    G5 -->|Return| G10["Process Return"]
    G6 --> G11["Update Inventory"]
    G7 --> G11
    G8 --> G11
    G9 --> G11
    G10 --> G11
    G11 --> G12["Return to Main Menu"]
    G12 --> D
    
    H --> I["💾 Flush Buffers"]
    I --> J["Close All Files"]
    J --> K["Free Memory"]
    K --> L["🛑 Program End"]
    
    style A fill:#90EE90,stroke:#000,stroke-width:2px
    style L fill:#FFB6C6,stroke:#000,stroke-width:2px
    style D fill:#87CEEB,stroke:#000,stroke-width:3px
    style F fill:#FFD700,stroke:#000,stroke-width:2px
    style G fill:#87CEEB,stroke:#000,stroke-width:2px
    style F4 fill:#FFA500,stroke:#000,stroke-width:2px
    style G4 fill:#FFA500,stroke:#000,stroke-width:2px
```

---

## Array & Memory Structure

```mermaid
graph TD
    ARRAYS["In-Memory Arrays"]
    
    ARRAYS --> ARR1["medicines[40]<br/>Max: 40 items"]
    ARRAYS --> ARR2["cart[20]<br/>Max: 20 items"]
    ARRAYS --> ARR3["members[20]<br/>Max: 20 items"]
    
    ARR1 --> D1["Medicine {<br/>id, name,<br/>category,<br/>price, stock}"]
    ARR2 --> D2["CartItem {<br/>id, name,<br/>price, qty, total}"]
    ARR3 --> D3["Member {<br/>no, name}"]
    
    D1 --> F1["inventory.txt"]
    D2 --> F2["sales.txt"]
    D3 --> F3["membership.txt"]
    
    style ARRAYS fill:#87CEEB,stroke:#000,stroke-width:2px
    style ARR1 fill:#87CEEB
    style ARR2 fill:#FFD700
    style ARR3 fill:#90EE90
    style D1 fill:#E6E6FA
    style D2 fill:#E6E6FA
    style D3 fill:#E6E6FA
    style F1 fill:#FFB6C6
    style F2 fill:#FFB6C6
    style F3 fill:#FFB6C6
```

---

## Summary: Component Interaction

```mermaid
graph TD
    subgraph CORE["Core System"]
        UI["🎨 User Interface<br/>Menus & Prompts"]
        BIZ["💼 Business Logic<br/>Search, Calculate"]
        DATA["💾 Data Management<br/>Arrays & Files"]
    end
    
    subgraph ROLES["User Roles"]
        CUST["👥 Customer<br/>Browse & Buy"]
        MGR["👨‍💼 Manager<br/>Administer"]
    end
    
    UI --> BIZ
    BIZ --> DATA
    DATA --> UI
    
    CUST --> UI
    MGR --> UI
    
    FEATURES["✅ File Persistence<br/>✅ Input Validation<br/>✅ Membership System<br/>✅ Sales Analytics<br/>✅ Error Handling"]
    
    style UI fill:#87CEEB,stroke:#000,stroke-width:2px
    style BIZ fill:#FFA500,stroke:#000,stroke-width:2px
    style DATA fill:#FFB6C6,stroke:#000,stroke-width:2px
    style CUST fill:#FFD700,stroke:#000,stroke-width:2px
    style MGR fill:#90EE90,stroke:#000,stroke-width:2px
    style FEATURES fill:#E6E6FA,stroke:#000,stroke-width:2px
```

---
