#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

// String cleaning
void toLowerCase(char* str);
void removePunctuation(char* str);

// Stop words handling
int isStopWord(const char* word);

// Memory wrappers
void* safeMalloc(size_t size);
char* safeStrdup(const char* s);

#endif // UTILS_H
