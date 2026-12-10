#include "Diff_reader.h"

void RecReading(Project* project) {
    my_assert(project,);
    my_assert(project->file_read != NULL,);

    fgets(project->read_str, LEN, project->file_read);

    project->p = 0;
    project->root = GetG(project);
}

Node_t* GetG(Project* project) {
    my_assert(project, NULL);

    Node_t* val = GetE(project);

    if (project->read_str[project->p] != '$')
        SyntaxError();

    project->p++;
    return val;
}

Node_t* GetE(Project* project) {
    my_assert(project, NULL);
    Node_t* val = GetT(project);

    while (project->read_str[project->p] == '+' || project->read_str[project->p] == '-') {
        char op = project->read_str[project->p];
        project->p++;

        Node_t* val2 = GetT(project);

        if (op == '+')
            val = _ADD(val, val2);
        else
            val = _SUB(val, val2);
    }
    return val;
}

Node_t* GetT(Project* project) {
    my_assert(project, NULL);

    Node_t* val = GetS(project);
    while (project->read_str[project->p] == '*' || project->read_str[project->p] == '/') {
        char op = project->read_str[project->p];
        project->p++;

        Node_t* val2 = GetS(project);
        
        if (op == '*')
            val = _MUL(val, val2);
        else { 
            if (val2->val.type == NUM && val2->val.num == 0) {
                printf(RED "division by 0\n" RESET);
                return val2;
            }
            val = _DIV(val, val2); 
        }
    }
    return val;
}

Node_t* GetS(Project* project) {
    my_assert(project, NULL);

    Node_t* val = GetP(project);
    while (project->read_str[project->p] == '^') {
        char op = project->read_str[project->p];
        project->p++;

        Node_t* val2 = GetP(project);
        
        val = NewOp(POWER, val, val2);
    }
    return val;
}

Node_t* GetP(Project* project) {
    my_assert(project, NULL);

    if (project->read_str[project->p] == '(') {

        project->p++;
        Node_t* val = GetE(project);

        if (project->read_str[project->p] != ')')
            SyntaxError();

        project->p++;
        return val;
    }

    if (project->read_str[project->p] == '-') {
        project->p++;
        return _MUL(_NUM(-1), GetP(project));
    }
    
    if(isalpha(project->read_str[project->p]) || project->read_str[project->p] == '_')
        return GetI(project);

    return GetN(project);
}

Node_t* GetN(Project* project) {
    my_assert(project, NULL);

    type_t val = 0;
    
    int old_p = project->p;
    while ('0' <= project->read_str[project->p] && project->read_str[project->p] <= '9') {
        val = val*10  + project->read_str[project->p] - '0';
        project->p++;
    }
    if (project->p == old_p)
        SyntaxError();

    return _NUM(val);
}

void SyntaxError() {
    printf("ERR\n");
    exit(-1);
}

Node_t* GetI(Project* project) {
    my_assert(project, NULL);

    char name[LEN] = "";

    GetId(project, name);

    if (project->read_str[project->p] != '(') 
        return _VAR(name, &project->vars);
    
    project->p++;

    Node_t* left = GetE(project);
    Node_t* right = NULL;

    if (project->read_str[project->p] == ',') {
        project->p++;
        right = GetE(project);
    }

    if (project->read_str[project->p] != ')')
        SyntaxError();

    project->p++;
    ssize_t founded = find_op_by_name(name);
    my_assert(founded >= 0, NULL);

    return NewOp(OP_TABLE[founded].type, left, right);
}

void GetId(Project* project, char* str) {
    my_assert(project,);
    my_assert(str,);

    if (!isalpha(project->read_str[project->p]) && project->read_str[project->p] != '_')
        SyntaxError();

    for (size_t i = 0; isalnum(project->read_str[project->p]) || project->read_str[project->p] == '_'; i++) {
        str[i] = project->read_str[project->p];
        project->p++;
    }
}
