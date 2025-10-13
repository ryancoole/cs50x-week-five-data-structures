// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// Number of buckets in hash table
// 26 is too small for the full dictionary, so let's use a larger prime
// for better distribution and fewer collisions.
const unsigned int N = 65536;

// Hash table (array of linked lists)
node *table[N];

// Keep track of how many words are loaded
unsigned int word_count = 0;

// Hashes word to a number (case-insensitive, DJB2 algorithm)
unsigned int hash(const char *word)
{
    unsigned long hash = 5381;
    int c;
    while ((c = *word++))
    {
        hash = ((hash << 5) + hash) + tolower(c); // hash * 33 + c
    }
    return hash % N;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    FILE *file = fopen(dictionary, "r");
    if (file == NULL)
    {
        fprintf(stderr, "Could not open %s\n", dictionary);
        return false;
    }

    char word[LENGTH + 1];

    // Read each word in the dictionary
    while (fscanf(file, "%45s", word) != EOF)
    {
        // Allocate memory for a new node
        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            fclose(file);
            return false;
        }

        // Copy the word into the node
        strcpy(n->word, word);

        // Hash word to find index
        unsigned int index = hash(word);

        // Insert node into hash table (prepend to linked list)
        n->next = table[index];
        table[index] = n;

        word_count++;
    }

    fclose(file);
    return true;
}

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // Hash the word to get the index
    unsigned int index = hash(word);

    // Traverse linked list at that index
    for (node *cursor = table[index]; cursor != NULL; cursor = cursor->next)
    {
        // Compare case-insensitively
        if (strcasecmp(cursor->word, word) == 0)
        {
            return true;
        }
    }
    return false;
}

// Returns number of words in dictionary if loaded, else 0
unsigned int size(void)
{
    return word_count;
}

// Unloads dictionary from memory, returning true if successful
bool unload(void)
{
    // Loop through each bucket
    for (int i = 0; i < N; i++)
    {
        node *cursor = table[i];
        while (cursor != NULL)
        {
            node *tmp = cursor;
            cursor = cursor->next;
            free(tmp);
        }
    }
    return true;
}
