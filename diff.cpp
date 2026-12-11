#include "Diff_dump.h"
#include "Reading/Diff_reader.h"

int main() {
    srand(time(NULL));
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Project differentiator = {0};
    init_project(&differentiator);

    StartWork(&differentiator);

    return 0;
}

//------------------------------------------------ GAME FUNCTIONS ---------------------------------------

void init_project(Project* project) {
    my_assert(project,);

    project->file_read = fopen(READ_FILE, "r");
    my_assert(project->file_read,);

    project->tex_file = fopen(TEX_FILE, "w");
    my_assert(project->tex_file,);
    TexDumpBegin(project->tex_file);

    project->vars = {0};
    VarTableInit(&project->vars, 10);
    
    RecReading(project);
    TexDumpFormula(project->root, &project->vars, project->tex_file, "Функция:");

    DiffDump_file(project->root, &project->vars, ERR_OK, LOG_FILE, __LINE__, __func__);
}

void destroy_project(Project* project) {
    my_assert(project,);

    TexDumpEnd(project->tex_file);

    DestroyBranch(project->root);

    VarTableDtor(&project->vars);
    fclose(project->file_read);
}

void StartWork(Project* project) {
    my_assert(project,);

    DiffDump_file(project->root, &project->vars, ERR_OK, LOG_FILE, __LINE__, __func__);
    Play(project);
    
    destroy_project(project);
}

enum modes {
    DEV = 1,
    DEV_IN_POINT = 2,
    MONOTONY = 3,
    CONVEXITY = 4,
    TAYLOR = 5,
    TAYLOR_IN_POINT = 6,
    FULL = 7,
    EXIT = 8
};

void Play(Project* project) {
    bool break_flag = false;
    while (!break_flag) {
        printf("Добро пожаловать! Выберите, что хотите делать с функцией:\n"
                "1. Найти производную любого порядка\n"
                "2. Найти значение производной любого порядка в точке\n"
                "3. Исследовать монотонность функции в точке\n"
                "4. Исследовать выпуклость функции в точке\n"
                "5. Найти многочлен Тейлора функции в окрестности заданной точки\n"
                "6. Посчитать значение многочлена Тейлора в данной точке\n"
                "7. Полное исследование функции\n"
                "8. Выйти\n");

        int mode = 0;

        if(scanf("%d", &mode) != 1)
            break_flag = true;

        switch(mode) {
            
            case DEV: 
                mode_dev(project);
                break;

            case DEV_IN_POINT: 
                mode_dev_in_point(project);
                break;
                
            case MONOTONY: 
                mode_monotony(project);
                break;

            case CONVEXITY: 
                mode_convexity(project);
                break;

            case TAYLOR: 
                mode_taylor(project);
                break;

            case TAYLOR_IN_POINT: 
                mode_taylor_in_point(project);
                break;

            case FULL:
                mode_full(project);
                break;

            case EXIT:
                break_flag = true;
                break;
        }
    }
}

//----------------------------------------------- MODES' FUNCTIONS ---------------------------------------

void mode_full(Project* project) {
    my_assert(project,);

    printf("Введите через пробел степень остаточного члена в форме Пеано и точку,"
            " в окрестности которой нужно разложить\n");

    size_t order = 0;
    double x0 = 0;
    scanf("%zu %lg", &order, &x0);


    Node_t* diffed_node = Simplify(Diff(project->root, 0), &project->vars, project->tex_file);
    TexDumpFormula(diffed_node, &project->vars, project->tex_file, "Первая производная:");

    Node_t* diffed_node2 = Simplify(Diff(diffed_node, 0), &project->vars, project->tex_file);
    TexDumpFormula(diffed_node2, &project->vars, project->tex_file, "Вторая производная:");

    Node_t* polinom = Taylor(project, x0, order);
    TexDumpTaylor(polinom, &project->vars, 0, project->tex_file, order, x0, "Многочлен Тейлора:");
    PlotTaylorGraph(project, polinom, x0, 5.0, PLOT);


    double res = CountVal(diffed_node, project->var_idx, x0);

    if (is_zero(res)) 
        printf("Точка %lg является экстремумом функции\n", x0);
    else if (res > 0) 
        printf("Функция возрастает в точке %lg\n", x0);
    else
        printf("Функция убывает в точке %lg\n", x0);


    double res2 = CountVal(diffed_node2, project->var_idx, x0);

    if (is_zero(res2)) 
        printf("Точка %lg является точкой перегиба функции\n", x0);

    else if (res2 > 0) 
        printf("Функция выпукла вниз в точке %lg\n", x0);

    else
        printf("Функция выпукла вверх в точке %lg\n", x0);


    double res_t = CountVal(polinom, project->var_idx, x0);
    printf("Значение многочлена Тейлора в точке %lg: %lg\n", x0, res_t);

    DestroyBranch(diffed_node);
    DestroyBranch(diffed_node2);
    DestroyBranch(polinom);

    TexDumpImage(project->tex_file, PLOT, "График функции и многочлена Тейлора:");

    char cmd[LEN] = "";
    sprintf(cmd, "start %s", PLOT_PNG);

    system(cmd);
}

void mode_dev(Project* project) {
    my_assert(project,);

    printf("Введите порядок производной\n");
    size_t ord = 0;
    scanf("%zu", &ord);

    Node_t* curr = project->root;

    for (size_t i = 0; i < ord; i++) {
        Node_t* diffed_node = Simplify(Diff(curr, 0), &project->vars, project->tex_file);
        TexDumpFormula(diffed_node, &project->vars, project->tex_file, "Diffed:");
    
        if (curr != project->root) 
            DestroyBranch(curr);
        curr = diffed_node;
    }
    PlotGraph(curr, 0, &project->vars, -5.0, 5.0, PLOT);
}

void mode_dev_in_point(Project* project) {
    my_assert(project,);

    printf("Введите порядок производной и значение точки через пробел\n");
    size_t ord = 0;
    double x = 0;

    scanf("%zu %lg", &ord, &x);
    Node_t* curr = project->root;

    for (size_t i = 0; i < ord; i++) {

        Node_t* diffed_node = Diff(curr, 0);
        TexDumpFormula(diffed_node, &project->vars, project->tex_file, "Diffed:");

        diffed_node = Simplify(diffed_node, &project->vars, project->tex_file);
        TexDumpFormula(diffed_node, &project->vars, project->tex_file, "Simpled:");
        if (curr != project->root) DestroyBranch(curr);

        curr = diffed_node;
    }
    
    double res = CountVal(curr, project->var_idx, x);
    printf("Значение производной порядка %zu в точке %lg: f = %lg\n", ord, x, res);
    PlotGraph(curr, 0, &project->vars, -5.0, 5.0, PLOT);
    if (curr != project->root) DestroyBranch(curr);
}

void mode_monotony(Project* project) {
    my_assert(project,);
    
    printf("Введите точку из области определения функции\n");
    double x = 0;
    scanf("%lg", &x);

    Node_t* diffed_node = Diff(project->root, 0);
    TexDumpFormula(diffed_node, &project->vars, project->tex_file, "Diffed:");

    double res = CountVal(diffed_node, project->var_idx, x);

    if (is_zero(res)) 
        printf("Точка %lg является экстремумом функции\n", x);
    else if (res > 0) 
        printf("Функция возрастает в точке %lg\n", x);
    else
        printf("Функция убывает в точке %lg\n", x);

    PlotGraph(diffed_node, 0, &project->vars, -5.0, 5.0, PLOT);
    DestroyBranch(diffed_node);
}

void mode_convexity(Project* project) {
    my_assert(project,);
    
    printf("Введите точку из области определения функции\n");
    double x = 0;
    scanf("%lg", &x);

    Node_t* diffed_node = Diff(project->root, 0);
    TexDumpFormula(diffed_node, &project->vars, project->tex_file, "Diffed:");

    Node_t* diffed_node2 = Diff(diffed_node, 0);
    TexDumpFormula(diffed_node2, &project->vars, project->tex_file, "Diffed:");

    double res = CountVal(diffed_node2, project->var_idx, x);

    if (is_zero(res)) 
        printf("Точка %lg является точкой перегиба функции\n", x);

    else if (res > 0) 
        printf("Функция выпукла вниз в точке %lg\n", x);

    else
        printf("Функция выпукла вверх в точке %lg\n", x);

    PlotGraph(diffed_node2, 0, &project->vars, -5.0, 5.0, PLOT);

    DestroyBranch(diffed_node);
    DestroyBranch(diffed_node2);
}

void mode_taylor(Project* project) {
    my_assert(project,);
    
    printf("Введите через пробел степень остаточного члена в форме Пеано и точку,"
            " в окрестности которой нужно разложить\n");

    size_t order = 0;
    double x0 = 0;
    scanf("%zu %lg", &order, &x0);

    Node_t* polinom = Taylor(project, x0, order);
    TexDumpTaylor(polinom, &project->vars, project->var_idx, project->tex_file, order, x0, "Taylor's polinom:");
    PlotTaylorGraph(project, polinom, x0, 5.0, PLOT);

    DestroyBranch(polinom);
}

void mode_taylor_in_point(Project* project) {
    my_assert(project,);
    
    printf("Введите через пробел степень остаточного члена в форме Пеано точку,"
            " в окрестности которой нужно разложить и точку, в которой хотите посчитать значение многочлена\n");

    size_t order = 0;
    double x0 = 0;
    double x = 0;

    scanf("%zu %lg %lg", &order, &x0, &x);

    Node_t* polinom = Taylor(project, x0, order);
    TexDumpTaylor(polinom, &project->vars, project->var_idx, project->tex_file, order, x0, "Taylor's polinom:");

    double res = CountVal(polinom, project->var_idx, x);
    printf("Значение многочлена в точке %lg: %lg", x, res);
    PlotTaylorGraph(project, polinom, x0, 5.0, PLOT);

    DestroyBranch(polinom);
}

//--------------------------------------------------- VAR_TABLE FUNCTIONS -----------------------------------------------

errors VarTableInit(VarTable* table, size_t capacity) {
    my_assert(table != NULL, ERR_NULL_PTR);

    table->names = (char**)calloc(capacity, sizeof(char*));
    my_assert(table->names, ERR_NO_MEMORY);

    table->capacity = capacity;
    table->size = 0;

    return ERR_OK;
}

errors VarTableDtor(VarTable* table) {
    my_assert(table != NULL, ERR_NULL_PTR);

    for (size_t i = 0; i < table->size; i++)
        free(table->names[i]);

    free(table->names);
    table->capacity = 0;
    table->size = 0;

    return ERR_OK;
}

errors AddVar(VarTable* table, const char* name, ssize_t* index) {
    my_assert(table, ERR_NULL_PTR);
    my_assert(name, ERR_NULL_PTR);
    my_assert(index, ERR_NULL_PTR);

    for (size_t i = 0; i < table->size; i++) {
        if (strcmp(name, table->names[i]) == 0) {
            (*index) = i;
            return ERR_OK;
        }
    }

    if (table->capacity <= table->size) {
        char** temp = 0;

        temp = (char**)realloc(table->names, sizeof(char*)*(table->capacity*2 + 1));
        my_assert(temp, ERR_NO_MEMORY);

        table->capacity = table->capacity*2 + 1;

        table->names = temp;
    }

    table->names[table->size] = strdup(name);
    my_assert(table->names[table->size], ERR_NO_MEMORY);

    (*index) = table->size;
    table->size++;

    return ERR_OK;
}


/**
 * @brief finds op in the table by it's number
 * 
 * @param[in] type number of op in enum op_type
 * @return ssize_t index in OP_TABLE, -1 if not_founded
 */
ssize_t find_op_by_type(op_type type) {
    size_t size = sizeof(OP_TABLE) / sizeof(OP_TABLE[0]);
    for (size_t i = 0; i < size; i++) {
        if (type == OP_TABLE[i].type)
            return i;
    }
    return NOT_FOUNDED;
}

/**
 * @brief finds op in the table by it's name 
 * 
 * @param[in] name name of op 
 * @return ssize_t index in OP_TABLE, -1 if not_founded
 */
ssize_t find_op_by_name(const char* name) {
    my_assert(name, NOT_FOUNDED);

    size_t size = sizeof(OP_TABLE) / sizeof(OP_TABLE[0]);
    for (size_t i = 0; i < size; i++) {
        if (strcmp(name, OP_TABLE[i].name) == 0)
            return i;
    }
    return NOT_FOUNDED;
}

//-------------------------------------------------- NODE FUNCTIONS --------------------------------------------

Node_t* NewNode(un_val value, Node_t* left, Node_t* right) {
    //некоторые узлы могут быть без сыновей, поэтому нет ассертов

    Node_t* node = (Node_t*)calloc(1, sizeof(Node_t));
    my_assert(node, NULL);

    switch(value.type) {

        case OP:
            node->val.num = NAN;
            node->val.op = value.op;
            node->val.index = -1;
            node->val.type = OP;
            break;

        case VAR:
            node->val.num = NAN;
            node->val.op = NO_OP;
            node->val.index = value.index;
            node->val.type = VAR;
            break;

        case NUM:
            node->val.num = value.num;
            node->val.op = NO_OP;
            node->val.index = -1;
            node->val.type = NUM;
            break;
    }
    node->left_son = left;
    node->right_son = right;

    if(node->left_son) 
        node->left_son->parent = node;
    
    if(node->right_son) 
        node->right_son->parent = node;

    return node;
}

Node_t* NewNum(double num) {

    un_val value = {};
    value.type = NUM;
    value.num = num;

    return NewNode(value, NULL, NULL);
}


Node_t* NewVar(const char* name, VarTable* vars) {
    my_assert(name, NULL);
    my_assert(vars, NULL);

    un_val value = {};
    value.type = VAR;

    size_t index = 0;
    errors err = AddVar(vars, name, &value.index);
    
    return NewNode(value, NULL, NULL);
}


Node_t* NewOp(op_type op, Node_t* left, Node_t* right) {

    un_val value = {};
    value.type = OP;
    value.op = op;

    return NewNode(value, left, right);
}

errors DeleteNode(Node_t* node) {
    my_assert(node, ERR_NULL_PTR);

    if (node->parent != NULL) {
        if (node->parent->left_son == node) node->parent->left_son = NULL;
        if (node->parent->right_son == node) node->parent->right_son = NULL;
    }
        
    if (node->left_son != NULL) 
        node->left_son->parent = NULL;
    
    if (node->right_son != NULL) 
        node->right_son->parent = NULL;


    node->val.index = -1;
    node->val.num = NAN;
    node->val.op = NO_OP;

    node->left_son = NULL;
    node->right_son = NULL;
    node->parent = NULL;

    free(node);

    return ERR_OK;
}

errors DestroyBranch(Node_t* node) {
    my_assert(node != NULL, ERR_NULL_PTR);

    errors err = ERR_OK;

    if (node->left_son != NULL)
        err = DestroyBranch(node->left_son);
    if (node->right_son != NULL)
        err = DestroyBranch(node->right_son);

    err = DeleteNode(node);

    return err;
}

//--------------------------------------------- READ FROM FILE ---------------------------------------

Node_t* ReadPrefix(VarTable* vars, FILE* file) {
    my_assert(vars, NULL);
    my_assert(file, NULL);

    int ch = 0;

    while (isspace(ch = fgetc(file)));
    if (ch == EOF) return NULL;

    if (ch == '(') {
        char buffer[LEN] = "";
        fscanf(file, " %255[^ \t\n\r()]", buffer);

        if (strcmp(buffer, "nil") == 0) {
            while (isspace(ch = fgetc(file)));
            return NULL;
        }
            

        char* end_num = NULL;
        double num = strtod(buffer, &end_num);
        if (*end_num == '\0' && end_num != buffer) {
            while (isspace(ch = fgetc(file)));
            if (ch == EOF) return NULL;

            return _NUM(num);
        }

        ssize_t idx = find_op_by_name(buffer);
        if (idx != -1) {

            Node_t* left = ReadPrefix(vars, file);
            Node_t* right = ReadPrefix(vars, file);

            while (isspace(ch = fgetc(file)));
            if (ch == EOF) return NULL;

            return NewOp(OP_TABLE[idx].type, left, right);
        } 
        while (isspace(ch = fgetc(file)));
        if (ch == EOF) return NULL;
        return _VAR(buffer, vars);
            
    } else if (ch == 'n') {
        fgetc(file); 
        fgetc(file);
        return NULL;
    }
    return NULL;
}


//------------------------------------------------- VERIFY --------------------------------------------

errors NodeVerify(const Node_t* node, const VarTable* vars, size_t* visited) {
    if (node == NULL) 
        return ERR_OK;

    if (visited != NULL) {
        (*visited)++;
        if (*visited > MAX_TREE_NODES)
            return ERR_TREE_CYCLE;
    }

    switch(node->val.type) {

        case NUM:
            if (node->left_son || node->right_son)
                return ERR_INVALID_CHILDREN;
            break;

        case VAR:
            if (node->left_son || node->right_son)
                return ERR_INVALID_CHILDREN;
            if (!vars || node->val.index >= vars->size) {
                return ERR_BAD_VAR_IDX;
            }
            break;

        case OP:
            if (!node->left_son && !node->right_son)
                return ERR_INVALID_CHILDREN;
            break;

        default:
            return ERR_UNKNOWN_NODE_TYPE;
    }

    errors err_left = NodeVerify(node->left_son, vars, visited);

    if (err_left != ERR_OK) 
        return err_left;

    return NodeVerify(node->right_son, vars, visited);
}

errors TreeVerify(const Node_t* root, const VarTable* vars) {
    if (!root)
        return ERR_OK;

    size_t visited = 0;
    return NodeVerify(root, vars, &visited);
}

//----------------------------------------------- DIFFERENTIATION -----------------------------------

Node_t* CopyNode(const Node_t* ctrl_c, Node_t* parent) {
    if (!ctrl_c) return NULL;

    Node_t* ctrl_v = (Node_t*)calloc(1, sizeof(Node_t));
    my_assert(ctrl_v, NULL);

    ctrl_v->val.index = ctrl_c->val.index;
    ctrl_v->val.num = ctrl_c->val.num;
    ctrl_v->val.op = ctrl_c->val.op;
    ctrl_v->val.type = ctrl_c->val.type;

    ctrl_v->parent = parent;

    ctrl_v->left_son = CopyNode(ctrl_c->left_son, ctrl_v);
    ctrl_v->right_son = CopyNode(ctrl_c->right_son, ctrl_v);

    return ctrl_v;
}


Node_t* Diff(const Node_t* dNode, ssize_t var_idx) {
    my_assert(dNode, NULL);

    un_val value = {};


    switch(dNode->val.type) {


        case NUM:
            value.type = NUM;
            value.num = 0;

            return NewNode(value, NULL, NULL);


        case VAR:

            if (dNode->val.index == var_idx) 
                return _1;

            return _0;
            

        case OP:
            return DiffOp(dNode, var_idx);
            

        default:
            printf(RED "Unknown type of node\n" RESET);
            break;
    }   
    return NULL;
}

Node_t* DiffOp(const Node_t* dNode, ssize_t var_idx) {
    my_assert(dNode, NULL);

    switch(dNode->val.op) {

        case ADD:
            return _ADD(_DL(dNode, var_idx), _DR(dNode, var_idx));

        case SUB:
            return _SUB(_DL(dNode, var_idx), _DR(dNode, var_idx));

        case MUL:
            return _ADD(_MUL(_DL(dNode, var_idx), _CR(dNode)), _MUL(_CL(dNode), _DR(dNode, var_idx)));

        case DIV:
            return _DIV(_SUB(_MUL(_DL(dNode, var_idx), _CR(dNode)), _MUL(_DR(dNode, var_idx), _CL(dNode))),
                        _MUL(_CR(dNode), _CR(dNode)));

        case POWER:
            return PowerDiff(dNode, var_idx);

        case SQRT:
            return FuncDiff(dNode, _DIV(_1, _MUL(_NUM(2), NewOp(SQRT, _CL(dNode), NULL))), var_idx);

        case LOG: {
            Node_t* temp = _DIV(NewOp(LN, _CR(dNode), NULL), NewOp(LN, _CL(dNode), NULL));
            Node_t* res = Diff(temp, var_idx);
            DestroyBranch(temp);

            return res;
        }

        case LN:
            if(dNode->left_son) return FuncDiff(dNode, _DIV(_1, _CL(dNode)), var_idx);
            return FuncDiff(dNode, _DIV(_1, _CR(dNode)), var_idx);

        case SIN:
            return FuncDiff(dNode, _FUNC(COS, dNode, var_idx), var_idx);

        case COS:
            return FuncDiff(dNode, _MUL(_NUM(-1), _FUNC(SIN, dNode, var_idx)), var_idx);

        case TG:
            return FuncDiff(dNode, _DIV(_1, NewOp(POWER, _FUNC(COS, dNode, var_idx), _NUM(2))), var_idx);

        case CTG:
            return FuncDiff(dNode, _DIV(_NUM(-1), NewOp(POWER, _FUNC(SIN, dNode, var_idx), _NUM(2))), var_idx);

        case ARCSIN:
            return FuncDiff(dNode, _DIV(_1, NewOp(SQRT, _SUB(_1, NewOp(POWER, _CL(dNode), _NUM(2))), NULL)), var_idx);

        case ARCCOS:
            return FuncDiff(dNode, _DIV(_NUM(-1), NewOp(SQRT, _SUB(_1, NewOp(POWER, _CL(dNode), _NUM(2))), NULL)), var_idx);

        case ARCTG:
            return FuncDiff(dNode, _DIV(_1, _ADD(_1, NewOp(POWER, _CL(dNode), _NUM(2)))), var_idx);

        case ARCCTG:
            return FuncDiff(dNode, _DIV(_NUM(-1), _ADD(_1, NewOp(POWER, _CL(dNode), _NUM(2)))), var_idx);

        case SH:
            return FuncDiff(dNode, _FUNC(CH, dNode, var_idx), var_idx);

        case CH:
            return FuncDiff(dNode, _FUNC(SH, dNode, var_idx), var_idx);

        case TH:
            return FuncDiff(dNode, _DIV(_1, NewOp(POWER, _FUNC(CH, dNode, var_idx), _NUM(2))), var_idx);

        case CTH:
            return FuncDiff(dNode, _DIV(_NUM(-1), NewOp(POWER, _FUNC(SH, dNode, var_idx), _NUM(2))), var_idx);
        
        case ARCSH:
            return FuncDiff(dNode, _DIV(_1, NewOp(SQRT, _ADD(_1, NewOp(POWER, _CL(dNode), _NUM(2))), NULL)), var_idx);

        case ARCCH:
            return FuncDiff(dNode, _DIV(_1, NewOp(SQRT, _SUB(NewOp(POWER, _CL(dNode), _NUM(2)), _1), NULL)), var_idx);

        case ARCTH:
        case ARCCTH:
            return FuncDiff(dNode, _DIV(_1, _SUB(_1, NewOp(POWER, _CL(dNode), _NUM(2)))), var_idx);

        default:
            printf(RED "I can't count this derivative yet\n" RESET);
            break;
    }
    return NULL;
}

Node_t* FuncDiff(const Node_t* dNode, Node_t* derivative, ssize_t var_idx) {
    my_assert(dNode, NULL);

    bool in_x_l = is_var_in_branch(dNode->left_son, var_idx);
    bool in_x_r = is_var_in_branch(dNode->right_son, var_idx);

    if (in_x_l)
        return _MUL(derivative, _DL(dNode, var_idx));
    
    if (in_x_r)
        return _MUL(derivative, _DR(dNode, var_idx));

    DestroyBranch(derivative);
    return _0;
}



Node_t* PowerDiff(const Node_t* dNode, ssize_t var_idx) {
    my_assert(dNode, NULL);

    bool var_in_left = is_var_in_branch(dNode->left_son, var_idx);
    bool var_in_right = is_var_in_branch(dNode->right_son, var_idx);

    if (var_in_left && var_in_right) {
        return _MUL(NewOp(POWER, _CL(dNode), _CR(dNode)), 
        _ADD(_MUL(_DR(dNode, var_idx), NewOp(LN, _CL(dNode), NULL)), 
        _MUL(_CR(dNode), _DIV(_DL(dNode, var_idx), _CL(dNode)))));
    }
    if (var_in_left)
        return _MUL(_MUL(_CR(dNode), NewOp(POWER, _CL(dNode), _SUB(_CR(dNode), _1))), _DL(dNode, var_idx));
    if (var_in_right) 
        return _MUL(_MUL(CopyNode(dNode, NULL), _DR(dNode, var_idx)), NewOp(LN, _CL(dNode), NULL));
    
    return _0;
}

bool is_var_in_branch(const Node_t* node, ssize_t var_idx) {
    if (!node) return false;
    
    if (node->val.type == VAR && node->val.index == var_idx)
        return true;
    
    bool in_left = is_var_in_branch(node->left_son, var_idx);
    if (in_left)
        return in_left;
    
    return is_var_in_branch(node->right_son, var_idx);   
}

//--------------------------------------------- SIMPLIFICATION ------------------------------------------

bool is_zero(double a) {
    if (fabs(a) < EPSILON)
        return true;
    return false;
}

bool is_equal(double a, double b) {
    if (is_zero(a - b)) 
        return true;
    return false;
}

Node_t* Simplify(Node_t* root, VarTable* vars, FILE* tex_file) {
    my_assert(root, NULL);
    bool changed = false;

    do {
        changed = false;
        root = SimplifyNode(root, &changed);

        int min = 0;
        int max = sizeof(phrases) / sizeof(phrases[0]);
        size_t r = min + rand() % (max - min);

        if (changed == true) TexDumpFormula(root, vars, tex_file, phrases[r]);
    } while(changed);

    return root;
}

Node_t* SimplifyNode(Node_t* node, bool* changed) {
    my_assert(changed, NULL);

    if (node == NULL) 
        return node;

    if (node->left_son) {
        node->left_son = SimplifyNode(node->left_son, changed);
        node->left_son->parent = node;
    }
        
    if (node->right_son) {
        node->right_son = SimplifyNode(node->right_son, changed);
        node->right_son->parent = node;
    }

    node = ConstFold(node, changed);
    if (node->val.type == VAR || node->val.type == NUM)
        return node;

    return SimpleOp(node, changed);
}

Node_t* SimpleOp(Node_t* node, bool* changed) {
    my_assert(changed, NULL);
    
    switch(node->val.op) {

        case ADD:
            if (node->left_son->val.type == NUM && is_zero(node->left_son->val.num)) 
                return ReplaceWithSon(node, node->right_son, changed);
            if (node->right_son->val.type == NUM && is_zero(node->right_son->val.num))
                return ReplaceWithSon(node, node->left_son, changed);
            break;

        case SUB:
            if (node->right_son->val.type == NUM && is_zero(node->right_son->val.num))
                return ReplaceWithSon(node, node->left_son, changed);
            break;

        case MUL:
            if (node->left_son->val.type == NUM && is_equal(node->left_son->val.num, 1.0)) 
                return ReplaceWithSon(node, node->right_son, changed);
            if (node->right_son->val.type == NUM && is_equal(node->right_son->val.num, 1.0))
                return ReplaceWithSon(node, node->left_son, changed);
            

            if (node->left_son->val.type == NUM && is_zero(node->left_son->val.num))
                return ReplaceWithNum(node, 0, changed);
            if (node->right_son->val.type == NUM && is_zero(node->right_son->val.num))
                return ReplaceWithNum(node, 0, changed);

            break;

        case DIV:
            if (node->left_son->val.type == NUM && is_zero(node->left_son->val.num))
                return ReplaceWithNum(node, 0, changed);
            if (node->right_son->val.type == NUM && is_zero(node->right_son->val.num))
                printf(RED "Dividing on 0!!!\n" RESET);

            if (node->right_son->val.type == NUM && is_equal(node->right_son->val.num, 1.0))
                return ReplaceWithSon(node, node->left_son, changed);
            break;


        case SQRT:
        case SIN:
        case SH:
        case TG:
        case TH:
        case ARCSH:
        case ARCSIN:
        case ARCTG:
        case ARCTH:

            if (node->left_son && node->left_son->val.type == NUM && is_zero(node->left_son->val.num))
                return ReplaceWithNum(node, 0, changed);
            if (node->right_son && node->right_son->val.type == NUM && is_zero(node->right_son->val.num))
                return ReplaceWithNum(node, 0, changed);
            break;

        case LN:
            if ((node->left_son && node->left_son->val.type == NUM && node->left_son->val.num <= 0) || 
                (node->right_son && node->right_son->val.type == NUM && node->right_son->val.num <= 0))
                printf(RED "LN ODZ!!!\n" RESET);

            if (node->left_son && node->left_son->val.type == NUM && is_equal(node->left_son->val.num, 1))
                return ReplaceWithNum(node, 0, changed);
            if (node->right_son && node->right_son->val.type == NUM && is_equal(node->right_son->val.num, 1))
                return ReplaceWithNum(node, 0, changed);
            break;

        case LOG:
            if ((node->right_son->val.type == NUM && node->right_son->val.num <= 0) || 
                (node->left_son->val.type == NUM && (node->left_son->val.num <= 0 || is_equal(node->left_son->val.num, 1))))
                printf(RED "LOG ODZ!!!\n" RESET);

            if (node->right_son->val.type == NUM && is_equal(node->right_son->val.num, 1))
                return ReplaceWithNum(node, 0, changed);
            break;

        
        case POWER:
            if (node->left_son->val.type == NUM && node->right_son->val.type == NUM &&
                is_zero(node->left_son->val.num) && is_zero(node->right_son->val.num))
                printf(RED "0^0\n" RESET);
            else {
                if (node->left_son->val.type == NUM && is_equal(node->left_son->val.num, 1))
                    return ReplaceWithNum(node, 1, changed);
                if (node->left_son->val.type == NUM && is_zero(node->left_son->val.num))
                    return ReplaceWithNum(node, 0, changed);

                if (node->right_son->val.type == NUM && is_zero(node->right_son->val.num))
                    return ReplaceWithNum(node, 1, changed);
                if (node->right_son->val.type == NUM && is_equal(node->right_son->val.num, 1))
                    return ReplaceWithSon(node, node->left_son, changed);
            }
            break;
        
        case COS:
        case CH:
            
            if (node->left_son && node->left_son->val.type == NUM && is_equal(node->left_son->val.num, 0))
                return ReplaceWithNum(node, 1, changed);
            if (node->right_son && node->right_son->val.type == NUM && is_equal(node->right_son->val.num, 0))
                return ReplaceWithNum(node, 1, changed);
            break;

        default:
            return node;
    }
    return node;
}

Node_t* ReplaceWithSon(Node_t* node, Node_t* alive, bool* changed) {
    my_assert(node, NULL);
    my_assert(alive, NULL);
    my_assert(changed, NULL);

    if (node->left_son == alive)
        node->left_son = NULL;
    else if (node->right_son == alive)
        node->right_son = NULL;
    
    alive->parent = node->parent;
    DestroyBranch(node);
    *changed = true;
    return alive;
}

Node_t* ReplaceWithNum(Node_t* node, double num, bool* changed) {
    my_assert(node, NULL);
    my_assert(changed, NULL);

    Node_t* parent = node->parent;
    DestroyBranch(node);
    Node_t* res = _NUM(num);
    res->parent = parent;
    *changed = true;

    return res;
}

Node_t* ConstFold(Node_t* node, bool* changed) {
    my_assert(node, NULL);
    my_assert(changed, NULL);

    if (node->left_son && node->right_son && node->left_son->val.type == NUM && node->right_son->val.type == NUM) {
        double l = node->left_son->val.num;
        double r = node->right_son->val.num;
        
        switch(node->val.op) {

            case ADD:
                return ReplaceWithNum(node, l + r, changed);

            case SUB:
                return ReplaceWithNum(node, l - r, changed);

            case MUL:
                return ReplaceWithNum(node, l * r, changed);

            case DIV:
                if (!is_zero(r)) {
                    double res = l / r;
                    
                    if (is_equal(round(res), res))
                        return ReplaceWithNum(node, round(res), changed);
                    else if (!is_equal(round(l), l) || !is_equal(round(r), r)) 
                        return ReplaceWithNum(node, res, changed);
                }
                break;

            default:
                break;
        }
    }
    return node;
}

//------------------------------------------------- ADDITIONS ----------------------------------------

double CountVal(const Node_t* node, ssize_t var_idx, double x0) {
    my_assert(node, NAN);
    if (node->val.type == NUM)
        return node->val.num;
    if (node->val.type == VAR)
        return x0;

    return CountOpTree(node, var_idx, x0);
}

double CountOpTree(const Node_t* node, ssize_t var_idx, double x0) {
    my_assert(node, NAN);
    
    switch(node->val.op) {

        case ADD:
            return CountVal(node->left_son, var_idx, x0) + CountVal(node->right_son, var_idx, x0);

        case SUB:
            return CountVal(node->left_son, var_idx, x0) - CountVal(node->right_son, var_idx, x0);

        case MUL:
            return CountVal(node->left_son, var_idx, x0) * CountVal(node->right_son, var_idx, x0);

        case DIV:
            return CountVal(node->left_son, var_idx, x0) / CountVal(node->right_son, var_idx, x0);

        case POWER:
            return pow(CountVal(node->left_son, var_idx, x0), CountVal(node->right_son, var_idx, x0));

        case LOG:
            return log(CountVal(node->right_son, var_idx, x0)) / log(CountVal(node->left_son, var_idx, x0));

        case MOD: {
            double l = CountVal(node->left_son, var_idx, x0);
            double r = CountVal(node->right_son, var_idx, x0);
            return l - floor(l / r)*r;
        }


        case SQRT:
            return sqrt(CountVal(node->left_son, var_idx, x0));

        case LN:
            return log(CountVal(node->left_son, var_idx, x0));

        case SIN:
            return sin(CountVal(node->left_son, var_idx, x0));

        case COS:
            return cos(CountVal(node->left_son, var_idx, x0));

        case TG:
            return tan(CountVal(node->left_son, var_idx, x0));

        case CTG:
            return 1 / tan(CountVal(node->left_son, var_idx, x0));

        case SH:
            return sinh(CountVal(node->left_son, var_idx, x0));

        case CH:
            return cosh(CountVal(node->left_son, var_idx, x0));

        case TH:
            return tanh(CountVal(node->left_son, var_idx, x0));

        case CTH:
            return 1 / tanh(CountVal(node->left_son, var_idx, x0));

        case ARCSIN:
            return asin(CountVal(node->left_son, var_idx, x0));

        case ARCCOS:
            return acos(CountVal(node->left_son, var_idx, x0));

        case ARCTG:
            return atan(CountVal(node->left_son, var_idx, x0));

        case ARCCTG:
            return 1.57079632 - atan(CountVal(node->left_son, var_idx, x0));

        case ARCSH:
            return asinh(CountVal(node->left_son, var_idx, x0));

        case ARCCH:
            return acosh(CountVal(node->left_son, var_idx, x0));

        case ARCTH:
            return atanh(CountVal(node->left_son, var_idx, x0));

        case ARCCTH:
            return atanh(1.0 / CountVal(node->left_son, var_idx, x0));

        case ABS:
            return fabs(CountVal(node->left_son, var_idx, x0));

        case SGN: {
            double temp = CountVal(node->left_son, var_idx, x0);
            if (fabs(temp) == 0) return 0;
            return (temp > 0 ? 1 : -1);
        }
        default:
            CHECK_POINT;
            printf(RED "UNKNOWN FUNCTION\n" RESET);
            break;
    }
    return NAN;
}

Node_t* Taylor(Project* project, double x0, int order) {
    ASSERT_OK(project->root, project->vars);

    Node_t* curr = CopyNode(project->root, NULL);
    Node_t* res = 0;
    double fact = 1.0;

    for (size_t k = 0; k <= order; k++) {
        if (k > 0)
            fact *= k;
        double val = CountVal(curr, project->var_idx, x0);
        my_assert_tell(isfinite(val), "derivative is not exist", NULL);

        if (!is_zero(val)) {
            Node_t* coeff = _DIV(_NUM(val), _NUM(fact));
            Node_t* base = _SUB(_VAR(project->vars.names[project->var_idx], &project->vars), _NUM(x0));
            Node_t* power = NewOp(POWER, base, _NUM(k));
            Node_t* term = _MUL(coeff, power);

            if (res == NULL)
                res = term;
            else
                res = _ADD(res, term);
        }

        if (k < order) {
            Node_t* next = Simplify(Diff(curr, project->var_idx), &project->vars, project->tex_file);
            DestroyBranch(curr);
            curr = next;
        }
    }
    if (res == NULL)
        res = _0;

    DestroyBranch(curr);

    return Simplify(res, &project->vars, project->tex_file);
}

size_t factorial(int n) {
    my_assert_tell(n >= 0, "Factorial of a negative number", 0);
    if (n <= 1) return 1;
    return n*factorial(n - 1);
}