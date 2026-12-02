/*
* FILE          : clinic.c
* PROJECT       : SENG1050 - Term Project: ClinicFlow Lite
* PROGRAMMER    : Eromosele Ekhomu
* FIRST VERSION : 2026-12-02
* DESCRIPTION   :
*   Clinic operations that tie the three data structures together:
*   registering a patient (hash table + BST), checking in (queue),
*   calling the next patient, and freeing everything at exit.
*   These functions take arguments and never prompt the user.
*/

#pragma warning(disable : 4996)
#include "clinic.h"

/*
* FUNCTION    : InitializeClinic
* DESCRIPTION : Creates an empty hash table, an empty tree and an empty queue.
* PARAMETERS  : none
* RETURNS     : Clinic* : the new clinic, or NULL if memory ran out
*/
Clinic* InitializeClinic(void)
{
    Clinic* clinic = (Clinic*)malloc(sizeof(Clinic));
    if (clinic == NULL)
    {
        return NULL;
    }

    clinic->Patients = InitializeHashTable();
    clinic->NameRoot = NULL;
    clinic->WaitingLine = InitializeQueue();

    if (clinic->Patients == NULL || clinic->WaitingLine == NULL)
    {
        FreeClinic(clinic);
        return NULL;
    }
    return clinic;
}

/*
* FUNCTION    : RegisterPatient
* DESCRIPTION : Creates ONE patient record and stores a pointer to it in
*               both the hash table and the BST. Rejects a duplicate ID.
* PARAMETERS  : Clinic* clinic   : the clinic
*               int id           : validated patient ID (1000-9999)
*               const char* name : validated patient name
* RETURNS     : int : SUCCESS, ERROR_DUPLICATE_ID or ERROR_NO_MEMORY
*/
int RegisterPatient(Clinic* clinic, int id, const char* name)
{
    if (SearchByID(clinic->Patients, id) != NULL)
    {
        return ERROR_DUPLICATE_ID;
    }

    Patient* patient = (Patient*)malloc(sizeof(Patient));
    if (patient == NULL)
    {
        return ERROR_NO_MEMORY;
    }
    patient->ID = id;
    strncpy(patient->Name, name, MAX_NAME_LENGTH);
    patient->Name[MAX_NAME_LENGTH] = '\0';
    patient->IsWaiting = 0;

    if (InsertWithSeparateChaining(clinic->Patients, patient) != SUCCESS)
    {
        free(patient);
        return ERROR_NO_MEMORY;
    }

    int status = SUCCESS;
    clinic->NameRoot = InsertByName(clinic->NameRoot, patient, &status);
    // If the tree node failed, the record is still owned by the hash table
    // and is freed at exit; it just will not appear in the alphabetical list.
    return status;
}

/*
* FUNCTION    : CheckInPatient
* DESCRIPTION : Adds a registered patient to the BACK of the waiting line.
*               Uses the IsWaiting flag so the queue is never searched.
* PARAMETERS  : Clinic* clinic : the clinic
*               int id         : validated patient ID
* RETURNS     : int : SUCCESS, ERROR_NOT_FOUND, ERROR_ALREADY_WAIT
*                     or ERROR_NO_MEMORY
*/
int CheckInPatient(Clinic* clinic, int id)
{
    Patient* patient = SearchByID(clinic->Patients, id);
    if (patient == NULL)
    {
        return ERROR_NOT_FOUND;
    }
    if (patient->IsWaiting)
    {
        return ERROR_ALREADY_WAIT;
    }

    if (Enqueue(clinic->WaitingLine, patient) != SUCCESS)
    {
        return ERROR_NO_MEMORY;
    }
    patient->IsWaiting = 1;
    return SUCCESS;
}

/*
* FUNCTION    : CallNextPatient
* DESCRIPTION : Removes the patient at the FRONT of the waiting line.
* PARAMETERS  : Clinic* clinic : the clinic
* RETURNS     : Patient* : the patient called, or NULL if no one is waiting
*/
Patient* CallNextPatient(Clinic* clinic)
{
    Patient* patient = Dequeue(clinic->WaitingLine);
    if (patient != NULL)
    {
        patient->IsWaiting = 0;
    }
    return patient;
}

/*
* FUNCTION    : PrintPatient
* DESCRIPTION : Prints one patient's ID and name on a single line.
* PARAMETERS  : Patient* patient : the record to print
* RETURNS     : void
*/
void PrintPatient(Patient* patient)
{
    printf("ID: %d  Name: %s\n", patient->ID, patient->Name);
}

/*
* FUNCTION    : FreeClinic
* DESCRIPTION : Frees the queue nodes, the tree nodes, then the hash table
*               (which frees each patient record exactly once), then the clinic.
* PARAMETERS  : Clinic* clinic : the clinic to free
* RETURNS     : void
*/
void FreeClinic(Clinic* clinic)
{
    if (clinic == NULL)
    {
        return;
    }
    FreeQueue(clinic->WaitingLine);
    FreeTree(clinic->NameRoot);
    FreeHashTable(clinic->Patients);
    free(clinic);
}