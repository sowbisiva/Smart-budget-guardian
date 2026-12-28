#include "budget.h"

/* SAVE: Store all records in a binary file */
void save_data(void) {

    FILE *fp = fopen("expenses.dat", "wb");

    if (fp == NULL) {
        printf("\nUnable to save your records!\n");
        return;
    }

    fwrite(&g_budget, sizeof(struct Budget), 1, fp);

    fwrite(g_cat_names, sizeof(g_cat_names), 1, fp);

    fwrite(&g_count, sizeof(int), 1, fp);

    if (g_count > 0) {
        fwrite(g_exp, sizeof(struct Expense),
               (size_t)g_count, fp);
    }

    fclose(fp);

    printf("\n====================================\n");
    printf("       DATA SAVED SUCCESSFULLY!\n");
    printf("====================================\n");

    printf("Your expense records are stored safely.\n");
    printf("Thank you for using Smart Budget Guardian!\n");
}


/* LOAD: Retrieve previously saved records */
int load_data(void) {

    struct Budget loaded_budget;

    char loaded_cats[MAX_CAT][15];

    struct Expense loaded_exp[MAX_EXP];

    int loaded_count = 0;

    FILE *fp = fopen("expenses.dat", "rb");

    if (fp == NULL) {
        return 0;
    }

    if (fread(&loaded_budget, sizeof(struct Budget),
              1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (fread(loaded_cats, sizeof(loaded_cats),
              1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (fread(&loaded_count, sizeof(int),
              1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (loaded_count < 0 || loaded_count > MAX_EXP ||
        loaded_budget.limit < 0 ||
        loaded_budget.goal < 0 ||
        loaded_budget.days_total < 1 ||
        loaded_budget.days_total > 31 ||
        loaded_budget.days_done < 0 ||
        loaded_budget.days_done > loaded_budget.days_total) {

        fclose(fp);
        return 0;
    }

    if (loaded_count > 0) {

        if (fread(loaded_exp, sizeof(struct Expense),
                  (size_t)loaded_count, fp) !=
                  (size_t)loaded_count) {

            fclose(fp);
            return 0;
        }
    }

    fclose(fp);

    g_budget = loaded_budget;

    memcpy(g_cat_names, loaded_cats, sizeof(g_cat_names));

    g_count = loaded_count;

    if (g_count > 0) {
        memcpy(g_exp, loaded_exp,
               (size_t)g_count * sizeof(struct Expense));
    }

    return 1;
}
