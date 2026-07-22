# 🔠 Word Search Puzzle Game

A console-based Word Search Puzzle Game developed in C++ as a Programming Fundamentals project. The game allows players to search for words in a character grid across multiple difficulty levels while supporting game saving, resuming, scoring, and leaderboard management using text files.

---

# 📌 Project Overview

The objective of the game is to find valid words hidden inside a board of characters. Words can appear horizontally, vertically, diagonally, and in reverse directions depending on the selected difficulty level.

The project demonstrates core Programming Fundamentals concepts including arrays, file handling, functions, searching algorithms, menu-driven programming, and basic game development.

---

# ✨ Features

- 🎮 Menu-driven console application
- 🆕 Start a new game
- ▶ Resume previously saved game
- 💾 Pause and save current game
- 📖 Dictionary-based word validation
- 🔍 Search words in multiple directions
- 📊 Score tracking
- ❤️ Three-life gameplay system
- 🏆 High score management
- 📂 File-based data storage
- 🎯 Three difficulty levels

---

# 🎯 Difficulty Levels

### Easy

- Horizontal search
- Vertical search

### Medium

- Horizontal (Forward & Reverse)
- Vertical (Forward & Reverse)

### Difficult

- Horizontal
- Vertical
- Diagonal
- Reverse Diagonal
- Forward & Backward Search

---

# 🛠️ Technologies Used

| Component | Technology |
|-----------|------------|
| Programming Language | C++ |
| Development Environment | Visual Studio |
| Data Storage | Text Files |
| Programming Concepts | Arrays, Functions, File Handling, Searching Algorithms |

---

# ⚙️ Project Workflow

### 1️⃣ Main Menu

Players can choose to:

- New Game
- Resume Game
- Select Difficulty
- View High Scores
- Exit

---

### 2️⃣ New Game

- Enter player name
- Load board from `board.txt`
- Display puzzle board
- Start searching words

---

### 3️⃣ Word Validation

Each entered word is:

- Verified using `dictionary.txt`
- Searched within the puzzle board

---

### 4️⃣ Word Search

The game searches words in:

- Horizontal
- Vertical
- Diagonal
- Reverse Horizontal
- Reverse Vertical
- Reverse Diagonal

Depending on the selected difficulty level.

---

### 5️⃣ Scoring System

- Correct Word → +10 Points
- Incorrect Word → Lose One Life
- Maximum Lives → 3

---

### 6️⃣ Pause & Resume

Players can pause the game at any time.

The current board state is saved in:

```
Pausedgame.txt
```

The game can later be resumed from the saved state.

---

### 7️⃣ High Score Management

The game stores the Top 5 player scores inside:

```
Highrecord.txt
```

Players can view the leaderboard from the main menu.

---

# 📂 Project Structure

```text
Word_Search_Puzzle_Game/
│
├── README.md
├── LICENSE
├── .gitignore
├── PF Project.cpp
├── board.txt
├── dictionary.txt
├── Pausedgame.txt
├── highrecord.txt
├── solves.txt
```

---

# 📚 Programming Concepts

- Arrays
- 2D Arrays
- Functions
- File Handling
- Searching Algorithms
- String Manipulation
- Menu-Driven Programming
- Conditional Statements
- Loops

---

# 👨‍💻 Author

**Usman Zafar**

BS Computer Science Graduate

---

## ⭐ If you found this project useful, consider giving it a star!