/*
* FILE          : queue.c
* PROJECT       : SENG1050 - Term Project: ClinicFlow Lite
* PROGRAMMER    : Eromosele Ekhomu
* FIRST VERSION : 2026-12-02
* DESCRIPTION   :
*   Linked FIFO queue for the waiting line. Patients are only added at the
*   Back and only removed from the Front, both in O(1). Queue nodes point to
*   records owned by the hash table, so this file frees only its own nodes.
*/

#pragma warning(disable : 4996)
#include "clinic.h"

/*
* FUNCTION    : InitializeQueue
* DESCRIPTION : Allocates an empty queue (Front and Back are NULL).
* PARAMETERS  : none
* RETURNS     : Queue* : the new queue, or NULL if memory ran out
*/
Queue* InitializeQueue(void)
{
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    if (queue == NULL)
    {
        return NULL;
    }
    queue->Front = NULL;
    queue->Back = NULL;
    return queue;
}

/*
* FUNCTION    : IsQueueEmpty
* DESCRIPTION : Checks whether anyone is waiting.
* PARAMETERS  : Queue* queue : the queue to check
* RETURNS     : int : 1 if empty, 0 if not
*/
int IsQueueEmpty(Queue* queue)
{
    return queue->Front == NULL;
}

/*
* FUNCTION    : Enqueue
* DESCRIPTION : Adds a patient to the BACK of the queue in O(1).
* PARAMETERS  : Queue* queue     : the queue to add to
*               Patient* patient : the record to add
* RETURNS     : int : SUCCESS, or ERROR_NO_MEMORY if the node could not be made
*/
int Enqueue(Queue* queue, Patient* patient)
{
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (newNode == NULL)
    {
        return ERROR_NO_MEMORY;
    }
    newNode->Record = patient;
    newNode->NextNode = NULL;

    if (IsQueueEmpty(queue))
    {
        queue->Front = newNode;
    }
    else
    {
        queue->Back->NextNode = newNode;
    }
    queue->Back = newNode;
    return SUCCESS;
}

/*
* FUNCTION    : Dequeue
* DESCRIPTION : Removes the patient at the FRONT of the queue in O(1) and
*               frees that queue node (the record itself is kept).
* PARAMETERS  : Queue* queue : the queue to remove from
* RETURNS     : Patient* : the patient removed, or NULL if the queue is empty
*/
Patient* Dequeue(Queue* queue)
{
    if (IsQueueEmpty(queue))
    {
        return NULL;
    }

    QueueNode* oldFront = queue->Front;
    Patient* patient = oldFront->Record;

    queue->Front = oldFront->NextNode;
    if (queue->Front == NULL)
    {
        // queue is now empty, so Back must not point at the freed node
        queue->Back = NULL;
    }
    free(oldFront);
    return patient;
}

/*
* FUNCTION    : PrintQueue
* DESCRIPTION : Prints everyone waiting, front to back, with their position.
*               Read-only: nothing is removed or changed.
* PARAMETERS  : Queue* queue : the queue to print
* RETURNS     : void
*/
void PrintQueue(Queue* queue)
{
    int position = 1;
    QueueNode* current = queue->Front;

    while (current != NULL)
    {
        printf("  %d. ", position);
        PrintPatient(current->Record);
        position++;
        current = current->NextNode;
    }
}

/*
* FUNCTION    : FreeQueue
* DESCRIPTION : Frees every queue node and the queue itself.
*               Patient records are NOT freed here; the hash table owns them.
* PARAMETERS  : Queue* queue : the queue to free
* RETURNS     : void
*/
void FreeQueue(Queue* queue)
{
    if (queue == NULL)
    {
        return;
    }

    QueueNode* current = queue->Front;
    while (current != NULL)
    {
        QueueNode* next = current->NextNode;
        free(current);
        current = next;
    }
    free(queue);
}