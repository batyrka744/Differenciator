#pragma once
#include "../Diff.h"

typedef double type_t;


void RecReading(Project* project);


Node_t* GetG(Project* project);

Node_t* GetE(Project* project);

Node_t* GetT(Project* project);

Node_t* GetS(Project* project);

Node_t* GetP(Project* project);

Node_t* GetN(Project* project);

Node_t* GetI(Project* project);

void GetId(Project* project, char* str);

void SyntaxError();
