#include "budget.h"

/* Clear invalid input */
void clear_input_line(void) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}


/* Read integer safely */
int read_int(const char *prompt, int *out) {
    printf("%s", prompt);

    if (scanf("%d", out) != 1) {
        clear_input_line();
        printf("Invalid input! Please enter a whole number.\n");
        return 0;
    }

    return 1;
}


/* Read decimal number safely */
int read_double(const char *prompt, double *out) {
    printf("%s", prompt);

    if (scanf("%lf", out) != 1) {
        clear_input_line();
        printf("Invalid input! Please enter a valid amount.\n");
        return 0;
    }

    return 1;
}


/* Get payment method name */
const char *get_mode_name(int mode) {
    if (mode == MODE_CASH)
        return "Cash";

    if (mode == MODE_CARD)
        return "Card";

    return "UPI";
}


/* Display available categories */
void print_categories(void) {
    int i;

    printf("\n---------- YOUR CATEGORIES ----------\n");

    for (i = 0; i < MAX_CAT; i++) {
        printf("[%d] %s\n", i, g_cat_names[i]);
    }

    printf("------------------------------------\n");
}


/* FACILITY 8: Demonstrate union shared memory */
void demo_union_memory(void) {

    union PayDetail u;

    printf("\n====================================\n");
    printf("       UNION MEMORY DEMONSTRATION\n");
    printf("====================================\n");

    strcpy(u.note, "Canteen-Cash");

    printf("Union size: %d bytes\n", (int)sizeof(u));
    printf("Stored cash note: %s\n", u.note);

    strcpy(u.upi_id, "UPI-12345");

    printf("\nAfter storing UPI reference:\n");
    printf("UPI ID: %s\n", u.upi_id);

    printf("The union uses the same memory for different members.\n");
}
