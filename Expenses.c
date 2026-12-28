#include "budget.h"

/* FACILITY 1: Add a new expense */
void add_expense(void) {
    struct Expense *p;
    char ref[25];

    if (g_count >= MAX_EXP) {
        printf("\nExpense storage is full!\n");
        return;
    }

    p = &g_exp[g_count];

    p->id = g_count + 1;

    printf("\n====================================\n");
    printf("           ADD NEW EXPENSE\n");
    printf("====================================\n");

    printf("Enter the details of your purchase.\n");

    print_categories();

    if (!read_int("Select a category (0-5): ", &p->cat) ||
        p->cat < 0 || p->cat >= MAX_CAT) {

        printf("Invalid category! Select between 0 and 5.\n");
        return;
    }

    if (!read_int("On which day did you spend? (1-31): ",
                  &p->day) ||
        p->day < 1 || p->day > 31) {

        printf("Please enter a valid day.\n");
        return;
    }

    if (p->day > g_budget.days_total) {
        printf("The day cannot exceed the total days in your month.\n");
        return;
    }

    if (!read_double("How much did you spend? (Rs.): ",
                     &p->amt) ||
        p->amt < 0) {

        printf("Please enter a valid expense amount.\n");
        return;
    }

    printf("\nChoose your payment method:\n");
    printf("1. Cash\n");
    printf("2. Debit/Credit Card\n");
    printf("3. UPI\n");

    if (!read_int("Select payment method (1-3): ",
                  &p->mode) ||
        p->mode < MODE_CASH || p->mode > MODE_UPI) {

        printf("Invalid payment method!\n");
        return;
    }

    if (p->mode == MODE_CASH) {
        printf("Enter a short note (example: Canteen) or NONE: ");
    }
    else if (p->mode == MODE_CARD) {
        printf("Enter last 4 card digits or NONE: ");
    }
    else {
        printf("Enter UPI transaction reference or NONE: ");
    }

    if (scanf("%24s", ref) != 1) {
        strcpy(ref, "NONE");
        clear_input_line();
    }

    if (strcmp(ref, "NONE") == 0) {

        p->has_ref = 0;
        p->detail.note[0] = '\0';

    }
    else {

        p->has_ref = 1;

        if (p->mode == MODE_CASH)
            strcpy(p->detail.note, ref);

        else if (p->mode == MODE_CARD)
            strcpy(p->detail.last4, ref);

        else
            strcpy(p->detail.upi_id, ref);
    }

    g_count++;

    printf("\n====================================\n");
    printf("      EXPENSE ADDED SUCCESSFULLY!\n");
    printf("====================================\n");

    printf("Expense ID : %d\n", p->id);
    printf("Category   : %s\n", g_cat_names[p->cat]);
    printf("Amount     : Rs. %.2f\n", p->amt);
    printf("Payment    : %s\n", get_mode_name(p->mode));

    printf("------------------------------------\n");
}


/* Calculate total expenses */
double get_total(void) {

    auto double sum = 0.0;
    int i;

    for (i = 0; i < g_count; i++) {
        sum = sum + g_exp[i].amt;
    }

    return sum;
}


/* FACILITY 3: Search expenses by category */
void search_category(int c) {

    register int i;
    int found = 0;
    const char *ref_text;

    if (c < 0 || c >= MAX_CAT) {
        printf("Invalid category! Select between 0 and 5.\n");
        return;
    }

    printf("\n====================================\n");
    printf("       EXPENSES IN %s\n", g_cat_names[c]);
    printf("====================================\n");

    for (i = 0; i < g_count; i++) {

        if (g_exp[i].cat == c) {

            if (g_exp[i].has_ref == 0)
                ref_text = "None";

            else if (g_exp[i].mode == MODE_CASH)
                ref_text = g_exp[i].detail.note;

            else if (g_exp[i].mode == MODE_CARD)
                ref_text = g_exp[i].detail.last4;

            else
                ref_text = g_exp[i].detail.upi_id;

            printf("\nExpense ID : %d\n", g_exp[i].id);
            printf("Day        : %d\n", g_exp[i].day);
            printf("Amount     : Rs. %.2f\n", g_exp[i].amt);
            printf("Payment    : %s\n",
                   get_mode_name(g_exp[i].mode));
            printf("Reference  : %s\n", ref_text);

            found = 1;
        }
    }

    if (!found) {
        printf("No expenses found in this category.\n");
    }
}


/* FACILITY 4: Sort expenses from highest to lowest */
void sort_expenses(void) {

    register int i, j;
    struct Expense tmp;

    if (g_count == 0) {
        printf("\nNo expenses available to sort.\n");
        return;
    }

    for (i = 0; i < g_count - 1; i++) {

        for (j = i + 1; j < g_count; j++) {

            if (g_exp[j].amt > g_exp[i].amt) {

                tmp = g_exp[i];
                g_exp[i] = g_exp[j];
                g_exp[j] = tmp;
            }
        }
    }

    printf("\n====================================\n");
    printf("       EXPENSES: HIGHEST FIRST\n");
    printf("====================================\n");

    for (i = 0; i < g_count; i++) {

        printf("ID: %d | Category: %s | Amount: Rs. %.2f\n",
               g_exp[i].id,
               g_cat_names[g_exp[i].cat],
               g_exp[i].amt);
    }

    printf("\nExpenses sorted successfully!\n");
}