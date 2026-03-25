#ifndef SEARCH_H
#define SEARCH_H

#include "types.h"

// Search a single exact word
FileNode* searchSingleWord(HashTable* ht, const char* word);

// Search words by prefix
FileNode* searchPrefix(HashTable* ht, const char* prefix);

// Search multiple words with logical AND (intersection)
FileNode* searchMultiWordAND(HashTable* ht, char** words, int numWords);

// Search multiple words with logical OR (union)
FileNode* searchMultiWordOR(HashTable* ht, char** words, int numWords);

// Rank results based on frequency
// Returns an array of pointers to FileNode, sorted by frequency descending
// Stores the number of results in outCount
FileNode** rankResults(FileNode* list, int* outCount);

// Free duplicated search results list
void freeSearchResults(FileNode* list);

#endif // SEARCH_H
