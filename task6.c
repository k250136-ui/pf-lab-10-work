#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_NOTES 100
#define MAX_LEN   100

void loadNotes(char notes[][MAX_LEN], int *count);
void saveNotes(char notes[][MAX_LEN], int count);

void addNote(char notes[][MAX_LEN], int *count);
void deleteNote(char notes[][MAX_LEN], int *count);
void editNote(char notes[][MAX_LEN], int count);
void searchNote(char notes[][MAX_LEN], int count);
void displayNotes(char notes[][MAX_LEN], int count);
void countWord(char notes[][MAX_LEN], int count);

int wordMatch(const char *str, const char *word);

int main() {
    char notes[MAX_NOTES][MAX_LEN];
    int count = 0;
    int choice;

    loadNotes(notes, &count);

    while (1) {
        printf("\n------ PODCAST NOTES MENU ------\n");
        printf("1. Add New Note\n");
        printf("2. Delete Note\n");
        printf("3. Edit Note\n");
        printf("4. Search Note\n");
        printf("5. Count Word Across Notes\n");
        printf("6. Display All Notes\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); 

        if (choice == 7) break;

        switch (choice) {
            case 1: addNote(notes, &count); break;
            case 2: deleteNote(notes, &count); break;
            case 3: editNote(notes, count); break;
            case 4: searchNote(notes, count); break;
            case 5: countWord(notes, count); break;
            case 6: displayNotes(notes, count); break;
            default: printf("Invalid input!\n");
        }
    }

    saveNotes(notes, count);
    printf("\nAll updates saved to episodes.txt\n");

    return 0;
}

void loadNotes(char notes[][MAX_LEN], int *count) {
    FILE *fp = fopen("episodes.txt", "r");
    if (!fp) return;

    while (fgets(notes[*count], MAX_LEN, fp)) {
        char *p = notes[*count];
        while (*p != '\0') {
            if (*p == '\n') { *p = '\0'; break; }
            p++;
        }
        (*count)++;
    }

    fclose(fp);
}

void saveNotes(char notes[][MAX_LEN], int count) {
    FILE *fp = fopen("episodes.txt", "w");
    for (int i = 0; i < count; i++)
        fprintf(fp, "%s\n", notes[i]);
    fclose(fp);
}

void addNote(char notes[][MAX_LEN], int *count) {
    if (*count >= MAX_NOTES) {
        printf("Storage full!\n");
        return;
    }

    printf("Enter new note title: ");
    fgets(notes[*count], MAX_LEN, stdin);

    char *p = notes[*count];
    while (*p != '\0') {
        if (*p == '\n') { *p = '\0'; break; }
        p++;
    }

    (*count)++;
    printf("Note added.\n");
}

void deleteNote(char notes[][MAX_LEN], int *count) {
    char search[MAX_LEN];
    printf("Enter note title to delete: ");
    fgets(search, MAX_LEN, stdin);

    char *p = search;
    while (*p) { if (*p == '\n') *p = '\0'; p++; }

    for (int i = 0; i < *count; i++) {
        if (strcmp(notes[i], search) == 0) {
            for (int j = i; j < *count - 1; j++)
                strcpy(notes[j], notes[j + 1]);
            (*count)--;
            printf("Deleted.\n");
            return;
        }
    }

    printf("Note not found.\n");
}

void editNote(char notes[][MAX_LEN], int count) {
    char search[MAX_LEN];
    printf("Enter note to edit: ");
    fgets(search, MAX_LEN, stdin);

    char *p = search;
    while (*p) { if (*p == '\n') *p = '\0'; p++; }

    for (int i = 0; i < count; i++) {
        if (strcmp(notes[i], search) == 0) {
            printf("Enter new title: ");
            fgets(notes[i], MAX_LEN, stdin);

            char *q = notes[i];
            while (*q) { if (*q == '\n') *q = '\0'; q++; }

            printf("Updated.\n");
            return;
        }
    }

    printf("Note not found.\n");
}

void searchNote(char notes[][MAX_LEN], int count) {
    char key[MAX_LEN];
    printf("Enter text to search: ");
    fgets(key, MAX_LEN, stdin);

    char *p = key;
    while (*p) { if (*p == '\n') *p = '\0'; p++; }

    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strstr(notes[i], key)) {
            printf("%d. %s\n", i+1, notes[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No matches found.\n");
}

void displayNotes(char notes[][MAX_LEN], int count) {
    printf("\n---- Notes ----\n");
    for (int i = 0; i < count; i++)
        printf("%d. %s\n", i + 1, notes[i]);
}

void countWord(char notes[][MAX_LEN], int count) {
    char word[MAX_LEN];
    printf("Enter word to count: ");
    fgets(word, MAX_LEN, stdin);

    char *p = word;
    while (*p) { if (*p == '\n') *p = '\0'; p++; }

    int total = 0;

    for (int i = 0; i < count; i++) {
        const char *ptr = notes[i];
        while (*ptr) {
            if (wordMatch(ptr, word))
                total++;
            ptr++;
        }
    }

    printf("Word '%s' appears %d times.\n", word, total);
}

int wordMatch(const char *str, const char *word) {
    while (*str && *word) {
        if (tolower(*str) != tolower(*word))
            return 0;
        str++; 
        word++;
    }
    return (*word == '\0');
}