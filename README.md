# CS50x - Week 5: Data Structures

This repo contains my solutions for **Week 5** of Harvard's [CS50x](https://pll.harvard.edu/course/cs50-introduction-computer-science) course. The focus this week was on learning the basics of the **data structures**, including:

- Structures
- Singly-Linked Lists
- Doubly-Linked Lists
- Stacks
- Queues
- Hash Tables
- Tries

---

## ✅ Projects

### `inheritance`

In `inheritance/inheritance.c`, I implemented a simulation of genetic inheritance to determine blood types across generations.  
Each person’s blood type is determined by two alleles, A, B, or O, which was passed down randomly from their parents. The program models this process recursively, creating family trees where each member inherits one allele from each parent.  
This demonstrates the use of recursion, dynamic memory allocation, and structures to simulate realistic genetic variation.

### `speller`

In `speller/speller.c`, I built a spell checker that uses a **hash table** to efficiently store and lookup words from a dictionary. The program loads a dictionary file into memory, then checks each word in a given text file for correctness.  
Core functionality is implemented in `dictionary.c`, which defines the logic for loading, hashing, checking, and unloading words. The focus is on optimizing performance for real-world runtime speed, not just asymptotic complexity, implementing efficient hashing and memory management for fast lookups and minimal overhead.
