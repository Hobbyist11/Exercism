#ifndef ANAGRAM_H
#define ANAGRAM_H

#include <stddef.h>
#include <stdbool.h>
#define MAX_STR_LEN 20

enum anagram_status { UNCHECKED = -1, NOT_ANAGRAM, IS_ANAGRAM };

struct candidate {
   enum anagram_status is_anagram;
   const char *word;
};

struct candidates {
   struct candidate *candidate;
   size_t count;
};

typedef struct {
    int size;
    int keys[25];
} map;

char* str_tolower(const char *str,char* bufffer,size_t size);
// Increaments the count of the key
void add_count(char c,map* m);

// I need to compare the counts in the map key & value must all match
bool compare(const char *str, map m);
/**
 * @description - determines if any of the words in candidate are anagrams
 *                for subject. Contents of candidate structures may be modified.
 */
void find_anagrams(const char *subject_tmp, struct candidates *candidates);

#endif
