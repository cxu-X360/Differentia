#define DEBUG
#include "differentia.h"


static double _calc_node(Node_t* node)
{
    START_FUNC

    if (!node) return NAN;
    if (node->type == CONST) {$(printf("const = <%lg>\n", node->val.val)); return node->val.val;}
    if (node->type == VAR) 
    {
        Var_t* cur_var = node->val.var;
        $( if (cur_var) printf("var_num = <%d>, var_val = <%d>,  var_name = <%s>\n", 
            cur_var->num, cur_var->val, cur_var->name);
           else printf("NO vars\n")); 
        return cur_var->val;
    }
    double first_arg = _calc_node(node->left);
    double second_arg = _calc_node(node->right);
    double sub_res = NAN;

    if (isnan(first_arg) && isnan(second_arg))
    {
        fprintf(stderr, RED"Both argument is nan, can`t calculate\n"DEFUALT);
        return NAN;
    }

    $(printf("[first = %lg] %s(%s)[%d] [second = %lg] = <%lg>\n", 
        first_arg, op_table[node->val.op_type], op_type_names[node->val.op_type], node->val.op_type, second_arg, sub_res));

    sub_res = op_funcs_table[node->val.op_type](first_arg, second_arg);


    return sub_res;
}

double  calculate_tree(Tree_t* tree)
{
    START_FUNC

    double result = NAN;

    if (!tree)
    {
        fprintf(stderr, RED"NULL TREE\n"DEFUALT);
        return NAN;
    }

    result = _calc_node(tree->root);

    if (isnan(result)) 
    {
        fprintf(stderr, RED"NAN result of calc\n"DEFUALT);
        tree->error = CALCULATION_ERROR;
        tree_dump(tree, "calc_error");
        return NAN;
    }

    END_FUNC
    return result;
}


Node_t* diff_node(Node_t* node, Var_t* dif_var)
{   
    if (!node) return NULL;

    if (node->type == CONST) return _NUM(0);
    
    if (node->type == VAR)
    {
        return _NUM(1);
    }

    if (node->type == OP)
    {
        switch (node->val.op_type)
        {
            case ADD: return _ADD(_dLEFT(node), _dRIGHT(node));
            case SUB: return _SUB(_dLEFT(node), _dRIGHT(node));
            
            case MUL: return _ADD(
                            _MUL(
                                        _dLEFT(node), 
                                       _COPY(node->right)), 
                           _MUL(_dRIGHT(node), 
                                      _COPY(node->left)));

            case DIV: return _DIV(
                                _SUB(
                                        _MUL(
                                                _dLEFT(node),
                                                _COPY(node->right)
                                        ),
                                        _MUL(
                                                _COPY(node->left),
                                                _dRIGHT(node)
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

    fprintf(stderr, RED"Wrong type\n"DEFUALT);
    return HUYNA;
}

Tree_t* diff_tree(Tree_t* tree, Var_t* dif_var)
{
   START_FUNC

   Tree_t* diffed_tree = tree_create();

   diffed_tree->root = diff_node(tree->root, dif_var);

   tree_verificator(diffed_tree);

    END_FUNC
   return diffed_tree;
}