# MINI-HACKATHON
# 💰 Personal Expense Tracker

A lightweight, menu-driven **personal expense tracker written in C**, built as a mini hackathon project by **Team Phoenix**. Log your income and expenses, filter and analyse your spending, and get alerts when you approach your monthly budget. All data is saved automatically to a simple CSV file.

---

## ✨ Features

- **Add transactions**: record income or expenses with a date, category, amount and optional note
- **View all transactions**: neatly formatted table of everything you've recorded
- **Filter**: search by month (`YYYY-MM`) or by category (case-insensitive, partial match), with totals for the matches
- **Summary & analytics**: total income, total expense, net balance, per-category breakdown with percentages, and your top expense category
- **Monthly budget**: set a budget and get a **warning at 80%** usage and an **alert when exceeded**
- **Delete by ID**: remove any transaction
- **Persistent storage**: data is saved to `expenses.csv` and reloaded on the next run
- **Input validation**: every prompt re-asks until the input is valid (dates, numbers, ranges)

---

## 🛠️ Requirements

- A C compiler (GCC, Clang, MinGW, etc.)
- Standard C library only, with no external dependencies

---

## 🚀 Getting Started

### Compile

```bash
gcc expense_tracker.c -o expense_tracker
```

### Run

```bash
./expense_tracker        # Linux / macOS
expense_tracker.exe      # Windows
```

---

## 📋 Menu Options

```
========================================
   PERSONAL EXPENSE TRACKER (HACKATHON)
========================================
1. Add Transaction
2. View All Transactions
3. Filter by Month or Category
4. Summary & Category Analytics
5. Set Monthly Budget
6. Delete Transaction by ID
0. Exit
```

| Option | What it does |
|--------|--------------|
| 1 | Add an expense or income. Category defaults to `General` if left blank. After an expense, the budget status for that month is shown. |
| 2 | Lists all transactions in a table. |
| 3 | Filter by month (`2026-11`) or category (`food`) and see matches, expenses, income and net. |
| 4 | Shows totals, net balance, expense breakdown by category and the top category. |
| 5 | Set a monthly budget (enter `0` to disable budget alerts). |
| 6 | Delete a transaction by its ID. |
| 0 | Save and exit. |

---

## 🧪 Example Session

```
Choose an option: 1
Type (1 = Expense, 2 = Income): 1
Date (YYYY-MM-DD): 2026-11-27
Category (Food, Travel, Study...): Food
Amount: 250
Note (optional): Lunch with friends
Added #1 (EXPENSE) in [Food] for 250.00.
[Budget 2026-11] Spent: 250.00 / 1000.00 (25.0%)
```

---

## 📁 Data Format

Transactions are stored in `expenses.csv` in the same folder as the program. The first line holds the budget, followed by one transaction per line:

```
#BUDGET,1000.00
1,2026-11-27,EXPENSE,Food,250.00,Lunch with friends
2,2026-11-28,INCOME,Allowance,5000.00,Monthly allowance
```

Columns: `id, date, type, category, amount, note`

> Commas typed into the category or note are replaced with spaces so the CSV columns never break.

---

## ⚙️ Implementation Notes

- **Dynamic memory**: transactions live in a heap-allocated array that doubles in size when full (`realloc`).
- **Structs**: `Tx` represents a single transaction and `Book` holds the whole ledger plus the budget.
- **Validation helpers**: `ask()` and `ask_num()` read input safely with `fgets` and `strtod`, re-prompting on invalid values; `valid_date()` checks the `YYYY-MM-DD` format.
- **Case-insensitive categories**: `Food` and `food` are grouped together in the summary.
- **Auto-save**: the file is saved after every add, delete and budget change.

---

## 📏 Limits

- Amount: `0.01` to `999999`
- Monthly budget: `0` to `999999`
- Category and note: up to 63 characters each
- Dates must be entered as `YYYY-MM-DD`

---

## 🔮 Future Improvements

- Edit existing transactions
- Per-category budgets
- Export monthly reports
- Stricter date validation (days per month, leap years)
- Sorting by date or amount

---

## 👥 Team

**Team Phoenix**: add your team member names here.

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).
