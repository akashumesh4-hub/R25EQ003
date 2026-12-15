#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 500
#define MAX_LENGTH 256
#define FILE_NAME "document.txt"

char document[MAX_LINES][MAX_LENGTH];
int lineCount = 0;

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

void displayDocument(void) {
    int i;
    if (lineCount == 0) {
        printf("\nDocument is empty.\n");
        return;
    }
    printf("\n------ DOCUMENT ------\n");
    for (i = 0; i < lineCount; i++)
        printf("%3d | %s\n", i + 1, document[i]);
    printf("----------------------\n");
}

void insertLine(void) {
    int position, i;
    char text[MAX_LENGTH];

    if (lineCount >= MAX_LINES) {
        printf("Document is full. Cannot insert more lines.\n");
        return;
    }
    printf("Enter line number to insert at (1 to %d): ", lineCount + 1);
    if (scanf("%d", &position) != 1) {
        printf("Invalid line number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    if (position < 1 || position > lineCount + 1) {
        printf("Invalid position. Choose 1 to %d.\n", lineCount + 1);
        return;
    }
    printf("Enter text: ");
    if (fgets(text, sizeof(text), stdin) == NULL) return;
    text[strcspn(text, "\n")] = '\0';
    for (i = lineCount; i >= position; i--)
        strcpy(document[i], document[i - 1]);
    strcpy(document[position - 1], text);
    lineCount++;
    printf("Line inserted successfully.\n");
}

void deleteLine(void) {
    int position, i;
    if (lineCount == 0) {
        printf("Document is empty. Nothing to delete.\n");
        return;
    }
    printf("Enter line number to delete (1 to %d): ", lineCount);
    if (scanf("%d", &position) != 1) {
        printf("Invalid line number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    if (position < 1 || position > lineCount) {
        printf("Invalid line number.\n");
        return;
    }
    for (i = position - 1; i < lineCount - 1; i++)
        strcpy(document[i], document[i + 1]);
    lineCount--;
    printf("Line deleted successfully.\n");
}

void saveDocument(void) {
    FILE *fp = fopen(FILE_NAME, "w");
    int i;
    if (fp == NULL) {
        printf("Error: Could not open file for saving.\n");
        return;
    }
    for (i = 0; i < lineCount; i++)
        fprintf(fp, "%s\n", document[i]);
    fclose(fp);
    printf("Document saved to %s.\n", FILE_NAME);
}

void loadDocument(void) {
    FILE *fp = fopen(FILE_NAME, "r");
    char buffer[MAX_LENGTH];
    if (fp == NULL) {
        printf("No saved document found. Starting with an empty document.\n");
        return;
    }
    lineCount = 0;
    while (lineCount < MAX_LINES && fgets(buffer, sizeof(buffer), fp) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        strcpy(document[lineCount], buffer);
        lineCount++;
    }
    fclose(fp);
    printf("Loaded %d line(s) from %s.\n", lineCount, FILE_NAME);
}

void searchText(void) {
    char word[MAX_LENGTH];
    int i, found = 0;
    printf("Enter word or phrase to search: ");
    if (fgets(word, sizeof(word), stdin) == NULL) return;
    word[strcspn(word, "\n")] = '\0';
    if (word[0] == '\0') {
        printf("Search text cannot be empty.\n");
        return;
    }
    for (i = 0; i < lineCount; i++) {
        if (strstr(document[i], word) != NULL) {
            printf("Found on line %d: %s\n", i + 1, document[i]);
            found = 1;
        }
    }
    if (!found) printf("Text not found.\n");
}

void replaceText(void) {
    int lineNumber;
    char oldWord[100], newWord[100], result[MAX_LENGTH];
    char *match;
    size_t prefixLength, remainingLength;

    if (lineCount == 0) {
        printf("Document is empty.\n");
        return;
    }
    printf("Enter line number to edit (1 to %d): ", lineCount);
    if (scanf("%d", &lineNumber) != 1) {
        printf("Invalid line number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    if (lineNumber < 1 || lineNumber > lineCount) {
        printf("Invalid line number.\n");
        return;
    }
    printf("Enter text to find: ");
    if (fgets(oldWord, sizeof(oldWord), stdin) == NULL) return;
    oldWord[strcspn(oldWord, "\n")] = '\0';
    printf("Enter replacement text: ");
    if (fgets(newWord, sizeof(newWord), stdin) == NULL) return;
    newWord[strcspn(newWord, "\n")] = '\0';
    if (oldWord[0] == '\0') {
        printf("Search text cannot be empty.\n");
        return;
    }
    match = strstr(document[lineNumber - 1], oldWord);
    if (match == NULL) {
        printf("Text not found on that line.\n");
        return;
    }
    prefixLength = (size_t)(match - document[lineNumber - 1]);
    remainingLength = strlen(match + strlen(oldWord));
    if (prefixLength + strlen(newWord) + remainingLength >= MAX_LENGTH) {
        printf("Replacement is too long for this line.\n");
        return;
    }
    memcpy(result, document[lineNumber - 1], prefixLength);
    result[prefixLength] = '\0';
    strcat(result, newWord);
    strcat(result, match + strlen(oldWord));
    strcpy(document[lineNumber - 1], result);
    printf("First matching occurrence replaced on line %d.\n", lineNumber);
}

void showStatistics(void) {
    int i, words = 0, inWord = 0;
    size_t characters = 0;
    for (i = 0; i < lineCount; i++) {
        int j;
        characters += strlen(document[i]);
        for (j = 0; document[i][j] != '\0'; j++) {
            if (isspace((unsigned char)document[i][j])) inWord = 0;
            else if (!inWord) {
                words++;
                inWord = 1;
            }
        }
        inWord = 0;
    }
    printf("\nLines: %d\nWords: %d\nCharacters (excluding newline): %zu\n",
           lineCount, words, characters);
}

void showMenu(void) {
    printf("\n========== SIMPLE LINE EDITOR ==========\n");
    printf("1. Insert a line\n2. Delete a line\n3. Display document\n");
    printf("4. Save document\n5. Load document\n6. Search text (bonus)\n");
    printf("7. Find and replace on a line (bonus)\n");
    printf("8. Show line/word/character count (bonus)\n0. Exit\n");
    printf("Choose an option: ");
}

int main(void) {
    int choice;
    loadDocument();
    do {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Please enter a number from the menu.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        switch (choice) {
            case 1: insertLine(); break;
            case 2: deleteLine(); break;
            case 3: displayDocument(); break;
            case 4: saveDocument(); break;
            case 5: loadDocument(); break;
            case 6: searchText(); break;
            case 7: replaceText(); break;
            case 8: showStatistics(); break;
            case 0: printf("Exiting Line Editor. Remember to save your work!\n"); break;
            default: printf("Invalid option. Please choose 0 to 8.\n");
        }
    } while (choice != 0);
    return 0;
}