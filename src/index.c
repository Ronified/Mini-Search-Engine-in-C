#include "../include/index.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

HashTable* createHashTable() {
    HashTable* ht = (HashTable*)safeMalloc(sizeof(HashTable));
    ht->size = HASH_TABLE_SIZE;
    ht->numElements = 0;
    ht->buckets = (WordNode**)safeMalloc(sizeof(WordNode*) * ht->size);
    for (int i = 0; i < ht->size; i++) {
        ht->buckets[i] = NULL;
    }
    return ht;
}

void freeFileNodes(FileNode* fn) {
    while (fn != NULL) {
        FileNode* temp = fn;
        fn = fn->next;
        free(temp->filename);
        free(temp);
    }
}

void freeHashTable(HashTable* ht) {
    if (!ht) return;
    for (int i = 0; i < ht->size; i++) {
        WordNode* wn = ht->buckets[i];
        while (wn != NULL) {
            WordNode* temp = wn;
            wn = wn->next;
            free(temp->word);
            freeFileNodes(temp->files);
            free(temp);
        }
    }
    free(ht->buckets);
    free(ht);
}

// djb2 hash algorithm
unsigned int hashFunction(const char* word, int size) {
    unsigned long hash = 5381;
    int c;
    while ((c = *word++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }
    return hash % size;
}

void insertWordWithCount(HashTable* ht, const char* word, const char* filename, int count) {
    if (!word || !filename) return;
    
    unsigned int index = hashFunction(word, ht->size);
    WordNode* wn = ht->buckets[index];
    
    // Check if word already exists
    while (wn != NULL) {
        if (strcmp(wn->word, word) == 0) {
            // Word exists, check if file exists
            FileNode* fn = wn->files;
            while (fn != NULL) {
                if (strcmp(fn->filename, filename) == 0) {
                    fn->count += count;
                    return;
                }
                fn = fn->next;
            }
            // File does not exist for this word, add it
            FileNode* newFile = (FileNode*)safeMalloc(sizeof(FileNode));
            newFile->filename = safeStrdup(filename);
            newFile->count = count;
            newFile->next = wn->files;
            wn->files = newFile;
            return;
        }
        wn = wn->next;
    }
    
    // Word does not exist in hash table, add to head of bucket
    WordNode* newWord = (WordNode*)safeMalloc(sizeof(WordNode));
    newWord->word = safeStrdup(word);
    
    FileNode* newFile = (FileNode*)safeMalloc(sizeof(FileNode));
    newFile->filename = safeStrdup(filename);
    newFile->count = count;
    newFile->next = NULL;
    
    newWord->files = newFile;
    newWord->next = ht->buckets[index];
    ht->buckets[index] = newWord;
    ht->numElements++;
}

void insertWord(HashTable* ht, const char* word, const char* filename) {
    insertWordWithCount(ht, word, filename, 1);
}

void processFile(HashTable* ht, const char* filepath, const char* filename) {
    FILE* file = fopen(filepath, "r");
    if (!file) {
        fprintf(stderr, "Warning: Cannot open file %s\n", filepath);
        return;
    }
    
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        removePunctuation(word);
        toLowerCase(word);
        
        if (strlen(word) > 0 && !isStopWord(word)) {
            insertWord(ht, word, filename);
        }
    }
    
    fclose(file);
}

void indexDirectory(HashTable* ht, const char* dirpath) {
    DIR *dir;
    struct dirent *ent;
    if ((dir = opendir(dirpath)) != NULL) {
        printf("Scanning directory: %s\n", dirpath);
        int filesIndexed = 0;
        while ((ent = readdir(dir)) != NULL) {
            // Check if file ends with .txt
            int len = strlen(ent->d_name);
            if (len > 4 && strcmp(ent->d_name + len - 4, ".txt") == 0) {
                char filepath[MAX_PATH];
                snprintf(filepath, MAX_PATH, "%s/%s", dirpath, ent->d_name);
                printf("  Indexing %s...\n", ent->d_name);
                processFile(ht, filepath, ent->d_name);
                filesIndexed++;
            }
        }
        closedir(dir);
        if (filesIndexed == 0) {
            printf("No .txt files found in directory.\n");
        } else {
            printf("Successfully indexed %d files.\n", filesIndexed);
        }
    } else {
        fprintf(stderr, "Error: Cannot open directory %s\n", dirpath);
    }
}

// Persistent storage functions
int saveIndex(HashTable* ht, const char* filepath) {
    if (!ht || ht->numElements == 0) {
        fprintf(stderr, "Index is empty, nothing to save.\n");
        return 0;
    }
    FILE* file = fopen(filepath, "w");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file for saving index.\n");
        return 0;
    }
    
    fprintf(file, "%d\n", ht->numElements);
    
    for (int i = 0; i < ht->size; i++) {
        WordNode* wn = ht->buckets[i];
        while (wn != NULL) {
            fprintf(file, "%s\n", wn->word);
            int fileCount = 0;
            FileNode* temp = wn->files;
            while(temp) { fileCount++; temp = temp->next; }
            fprintf(file, "%d\n", fileCount);
            
            FileNode* fn = wn->files;
            while (fn != NULL) {
                // filename could have spaces? Usually let's assume no spaces or write special parser
                // Actually if filename has spaces we should quote it, or better, assuming no spaces for simple words.
                // Let's assume standard filenames without spaces for simplicity.
                fprintf(file, "%s %d\n", fn->filename, fn->count);
                fn = fn->next;
            }
            wn = wn->next;
        }
    }
    
    fclose(file);
    printf("Index successfully saved to %s\n", filepath);
    return 1;
}

int loadIndex(HashTable* ht, const char* filepath) {
    FILE* file = fopen(filepath, "r");
    if (!file) {
        fprintf(stderr, "Could not open index file %s. It may not exist yet.\n", filepath);
        return 0;
    }
    
    int numElements;
    if (fscanf(file, "%d", &numElements) != 1) {
        fclose(file);
        return 0;
    }
    
    char word[MAX_WORD_LENGTH];
    int fileCount;
    char filename[MAX_PATH];
    int count;
    
    for (int i = 0; i < numElements; i++) {
        if (fscanf(file, "%99s", word) != 1) break;
        if (fscanf(file, "%d", &fileCount) != 1) break;
        
        for(int j = 0; j < fileCount; j++) {
            if (fscanf(file, "%259s %d", filename, &count) != 2) break;
            insertWordWithCount(ht, word, filename, count);
        }
    }
    fclose(file);
    printf("Index successfully loaded from %s\n", filepath);
    return 1;
}
