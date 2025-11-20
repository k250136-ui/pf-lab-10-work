#include <stdio.h>
#include <string.h>
void addSong(){
    char song[50];
    FILE *fp;

    fp = fopen("playlist.txt", "a");

    printf("Enter song title: \n");
    scanf(" %[^\n]", song);       

    fprintf(fp, "%s\n", song);
    fclose(fp);         
}

void deleteSong() {
    char target[100], line[100];
    int found = 0;

    printf("Enter song title to delete: ");
    scanf(" %[^\n]", target);

    FILE *fp = fopen("playlist.txt", "r");
    if (!fp) {
        printf("File not found!\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");

    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\n")] = 0;

        if (strcmp(line, target) != 0)
            fprintf(temp, "%s\n", line);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove("playlist.txt");
    rename("temp.txt", "playlist.txt");

    if (found)
        printf("Song deleted successfully!\n");
    else
        printf("Song not found!\n");
}

void updateSong() {
    char oldSong[100], newSong[100], line[100];
    int found = 0;

    printf("Enter song title to update: ");
    scanf(" %[^\n]", oldSong);

    printf("Enter new title: ");
    scanf(" %[^\n]", newSong);

    FILE *fp = fopen("playlist.txt", "r");
    if (!fp) {
        printf("File not found!\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");

    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\n")] = 0;

        if (strcmp(line, oldSong) == 0) {
            fprintf(temp, "%s\n", newSong);
            found = 1;
        } else {
            fprintf(temp, "%s\n", line);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("playlist.txt");
    rename("temp.txt", "playlist.txt");

    if (found)
        printf("Song updated successfully!\n");
    else
        printf("Song not found!\n");
}

void searchSong() {
    char target[100], line[100];
    int found = 0;

    printf("Enter song title to search: ");
    scanf(" %[^\n]", target);

    FILE *fp = fopen("playlist.txt", "r");
    if (!fp) {
        printf("File not found!\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\n")] = 0;

        if (strcmp(line, target) == 0) {
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
        printf("Song FOUND in playlist!\n");
    else
        printf("Song NOT found!\n");
}

int main(){

    while (1)
    {
        int choice;
        printf("1-Add song: \n");
        printf("2-Delete song: \n");
        printf("3-Update song: \n");
        printf("4-Search song: \n");
        printf("!!!!!!!!exit program enter -1: \n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        if (choice == -1)
        {
            break;
        }
    switch(choice){
        case 1:
            addSong();
            break;
        case 2:
            deleteSong();
            break;
        case 3:
            updateSong();
            break;        
        case 4:
            searchSong();
            break;
        default:
            printf("Invalid Choice!\n");
            break;
    }
    }   
    return 0;
}