#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h> 

typedef struct {
    char name[50];
    int score;
} Player;

void displayMenu();
void startGame(Player *player);
void saveScore(Player *player);
int generateQuestion();

int main() {
    Player player;
    int choice;

    printf("Welcome to the Mathematical Problem-Solving Game!\n");
    printf("Enter your name: ");
    
    fgets(player.name, sizeof(player.name), stdin);
    
    size_t len = strlen(player.name);
    if (len > 0 && player.name[len - 1] == '\n') {
        player.name[len - 1] = '\0';  
    }

    player.score = 0;
    
    srand(time(0));  

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');  
            continue;
        }

        switch (choice) {
            case 1:
                startGame(&player);
                break;
            case 2:
                printf("Your current score: %d\n", player.score);
                break;
            case 3:
                saveScore(&player);
                printf("Thank you for playing, %s! Your score has been saved.\n", player.name);
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

void displayMenu() {
    printf("\n--- Main Menu ---\n");
    printf("1. Start Game\n");
    printf("2. View Current Score\n");
    printf("3. Save and Exit\n");
}

void startGame(Player *player) {
    int numQuestions = 5;
    int correctAnswers = 0;

    printf("\nStarting the game! Answer the questions correctly.\n");

    for (int i = 0; i < numQuestions; i++) {
        printf("\nQuestion %d:\n", i + 1);
        if (generateQuestion()) {
            printf("Correct!\n");
            correctAnswers++;
        } else {
            printf("Wrong answer.\n");
        }
    }

    player->score += correctAnswers * 10; 
    printf("\nGame over! You answered %d out of %d questions correctly.\n", correctAnswers, numQuestions);
    printf("Your total score is now: %d\n", player->score);
}

int generateQuestion() {
    int num1, num2, answer, userAnswer;
    char mathOperator;  
    int operators[] = {'+', '-', '*'}; 

    num1 = rand() % 10 + 1;
    num2 = rand() % 10 + 1;
    mathOperator = operators[rand() % 3];  

    switch (mathOperator) {  
        case '+':
            answer = num1 + num2;
            break;
        case '-':
            answer = num1 - num2;
            break;
        case '*':
            answer = num1 * num2;
            break;
}

    printf("What is %d %c %d? ", num1, mathOperator, num2);
    
    if (scanf("%d", &userAnswer) != 1) {
        printf("Invalid answer. Please enter a number.\n");
        while (getchar() != '\n');
        return 0; 
    }

    return userAnswer == answer;
}

void saveScore(Player *player) {
    FILE *file = fopen("scores.txt", "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(file, "Name: %s, Score: %d\n", player->name, player->score);
    fclose(file);
    printf("Score saved successfully!\n");
}
