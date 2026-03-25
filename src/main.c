#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/index.h"
#include "../include/search.h"
#include "../include/utils.h"

void printMenu() {
    printf("\n==== Mini Search Engine ====\n");
    printf("1. Index Files from Directory\n");
    printf("2. Search Single Keyword (Exact or Prefix)\n");
    printf("3. Search Multiple Keywords (AND/OR)\n");
    printf("4. Save Index to File\n");
    printf("5. Load Index from File\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
}

void displayResults(FileNode* results) {
    if (!results) {
        printf("\nNo matches found.\n");
        return;
    }
    int count = 0;
    FileNode** ranked = rankResults(results, &count);
    
    printf("\n--- Search Results (%d files found) ---\n", count);
    for (int i = 0; i < count; i++) {
        printf("%d. %s -> %d matches\n", i + 1, ranked[i]->filename, ranked[i]->count);
    }
    printf("--------------------------------------\n");
    free(ranked);
}

int main() {
    HashTable* ht = createHashTable();
    int choice;
    char buffer[MAX_PATH];
    
    while (1) {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            // clear input buffer
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        
        switch (choice) {
            case 1:
                printf("\nEnter directory path to index: ");
                scanf("%259s", buffer);
                indexDirectory(ht, buffer);
                break;
            case 2: {
                printf("\nEnter keyword to search: ");
                char word[MAX_WORD_LENGTH];
                scanf("%99s", word);
                toLowerCase(word);
                removePunctuation(word);
                
                int stype;
                printf("1. Exact Match\n2. Prefix Match\nChoose search type (1/2): ");
                if (scanf("%d", &stype) != 1) {
                    while (getchar() != '\n');
                    stype = 1;
                }
                
                FileNode* res;
                if (stype == 2) {
                    res = searchPrefix(ht, word);
                } else {
                    res = searchSingleWord(ht, word);
                }
                displayResults(res);
                freeSearchResults(res);
                break;
            }
            case 3: {
                printf("\nEnter keywords separated by space (end with type END): ");
                char* words[50]; // max 50 words
                int numWords = 0;
                char word[MAX_WORD_LENGTH];
                while (scanf("%99s", word) == 1 && strcmp(word, "END") != 0 && numWords < 50) {
                    toLowerCase(word);
                    removePunctuation(word);
                    if (strlen(word) > 0 && !isStopWord(word)) {
                        words[numWords] = safeStrdup(word);
                        numWords++;
                    }
                }
                
                if (numWords == 0) {
                    printf("No valid words to search (maybe all were stop words).\n");
                    break;
                }
                
                int ltype;
                printf("1. AND (All words must be present)\n2. OR (Any word can be present)\nChoose logic (1/2): ");
                if (scanf("%d", &ltype) != 1) {
                    while (getchar() != '\n');
                    ltype = 1;
                }
                
                FileNode* res = NULL;
                if (ltype == 2) {
                    res = searchMultiWordOR(ht, words, numWords);
                } else {
                    res = searchMultiWordAND(ht, words, numWords);
                }
                displayResults(res);
                freeSearchResults(res);
                
                for(int i = 0; i < numWords; i++) {
                    free(words[i]);
                }
                break;
            }
            case 4:
                printf("\nEnter file path to save index (e.g., index.dat): ");
                scanf("%259s", buffer);
                saveIndex(ht, buffer);
                break;
            case 5:
                printf("\nEnter file path to load index (e.g., index.dat): ");
                scanf("%259s", buffer);
                loadIndex(ht, buffer);
                break;
            case 6:
                printf("\nExiting... Freeing memory.\n");
                freeHashTable(ht);
                exit(0);
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    }
    return 0;
}
