#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- STRUCTURE ---------- */

struct Question {
    int id;
    char question[200];
    char optionA[50];
    char optionB[50];
    char optionC[50];
    char optionD[50];
    char correctOption;
};

/* ---------- FUNCTION DECLARATIONS ---------- */

void mainMenu();
void adminMenu();
void userMenu();

void addQuestion();
void viewQuestions();
void updateQuestion();
void deleteQuestion();
void startQuiz();

int questionExists(int id);

/* ---------- MAIN FUNCTION ---------- */

int main() {
    mainMenu();
    return 0;
}

/* ---------- MAIN MENU ---------- */

void mainMenu() {
    int choice;

    do {
        printf("\n===== QUIZ APPLICATION =====\n");
        printf("1. Admin\n");
        printf("2. User\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                adminMenu();
                break;
            case 2:
                userMenu();
                break;
            case 0:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 0);
}

/* ---------- ADMIN MENU ---------- */

void adminMenu() {
    int choice;

    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Question\n");
        printf("2. View Questions\n");
        printf("3. Update Question\n");
        printf("4. Delete Question\n");
        printf("0. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addQuestion();
                break;
            case 2:
                viewQuestions();
                break;
            case 3:
                updateQuestion();
                break;
            case 4:
                deleteQuestion();
                break;
            case 0:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 0);
}

/* ---------- USER MENU ---------- */

void userMenu() {
    int choice;

    do {
        printf("\n===== USER MENU =====\n");
        printf("1. Start Quiz\n");
        printf("0. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                startQuiz();
                break;
            case 0:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 0);
}

/* ---------- ADD QUESTION ---------- */

void addQuestion() {
    FILE *fp;
    struct Question q;

    fp = fopen("questions.dat", "ab");
    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("\nEnter Question ID: ");
    scanf("%d", &q.id);

    if (questionExists(q.id)) {
        printf("Question ID already exists!\n");
        fclose(fp);
        return;
    }

    getchar(); // clear buffer

    printf("Enter Question: ");
    gets(q.question);

    printf("Option A: ");
    gets(q.optionA);

    printf("Option B: ");
    gets(q.optionB);

    printf("Option C: ");
    gets(q.optionC);

    printf("Option D: ");
    gets(q.optionD);

    printf("Correct Option (A/B/C/D): ");
    scanf(" %c", &q.correctOption);

    fwrite(&q, sizeof(q), 1, fp);
    fclose(fp);

    printf("Question added successfully!\n");
}

/* ---------- VIEW QUESTIONS ---------- */

void viewQuestions() {
    FILE *fp;
    struct Question q;

    fp = fopen("questions.dat", "rb");
    if (fp == NULL) {
        printf("No questions found!\n");
        return;
    }

    printf("\n===== QUESTION LIST =====\n");

    while (fread(&q, sizeof(q), 1, fp)) {
        printf("\nID: %d", q.id);
        printf("\nQ: %s", q.question);
        printf("\nA. %s", q.optionA);
        printf("\nB. %s", q.optionB);
        printf("\nC. %s", q.optionC);
        printf("\nD. %s", q.optionD);
        printf("\nCorrect: %c\n", q.correctOption);
    }

    fclose(fp);
}

/* ---------- UPDATE QUESTION ---------- */

void updateQuestion() {
    FILE *fp;
    struct Question q;
    int id, found = 0;

    fp = fopen("questions.dat", "rb+");
    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Question ID to update: ");
    scanf("%d", &id);

    while (fread(&q, sizeof(q), 1, fp)) {
        if (q.id == id) {
            found = 1;
            getchar();

            printf("Enter new Question: ");
            gets(q.question);

            printf("Option A: ");
            gets(q.optionA);

            printf("Option B: ");
            gets(q.optionB);

            printf("Option C: ");
            gets(q.optionC);

            printf("Option D: ");
            gets(q.optionD);

            printf("Correct Option: ");
            scanf(" %c", &q.correctOption);

            fseek(fp, -sizeof(q), SEEK_CUR);
            fwrite(&q, sizeof(q), 1, fp);
            printf("Question updated!\n");
            break;
        }
    }

    if (!found)
        printf("Question not found!\n");

    fclose(fp);
}

/* ---------- DELETE QUESTION ---------- */

void deleteQuestion() {
    FILE *fp, *temp;
    struct Question q;
    int id, found = 0;

    fp = fopen("questions.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Question ID to delete: ");
    scanf("%d", &id);

    while (fread(&q, sizeof(q), 1, fp)) {
        if (q.id != id) {
            fwrite(&q, sizeof(q), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("questions.dat");
    rename("temp.dat", "questions.dat");

    if (found)
        printf("Question deleted successfully!\n");
    else
        printf("Question not found!\n");
}

/* ---------- START QUIZ ---------- */

void startQuiz() {
    FILE *fp;
    struct Question q;
    char answer;
    int score = 0, total = 0;

    fp = fopen("questions.dat", "rb");
    if (fp == NULL) {
        printf("No questions available!\n");
        return;
    }

    printf("\n===== QUIZ STARTED =====\n");

    while (fread(&q, sizeof(q), 1, fp)) {
        printf("\n%s", q.question);
        printf("\nA. %s", q.optionA);
        printf("\nB. %s", q.optionB);
        printf("\nC. %s", q.optionC);
        printf("\nD. %s", q.optionD);
        printf("\nYour answer: ");
        scanf(" %c", &answer);

        if (answer == q.correctOption || answer == q.correctOption + 32)
            score++;

        total++;
    }

    fclose(fp);

    printf("\n===== RESULT =====\n");
    printf("Total Questions: %d\n", total);
    printf("Score: %d\n", score);
}

/* ---------- CHECK QUESTION EXISTS ---------- */

int questionExists(int id) {
    FILE *fp;
    struct Question q;

    fp = fopen("questions.dat", "rb");
    if (fp == NULL)
        return 0;

    while (fread(&q, sizeof(q), 1, fp)) {
        if (q.id == id) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}
