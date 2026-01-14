# Quiz Application (C)

A menu-driven, console-based quiz application developed in C as part of academic practice.  
The application allows an administrator to manage quiz questions and enables users to attempt the quiz using file-based data storage.

---

## Features

### Admin Functions
- Add new quiz questions
- View all existing questions
- Update a question by its ID
- Delete a question by its ID

### User Functions
- Attempt the quiz
- Answer multiple-choice questions
- View final score after quiz completion

---

## Technical Details

- **Language:** C  
- **Data Storage:** Binary file (`questions.dat`)  
- **Core Concepts Used:**
  - Structures
  - File handling (`fopen`, `fread`, `fwrite`, `fseek`)
  - Modular programming with functions
  - Menu-driven control flow

---

## Project Files

- `quiz.c` – Main source code
- `questions.dat` – Binary file storing quiz questions (auto-generated)

---

## How to Compile and Run

Using GCC:

```bash
gcc quiz.c -o quiz
./quiz
