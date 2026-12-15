#include "differentia.h"


Node_t* new_node(N_TYPE node_type, N_VAL node_val, Node_t* left, Node_t* right)
{
    Node_t* node = _node_create();
    if (_node_init(node, node_type, node_val)) return NULL;
    if (_node_link(node, left, LEFT)) return NULL;
    if (_node_link(node, right, RIGHT)) return NULL;

    return node;
}

Node_t* _dLEFT(Node_t* node, Var_t* var)
{
    return diff_node(node->left, var);
}
Node_t* _dRIGHT(Node_t* node, Var_t* var)
{
    return diff_node(node->right, var);
}

Node_t* _NUM(int val)
{
    return new_node(CONST, (N_VAL) {.val = val}, NULL, NULL);
}

Node_t* _VAR(Var_t* var)
{
    return new_node(VAR, (N_VAL) {.var = var}, NULL, NULL);
}

Node_t* _COPY(Node_t* node)
{
    if (!node) return NULL;

    return new_node(node->type, node->val, _COPY(node->left), _COPY(node->right));
}

Node_t* _ADD(Node_t* first, Node_t* second)
{
    return new_node(OP, (N_VAL) {.op_type = ADD}, first, second);
}

Node_t* _SUB(Node_t* first, Node_t* second)
{
    return new_node(OP, (N_VAL) {.op_type = SUB}, first, second);
}

Node_t* _MUL(Node_t* first, Node_t* second)
{
    return new_node(OP, (N_VAL) {.op_type = MUL}, first, second);
}

Node_t* _DIV(Node_t* first, Node_t* second)
{
    return new_node(OP, (N_VAL) {.op_type = DIV}, first, second);
}

Node_t* _POW(Node_t* first, Node_t* second)
{
    return new_node(OP, (N_VAL) {.op_type = POW}, first, second);
}

Node_t* _INITS(Node_t* first, Node_t* second)
{
    return new_node(INITS, (N_VAL) {.val = 0}, first, second);
}

Node_t* _ASS(Node_t* right, Node_t* left)
{
    return new_node(OP, (N_VAL) {.op_type = ASS},  left, right);
}
