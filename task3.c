#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_RECIPES 40
#define MAX_NAME 150   

void sortRecipes(char arr[][MAX_NAME], int count) {
    char temp[MAX_NAME];
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(arr[i], arr[j]) > 0) {
                strcpy(temp, arr[i]);
                strcpy(arr[i], arr[j]);
                strcpy(arr[j], temp);
            }
        }
    }
}

int main() {
    FILE *fp;
    char recipes[MAX_RECIPES][MAX_NAME];
    int count = 0;
    char input[MAX_NAME];

    fp = fopen("recipes.txt", "r");
    if (fp != NULL) {
        while (fgets(recipes[count], MAX_NAME, fp) != NULL && count < MAX_RECIPES) {
            recipes[count][strcspn(recipes[count], "\n")] = '\0'; 
            count++;
        }
        fclose(fp);
    }

    while (1) {
        printf("\n===== RECIPE MANAGER =====\n");
        printf("1. Add new recipe\n");
        printf("2. Modify recipe\n");
        printf("3. Delete recipe\n");
        printf("4. Search recipe (partial match allowed)\n");
        printf("Enter -1 to exit\n");
        printf("Choice: ");

        fgets(input, MAX_NAME, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "-1") == 0) {
            break; 
        }

        int choice = atoi(input);

        if (choice == 1) {
            if (count >= MAX_RECIPES) {
                printf("Cannot add more recipes (limit reached).\n");
                continue;
            }

            printf("Enter new recipe name: ");
            fgets(recipes[count], MAX_NAME, stdin);
            recipes[count][strcspn(recipes[count], "\n")] = '\0';

            count++;
            printf("Recipe added!\n");
        }

        else if (choice == 2) {
            printf("Enter the recipe name to modify: ");
            fgets(input, MAX_NAME, stdin);
            input[strcspn(input, "\n")] = '\0';

            int index = -1;
            for (int i = 0; i < count; i++) {
                if (strcmp(recipes[i], input) == 0) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                printf("Recipe not found.\n");
                continue;
            }

            printf("Enter new recipe name: ");
            fgets(recipes[index], MAX_NAME, stdin);
            recipes[index][strcspn(recipes[index], "\n")] = '\0';

            printf("Recipe updated!\n");
        }

        else if (choice == 3) {
            printf("Enter recipe name to delete: ");
            fgets(input, MAX_NAME, stdin);
            input[strcspn(input, "\n")] = '\0';

            int index = -1;
            for (int i = 0; i < count; i++) {
                if (strcmp(recipes[i], input) == 0) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                printf("Recipe not found.\n");
                continue;
            }

            for (int i = index; i < count - 1; i++) {
                strcpy(recipes[i], recipes[i + 1]);
            }

            count--;
            printf("Recipe deleted.\n");
        }

        else if (choice == 4) {
            printf("Enter keyword to search: ");
            fgets(input, MAX_NAME, stdin);
            input[strcspn(input, "\n")] = '\0';

            int found = 0;

            printf("\nRecipes matching \"%s\":\n", input);
            for (int i = 0; i < count; i++) {
                if (strstr(recipes[i], input) != NULL) {  
                    printf("- %s\n", recipes[i]);
                    found = 1;
                }
            }

            if (!found) {
                printf("No matching recipes found.\n");
            }
        }

        else {
            printf("Invalid choice.\n");
        }
    }

    sortRecipes(recipes, count);

    fp = fopen("recipes.txt", "w");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", recipes[i]);
    }
    fclose(fp);

    printf("\nAll recipes saved in alphabetical order. Goodbye!\n");

    return 0;
}