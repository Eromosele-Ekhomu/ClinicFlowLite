/*
* FILE          : input.c
* PROJECT       : SENG1050 - Term Project: ClinicFlow Lite
* PROGRAMMER    : Eromosele Ekhomu
* FIRST VERSION : 2026-12-02
* DESCRIPTION   :
*   Input layer. Reads every line with fgets and checks it with sscanf, so
*   letters, extra characters, blank lines and out-of-range values are all
*   rejected with a message instead of breaking the program.
*/

#pragma warning(disable : 4996)
#include "clinic.h"
#include "input.h"

#define LINE_SIZE 100

/*
* FUNCTION    : ReadLine
* DESCRIPTION : Reads one line from the keyboard and removes the newline.
*               If the line is longer than the buffer, the rest is thrown away.
* PARAMETERS  : char* buffer : where the text is stored
*               int size     : size of the buffer
* RETURNS     : int : 1 if read, 0 if the line was too long or input ended
*/
static int ReadLine(char* buffer, int size)
{
    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return 0;
    }

    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';
        return 1;
    }

    // no newline means the line was too long: clear the rest of it
    int ch = getchar();
    while (ch != '\n' && ch != EOF)
    {
        ch = getchar();
    }
    return 0;
}

/*
* FUNCTION    : IsBlank
* DESCRIPTION : Checks whether a string is empty or only spaces/tabs.
* PARAMETERS  : const char* text : the string to check
* RETURNS     : int : 1 if blank, 0 if it has a visible character
*/
static int IsBlank(const char* text)
{
    while (*text != '\0')
    {
        if (*text != ' ' && *text != '\t')
        {
            return 0;
        }
        text++;
    }
    return 1;
}

/*
* FUNCTION    : ReadWholeNumber
* DESCRIPTION : Reads a line and accepts it only if it is a single whole
*               number with nothing else after it (e.g. "12abc" is rejected).
* PARAMETERS  : int* value : where the number is stored
* RETURNS     : int : 1 if a valid number was read, 0 if not
*/
static int ReadWholeNumber(int* value)
{
    char line[LINE_SIZE];
    char extra;

    if (!ReadLine(line, LINE_SIZE))
    {
        return 0;
    }
    return sscanf(line, "%d %c", value, &extra) == 1;
}

/*
* FUNCTION    : GetMenuChoice
* DESCRIPTION : Reads the user's menu choice.
* PARAMETERS  : none
* RETURNS     : int : the number entered, or -1 if it was not a number
*/
int GetMenuChoice(void)
{
    int choice = 0;

    printf("Enter your choice: ");
    if (!ReadWholeNumber(&choice))
    {
        return -1;
    }
    return choice;
}

/*
* FUNCTION    : GetPatientID
* DESCRIPTION : Asks for a patient ID until a whole number from
*               MIN_ID to MAX_ID is entered.
* PARAMETERS  : none
* RETURNS     : int : a valid patient ID
*/
int GetPatientID(void)
{
    int id = 0;

    while (1)
    {
        printf("Enter patient ID (%d-%d): ", MIN_ID, MAX_ID);
        if (ReadWholeNumber(&id) && id >= MIN_ID && id <= MAX_ID)
        {
            return id;
        }
        printf("Invalid ID. Please enter a 4-digit number from %d to %d.\n", MIN_ID, MAX_ID);
    }
}

/*
* FUNCTION    : GetPatientName
* DESCRIPTION : Asks for a patient name until one is entered that is not
*               blank and not longer than MAX_NAME_LENGTH characters.
* PARAMETERS  : char* name : where the name is stored
*                            (must hold MAX_NAME_LENGTH + 1 characters)
* RETURNS     : void
*/
void GetPatientName(char* name)
{
    char line[LINE_SIZE];

    while (1)
    {
        printf("Enter patient name: ");
        if (!ReadLine(line, LINE_SIZE) || strlen(line) > MAX_NAME_LENGTH)
        {
            printf("Name is too long. Please use %d characters or fewer.\n", MAX_NAME_LENGTH);
        }
        else if (IsBlank(line))
        {
            printf("Name cannot be blank.\n");
        }
        else
        {
            strcpy(name, line);
            return;
        }
    }
}