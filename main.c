#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include "functions.h"

int main()
{
    bool game = false;
    bool win = false;
    char play;
    int round = 0;
    int score = 0;
    int lives = 3;
    int count;
    char choice;
    char *arr[] = {"chat", "chien", "lapin", "cheval", "mouton", "canard", "oie", "poisson", "voiture", "camion", "bus", "noir", "singe"};  //Avoir les différents mots dans un autre fichier !
    char used[27] = {};

    srand(time(NULL));
    printf("Lancer le jeu ? Oui (y) / Non (n) : ");
    scanf("%1c", &play);
    // Variables's value verification with ASCII
    if (play != 89 && play != 121)
    {
        printf("Fin du jeu\n");
        return 0;
    }
    game = !game; //Start the game
    clearStdin(); //Clear standart input
    while (game) // Game in progress
    {
        int randomNumber = rand() % (sizeof(arr) / sizeof(arr[0])); // Random number
        int sizeLetter = strlen(arr[randomNumber]); //Number of letters in the word
        int sizeTotal = sizeLetter + 1; // Number of letters + \0
        int *duplicates = malloc((sizeTotal)*sizeof *duplicates); // Array for duplicates letter with dynamic memories
        char word[sizeTotal]; // Defining size of the word to guess  
        char searchWord[sizeTotal]; // Defining size of the word player will add letter
        round++; //Round incrementation
        count = 0; // Numbers of letter used
        printf("Début de la manche %d\n", round);
        strcpy(word, arr[randomNumber]); // Word to guess
        // Making the word see by the player look '----'
        for (int i = 0; i < sizeLetter; i++)
        {
            searchWord[i] = '-';
        }
        searchWord[sizeLetter] = '\0'; // Add \0 to finish the string
        printf("Voici le mot à trouver : %s\n", searchWord);
        while (lives > 0 && win == false) // Round continue if player have more than 0 lives or he didn't find the word
        {
            duplicates[0] = 0; // Reset the duplicate letters
            printf("Nombres de vies restantes : %d\n", lives);
            printf("Choisir une lettre : ");
            scanf("%1c", &choice);
            clearStdin();
            // Rajoute les lettre avec accents !!!
            if (64 < choice && choice < 90) // Upper case letter
            {
                choice = tolower(choice);
            }
            else if (96 > choice || choice > 122) // Not a letter
            {
                printf("Valeur incorrect\n");
                continue;
            }

            int sizeUsed = sizeof(used) / sizeof(used[0]); // Number of letter already used

            if (checkLetter(choice, used, sizeUsed) == 1)
            {
                used[count] = choice; // Add the letter to used letter
                count++;
            }
            else
            {
                printf("Cette lettre a déjà été utilisé !\n");
                continue;
            }

            checkWord(word, sizeLetter, choice, duplicates); // Check if the word is correct
            if (duplicates[0] == 1) // Player's letter is found in the word
            {
                printf("Bonne réponse !\n");
                for (int i = 1; i < sizeTotal; i++)
                {
                    searchWord[duplicates[i]] = choice; // Add the letter to the word seen by the player
                }
                printf("%s\n", searchWord);
            }
            else // Player's letter not found in the word
            {
                printf("Mauvaise réponse !\n");
                printf("%s\n", searchWord);
                lives--; // Lose a life
            }

            for (int i = 1; i < sizeTotal; i++)
            {
                duplicates[i] = ' '; // Reset the array with duplicate letter
            }

            if (checkComplete(searchWord, sizeLetter) == 0)  // See if the word the player have is the same as the word to find
            {
                win = true;
                break;
            }
        }
        if (win == true) // Player win the game
        {
            printf("Bravo, vous avez trouver le mot : %s\n", word);
            win = false;
        }
        else
        {
            printf("Dommage, le mot était : %s\n", word);
        }
        free(duplicates); // Freed memories bloc 
        printf("Continuer le jeu ? Oui (y) : ");
        scanf("%1c", &play);
        clearStdin();
        if (play != 89 && play != 121) // Player don't chose y or Y
        {
            printf("Merci d'avoir joué !\n");
            return 0;
        }
        lives = 3; // Lives go back to 3
        for (int i = 0; i < sizeof(used); i++)
        {
            used[i] = ' '; // Clear the array of used letter
        }
    }

    return 0;
}