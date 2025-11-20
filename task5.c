#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TAGS 100
#define MAX_TEXT 200

// -----------------------------
// FUNCTION DECLARATIONS
// -----------------------------
int countWords(char *str);
void displayTags(char tags[][MAX_TEXT], int count);
int addTag(char tags[][MAX_TEXT], int *count, char *newTag);
int deleteTag(char tags[][MAX_TEXT], int *count, char *target);
int updateTag(char tags[][MAX_TEXT], int count, char *oldTag, char *newTag);
void searchTags(char tags[][MAX_TEXT], int count, char *keyword);
void saveToFile(char tags[][MAX_TEXT], int count);

// -----------------------------
// COUNT WORDS (using pointers)
// -----------------------------
int countWords(char *str) {
    int words = 0;
    char *p = str;

    while (*p) {
        while (*p == ' ') p++;         // skip spaces
        if (*p != '\0') words++;       // found a word
        while (*p && *p != ' ') p++;   // skip word
    }
    return words;
}

// -----------------------------
// DISPLAY TAGS
// -----------------------------
void displayTags(char tags[][MAX_TEXT], int count) {
    printf("\n--- Photo Tags ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, tags[i]);
    }
}

// -----------------------------
// ADD TAG
// -----------------------------
int addTag(char tags[][MAX_TEXT], int *count, char *newTag) {
    int words = countWords(newTag);
    if (words < 5 || words > 7) {
        printf("Error: Tag must contain 5–7 words.\n");
        return 0;
    }

    strcpy(*(tags + *count), newTag); // pointer-based access
    (*count)++;
    return 1;
}

// -----------------------------
// DELETE TAG
// -----------------------------
int deleteTag(char tags[][MAX_TEXT], int *count, char *target) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(*(tags + i), target) == 0) {
            // Shift up
            for (int j = i; j < *count - 1; j++) {
                strcpy(*(tags + j), *(tags + j + 1));
            }
            (*count)--;
            return 1;
        }
    }
    return 0;
}

// -----------------------------
// UPDATE TAG
// -----------------------------
int updateTag(char tags[][MAX_TEXT], int count, char *oldTag, char *newTag) {
    int words = countWords(newTag);
    if (words < 5 || words > 7) {
        printf("Error: Tag must contain 5–7 words.\n");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        if (strcmp(*(tags + i), oldTag) == 0) {
            strcpy(*(tags + i), newTag);
            return 1;
        }
    }
    return 0;
}
\
void searchTags(char tags[][MAX_TEXT], int count, char *keyword) {
    int found = 0;
    printf("\nMatching Tags:\n");

    for (int i = 0; i < count; i++) {
        if (strstr(*(tags + i), keyword) != NULL) {
            printf("- %s\n", *(tags + i));
            found = 1;
        }
    }

    if (!found) printf("No matching tags found.\n");
}

void saveToFile(char tags[][MAX_TEXT], int count) {
    FILE *fp = fopen("tags.txt", "w");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", tags[i]);
    }
    fclose(fp);
}

int main() {
    FILE *fp;
    char tags[MAX_TAGS][MAX_TEXT];
    int count = 0;
    char input[MAX_TEXT];

    fp = fopen("tags.txt", "r");
    if (fp != NULL) {
        while (fgets(tags[count], MAX_TEXT, fp) != NULL) {
            tags[count][strcspn(tags[count], "\n")] = '\0';
            count++;
        }
        fclose(fp);
    }

    while (1) {
        printf("\n=== DIGITAL CAMERA TAG MANAGER ===\n");
        printf("1. Add new tag\n");
        printf("2. Delete tag\n");
        printf("3. Update tag\n");
        printf("4. Search tags\n");
        printf("5. Display all tags\n");
        printf("Enter -1 to exit\n");
        printf("Choice: ");
        
        fgets(input, MAX_TEXT, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "-1") == 0)
            break;

        int choice = atoi(input);

        if (choice == 1) {
            printf("Enter new tag (5–7 words): ");
            fgets(input, MAX_TEXT, stdin);
            input[strcspn(input, "\n")] = '\0';

            addTag(tags, &count, input);
        }

        else if (choice == 2) {
            printf("Enter tag to delete: ");
            fgets(input, MAX_TEXT, stdin);
            input[strcspn(input, "\n")] = '\0';

            if (deleteTag(tags, &count, input))
                printf("Tag deleted.\n");
            else
                printf("Tag not found.\n");
        }

        else if (choice == 3) {
            char oldTag[MAX_TEXT], newTag[MAX_TEXT];

            printf("Enter existing tag: ");
            fgets(oldTag, MAX_TEXT, stdin);
            oldTag[strcspn(oldTag, "\n")] = '\0';

            printf("Enter new tag (5–7 words): ");
            fgets(newTag, MAX_TEXT, stdin);
            newTag[strcspn(newTag, "\n")] = '\0';

            if (updateTag(tags, count, oldTag, newTag))
                printf("Tag updated!\n");
            else
                printf("Tag not found.\n");
        }

        else if (choice == 4) {
            printf("Enter keyword to search: ");
            fgets(input, MAX_TEXT, stdin);
            input[strcspn(input, "\n")] = '\0';

            searchTags(tags, count, input);
        }

        else if (choice == 5) {
            displayTags(tags, count);
        }

        else {
            printf("Invalid choice.\n");
        }
    }

    saveToFile(tags, count);
    printf("\nAll tags saved. Goodbye!\n");

    return 0;
}
