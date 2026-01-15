#include <stdio.h>

/*
  Used after scanf   
*/ 
void clearStdin() 
{
    int clean;
    clean = getchar();
    while (clean != '\n')
    {
        clean = getchar();
    }
}

int checkLetter(char letter, char arr[], int arrSize)
{
    int x = 1;
    for (int i = 0; i < arrSize; i++)
    {
        if (letter == arr[i])
        {
            x = 0;
            break;
        }
    }
    return x;
}

void checkWord(char word[], int size, char letter, int x[])
{
    for (int i = 0; i < size; i++)
    {
        if (word[i] == ' ')
        {
            continue;
        }
        else if (word[i] == letter)
        {
            x[0] = 1;
            x[i + 1] = i;
        }
    }
}

int checkComplete(char word[], int size)
{
    for (int i = 0; i < size; i++)
    {
        if (word[i] == 45)
        {
            return 1;
        }
    }
    return 0;
}
