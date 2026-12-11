#include "Diff_dump.h"
#define FULL_DUMP

void DiffDumpGraph(Node_t* root, VarTable* vars, const char* reason) {
    my_assert(root != NULL,);
    my_assert(vars != NULL,);
    my_assert(reason != NULL,);

    FILE* file = fopen(DOT_FILE, "w");
    my_assert(file != NULL,);

    fprintf(file, "digraph Tree {\n");
    fprintf(file, "\trankdir=TB;\n");
    fprintf(file, "\tnode [style=filled, fillcolor=\"" VAR_RGB "\"];\n\n");

    fprintf(file, "\tlabelloc=\"t\";\n");
    fprintf(file, "\tlabeljust=\"l\";\n");
    fprintf(file, "\tlabel=\"Dump: %s \npointer to root: %p | pointer to VarTable: %p | pointer to array with var names: %p "
                    "| VarTable capacity: %zu | num_of_vars: %zu\";\n",
            reason, root, vars, vars->names, vars->capacity, vars->size);
    fprintf(file, "\tfontsize=16;\n\n");
    

    #ifdef FULL_DUMP
        RecOutputFull(root, vars, file);
    #else
        RecOutputMin(root, vars, file);
    #endif
    
    fprintf(file, "}\n");
    fclose(file);

    char command[LEN] = "";
    sprintf(command, "dot -Tpng %s -o %s", DOT_FILE, GRAPH_PNG);
    system(command);
}


void RecOutputFull(Node_t* node, VarTable* vars, FILE* file) {
    my_assert(node != NULL,);
    my_assert(vars != NULL,);
    my_assert(file != NULL,);

    switch(node->val.type) {

        case NUM:
            fprintf(file, "\tnode%p [shape=Mrecord, label=\"{ node: %p | parent: %p | NUM | %lg | { <l> L: %p | <r> R: %p } }\"];\n",
                    node, node, node->parent, node->val.num, node->left_son, node->right_son);
            break;

        case VAR:
            fprintf(file, "\tnode%p [shape=Mrecord, fillcolor=\"#FFFF00\", label=\"{ node: %p | parent: %p | VAR [%zd] | %s | { <l> L: %p | <r> R: %p } }\"];\n",
                    node, node, node->parent, node->val.index, vars->names[node->val.index], node->left_son, node->right_son);
            break;

        case OP: {
            char color[256] = "";

            switch(node->val.op) {

                case ADD:
                    strcpy(color, LIGHT_GREEN_RGB);
                    break;

                case SUB:
                    strcpy(color, LIGHT_BLUE_RGB);
                    break;

                case MUL:
                    strcpy(color, YELLOW_RGB);
                    break;

                case DIV:
                    strcpy(color, BLUE_RGB);
                    break;  

                default:
                    strcpy(color, PURPLE_RGB);
                    break;
            }
            fprintf(file, "\tnode%p [shape=Mrecord, fillcolor=\"%s\", label=\"{ node: %p | parent: %p | OP [%d] | %s | { <l> L: %p | <r> R: %p } }\"];\n",
                    node, color, node, node->parent, node->val.op, OP_TABLE[(node->val.op)].name, node->left_son, node->right_son);
            break;
        }

        default:
            fprintf(file, "\tnode%p [shape=Mrecord, fillcolor=\"" GREY_RGB "\", label=\"{ node: %p | parent: %p | UNKNOWN [%d] | num: %lg | idx: %zd | op: %d | { <l> L: %p | <r> R: %p } }\"];\n",
                    node, node, node->parent, node->val.type, node->val.num, node->val.index, node->val.op, node->left_son, node->right_son);
            break;
    }

    if (node->left_son != NULL) {
        fprintf(file, "\tnode%p:l -> node%p [color=\"" RED_RGB "\"];\n", node, node->left_son);

        RecOutputFull(node->left_son, vars, file);
    }     
    if (node->right_son != NULL) {
        fprintf(file, "\tnode%p:r -> node%p [color=\"" GREEN_RGB "\"];\n", node, node->right_son);

        RecOutputFull(node->right_son, vars, file);
    }
}

void RecOutputMin(Node_t* node, VarTable* vars, FILE* file) {
    my_assert(node != NULL,);
    my_assert(vars != NULL,);
    my_assert(file != NULL,);
    
    switch(node->val.type) {

        case NUM:
            fprintf(file, "\tnode%p [shape=circle, label=\" %lg\"];\n", node, node->val.num);
            break;

        case VAR:
            fprintf(file, "\tnode%p [shape=square, fillcolor = \"#FFFF00\", label=\" %s\"];\n", node, vars->names[node->val.index]);
            break;

        case OP: {
            char color[256] = "";
            switch(node->val.op) {
                case ADD:
                    strcpy(color, LIGHT_GREEN_RGB);
                    break;
                case SUB:
                    strcpy(color, LIGHT_BLUE_RGB);
                    break;
                case MUL:
                    strcpy(color, YELLOW_RGB);
                    break;
                case DIV:
                    strcpy(color, BLUE_RGB);
                    break;  
                default:
                    strcpy(color, PURPLE_RGB);
                    break;
            }
            fprintf(file, "\tnode%p [shape=invtriangle, fillcolor=\"%s\", label=\" %s\"];\n", node, color, OP_TABLE[(node->val.op)].name);
            break;
        }
        default:
            fprintf(file, "\tnode%p [fillcolor=\"" GREY_RGB "\", label=\"unknown value_type: %d\"];\n", node, node->val.type);
            break;
    }

    if (node->left_son != NULL) {
        fprintf(file, "\tnode%p -> node%p [color=\"" RED_RGB "\"];\n", node, node->left_son);
        RecOutputMin(node->left_son, vars, file);
    }     
    if (node->right_son != NULL) {
        fprintf(file, "\tnode%p -> node%p [color=\"" GREEN_RGB "\"];\n", node, node->right_son);
        RecOutputMin(node->right_son, vars, file);
    }
}



void DiffDump_file(Node_t* node, VarTable* vars, errors err_code, const char* file, int line, const char* func) {
    FILE* log_file = fopen(LOG_GRAPH, "w"); 
    my_assert_tell(log_file != NULL, "Open-file err",);

    fprintf(log_file, "<pre>\n");
    fprintf(log_file, "========================================\n");
    fprintf(log_file, "DIFF DUMP\n");
    fprintf(log_file, "Error code: %d (%s)\n", err_code, ErrCode(err_code));
    fprintf(log_file, "Called from: %s() at %s:%d\n\n", func, file, line);

    fprintf(log_file, "capacity = %d\n", vars->capacity);
    fprintf(log_file, "size = %d\n", vars->size);
    fprintf(log_file, "vars [%p]\n{\n", vars->names);
    for (size_t i = 0; i < vars->size; i++) {
        fprintf(log_file, "\tvar%d: %p - \"%s\"\n", i, vars->names[i], vars->names[i]);
    }         
    fprintf(log_file, "}\n");

    fprintf(log_file, "\npointer to root: %p\npointer to VarTable: %p\npointer to array with var names: %p "
                    "\nVarTable capacity: %zu\nnum_of_vars: %zu\";\n",
            node, vars, vars->names, vars->capacity, vars->size);

    fprintf(log_file, "\nCurrent node: [%p]\n", (void*)node);
    fprintf(log_file, "========================================\n");
    fprintf(log_file, "</pre>\n");

    DiffDumpGraph(node, vars, "In DiffDump_file");
    fprintf(log_file, "<img src=\"graph.png\">\n<hr>\n");

    fclose(log_file);
}

const char* ErrCode(errors err) {

    switch(err) {
        case ERR_OK:
            return "ERR_OK";

        case ERR_NULL_PTR:
            return "ERR_NULL_PTR";

        case ERR_NO_MEMORY:
            return "ERR_NO_MEMORY";

        case ERR_TREE_CYCLE:
            return "ERR_TREE_CYCLE";

        case ERR_BAD_VAR_IDX:
            return "ERR_BAD_VAR_IDX";

        case ERR_INVALID_CHILDREN:
            return "ERR_INVALID_CHILDREN";

        case ERR_UNKNOWN_NODE_TYPE:
            return "ERR_UNKNOWN_NODE_TYPE";

        default:
            return "UNKNOWN ERROR";
    }
    return "SWITCH ERROR ERROR";
}

void TexDumpBegin(FILE* tex_file) {
    my_assert(tex_file,);

    fprintf(tex_file, "\\documentclass[a4paper,12pt]{article}\n"
                      "\\usepackage[utf8]{inputenc}\n"
                      "\\usepackage[russian]{babel}\n"
                      "\\usepackage[margin=1.5cm]{geometry}\n"
                      "\\usepackage{amsmath}\n"
                      "\\usepackage{graphicx}\n\n"
                      "\\begin{document}\n");
}

void TexDumpFormula(const Node_t* root, VarTable* vars, FILE* tex_file, const char* comment) {
    my_assert(root,);
    my_assert(vars,);
    my_assert(tex_file,);

    if (comment)
        fprintf(tex_file, "%s\n", comment);

    fprintf(tex_file, "\\[\n\\sbox0{$\\displaystyle ");
    TexPrintNode(root, vars, tex_file);
    fprintf(tex_file, "$}\\ifdim\\wd0>\\linewidth\\resizebox{\\linewidth}{!}{\\usebox0}\\else\\usebox0\\fi\n\\]\n\n");
}

void TexDumpTaylor(const Node_t* root, VarTable* vars, size_t var_idx, FILE* tex_file, 
                    size_t order, double x0,  const char* comment) {
    
    my_assert(root,);
    my_assert(vars,);
    my_assert(tex_file,);

    if (comment)
        fprintf(tex_file, "%s\n", comment);

    fprintf(tex_file, "\\[ ");
    TexPrintNode(root, vars, tex_file);

    if (is_zero(x0)) {
        if (order == 1)
            fprintf(tex_file, " + o\\left(%s\\right)", vars->names[var_idx]);
        else
            fprintf(tex_file, " + o\\left(%s^{%zu}\\right)", vars->names[var_idx], order);
    } else {
        char sign = (x0 < 0) ? '+' : '-';
        if (order == 1)
            fprintf(tex_file, " + o\\left(%s %c %lg\\right)", vars->names[var_idx], sign, fabs(x0));
        else
            fprintf(tex_file, " + o\\left((%s %c %lg)^{%zu}\\right)", vars->names[var_idx], sign, fabs(x0), order);
    }

    fprintf(tex_file, " \\]\n\n");
}

void TexDumpEnd(FILE* tex_file) {
    my_assert(tex_file,);

    fprintf(tex_file, "\\end{document}\n");
    fclose(tex_file);
    char command[LEN] = "";
    sprintf(command, "pdflatex -quiet -output-directory=%s %s", DIRECTORY, TEX);
    system(command);
}

void TexPrintNode(const Node_t* node, VarTable* vars, FILE* file) {
    ASSERT_OK(node, vars);

    my_assert(file,);
    if (!node) return;

    switch(node->val.type) {
        
        case NUM:
            fprintf(file, "%lg", node->val.num);
            break;

        case VAR:
            fprintf(file, "%s", vars->names[node->val.index]);
            break;

        case OP: {
            ssize_t i = find_op_by_type(node->val.op);
            my_assert(i >= 0,);

            switch(node->val.op) {

                case DIV:

                    fprintf(file, "%s{", OP_TABLE[i].tex);
                    TexPrintNode(node->left_son, vars, file);

                    fprintf(file, "}{");
                    TexPrintNode(node->right_son, vars, file);
                    fprintf(file, "}");

                    break;


                case ADD:
                case SUB:
                case MUL:
                    TexPrintChild(node, node->left_son, false, vars, file);
                    fprintf(file, "%s", OP_TABLE[i].tex);
                    TexPrintChild(node, node->right_son, true, vars, file);

                    break;


                case POWER:
                    fprintf(file, "{");
                    TexPrintChild(node, node->left_son, false, vars, file);
                    fprintf(file, "}^{");
                    TexPrintNode(node->right_son, vars, file);
                    fprintf(file, "}");

                    break;
                    

                case SQRT:
                    fprintf(file, "%s{", OP_TABLE[i].tex);
                    TexPrintNode(node->left_son, vars, file);
                    TexPrintNode(node->right_son, vars, file);
                    fprintf(file, "}");

                    break;

                case LOG:
                    fprintf(file, "\\log_{");
                    TexPrintNode(node->left_son, vars, file);
                    fprintf(file, "}\\left(");
                    TexPrintNode(node->right_son, vars, file);
                    fprintf(file, "\\right)");

                    break;

                default:
                    fprintf(file, "%s(", OP_TABLE[i].tex);
                    TexPrintNode(node->left_son, vars, file);
                    TexPrintNode(node->right_son, vars, file);
                    fprintf(file, ")");

                    break;
            }

            break;
        }
    }
}

bool NeedBrackets(const Node_t* parent, const Node_t* child, bool is_right) {
    if (!parent || !child) return false;
    if (parent->val.type != OP || child->val.type != OP) return false;
    if (parent->val.op == DIV) return false;

    op_priority parent_prio = OP_TABLE[parent->val.op].prio;
    op_priority child_prio  = OP_TABLE[child->val.op].prio;

    if (child_prio < parent_prio) return true;
    if (child_prio == parent_prio && is_right && parent->val.op == SUB) return true;
    if (child_prio == parent_prio && !is_right && parent->val.op == POWER) return true;

    return false;
}

void TexPrintChild(const Node_t* parent, const Node_t* child, bool is_right, VarTable* vars, FILE* file) {
    bool brackets = NeedBrackets(parent, child, is_right);
    if (brackets) fprintf(file, "\\left(");
    TexPrintNode(child, vars, file);
    if (brackets) fprintf(file, "\\right)");
}

void PlotGraph(const Node_t* root, ssize_t var_idx, VarTable* vars, double x_min, double x_max, const char* png_path) {
    my_assert(root,);
    my_assert(png_path,);

    FILE* data = fopen(DAT_FILE, "w");
    my_assert(data,);

    double step = (x_max - x_min) / 500.0;
    for (double x = x_min; x <= x_max; x += step) {
        double y = CountVal(root, var_idx, x);
        if (isfinite(y))
            fprintf(data, "%lg %lg\n", x, y);
        else
            fprintf(data, "\n");
    }
    fclose(data);

    FILE* gp = fopen("Dump_files\\plot.gp", "w");
    my_assert(gp,);

    fprintf(gp, "set terminal pngcairo size 800,800 enhanced font 'Arial,12'\n");
    fprintf(gp, "set output '%s'\n", png_path);
    fprintf(gp, "set grid\n");
    fprintf(gp, "set zeroaxis lw 1.5\n");
    fprintf(gp, "set xlabel 'x'\n");
    fprintf(gp, "set ylabel 'y'\n");
    fprintf(gp, "set size ratio -1\n");
    fprintf(gp, "set xrange [%lg:%lg]\n", x_min, x_max);
    fprintf(gp, "set yrange [%lg:%lg]\n", x_min, x_max);

    fprintf(gp, "set samples 1000\n");
    fprintf(gp, "plot ");
    GnuplotPrintNode(root, vars, gp);
    fprintf(gp, " with lines lw 2 lc rgb 'blue' notitle\n");

    //fprintf(gp, "plot 'Dump_files/data.dat' using 1:2 with lines lw 2 lc rgb 'blue' notitle\n");

    fclose(gp);

    system("gnuplot Dump_files\\plot.gp");
}

void PlotTaylorGraph(Project* project, const Node_t* taylor, double x0, double radius, const char* png_path) {
    my_assert(project,);
    my_assert(taylor,);
    my_assert(png_path,);

    double x_min = x0 - radius;
    double x_max = x0 + radius;

    double y0 = CountVal(project->root, project->var_idx, x0);
    if (!isfinite(y0))
        y0 = 0.0;

    double y_min = y0 - radius;
    double y_max = y0 + radius;

    FILE* gp = fopen("Dump_files\\plot.gp", "w");
    my_assert(gp,);

    size_t x_sz = project->params.x_size ? project->params.x_size : 800;
    size_t y_sz = project->params.y_size ? project->params.y_size : 800;
    size_t dots = project->params.num_dots ? project->params.num_dots : 1000;
    double lw   = project->params.weight_lin > 0 ? project->params.weight_lin : 2.0;

    fprintf(gp, "set terminal pngcairo size %zu,%zu enhanced font 'Arial,12'\n", x_sz, y_sz);
    fprintf(gp, "set output '%s'\n", png_path);
    fprintf(gp, "set grid\n");
    fprintf(gp, "set zeroaxis lw 1.5\n");
    fprintf(gp, "set xlabel 'x'\n");
    fprintf(gp, "set ylabel 'y'\n");
    fprintf(gp, "set xrange [%lg:%lg]\n", x_min, x_max);
    fprintf(gp, "set yrange [%lg:%lg]\n", y_min, y_max);

    if (project->params.ox_delenie > 0)
        fprintf(gp, "set xtics %lg\n", project->params.ox_delenie);


    #ifdef PLOT_BY_DOTS
        plot_by_dots(project, taylor, gp, x_max, x_min, y_max, y_min, dots, lw);
    #else
        plot_by_formula(project, gp, dots, lw, taylor);
    #endif

    fclose(gp);

    system("gnuplot Dump_files\\plot.gp");
}

void plot_by_formula(Project* project, FILE* gp, size_t dots, double lw, const Node_t* taylor) {
    my_assert(project,);
    my_assert(gp,);
    my_assert(taylor,);

    fprintf(gp, "set samples %zu\n", dots);
    fprintf(gp, "plot ");
    GnuplotPrintNode(project->root, &project->vars, gp);
    fprintf(gp, " with lines lw %lg lc rgb 'blue' title 'f(x)', ", lw);
    GnuplotPrintNode(taylor, &project->vars, gp);
    fprintf(gp, " with lines lw %lg dt 2 lc rgb 'red' title 'Taylor'\n", lw);
}

void plot_by_dots(Project* project, const Node_t* taylor, FILE* gp, 
                    double x_max, double x_min, double y_max, double y_min, size_t dots, double lw) {

    my_assert(project,);
    my_assert(gp,);
    my_assert(taylor,);

    FILE* data = fopen(DAT_FILE, "w");
    my_assert(data,);

    double step = (x_max - x_min) / (double)dots;
    for (double x = x_min; x <= x_max; x += step) {
        double y_orig = CountVal(project->root, project->var_idx, x);
        double y_tayl = CountVal(taylor, project->var_idx, x);

        fprintf(data, "%lg ", x);
        if (isfinite(y_orig))
            fprintf(data, "%lg ", y_orig);
        else
            fprintf(data, "NaN ");

        if (isfinite(y_tayl))
            fprintf(data, "%lg\n", y_tayl);
        else
            fprintf(data, "NaN\n");
    }
    fclose(data);

    fprintf(gp, "plot 'Dump_files/data.dat' using 1:2 with lines lw %lg lc rgb 'blue' title 'f(x)', "
                "'' using 1:3 with lines lw %lg dt 2 lc rgb 'red' title 'Taylor'\n", lw, lw);
}

void GnuplotPrintNode(const Node_t* node, VarTable* vars, FILE* file) {
    if (!node) return;

    switch (node->val.type) {
        case NUM:
            fprintf(file, "(%.10f)", node->val.num);
            break;

        case VAR:
            fprintf(file, "x");
            break;

        case OP:

            switch (node->val.op) {

                case ADD:
                    fprintf(file, "(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, "+");
                    GnuplotPrintNode(node->right_son, vars, file);
                    fprintf(file, ")");

                    break;

                case SUB:
                    fprintf(file, "(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, "-");
                    GnuplotPrintNode(node->right_son, vars, file);
                    fprintf(file, ")");

                    break;

                case MUL:
                    fprintf(file, "(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, "*");
                    GnuplotPrintNode(node->right_son, vars, file);
                    fprintf(file, ")");

                    break;

                case DIV:
                    fprintf(file, "(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, "/");
                    GnuplotPrintNode(node->right_son, vars, file);
                    fprintf(file, ")");

                    break;

                case POWER:
                    fprintf(file, "(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, "**");
                    GnuplotPrintNode(node->right_son, vars, file);
                    fprintf(file, ")");

                    break;

                case LOG:
                    fprintf(file, "(log(");
                    GnuplotPrintNode(node->right_son, vars, file);
                    fprintf(file, ")/log(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, "))");

                    break;

                case LN:
                    fprintf(file, "log(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case SQRT:
                    fprintf(file, "sqrt(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case SIN:
                    fprintf(file, "sin(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case COS:
                    fprintf(file, "cos(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case TG:
                    fprintf(file, "tan(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case CTG:
                    fprintf(file, "(1.0/tan(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, "))");

                    break;

                case ARCSIN:
                    fprintf(file, "asin(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case ARCCOS:
                    fprintf(file, "acos(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case ARCTG:
                    fprintf(file, "atan(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case ARCCTG:
                    fprintf(file, "(pi/2.0-atan(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, "))");

                    break;

                case SH:
                    fprintf(file, "sinh(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case CH:
                    fprintf(file, "cosh(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case TH:
                    fprintf(file, "tanh(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case CTH:
                    fprintf(file, "(1.0/tanh(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, "))");

                    break;

                case ARCSH:
                    fprintf(file, "asinh(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case ARCCH:
                    fprintf(file, "acosh(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case ARCTH:
                    fprintf(file, "atanh(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case ARCCTH:
                    fprintf(file, "atanh(1.0/(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, "))");

                    break;

                case ABS:
                    fprintf(file, "abs(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                case SGN:
                    fprintf(file, "sgn(");
                    GnuplotPrintNode(node->left_son, vars, file);
                    fprintf(file, ")");

                    break;

                default:
                    fprintf(file, "0.0");
                    break;
            }
            break;
    }
}

void TexDumpImage(FILE* tex_file, const char* img_path, const char* comment) {
    my_assert(tex_file,);
    my_assert(img_path,);

    if (comment)
        fprintf(tex_file, "%s\n", comment);

    fprintf(tex_file, "\\begin{center}\n"
                      "\\includegraphics[width=0.8\\linewidth]{%s}\n"
                      "\\end{center}\n\n", img_path);
}