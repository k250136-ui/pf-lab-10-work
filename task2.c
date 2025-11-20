#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEVELS 50
#define MAX_DESC 200

void showMenu() {
    printf("\n=== LEVEL MANAGEMENT MENU ===\n");
    printf("1. Add new level\n");
    printf("2. Search for a level\n");
    printf("3. Update a level\n");
    printf("4. Delete a level\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    FILE *fp;
    char levels[MAX_LEVELS][MAX_DESC];
    int count = 0;
    char input[MAX_DESC];

    fp = fopen("levels.txt", "r");
    if (fp != NULL) {
        while (fgets(levels[count], MAX_DESC, fp) != NULL && count < MAX_LEVELS) {
            levels[count][strcspn(levels[count], "\n")] = '\0'; // remove newline
            count++;
        }
        fclose(fp);
    }

    while (1) {
        showMenu();
        fgets(input, MAX_DESC, stdin);
        int choice = atoi(input);

        if (choice == 1) { 
            if (count >= MAX_LEVELS) {
                printf("Maximum number of levels reached.\n");
                continue;
            }
            printf("Enter level description: ");
            fgets(levels[count], MAX_DESC, stdin);
            levels[count][strcspn(levels[count], "\n")] = '\0';
            count++;
            printf("Level added.\n");
        }

        else if (choice == 2) { 
            printf("Enter level description to search: ");
            fgets(input, MAX_DESC, stdin);
            input[strcspn(input, "\n")] = '\0';

            int found = -1;
            for (int i = 0; i < count; i++) {
                if (strcmp(levels[i], input) == 0) {
                    found = i;
                    break;
                }
            }

            if (found != -1)
                printf("Level found at position %d.\n", found + 1);
            else
                printf("Level not found.\n");
        }

        else if (choice == 3) {
            printf("Enter level description to update: ");
            fgets(input, MAX_DESC, stdin);
            input[strcspn(input, "\n")] = '\0';

            int index = -1;
            for (int i = 0; i < count; i++) {
                if (strcmp(levels[i], input) == 0) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                printf("Level not found.\n");
                continue;
            }

            printf("Enter new description: ");
            fgets(levels[index], MAX_DESC, stdin);
            levels[index][strcspn(levels[index], "\n")] = '\0';
            printf("Level updated.\n");
        }

        else if (choice == 4) { 
            printf("Enter level description to delete: ");
            fgets(input, MAX_DESC, stdin);
            input[strcspn(input, "\n")] = '\0';

            int index = -1;
            for (int i = 0; i < count; i++) {
                if (strcmp(levels[i], input) == 0) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                printf("Level not found.\n");
                continue;
            }

            for (int i = index; i < count - 1; i++) {
                strcpy(levels[i], levels[i + 1]);
            }
            count--;
            printf("Level deleted.\n");
        }

        else if (choice == 5) { 
            fp = fopen("levels.txt", "w");
            if (fp != NULL) {
                for (int i = 0; i < count; i++) {
                    fprintf(fp, "%s\n", levels[i]);
                }
                fclose(fp);
            }
            printf("Changes saved. Goodbye!\n");
            break;
        }

        else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}