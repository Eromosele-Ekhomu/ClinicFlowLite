/*
* FILE          : clinic.h
* PROJECT       : SENG1050 - Term Project: ClinicFlow Lite
* PROGRAMMER    : Eromosele Ekhomu
* FIRST VERSION : 2026-12-02
* DESCRIPTION   :
*   Shared constants, structures and function prototypes for ClinicFlow Lite.
*   Each patient record is allocated once. The hash table (lookup by ID),
*   the binary search tree (alphabetical list) and the waiting queue (FIFO)
*   all store a pointer to that same record. The hash table owns the records
*   and is the only structure that frees them.
*/

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE      10      // number of hash table buckets
#define MIN_ID          1000    // smallest valid patient ID
#define MAX_ID          9999    // largest valid patient ID
#define MAX_NAME_LENGTH 30      // longest name allowed (characters)

// Status codes returned by the clinic functions
#define SUCCESS             0
#define ERROR_DUPLICATE_ID  1
#define ERROR_NOT_FOUND     2
#define ERROR_ALREADY_WAIT  3
#define ERROR_NO_MEMORY     4

// One patient record (allocated once, shared by all three structures)
typedef struct Patient
{
    int ID;
    char Name[MAX_NAME_LENGTH + 1];
    int IsWaiting;      // 1 while in the queue, so check-in never searches the queue
} Patient;

// Hash table: separate chaining, one linked chain per bucket
typedef struct HashNode
{
    Patient* Record;
    struct HashNode* NextNode;
} HashNode;

typedef struct HashTable
{
    HashNode* Table[TABLE_SIZE];
} HashTable;

// Binary search tree ordered by patient name
typedef struct TreeNode
{
    Patient* Record;
    struct TreeNode* LeftChild;
    struct TreeNode* RightChild;
} TreeNode;

// Waiting line: linked FIFO queue (add at Back, remove from Front)
typedef struct QueueNode
{
    Patient* Record;
    struct QueueNode* NextNode;
} QueueNode;

typedef struct Queue
{
    QueueNode* Front;
    QueueNode* Back;
} Queue;

// The whole clinic: the three data structures together
typedef struct Clinic
{
    HashTable* Patients;
    TreeNode* NameRoot;
    Queue* WaitingLine;
} Clinic;

// hashTable.c
HashTable* InitializeHashTable(void);
int GenerateHash(int id);
int InsertWithSeparateChaining(HashTable* hashTable, Patient* patient);
Patient* SearchByID(HashTable* hashTable, int id);
void FreeHashTable(HashTable* hashTable);

// bst.c
TreeNode* InitializeTreeNode(Patient* patient);
TreeNode* InsertByName(TreeNode* node, Patient* patient, int* status);
void PrintInOrder(TreeNode* node);
void FreeTree(TreeNode* node);

// queue.c
Queue* InitializeQueue(void);
int IsQueueEmpty(Queue* queue);
int Enqueue(Queue* queue, Patient* patient);
Patient* Dequeue(Queue* queue);
void PrintQueue(Queue* queue);
void FreeQueue(Queue* queue);

// clinic.c
Clinic* InitializeClinic(void);
int RegisterPatient(Clinic* clinic, int id, const char* name);
int CheckInPatient(Clinic* clinic, int id);
Patient* CallNextPatient(Clinic* clinic);
void PrintPatient(Patient* patient);
void FreeClinic(Clinic* clinic);