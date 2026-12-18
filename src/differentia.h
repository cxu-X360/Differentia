#ifndef DIFF_H
#define DIFF_H

#define DEBUG
#include "../includes/Tree/Tree.h"


#define MAX_VAR_COUNT 1024
#define ERROR(s) fprintf(stderr, RED"%s\n" DEFUALT, s)


typedef struct
{
    char*   filename;
    Tree_t* tree;
    Var_t** var_table;
    int* diff_val_table;
} DContext; //Differentia  Context


typedef struct
{
    char*   string;
    uint    ptr;
    Var_t** var_table;
    int     var_count;
} EContext; //Expression Context

//Make LaTeX

void make_latex_file (DContext* ctx);
void fprint_tex_tree (FILE* stream, Tree_t* tree);

//Debug
void differentia_tree_dump (DContext* ctx, const char*);
void print_var_table       (Var_t** var_table);


//DSL
Node_t* new_node (N_TYPE, N_VAL, Node_t* left, Node_t* right);

Node_t* _NUM     (int val);
Node_t* _VAR     (Var_t* var);

Node_t* _dLEFT   (Node_t* node, Var_t* var);
Node_t* _dRIGHT  (Node_t* node, Var_t* var);

Node_t* _COPY    (Node_t* node);

Node_t* _ADD     (Node_t* first, Node_t* second);
Node_t* _SUB     (Node_t* first, Node_t* second);
Node_t* _MUL     (Node_t* first, Node_t* second);
Node_t* _DIV     (Node_t* first, Node_t* second);
Node_t* _POW     (Node_t* first, Node_t* second);

//Operations
int add   (int a, int b);
int sub   (int a, int b);
int mul   (int a, int b);
int divid (int a, int b);
int power (int a, int b);

static int (*op_funcs_table[])(int, int) = 
{
    add, sub, mul, divid, power
};

//Evaluetion
int evaluate_tree (DContext* ctx);
int eval_node     (Node_t* node, DContext* );

//Calculation
int calculate_tree (DContext* ctx);
int calc_node      (Node_t* node, DContext* ctx);
int simplify       (Tree_t* tree);

//Differention
Tree_t* diff_tree (Tree_t* tree, Var_t* diff_var);
Node_t* diff_node (Node_t* node, Var_t* diff_var);

//Parser
int     read_programm    (DContext* prs_ctx);
Node_t* parse_grammar    (EContext* ctx);
Node_t* parse_inits      (EContext* ctx);
Node_t* parse_assignment (EContext* ctx);
Node_t* parse_func       (EContext* ctx);
Node_t* parse_expression (EContext* ctx);
Node_t* parse_term3      (EContext* ctx);
Node_t* parse_term2      (EContext* ctx);
Node_t* parse_term1      (EContext* ctx);
Node_t* parse_var        (EContext* ctx);
Node_t* parse_num        (EContext* ctx);


#endif