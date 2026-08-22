# Pharmacy Management System v2

A terminal-based pharmacy management system written in C for City Pharmacy.

Version 2 adds expanded medicine categories, customer IDs, payment methods, receipt files, sales search, returns, and a manager dashboard.

## Requirements

- GCC or another C compiler
- A terminal that supports standard input and output

## Compile

Linux or macOS:

```bash
gcc pharmacy_v2.c -o pharmacy_v2
```

Windows with MinGW:

```powershell
gcc pharmacy_v2.c -o pharmacy_v2.exe
```

## Run

Linux or macOS:

```bash
./pharmacy_v2
```

Windows:

```powershell
.\pharmacy_v2.exe
```

Run the executable from the project directory so the program can find and update its data files.

## Main Menu

1. **Customer**
2. **Manager**
3. **Exit**

### Customer Features

- Display the medicine catalogue with ID, name, category, price, and stock.
- Search for a medicine by ID or exact name, without case sensitivity.
- Add up to 20 medicine lines to a purchase cart.
- Validate medicine IDs, quantities, and available stock.
- Apply membership and bulk discounts.
- Select Cash, Card, or Mobile Banking as the payment method.
- Print and save a receipt after a completed purchase.

### Manager Features

Manager access provides the following operations:

- Restock an existing medicine.
- Add a new medicine, up to 40 total medicines.
- View the current inventory.
- Search previous sales by date or customer name.
- Return previously purchased medicine and restock it.
- View a dashboard containing:
  - Best-selling medicine and units sold
  - Top customer and total spent
  - Today's sales
  - Current month's sales
  - Inventory stock snapshot
- Log out and return to the main menu.

## Default Manager Login

```text
Username: admin
Password: admin123
```

The login is stored in `manager.txt` as comma-separated `username,password` data. Update that file to change the credentials.

## Default Memberships

Membership numbers receive a 5% discount when they match a record in `membership.txt`.

| Membership Number | Member      |
| ----------------- | ----------- |
| `0111`            | Saad        |
| `0222`            | Mawa        |
| `0333`            | Abir        |
| `0444`            | Abrar Hasan |

Membership records use this format:

```text
membership_number,member_name
```

## Pricing Rules

- Membership discount: 5% of the subtotal.
- Bulk discount: 10% of the subtotal when the subtotal is greater than 5,000.
- VAT: 5% calculated after both discounts.
- Net payable: subtotal minus discounts plus VAT.

Both discounts may apply to the same purchase.

## Data Files

The program reads and writes these files in the working directory:

| File                        | Purpose                                                                                       |
| --------------------------- | --------------------------------------------------------------------------------------------- |
| `inventory.txt`             | Medicine ID, name, category, price, and stock. Created with the default catalogue if missing. |
| `membership.txt`            | Membership numbers and member names. Created with four default members if missing.            |
| `manager.txt`               | Manager login credentials. Created with the default login if missing.                         |
| `customer_counter.txt`      | Stores the next customer ID used for receipts.                                                |
| `sales.txt`                 | Per-medicine sales records used by sales search and the dashboard.                            |
| `returns.txt`               | Records processed medicine returns.                                                           |
| `Receipt_<customer_id>.txt` | Receipt generated for each completed purchase.                                                |

### Inventory Format

```text
id,name,category,price,stock
```

The included catalogue contains 20 medicines, including Napa, Ace, Seclo, Fexo, Zimax, ORS, and other common pharmacy products. The catalogue can be edited through the manager menu or by updating `inventory.txt` carefully.

## Notes

- Customer names are stored in `sales.txt` with spaces replaced by underscores so that comma-separated records can be parsed.
- Returns are matched by customer name and medicine ID. The program checks the total quantity previously sold for that combination.
- Prices are representative values in BDT and can be changed for the needs of the pharmacy.
- The program uses plain text files for persistence; keep backup copies before manually editing them.
