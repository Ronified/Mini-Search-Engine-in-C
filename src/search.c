#include "../include/search.h"
#include "../include/utils.h"
#include "../include/index.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Helper to duplicate a FileNode list (deep copy)
// This is useful because search results (like AND/OR) create temporary merged lists
FileNode* duplicateFileList(FileNode* original) {
    if (!original) return NULL;
    FileNode* head = NULL;
    FileNode* tail = NULL;
    
    while (original) {
        FileNode* newNode = (FileNode*)safeMalloc(sizeof(FileNode));
        newNode->filename = safeStrdup(original->filename);
        newNode->count = original->count;
        newNode->next = NULL;
        
        if (!head) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        original = original->next;
    }
    return head;
}

void freeSearchResults(FileNode* list) {
    while (list) {
        FileNode* temp = list;
        list = list->next;
        free(temp->filename);
        free(temp);
    }
}

FileNode* searchSingleWord(HashTable* ht, const char* word) {
    if (!word) return NULL;
    unsigned int index = hashFunction(word, ht->size);
    WordNode* wn = ht->buckets[index];
    
    while (wn != NULL) {
        if (strcmp(wn->word, word) == 0) {
            return duplicateFileList(wn->files);
        }
        wn = wn->next;
    }
    return NULL;
}

FileNode* searchPrefix(HashTable* ht, const char* prefix) {
    if (!prefix) return NULL;
    FileNode* resultHead = NULL;
    int prefixLen = strlen(prefix);
    
    for (int i = 0; i < ht->size; i++) {
        WordNode* wn = ht->buckets[i];
        while (wn != NULL) {
            if (strncmp(wn->word, prefix, prefixLen) == 0) {
                // Merge this word's files into resultHead (OR logic essentially)
                FileNode* current = wn->files;
                while (current) {
                    // Check if already in resultHead
                    FileNode* resTemp = resultHead;
                    int found = 0;
                    while (resTemp) {
                        if (strcmp(resTemp->filename, current->filename) == 0) {
                            resTemp->count += current->count;
                            found = 1;
                            break;
                        }
                        resTemp = resTemp->next;
                    }
                    if (!found) {
                        FileNode* newNode = (FileNode*)safeMalloc(sizeof(FileNode));
                        newNode->filename = safeStrdup(current->filename);
                        newNode->count = current->count;
                        newNode->next = resultHead;
                        resultHead = newNode;
                    }
                    current = current->next;
                }
            }
            wn = wn->next;
        }
    }
    return resultHead;
}

// Logic AND intersection
FileNode* searchMultiWordAND(HashTable* ht, char** words, int numWords) {
    if (numWords == 0) return NULL;
    
    FileNode* result = searchSingleWord(ht, words[0]);
    if (!result) return NULL;
    
    for (int i = 1; i < numWords; i++) {
        FileNode* nextWordFiles = searchSingleWord(ht, words[i]);
        if (!nextWordFiles) {
            freeSearchResults(result);
            return NULL; // Intersection with empty set is empty
        }
        
        // Intersect result and nextWordFiles
        FileNode* newResult = NULL;
        FileNode* currRes = result;
        while (currRes) {
            FileNode* currNext = nextWordFiles;
            while (currNext) {
                if (strcmp(currRes->filename, currNext->filename) == 0) {
                    FileNode* newNode = (FileNode*)safeMalloc(sizeof(FileNode));
                    newNode->filename = safeStrdup(currRes->filename);
                    newNode->count = currRes->count + currNext->count; // Add frequency
                    newNode->next = newResult;
                    newResult = newNode;
                    break;
                }
                currNext = currNext->next;
            }
            currRes = currRes->next;
        }
        
        freeSearchResults(result);
        freeSearchResults(nextWordFiles);
        result = newResult;
        
        if (!result) break; // Optimization: empty intermediate result
    }
    
    return result;
}

// Logic OR union
FileNode* searchMultiWordOR(HashTable* ht, char** words, int numWords) {
    if (numWords == 0) return NULL;
    
    FileNode* result = NULL;
    
    for (int i = 0; i < numWords; i++) {
        FileNode* currentFiles = searchSingleWord(ht, words[i]);
        
        FileNode* curr = currentFiles;
        while (curr) {
            FileNode* resTemp = result;
            int found = 0;
            while (resTemp) {
                if (strcmp(resTemp->filename, curr->filename) == 0) {
                    resTemp->count += curr->count;
                    found = 1;
                    break;
                }
                resTemp = resTemp->next;
            }
            if (!found) {
                FileNode* newNode = (FileNode*)safeMalloc(sizeof(FileNode));
                newNode->filename = safeStrdup(curr->filename);
                newNode->count = curr->count;
                newNode->next = result;
                result = newNode;
            }
            curr = curr->next;
        }
        freeSearchResults(currentFiles);
    }
    
    return result;
}

// Comparator for qsort
int compareFileNodes(const void* a, const void* b) {
    FileNode* fnA = *(FileNode**)a;
    FileNode* fnB = *(FileNode**)b;
    // Sort descending by count
    return fnB->count - fnA->count;
}

FileNode** rankResults(FileNode* list, int* outCount) {
    int count = 0;
    FileNode* curr = list;
    while (curr) {
        count++;
        curr = curr->next;
    }
    
    *outCount = count;
    if (count == 0) return NULL;
    
    FileNode** array = (FileNode**)safeMalloc(count * sizeof(FileNode*));
    curr = list;
    for (int i = 0; i < count; i++) {
        array[i] = curr;
        curr = curr->next;
    }
    
    qsort(array, count, sizeof(FileNode*), compareFileNodes);
    
    return array;
}
