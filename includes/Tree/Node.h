#ifndef NODE_H
#define NODE_H

#include <asm-generic/errno.h>
#include <stdio.h>


#define VAR_NUM_TO_CHAR(var_num) var_num + 65
#define VAR_CHAR_TO_NUM(var_char) var_char - 65

typedef enum
{
    LEFT = -1,
    CURRENT = 0,
    RIGHT = 1,
} SIDE;

typedef enum
{
    CONST = 0,
    VAR,
    OP,
    NOT_TYPE,
} N_TYPE;
static const char* n_type_names[] = {"CONST", "VAR", "OP"};

typedef enum
{
    ADD = 0,
    SUB,
    MUL,
    DIV,
    POW,
    COS,
    SIN,
    LOG,
    COUNT_OPS,
    NOT_OP,
} OP_TYPE; 

static char* op_table[] = {"+", "-", "*", "/", "^"};
static const char* op_type_names[] = {"ADD", "SUB", "MUL", "DIV", "POW"};

typedef union
{
    double val;
    int var_num;
    OP_TYPE op_type;
} N_VAL;

typedef struct _node_t
{
    N_TYPE type;
    N_VAL val;
    struct _node_t* left;
    struct _node_t* right;
} Node_t;


int equal_dbl(double a, double b);

Node_t* _node_create();
int _node_init(Node_t* node, N_TYPE, N_VAL val);
int _node_link(Node_t* parent, Node_t* child, SIDE side);      
int _node_clear(Node_t* node);
int _node_destroy(Node_t* node);
void fprint_node_val(Node_t* node, FILE* stream);

#endif