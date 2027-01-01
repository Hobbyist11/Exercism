#include "anagram.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// The words should match the letter case? No. Nose = Eons, ONES It's case
// INSENSITIVE Repeated word = not anagram = counts don't match Words are not
// anagrams of themselves = same order IS NOT ANAGRAM

// My data structure should keep track of the index where the letter appears, I
// should change everything to a lowercase to make this easier before passing it
// to processing, ORDERED MAP

// Increaments the count of the key
void add_count(char c, map *m) {
  m->keys[c - 'a'] += 1;

  // Create the key-value pair where a = 1, b = 2, c = 3,(this is less efficient
  // compared to hashing since we have to store a look up table of the entire
  // alphabet)
}

char *str_tolower(const char *str, char *buffer, size_t size) {
  for (size_t i = 0; i < size; i++) {
    buffer[i] = tolower((unsigned char)str[i]);
  }
  buffer[size] = '\0';
  // printf("Buffer:%s\n", buffer);
  return buffer;
}

// I need to compare the counts in the map key & value must all match
bool compare(const char *str, map m) {
  if (str == NULL) {
    return false;
  }
  size_t len = strlen(str);
  for (size_t i = 0; i < len; i++) {
    m.keys[str[i] - 'a'] -= 1;
  }
  for (int i = 0; i < 26; i++) {
    // printf("i:%d m.keys[i]:%d\n", i, m.keys[i]);
    if (m.keys[i] > 0) {
      // printf("i:%d m.keys[i]:%d\n", i, m.keys[i - 'a']);
      // printf("ReTURNED FALSE\n");
      return false;
    }
  }
  // printf("RETURNED TRUE:%s\n", str);
  return true;
}

void find_anagrams(const char *subject_tmp, struct candidates *candidates) {

  // mymap.size = strlen(subject);
  // mymap.keys = calloc(25,sizeof(char));

  for (size_t i = 0; i < candidates->count; i++) {
    size_t subject_size = strlen(subject_tmp);
    char subject[subject_size];
    str_tolower(subject_tmp, subject, subject_size);
    // (How to do this efficiently? Use a map.
    map mymap = {.size = strlen(subject), .keys = {0}};
   

    size_t letter_count = strlen(candidates->candidate[i].word);

      size_t size = strlen(candidates->candidate[i].word);
       char candidate_lower[size];
    str_tolower(candidates->candidate[i].word, candidate_lower, size);
      
 // If letters don't match early exit
      printf("strcmp result:%d\n",strcmp(subject,candidate_lower));
 printf("strlen result:%d\n",strlen(subject_tmp) != letter_count);
    if ((strlen(subject_tmp) != letter_count) || (strcmp(subject,candidate_lower) == 0)) {
      candidates->candidate[i].is_anagram = NOT_ANAGRAM;
        continue;
      // printf("i:%ld, fails at strlen", i);
    }

    // Check letters of the subject
    for (size_t i = 0; i < strlen(subject); i++) {
      // printf("subject[i]: %c \n", subject[i]);
      add_count(subject[i], &mymap);
    }
      
    // Compare it to candidates
    bool is_anagram = compare(candidate_lower, mymap);
    if (is_anagram) {
      candidates->candidate[i].is_anagram = IS_ANAGRAM;
    } else {
      candidates->candidate[i].is_anagram = NOT_ANAGRAM;
    }
    printf("Word:%s, Result:%d\n", candidates->candidate[i].word,
           candidates->candidate[i].is_anagram);
  }
}

