# Overview

Console-based word guessing game in C++. The program randomly selects a five-letter word from a predefined list, then gives the player up to six attempts to guess it. After each guess, the game prints a board showing all previous guesses along with feedback for correct position or wrong position. Also tracks and displays the letters the player has used so far to help guide future guesses.

My purpose in writing this software was to practice essential C++ concepts in one program: using variables, expressions, conditionals, loops, functions, classes, and data structure from standard library containers.

[Software Demo Video](https://youtu.be/fB-8bFP2Tnc)

# Development Environment

- MinGW Gnu Compiler Collection (GCC)
- Visual Studio Code
- Git/GitHub
- C++ Standard Libraries:
  - `<cctype>`
  - `<cstdlib>`
  - `<ctime>`
  - `<iostream>`
  - `<set>`
  - `<string>`
  - `<vector>`

# Useful Websites

- [C++ Tutorial: W3Schools](https://www.w3schools.com/cpp/)
- [C++ Documentation](https://cplusplus.com/)
- [MSYS2](https://www.msys2.org/)

# Future Work

- Improve the UI by showing a clearer “keyboard” status (letters marked as G/Y/.)
- Expand the word list and add an option to load words from a file.
- Add a “replay” feature.