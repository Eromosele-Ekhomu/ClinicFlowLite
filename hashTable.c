/*
* FILE          : hashTable.c
* PROJECT       : SENG1050 - Term Project: ClinicFlow Lite
* PROGRAMMER    : Eromosele Ekhomu
* FIRST VERSION : 2026-12-02
* DESCRIPTION   :
*   Hash table of patient records keyed by patient ID. Uses 10 buckets,
*   hash = ID % 10, and separate chaining to handle collisions.
*   The hash table owns the patient records and frees each one exactly once.
*/

#pragma warning(disable : 4996)
#include "clinic.h"

/*
* FUNCTION    : InitializeHashTable
* DESCRIPTION : Allocates a hash table and sets every bucket to empty (NULL).
* PARAMETERS  : none
* RETURNS     : HashTable* : the new table, or NULL if memory ran out
*/
HashTable* InitializeHashTable(void)
{
    HashTable* hashTable = (HashTable*)malloc(sizeof(HashTable));
    if (hashTable == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        hashTable->Table[i] = NULL;
    }
    return hashTable;
}

/*
* FUNCTION    : GenerateHash
* DESCRIPTION : Turns a patient ID into a bucket index (ID % TABLE_SIZE).
*               The same ID always gives the same index.
* PARAMETERS  : int id : the patient ID
* RETURNS     : int    : bucket index from 0 to TABLE_SIZE - 1
*/
int GenerateHash(int id)
{
    return id % TABLE_SIZE;
}

/*
* FUNCTION    : InsertWithSeparateChaining
* DESCRIPTION : Adds a patient record to its bucket. If the bucket already
*               has nodes (a collision), the new node is added to the end
*               of that bucket's chain. The caller checks for duplicates first.
* PARAMETERS  : HashTable* hashTable : the table to insert into
*               Patient* patient     : the record to store
* RETURNS     : int : SUCCESS, or ERROR_NO_MEMORY if the node could not be made
*/
int InsertWithSeparateChaining(HashTable* hashTable, Patient* patient)
{
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    if (newNode == NULL)
    {
        return ERROR_NO_MEMORY;
    }
    newNode->Record = patient;
    newNode->NextNode = NULL;

    int index = GenerateHash(patient->ID);

    if (hashTable->Table[index] == NULL)
    {
        // empty bucket: the new node starts the chain
        hashTable->Table[index] = newNode;
    }
    else
    {
        // collision: walk to the end of the chain and attach the new node
        HashNode* current = hashTable->Table[index];
        while (current->NextNode != NULL)
        {
            current = current->NextNode;
        }
        current->NextNode = newNode;
    }
    return SUCCESS;
}

/*
* FUNCTION    : SearchByID
* DESCRIPTION : Finds a patient by ID. Only the one bucket for that ID
*               is searched, not the whole table.
* PARAMETERS  : HashTable* hashTable : the table to search
*               int id               : the patient ID to find
* RETURNS     : Patient* : the matching record, or NULL if not registered
*/
Patient* SearchByID(HashTable* hashTable, int id)
{
    HashNode* current = hashTable->Table[GenerateHash(id)];

    while (current != NULL)
    {
        if (current->Record->ID == id)
        {
            return current->Record;
        }
        current = current->NextNode;
    }
    return NULL;
}

/*
* FUNCTION    : FreeHashTable
* DESCRIPTION : Frees every chain node, every patient record and the table.
*               This is the only place patient records are freed.
* PARAMETERS  : HashTable* hashTable : the table to free
* RETURNS     : void
*/
void FreeHashTable(HashTable* hashTable)
{
    if (hashTable == NULL)
    {
        return;
    }

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = hashTable->Table[i];
        while (current != NULL)
        {
            HashNode* next = current->NextNode;
            free(current->Record);
            free(current);
            current = next;
        }
        hashTable->Table[i] = NULL;
    }
    free(hashTable);
}