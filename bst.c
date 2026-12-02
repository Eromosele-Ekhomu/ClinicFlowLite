/*
* FILE          : bst.c
* PROJECT       : SENG1050 - Term Project: ClinicFlow Lite
* PROGRAMMER    : Eromosele Ekhomu
* FIRST VERSION : 2026-12-02
* DESCRIPTION   :
*   Binary search tree of patients ordered by name (strcmp). Names that
*   compare equal go to the right subtree. An in-order traversal prints the
*   patients alphabetically. Tree nodes point to records owned by the hash
*   table, so this file frees only its own nodes.
*/

#pragma warning(disable : 4996)
#include "clinic.h"

/*
* FUNCTION    : InitializeTreeNode
* DESCRIPTION : Allocates a tree node for a patient with no children.
* PARAMETERS  : Patient* patient : the record the node points to
* RETURNS     : TreeNode* : the new node, or NULL if memory ran out
*/
TreeNode* InitializeTreeNode(Patient* patient)
{
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (newNode == NULL)
    {
        return NULL;
    }
    newNode->Record = patient;
    newNode->LeftChild = NULL;
    newNode->RightChild = NULL;
    return newNode;
}

/*
* FUNCTION    : InsertByName
* DESCRIPTION : Recursively inserts a patient into the tree by name.
*               Smaller names go left; equal or larger names go right.
*               Called as: root = InsertByName(root, patient, &status);
* PARAMETERS  : TreeNode* node   : root of the current subtree
*               Patient* patient : the record to insert
*               int* status      : set to ERROR_NO_MEMORY if a node could
*                                  not be made (otherwise left unchanged)
* RETURNS     : TreeNode* : root of the subtree after the insert
*/
TreeNode* InsertByName(TreeNode* node, Patient* patient, int* status)
{
    if (node == NULL)
    {
        TreeNode* newNode = InitializeTreeNode(patient);
        if (newNode == NULL)
        {
            *status = ERROR_NO_MEMORY;
        }
        return newNode;
    }

    if (strcmp(patient->Name, node->Record->Name) < 0)
    {
        node->LeftChild = InsertByName(node->LeftChild, patient, status);
    }
    else
    {
        node->RightChild = InsertByName(node->RightChild, patient, status);
    }
    return node;
}

/*
* FUNCTION    : PrintInOrder
* DESCRIPTION : Recursively prints the tree left, node, right, which lists
*               patients in alphabetical order. Does not change the tree.
* PARAMETERS  : TreeNode* node : root of the current subtree
* RETURNS     : void
*/
void PrintInOrder(TreeNode* node)
{
    if (node == NULL)
    {
        return;
    }
    PrintInOrder(node->LeftChild);
    PrintPatient(node->Record);
    PrintInOrder(node->RightChild);
}

/*
* FUNCTION    : FreeTree
* DESCRIPTION : Recursively frees every tree node (children first).
*               Patient records are NOT freed here; the hash table owns them.
* PARAMETERS  : TreeNode* node : root of the subtree to free
* RETURNS     : void
*/
void FreeTree(TreeNode* node)
{
    if (node == NULL)
    {
        return;
    }
    FreeTree(node->LeftChild);
    FreeTree(node->RightChild);
    free(node);
}