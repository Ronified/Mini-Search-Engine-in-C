#ifndef TYPES_H
#define TYPES_H

#define MAX_PATH 260
#define MAX_WORD_LENGTH 100
#define HASH_TABLE_SIZE 10007 // Prime number for better distribution

// Node to store file reference and frequency
typedef struct FileNode {
    char* filename;
    int count;
    struct FileNode* next;
} FileNode;

// Node to store the word, and its associated file list
typedef struct WordNode {
    char* word;
    FileNode* files;
    struct WordNode* next; // For collision chaining
} WordNode;

// The Hash Table
typedef struct HashTable {
    WordNode** buckets;
    int size;
    int numElements;
} HashTable;

#endif // TYPES_H
