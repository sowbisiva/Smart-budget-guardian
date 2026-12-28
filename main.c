#include "budget.h"

/* Global budget definition */
struct Budget g_budget = {0.0, 0.0, 0, 0};

/* STATIC/SHARED: Maintains expense count within this program */
int g_count = 0;

struct Expense g_exp[MAX_EXP];
char g_cat_names[MAX_CAT][15];


/* STEP 1: Set up monthly budget */
void setup_budget(void) {

    printf("\n====================================\n");
    printf("         MONTHLY BUDGET SETUP\n");
    printf("====================================\n");

    printf("\nLet's create your monthly spending plan.\n");

    /* Monthly budget */
    do {
        if (!read_double("\nEnter your monthly budget (Rs.): ",
                         &g_budget.limit)) {
            continue;
        }

        if (g_budget.limit < 0)
            printf("Budget cannot be negative. Try again.\n");

    } while (g_budget.limit < 0);

    /* Savings goal */
    do {
        if (!read_double("Enter your savings target (Rs.): ",
                         &g_budget.goal)) {
            continue;
        }

        if (g_budget.goal < 0)
            printf("Savings target cannot be negative. Try again.\n");

    } while (g_budget.goal < 0);

    /* Total days */
    do {
        if (!read_int("Enter total days in this month (1-31): ",
                      &g_budget.days_total)) {
            continue;
        }

        if (g_budget.days_total < 1 ||
            g_budget.days_total > 31) {
            printf("Please enter a number between 1 and 31.\n");
        }

    } while (g_budget.days_total < 1 ||
             g_budget.days_total > 31);

    /* Days passed */
    do {
        if (!read_int("Enter how many days have passed: ",
                      &g_budget.days_done)) {
            continue;
        }

        if (g_budget.days_done < 0 ||
            g_budget.days_done > g_budget.days_total) {
            printf("Enter a valid number of days.\n");
        }

    } while (g_budget.days_done < 0 ||
             g_budget.days_done > g_budget.days_total);

    printf("\n------------------------------------\n");
    printf("       BUDGET SETUP COMPLETED!\n");
    printf("------------------------------------\n");

    printf("Monthly Budget : Rs. %.2f\n", g_budget.limit);
    printf("Savings Goal   : Rs. %.2f\n", g_budget.goal);

    printf("------------------------------------\n");
}


/* STEP 2: Set up expense categories */
void setup_categories(void) {
    int i;

    printf("\n====================================\n");
    printf("        EXPENSE CATEGORIES\n");
    printf("====================================\n");

    printf("Create six categories to organize your spending.\n");
    printf("Examples: Food, Travel, Shopping, Books.\n\n");

    for (i = 0; i < MAX_CAT; i++) {

        printf("Enter name for category %d: ", i);

        if (scanf("%14s", g_cat_names[i]) != 1) {
            strcpy(g_cat_names[i], "Category");
            clear_input_line();
        }
    }

    printf("\nAll categories have been created successfully!\n");
}


/* MAIN FUNCTION */
int main(void) {

    int ch = -1;
    int cat;

    printf("\n");
    printf("============================================\n");
    printf("             SMART BUDGET GUARDIAN\n");
    printf("        Personal Expense Tracker\n");
    printf("============================================\n");

    printf("\nWelcome!\n");

    printf("Manage your daily expenses and achieve\n");
    printf("your monthly savings goals easily.\n");

    /* Load existing data or create a new profile */
    if (load_data()) {

        printf("\nPrevious expense records loaded successfully!\n");
        printf("Your saved budget and categories are ready.\n");

    }
    else {

        printf("\nLet's create your budget profile first.\n");

        setup_budget();

        setup_categories();
    }

    /* Main menu */
    while (ch != 0) {

        printf("\n");
        printf("============================================\n");
        printf("                 MAIN MENU\n");
        printf("============================================\n");

        printf("\n1. Add New Expense\n");
        printf("   Record your daily spending.\n");

        printf("\n2. Check Savings Goal\n");
        printf("   Check whether you are saving enough.\n");

        printf("\n3. View Category Expenses\n");
        printf("   View spending under a selected category.\n");

        printf("\n4. Sort Expenses\n");
        printf("   Arrange expenses from highest to lowest.\n");

        printf("\n5. Missing Payment Details Check\n");
        printf("   Find missing payment reference details.\n");

        printf("\n6. Monthly Expense Report\n");
        printf("   View total spending in every category.\n");

        printf("\n7. Smart Budget Shift Simulator\n");
        printf("   Preview moving amounts between categories.\n");

        printf("\n8. Payment Memory Demonstration\n");
        printf("   Understand how union shared memory works.\n");

        printf("\n0. Save and Exit\n");
        printf("   Save all your records before closing.\n");

        printf("\n============================================\n");

        if (!read_int("What would you like to do? Enter option (0-8): ",
                      &ch)) {

            ch = -1;
            continue;
        }

        switch (ch) {

            case 1:
                add_expense();
                break;

            case 2:
                check_savings_goal();
                break;

            case 3:
                print_categories();

                if (read_int("Which category would you like to view? ",
                             &cat)) {

                    search_category(cat);
                }

                break;

            case 4:
                sort_expenses();
                break;

            case 5:
                leakage_check();
                break;

            case 6:
                category_report();
                break;

            case 7:
                simulate_shift();
                break;

            case 8:
                demo_union_memory();
                break;

            case 0:
                save_data();
                break;

            default:
                printf("\nInvalid option!\n");
                printf("Please select a number between 0 and 8.\n");
        }
    }

    return 0;
}
