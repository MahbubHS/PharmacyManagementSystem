# Pharmacy Management System

A terminal-based pharmacy management system written in C.

## Files

| File         | Description                                                                                              |
| ------------ | -------------------------------------------------------------------------------------------------------- |
| `pharmacy.c` | Complete pharmacy system: menus, inventory, purchases, reports, returns, login, receipts, and dashboard. |

## How to Compile

```bash
gcc pharmacy.c -o pharmacy
```

## How to Run

Linux or macOS:

```bash
./pharmacy
```

Windows, after compiling with GCC or MinGW:

```powershell
pharmacy.exe
```

## First-Run Behavior

On first run, the program automatically creates these data files if they do not already exist:

- `medicines.txt`: Pre-loaded with 20 common Bangladeshi OTC medicines.
- `membership.txt`: Pre-loaded members including Saad, Mawa, Abir, and Abrar Hasan.
- `manager.txt`: Default manager login with username `admin` and password `admin123`.
- `invoice_counter.txt`: Invoice numbering starts at `1001`.

As the program is used, it will also create:

- `sales.txt`: Per-medicine line items for every sale, used for reports.
- `invoices.txt`: Per-invoice summaries, used for reports.
- `returns.txt`: Log of processed returns.
- `Receipt_<invoice_no>.txt`: One receipt file per completed purchase.

## Default Manager Login

```text
Username: admin
Password: admin123
```

Change or add accounts by editing `manager.txt`. Use one `username|password` entry per line.

## Membership Numbers

Membership holders receive a 5% discount when their membership number and name match.

| Membership Number | Member      |
| ----------------- | ----------- |
| `1001`            | Saad        |
| `1002`            | Mawa        |
| `1003`            | Abir        |
| `1004`            | Abrar Hasan |

Memberships can be edited in `membership.txt` using one `membershipNo|Name` entry per line.

## Main Menu

1. **Customer**: No login required; opens the customer menu.
2. **Manager**: Requires login and unlocks reports and inventory management.
3. **Exit**

## Customer Menu

1. Display medicines.
2. Search medicine by ID or name.
3. Purchase medicine using a cart, membership discount, bulk discount, VAT, and a payment method. The purchase generates a receipt and updates inventory.
4. Return to the main menu.

## Manager Menu

Available after a successful manager login:

1. View the top-selling medicine.
2. View the top customer.
3. View today's sales.
4. View monthly sales.
5. Restock medicine.
6. Add a new medicine.
7. View inventory.
8. Search previous sales by date or customer name.
9. Return medicine, restock inventory, and log the return.
10. View the ASCII dashboard with a stock overview and today's snapshot.
11. Log out.

## Notes

- Medicine prices are representative retail prices in BDT for commonly used medicines sold in Bangladeshi pharmacies, such as Napa, Ace, Seclo, Fexo, Zimax, and ORS. Adjust them freely in `medicines.txt`.
- The discount rule applies a 5% membership discount when the membership number matches, plus a 10% bulk discount when the subtotal exceeds 5,000 BDT. Both discounts can be applied together.
- VAT of 5% is calculated after discounts are applied.
- Input validation handles invalid medicine IDs, invalid or negative quantities, quantities exceeding available stock, empty customer names, and invalid menu choices.
