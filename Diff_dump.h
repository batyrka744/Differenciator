#pragma once

#include "Diff.h"

//#define FULL_DUMP
#define DOT_FILE "Dump_files\\graph_dump.dot"
#define GRAPH_PNG "Dump_files\\graph.png"
#define DIRECTORY "Dump_files"
#define TEX "Dump_files\\tex_dump.tex"
#define DAT_FILE "Dump_files\\data.dat"
#define PLOT_PNG "Dump_files\\plot.png"

#define LIGHT_GREEN_RGB "#90EE90"
#define YELLOW_RGB "#FFA500"
#define LIGHT_BLUE_RGB "#87CEFA"
#define BLUE_RGB "#0000FF"
#define PURPLE_RGB "#BA55D3"
#define GREY_RGB "#D3D3D3"

#define VAR_RGB "#00FFFF"

#define RED_RGB "#B22222"
#define GREEN_RGB "#2E8B57"

void DiffDumpGraph(Node_t* root, VarTable* vars, const char* reason);

void RecOutputMin(Node_t* node, VarTable* vars, FILE* file);

void DiffDump_file(Node_t* node, VarTable* vars, errors err_code, const char* file, int line, const char* func);

const char* ErrCode(errors err);

void TexPrintNode(const Node_t* node, VarTable* vars, FILE* file);

bool NeedBrackets(const Node_t* parent, const Node_t* child, bool is_right);

void TexPrintChild(const Node_t* parent, const Node_t* child, bool is_right, VarTable* vars, FILE* file);

void RecOutputFull(Node_t* node, VarTable* vars, FILE* file);

void TexDumpBegin(FILE* tex_file);

void TexDumpFormula(const Node_t* root, VarTable* vars, FILE* tex_file, const char* comment);

void TexDumpEnd(FILE* tex_file);

void TexDumpTaylor(const Node_t* root, VarTable* vars, size_t var_idx, FILE* tex_file, 
                    size_t order, double x0,  const char* comment);
                    
void PlotGraph(const Node_t* root, ssize_t var_idx, VarTable* vars, double x_min, double x_max, const char* png_path);

void GnuplotPrintNode(const Node_t* node, VarTable* vars, FILE* file);

void PlotTaylorGraph(Project* project, const Node_t* taylor, double x0, double radius, const char* png_path);

void TexDumpImage(FILE* tex_file, const char* img_path, const char* comment);

void plot_by_formula(Project* project, FILE* gp, size_t dots, double lw, const Node_t* taylor);

void plot_by_dots(Project* project, const Node_t* taylor, FILE* gp, 
                    double x_max, double x_min, double y_max, double y_min, size_t dots, double lw);