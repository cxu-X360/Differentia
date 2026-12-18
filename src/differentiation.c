#define DEBUG
#include "differentia.h"

Node_t* diff_node(Node_t* node, Var_t* var)
{   
    START_FUNC

    if (!node) return NULL;

    if (node->type == PROG) return diff_node(node->right, var);

    if (node->type == INITS) return (ERROR("Unexeptable assighnment in differetioation"), NULL);

    if (node->type == CONST) return _NUM(0);
    
    if (node->type == VAR)
    {
        if (!strcmp(node->val.var->name, var->name))
            return _NUM(1);
        else return _NUM(0);
    }

    if (node->type == OP)
    {
        switch (node->val.op_type)
        {
            case ADD: return _ADD(_dLEFT(node, var), _dRIGHT(node, var));
            case SUB: return _SUB(_dLEFT(node, var), _dRIGHT(node, var));
            
            case MUL: return _ADD(
                            _MUL(
                                        _dLEFT(node, var), 
                                       _COPY(node->right)), 
                           _MUL(_dRIGHT(node, var), 
                                      _COPY(node->left)));

            case DIV: return _DIV(
                                _SUB(
                                        _MUL(
                                                _dLEFT(node, var),
                                                _COPY(node->right)
                                        ),
                                        _MUL(
                                                _COPY(node->left),
                                                _dRIGHT(node, var)
                                        )
                                    ),
                                _POW(
                                        _COPY(node->right),
                                        _NUM(2)
                                )
                                );
            //case POW:
                                
            
            default: 
                fprintf(stderr, RED"CAN`t diff a func\n"DEFUALT);
                return HUYNA;
        }
    }
    return (ERROR("UNKNOWM data while differentiation"), NULL);
}

Tree_t* diff_tree(Tree_t* tree, Var_t* dif_var)
{
   START_FUNC

   Tree_t* diffed_tree = tree_create();

   if (!tree) return (ERROR("NULL ptr tree on diff"), NULL);
   diffed_tree->root = diff_node(tree->root, dif_var);

   tree_verificator(diffed_tree);
   simplify(diffed_tree);
   
   END_FUNC
   return diffed_tree;
}