/*
* FILE          : main.c
* PROJECT       : SENG1050 - Term Project: ClinicFlow Lite
* PROGRAMMER    : Eromosele Ekhomu
* FIRST VERSION : 2026-12-02
* DESCRIPTION   :
*   Menu-driven walk-in clinic system. Patients are registered into a hash
*   table (lookup by ID) and a binary search tree (alphabetical list), and
*   checked in to a FIFO waiting queue. All memory is freed on exit.
*/

#pragma warning(disable : 4996)
#include "clinic.h"
#include "input.h"

#define MENU_REGISTER   1
#define MENU_LOOKUP     2
#define MENU_LIST       3
#define MENU_CHECK_IN   4
#define MENU_CALL_NEXT  5
#define MENU_VIEW_WAIT  6
#define MENU_EXIT       7

/*
* FUNCTION    : PrintMenu
* DESCRIPTION : Displays the main menu.
* PARAMETERS  : none
* RETURNS     : void
*/
static void PrintMenu(void)
{
    printf("\n===== ClinicFlow Lite =====\n");
    printf("%d. Register patient\n", MENU_REGISTER);
    printf("%d. Look up patient by ID\n", MENU_LOOKUP);
    printf("%d. List patients alphabetically\n", MENU_LIST);
    printf("%d. Check in patient\n", MENU_CHECK_IN);
    printf("%d. Call next patient\n", MENU_CALL_NEXT);
    printf("%d. View waiting line\n", MENU_VIEW_WAIT);
    printf("%d. Exit\n", MENU_EXIT);
}

/*
* FUNCTION    : main
* DESCRIPTION : Runs the menu loop until the user chooses Exit,
*               then frees all memory.
* PARAMETERS  : none
* RETURNS     : int : 0 on normal exit, 1 if memory could not be allocated
*/
int main(void)
{
    Clinic* clinic = InitializeClinic();
    if (clinic == NULL)
    {
        printf("Error: out of memory.\n");
        return 1;
    }

    int choice = 0;
    while (choice != MENU_EXIT)
    {
        PrintMenu();
        choice = GetMenuChoice();

        switch (choice)
        {
        case MENU_REGISTER:
        {
            char name[MAX_NAME_LENGTH + 1];
            int id = GetPatientID();
            GetPatientName(name);

            int status = RegisterPatient(clinic, id, name);
            if (status == SUCCESS)
            {
                printf("Patient %d (%s) registered.\n", id, name);
            }
            else if (status == ERROR_DUPLICATE_ID)
            {
                printf("Error: patient ID %d is already registered.\n", id);
            }
            else
            {
                printf("Error: out of memory. Patient not fully registered.\n");
            }
            break;
        }
        case MENU_LOOKUP:
        {
            int id = GetPatientID();
            Patient* patient = SearchByID(clinic->Patients, id);
            if (patient != NULL)
            {
                printf("Found: ");
                PrintPatient(patient);
            }
            else
            {
                printf("No patient registered with ID %d.\n", id);
            }
            break;
        }
        case MENU_LIST:
            if (clinic->NameRoot == NULL)
            {
                printf("No patients registered yet.\n");
            }
            else
            {
                printf("Patients (A-Z):\n");
                PrintInOrder(clinic->NameRoot);
            }
            break;
        case MENU_CHECK_IN:
        {
            int id = GetPatientID();
            int status = CheckInPatient(clinic, id);
            if (status == SUCCESS)
            {
                printf("Patient %d checked in.\n", id);
            }
            else if (status == ERROR_NOT_FOUND)
            {
                printf("Error: no patient registered with ID %d.\n", id);
            }
            else if (status == ERROR_ALREADY_WAIT)
            {
                printf("Error: patient %d is already in the waiting line.\n", id);
            }
            else
            {
                printf("Error: out of memory. Patient not checked in.\n");
            }
            break;
        }
        case MENU_CALL_NEXT:
        {
            Patient* patient = CallNextPatient(clinic);
            if (patient != NULL)
            {
                printf("Now calling: ");
                PrintPatient(patient);
            }
            else
            {
                printf("The waiting line is empty.\n");
            }
            break;
        }
        case MENU_VIEW_WAIT:
            if (IsQueueEmpty(clinic->WaitingLine))
            {
                printf("The waiting line is empty.\n");
            }
            else
            {
                printf("Waiting line (front to back):\n");
                PrintQueue(clinic->WaitingLine);
            }
            break;
        case MENU_EXIT:
            printf("Freeing memory and exiting. Goodbye!\n");
            break;
        default:
            printf("Invalid choice. Please enter a number from %d to %d.\n", MENU_REGISTER, MENU_EXIT);
            break;
        }
    }

    FreeClinic(clinic);
    return 0;
}