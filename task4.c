#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_AFFIRM 100
#define MAX_TEXT 200

int countWords(char *str) {
    int count = 0;
    char copy[MAX_TEXT];
    strcpy(copy, str);

    char *token = strtok(copy, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

int main() {
    FILE *fp;
    char affirmations[MAX_AFFIRM][MAX_TEXT];
    int count = 0;
    char input[MAX_TEXT];

    fp = fopen("affirm.txt", "r");
    if (fp != NULL) {
        while (fgets(affirmations[count], MAX_TEXT, fp) != NULL && count < MAX_AFFIRM) {
            affirmations[count][strcspn(affirmations[count], "\n")] = '\0';
            count++;
        }
        fclose(fp);
    }

    while (1) {
        printf("\n===== WELLNESS APP MENU =====\n");
        printf("1. Add new affirmation\n");
        printf("2. Delete affirmation\n");
        printf("3. Update affirmation\n");
        printf("4. Search affirmations\n");
        printf("Enter -1 to exit\n");
        printf("Choice: ");

        fgets(input, MAX_TEXT, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "-1") == 0) {
            break;
        }

        int choice = atoi(input);

        if (choice == 1) {
            if (count >= MAX_AFFIRM) {
                printf("Cannot add more affirmations.\n");
                continue;
            }

            printf("Enter new affirmation (max 7 words): ");
            fgets(input, MAX_TEXT, stdin);
            input[strcspn(input, "\n")] = '\0';

            if (countWords(input) > 7) {
                printf("Error: Affirmation cannot exceed 7 words.\n");
                continue;
            }

            strcpy(affirmations[count], input);
            count++;

            printf("Affirmation added!\n");
        }

        else if (choice == 2) {
            printf("Enter affirmation to delete: ");
            fgets(input, MAX_TEXT, stdin);
            input[strcspn(input, "\n")] = '\0';

            int index = -1;
            for (int i = 0; i < count; i++) {
                if (strcmp(affirmations[i], input) == 0) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                printf("Affirmation not found.\n");
                continue;
            }

            for (int i = index; i < count - 1; i++) {
                strcpy(affirmations[i], affirmations[i + 1]);
            }

            count--;
            printf("Affirmation deleted.\n");
        }

        else if (choice == 3) {
            printf("Enter the affirmation to update: ");
            fgets(input, MAX_TEXT, stdin);
            input[strcspn(input, "\n")] = '\0';

            int index = -1;
            for (int i = 0; i < count; i++) {
                if (strcmp(affirmations[i], input) == 0) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                printf("Affirmation not found.\n");
                continue;
            }

            printf("Enter the new affirmation (max 7 words): ");
            fgets(input, MAX_TEXT, stdin);
            input[strcspn(input, "\n")] = '\0';

            if (countWords(input) > 7) {
                printf("Error: Cannot exceed 7 words.\n");
                continue;
            }

            strcpy(affirmations[index], input);
            printf("Affirmation updated!\n");
        }

        else if (choice == 4) {
            printf("Enter phrase to search for: ");
            fgets(input, MAX_TEXT, stdin);
            input[strcspn(input, "\n")] = '\0';

            int found = 0;

            printf("\nMatches found:\n");
            for (int i = 0; i < count; i++) {
                if (strstr(affirmations[i], input) != NULL) {
                    printf("- %s\n", affirmations[i]);
                    found = 1;
                }
            }

            if (!found) {
                printf("No matching affirmations found.\n");
            }
        }

        else {
            printf("Invalid choice.\n");
        }
    }

    fp = fopen("affirm.txt", "w");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", affirmations[i]);
    }
    fclose(fp);

    printf("\nAll affirmations saved. Goodbye!\n");

    return 0;
}
