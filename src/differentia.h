#ifndef DIFF_H
#define DIFF_H

#define DEBUG
#include "../includes/Tree/Tree.h"

#define MAIN_VAR 'x'

static double var_table[58] = {1};

//DSL
Node_t* new_node(N_TYPE, N_VAL, Node_t* left, Node_t* right);

Node_t* _NUM(double val);
Node_t* _VAR(char var);

Node_t* _dLEFT(Node_t* node);
Node_t* _dRIGHT(Node_t* node);

Node_t* _COPY(Node_t* node);

Node_t* _ADD(Node_t* first, Node_t* second);
Node_t* _SUB(Node_t* first, Node_t* second);
Node_t* _MUL(Node_t* first, Node_t* second);
Node_t* _DIV(Node_t* first, Node_t* second);
Node_t* _POW(Node_t* first, Node_t* second);


//Operations
double get_val(char var);

double add(double a, double b);
double sub(double a, double b);
double mul(double a, double b);
double divid(double a, double b);
double power(double a, double b);

static double (*op_funcs_table[])(double, double) = 
{
    add, sub, mul, divid, power
};

//Calculation
double  calculate_tree(Tree_t* tree);

//Differention
Tree_t* diff_tree(Tree_t* tree);
Node_t* diff_node(Node_t* node);

#endif