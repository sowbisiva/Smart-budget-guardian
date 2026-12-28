#ifndef BUDGET_H
#define BUDGET_H

#include <stdio.h>
#include <string.h>

#define MAX_EXP 100
#define MAX_CAT 6

#define MODE_CASH 1
#define MODE_CARD 2
#define MODE_UPI 3

/* UNION: Stores one payment detail at a time */
union PayDetail {
    char note[25];
    char last4[25];
    char upi_id[25];
};

/* STRUCTURE: Expense details */
struct Expense {
    int id;
    int cat;
    int day;
    double amt;
    int mode;
    int has_ref;
    union PayDetail detail;
};

/* STRUCTURE: Monthly budget details */
struct Budget {
    double limit;
    double goal;
    int days_done;
    int days_total;
};

/* EXTERN: Shared globals defined in main.c */
extern struct Budget g_budget;
extern int g_count;
extern struct Expense g_exp[MAX_EXP];
extern char g_cat_names[MAX_CAT][15];

/* main.c */
void setup_budget(void);
void setup_categories(void);

/* input_helpers.c */
void clear_input_line(void);
int read_int(const char *prompt, int *out);
int read_double(const char *prompt, double *out);
const char *get_mode_name(int mode);
void print_categories(void);
void demo_union_memory(void);

/* expenses.c */
void add_expense(void);
double get_total(void);
void search_category(int c);
void sort_expenses(void);

/* reports.c */
void check_savings_goal(void);
void leakage_check(void);
void category_report(void);
void simulate_shift(void);

/* storage.c */
void save_data(void);
int load_data(void);

#endif
