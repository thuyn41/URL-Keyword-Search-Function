# URL-Keyword-Search-Function

# Summary
The program here is supposed to create sets of URLs with their associated string keywords, and create a search function to output URLs whose keywords match the user's input.

# Description
The program is coded in C++ with terminal commands for testing saved into makefiles. Being a project, the template is given to me, coded by the Professors of my class. I approached the project first through studying the template, identifying which functions were missing code and how they were implemented into the main program. My next steps were to write out the function's body (its declaration and parameters were given to me by the template). During the process, I encountered errors with misalignment between maps and sets, and had to use my knowledge of such to ensure function input/outputs were compatible with each other. The program reads a .txt file line-by-line for URLs and string of text, pairing respectful ones into an index. Essentially, the index is a map of tokens (singular string words) with elements that were URLs whose text includes that token. Once the main function was finished, I worked on incorporating filters using '+' and '-' for user queries. The user can find URLs that include a particular word + (AND) another word as well as a particular word - (OR) another word. This is done by comparing multiple map entries that include one word to multiple map entries that include another word, and delivering URLs that appear in both to the user.

# Features
- Takes in .txt files with lines alternating between URLs and texts
- Filter using '+' and '-'

# Contributors
- Professor Daniel Ayala (main structure)
- Professor Miyo Thida (main structure)
- Tim Huynh (functions)

<img width="1270" height="653" alt="image" src="https://github.com/user-attachments/assets/9c405ef0-e287-4f1b-8b0b-8343f3d2d6a5" />
This is an image of me building the program
