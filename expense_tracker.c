/* Personal Expense Tracker - Team Phoenix */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define FILE_NAME "expenses.csv"
#define S 64

typedef struct { int id, income; char date[16], cat[S], note[S]; double amt; } Tx;
typedef struct { Tx *v; int n, cap, next_id; double budget; } Book;

/* Input helpers: validate and re-prompt until the input is correct */
static void ask(const char *p, char *b, int size) {
    printf("%s", p); if (!fgets(b, size, stdin)) exit(0);
    b[strcspn(b, "\r\n")] = 0;
}
static double ask_num(const char *p, double lo, double hi, int whole) {
    char b[S], *e; double v;
    for (;;) {
        ask(p, b, S); v = strtod(b, &e);
        if (*b && !*e && v >= lo && v <= hi && (!whole || v == (long)v)) return v;
        printf("Invalid input. Enter a %snumber between %g and %g.\n", whole ? "whole " : "", lo, hi);
    }
}
static int valid_date(const char *d) {
    int y, m, day, n = 0;
    return sscanf(d, "%4d-%2d-%2d%n", &y, &m, &day, &n) == 3 && n == 10 && !d[n] && m >= 1 && m <= 12 && day >= 1 && day <= 31;
}
static char *lower(char *d, const char *s) { int i = 0; for (; s[i]; i++) d[i] = (char)tolower((unsigned char)s[i]); d[i] = 0; return d; }
static void clean(char *s) { for (; *s; s++) if (*s == ',') *s = ' '; }   /* keep CSV columns aligned */
static const char *kind(const Tx *t) { return t->income ? "INCOME" : "EXPENSE"; }

static void push(Book *b, Tx t) {
    if (b->n == b->cap && !(b->v = realloc(b->v, sizeof(Tx) * (b->cap *= 2)))) { puts("Out of memory."); exit(1); }
    b->v[b->n++] = t;
    if (t.id >= b->next_id) b->next_id = t.id + 1;
}
static void save(const Book *b) {
    FILE *f = fopen(FILE_NAME, "w");
    if (!f) { puts("Could not save file."); return; }
    fprintf(f, "#BUDGET,%.2f\n", b->budget);
    for (int i = 0; i < b->n; i++)
        fprintf(f, "%d,%s,%s,%s,%.2f,%s\n", b->v[i].id, b->v[i].date, kind(&b->v[i]), b->v[i].cat, b->v[i].amt, b->v[i].note);
    fclose(f);
}
static void load(Book *b) {
    FILE *f = fopen(FILE_NAME, "r"); char line[256], type[8];
    if (!f) return;                                   /* first run: no file yet */
    while (fgets(line, sizeof line, f)) {
        Tx t = {0};
        if (!strncmp(line, "#BUDGET,", 8)) { b->budget = atof(line + 8); continue; }
        if (sscanf(line, "%d,%15[^,],%7[^,],%63[^,],%lf,%63[^\r\n]", &t.id, t.date, type, t.cat, &t.amt, t.note) < 5) continue;
        t.income = !strcmp(type, "INCOME"); push(b, t);
    }
    fclose(f);
}

static double total(const Book *b, int income, const char *month) {
    double s = 0;
    for (int i = 0; i < b->n; i++)
        if (b->v[i].income == income && (!month || !strncmp(b->v[i].date, month, 7))) s += b->v[i].amt;
    return s;
}
static void check_budget(const Book *b, const char *month) {
    if (b->budget <= 0) return;
    double spent = total(b, 0, month), r = spent / b->budget;
    printf("[Budget %.7s] Spent: %.2f / %.2f (%.1f%%)\n", month, spent, b->budget, r * 100);
    if (r >= 1) printf("ALERT: Monthly budget exceeded by %.2f!\n", spent - b->budget);
    else if (r >= 0.8) puts("WARNING: You have used 80% or more of your monthly budget.");
}
static void summary(const Book *b) {
    double inc = total(b, 1, NULL), spent = total(b, 0, NULL), top = 0;
    char x[S], y[S], top_name[S] = "";
    printf("\n=== Summary ===\nTotal Income : %.2f\nTotal Expense: %.2f\nNet Balance  : %.2f\n", inc, spent, inc - spent);
    if (b->budget > 0) printf("Monthly Budget: %.2f\n", b->budget);
    if (spent > 0) puts("\n=== Expense by Category ===");
    for (int i = 0; i < b->n; i++) {                  /* one line per distinct category */
        double sum = 0; int seen = 0;
        if (b->v[i].income) continue;
        for (int j = 0; j < b->n; j++)
            if (!b->v[j].income && !strcmp(lower(x, b->v[j].cat), lower(y, b->v[i].cat))) { sum += b->v[j].amt; if (j < i) seen = 1; }
        if (seen) continue;
        printf("%-14s: %9.2f (%5.1f%%)\n", b->v[i].cat, sum, sum / spent * 100);
        if (sum > top) { top = sum; strcpy(top_name, b->v[i].cat); }
    }
    if (top > 0) printf("Top Expense Category: %s (%.2f)\n", top_name, top);
}

static void header(void) { puts("\nID   | Date       | Type    | Category     |    Amount | Note\n-----+------------+---------+--------------+-----------+-----------"); }
static void row(const Tx *t) { printf("%-4d | %-10s | %-7s | %-12s | %9.2f | %s\n", t->id, t->date, kind(t), t->cat, t->amt, t->note); }
static void add(Book *b) {
    Tx t = {.id = b->next_id};
    t.income = ask_num("Type (1 = Expense, 2 = Income): ", 1, 2, 1) == 2;
    while (ask("Date (YYYY-MM-DD): ", t.date, sizeof t.date), !valid_date(t.date))
        puts("Invalid date. Use YYYY-MM-DD (e.g., 2026-11-27).");
    ask("Category (Food, Travel, Study...): ", t.cat, S);
    if (!*t.cat) strcpy(t.cat, "General");
    t.amt = ask_num("Amount: ", 0.01, 999999, 0);
    ask("Note (optional): ", t.note, S); clean(t.cat); clean(t.note);
    push(b, t); save(b);
    printf("Added #%d (%s) in [%s] for %.2f.\n", t.id, kind(&t), t.cat, t.amt);
    if (!t.income) check_budget(b, t.date);
}
static void list(const Book *b) {
    header(); for (int i = 0; i < b->n; i++) row(&b->v[i]);
    if (!b->n) puts("No transactions recorded yet.");
}
static void filter(const Book *b) {
    char q[S], x[S], y[S];
    int mode = (int)ask_num("Filter by (1 = Month YYYY-MM, 2 = Category): ", 1, 2, 1), hits = 0;
    double spent = 0, inc = 0;
    ask(mode == 1 ? "Enter month (YYYY-MM): " : "Enter category name: ", q, S);
    header();
    for (int i = 0; i < b->n; i++) {
        const Tx *t = &b->v[i];
        if (mode == 1 ? strncmp(t->date, q, strlen(q)) : !strstr(lower(x, t->cat), lower(y, q))) continue;
        row(t); hits++;
        if (t->income) inc += t->amt; else spent += t->amt;
    }
    printf("Matches: %d | Expenses: %.2f | Income: %.2f | Net: %.2f\n", hits, spent, inc, inc - spent);
}
static void del(Book *b) {
    int id = (int)ask_num("Transaction ID to delete: ", 1, 999999, 1), i = 0;
    while (i < b->n && b->v[i].id != id) i++;
    if (i == b->n) { printf("Transaction #%d not found.\n", id); return; }
    memmove(&b->v[i], &b->v[i + 1], sizeof(Tx) * (b->n - i - 1));   /* close the gap */
    b->n--; save(b);
    printf("Deleted transaction #%d.\n", id);
}

int main(void) {
    Book b = {malloc(sizeof(Tx) * 16), 0, 16, 1, 0};
    if (!b.v) return 1;
    load(&b);
    for (;;) {
        puts("\n========================================\n   PERSONAL EXPENSE TRACKER (HACKATHON)\n========================================\n"
             "1. Add Transaction\n2. View All Transactions\n3. Filter by Month or Category\n4. Summary & Category Analytics\n5. Set Monthly Budget\n6. Delete Transaction by ID\n0. Exit");
        switch ((int)ask_num("Choose an option: ", 0, 6, 1)) {
            case 1: add(&b); break;
            case 2: list(&b); break;
            case 3: filter(&b); break;
            case 4: summary(&b); break;
            case 5: b.budget = ask_num("Enter monthly budget (0 to disable): ", 0, 999999, 0); save(&b); printf("Monthly budget updated to %.2f.\n", b.budget); break;
            case 6: del(&b); break;
            case 0: save(&b); free(b.v); puts("Saved to " FILE_NAME ". Exiting."); return 0;
        }
    }
}
