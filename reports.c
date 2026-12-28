#include "budget.h"

/* FACILITY 2: Check savings goal */
void check_savings_goal(void) {

    auto double spent = get_total();
    auto double avg_day = 0.0;
    auto double proj_spend;
    auto double proj_save;

    if (g_budget.days_done > 0) {
        avg_day = spent / g_budget.days_done;
    }

    proj_spend = avg_day * g_budget.days_total;
    proj_save = g_budget.limit - proj_spend;

    printf("\n====================================\n");
    printf("          SAVINGS GOAL CHECK\n");
    printf("====================================\n");

    printf("Total amount spent       : Rs. %.2f\n", spent);
    printf("Average daily spending   : Rs. %.2f\n", avg_day);
    printf("Expected monthly spending: Rs. %.2f\n", proj_spend);
    printf("Expected monthly savings : Rs. %.2f\n", proj_save);
    printf("Your savings target      : Rs. %.2f\n", g_budget.goal);

    printf("------------------------------------\n");

    if (spent > g_budget.limit) {
        printf("WARNING: Your current spending has exceeded your budget!\n");
    }
    else {
        printf("Remaining budget: Rs. %.2f\n",
               g_budget.limit - spent);
    }

    if (proj_save >= g_budget.goal) {
        printf("\nStatus: You are ON TRACK with your savings goal!\n");
        printf("Expected extra savings: Rs. %.2f\n",
               proj_save - g_budget.goal);
    }
    else {
        printf("\nStatus: Your savings are BEHIND the target.\n");
        printf("Amount to improve: Rs. %.2f\n",
               g_budget.goal - proj_save);
    }
}


/* FACILITY 5: Find missing payment references */
void leakage_check(void) {

    register int i;

    int cash_miss = 0;
    int card_miss = 0;
    int upi_miss = 0;

    for (i = 0; i < g_count; i++) {

        if (g_exp[i].has_ref == 0) {

            if (g_exp[i].mode == MODE_CASH)
                cash_miss++;

            else if (g_exp[i].mode == MODE_CARD)
                card_miss++;

            else if (g_exp[i].mode == MODE_UPI)
                upi_miss++;
        }
    }

    printf("\n====================================\n");
    printf("       PAYMENT DETAILS CHECK\n");
    printf("====================================\n");

    printf("Cash entries without notes : %d\n", cash_miss);
    printf("Card entries without digits: %d\n", card_miss);
    printf("UPI entries without ID     : %d\n", upi_miss);

    printf("------------------------------------\n");

    if (cash_miss + card_miss + upi_miss == 0) {
        printf("All payment entries have reference details!\n");
    }
    else {
        printf("Some payment entries are missing reference details.\n");
    }
}


/* FACILITY 6: Category-wise expense report */
void category_report(void) {

    static int runs = 0;

    double totals[MAX_CAT] = {0};
    int i;

    runs++;

    for (i = 0; i < g_count; i++) {

        if (g_exp[i].cat >= 0 &&
            g_exp[i].cat < MAX_CAT) {

            totals[g_exp[i].cat] += g_exp[i].amt;
        }
    }

    printf("\n====================================\n");
    printf("        MONTHLY EXPENSE REPORT\n");
    printf("        Report Number: %d\n", runs);
    printf("====================================\n");

    for (i = 0; i < MAX_CAT; i++) {

        printf("%-15s : Rs. %.2f\n",
               g_cat_names[i], totals[i]);
    }

    printf("------------------------------------\n");
    printf("Total Spending : Rs. %.2f\n", get_total());
}


/* FACILITY 7: What-if budget shift simulator */
void simulate_shift(void) {

    double totals[MAX_CAT] = {0};

    int i, from_c, to_c;
    double shift;

    for (i = 0; i < g_count; i++) {

        if (g_exp[i].cat >= 0 &&
            g_exp[i].cat < MAX_CAT) {

            totals[g_exp[i].cat] += g_exp[i].amt;
        }
    }

    printf("\n====================================\n");
    printf("       CATEGORY SHIFT SIMULATOR\n");
    printf("====================================\n");

    printf("Preview how an amount can be moved between categories.\n");
    printf("This is only a simulation. Saved records will not change.\n");

    print_categories();

    if (!read_int("Select the category to move money FROM: ",
                  &from_c)) {
        return;
    }

    if (!read_int("Select the category to move money TO: ",
                  &to_c)) {
        return;
    }

    if (!read_double("Enter the amount to move (Rs.): ",
                     &shift)) {
        return;
    }

    if (from_c < 0 || from_c >= MAX_CAT ||
        to_c < 0 || to_c >= MAX_CAT) {

        printf("Please select valid categories between 0 and 5.\n");
        return;
    }

    if (from_c == to_c) {
        printf("Please select two different categories.\n");
        return;
    }

    if (shift < 0 || shift > totals[from_c]) {
        printf("Enter a valid amount not exceeding Rs. %.2f.\n",
               totals[from_c]);
        return;
    }

    printf("\n----------- SHIFT PREVIEW -----------\n");

    printf("%s: Rs. %.2f -> Rs. %.2f\n",
           g_cat_names[from_c],
           totals[from_c],
           totals[from_c] - shift);

    printf("%s: Rs. %.2f -> Rs. %.2f\n",
           g_cat_names[to_c],
           totals[to_c],
           totals[to_c] + shift);

    printf("------------------------------------\n");
    printf("Preview completed. No saved data was changed.\n");
}
