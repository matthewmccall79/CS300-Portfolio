# CS300-Portfolio

## What problem was I solving?
ABCU's academic advisors needed a program that loads the Computer Science course list from a file, prints the courses in alphanumeric order, and shows any course with its prerequisites.

## How did I approach it, and why do data structures matter?
I started with pseudocode and compared a vector, a hash table, and a binary search tree. I recommended the tree because it keeps courses in order and can search quickly when it stays reasonably balanced. Data structures matter because the choice affects speed, memory use, and how much extra work the program has to do.

## How did I overcome roadblocks?
One challenge was handling bad input, such as missing fields and prerequisites that don't exist. I broke the problems into smaller steps and validated the file before creating any course objects.

## How has this this expanded my approach to design?
I now plan the data and the operations before writing code. Comparing runtime and memory showed me that there are tradeoffs, and the best choice depends on what the user needs.

## How has it changed how I write maintainable, readable, adaptable, code?
I focus on small functions with clear jobs and descriptive names. Keeping loading, searching, and printing separate makes the program easier to test and change. 
