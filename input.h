/*
* FILE          : input.h
* PROJECT       : SENG1050 - Term Project: ClinicFlow Lite
* PROGRAMMER    : Eromosele Ekhomu
* FIRST VERSION : 2026-12-02
* DESCRIPTION   :
*   Prototypes for the input layer. All prompting and validation of user
*   input happens here, never inside the data structure functions.
*/

#pragma once

int GetMenuChoice(void);
int GetPatientID(void);
void GetPatientName(char* name);