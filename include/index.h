#ifndef INDEX_H
#define INDEX_H

#include "types.h"

// HashTable functions
HashTable* createHashTable();
void freeHashTable(HashTable* ht);
unsigned int hashFunction(const char* word, int size);
void insertWord(HashTable* ht, const char* word, const char* filename);
void insertWordWithCount(HashTable* ht, const char* word, const char* filename, int count);

// Process a single file
void processFile(HashTable* ht, const char* filepath, const char* filename);

// Process a directory of .txt files
void indexDirectory(HashTable* ht, const char* dirpath);

// Persistent storage
int saveIndex(HashTable* ht, const char* filepath);
int loadIndex(HashTable* ht, const char* filepath);

#endif // INDEX_H
