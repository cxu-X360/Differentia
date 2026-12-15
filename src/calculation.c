#include <asm-generic/errno.h>
#define DEBUG
#include "differentia.h"

int eval_node(Node_t* node, DContext* ctx)
{
    START_FUNC

    if (!node) return 0;

    if (node->type == PROG) return eval_node(node->left, ctx);
    if (node->type == INITS) 
        return eval_node(node->left, ctx) || eval_node(node->right, ctx);

    if (node->type == CONST || node->type == VAR) return ERROR("Wrong inits segment - unexeptible data");
    if (node->type == OP)
    {
        if (node->val.op_type != ASS) return ERROR("Wrong structure inits segment - unexeptible operation");
        
        Var_t* variable = node->left->val.var;  
        ctx->var_table[variable->num]->val = calc_node(node->right, ctx);
        return 0;
    }

    return ERROR("Wrong structure of inits segment - UNKNOWN data");
}


int evaluate_tree(DContext* ctx)
{
    START_FUNC

    if (!ctx->tree) return ERROR("NULL PTR tree");

    if (eval_node(ctx->tree->root, ctx)) 
    {
        return ERROR("Error while evaluate tree");
    }

    END_FUNC
    return 0;
}

static int _get_varivale_val(Var_t* var, DContext* ctx)
{
    if (!var) return (ERROR("NULL ptr Variable"), PZ);
    return ctx->var_table[var->num]->val;
}

int calc_node(Node_t* node, DContext* ctx)
{
    START_FUNC

    if (!node) return PZ;
    if (node->type == PROG) return calc_node(node->right, ctx);
    if (node->type == INITS) return (ERROR("Wrong structure of func - unexeptable Assignment"), PZ);
    if (node->type == CONST) {$(printf("const = <%d>\n", node->val.val)); return node->val.val;}
    if (node->type == VAR) 
    {
        Var_t* cur_var = node->val.var;
        if (cur_var->val == PZ) return (ERROR("Unknown variable"), PZ);
        $( if (cur_var) printf("var_num = <%d>, var_val = <%d>,  var_name = <%s>\n", 
            cur_var->num, cur_var->val, cur_var->name);
           else printf("NO vars\n")); 
        return _get_varivale_val(cur_var, ctx);
    }
    if (node->type == OP)
    {
        if (node->val.op_type == ASS || node->val.op_type == NOT_OP)
            return (ERROR("Wrong structure of func - unexeptable operation"), PZ);

        
        int first_arg = calc_node(node->left, ctx);
        int second_arg = calc_node(node->right, ctx);
        int sub_res = PZ;

        if (first_arg == PZ || second_arg == PZ) 
            return (ERROR("Both argument is nan, can`t calculate"), PZ);
 
        $(printf("[first = %d] %s(%s)[%d] [second = %d] = <%d>\n", 
            first_arg, op_table[node->val.op_type], op_type_names[node->val.op_type], node->val.op_type, second_arg, sub_res));

        sub_res = op_funcs_table[node->val.op_type](first_arg, second_arg);

        return sub_res;
    }

    return (ERROR("UNKNOWN data in func"), PZ);
}

int  calculate_tree(DContext* ctx)
{
    START_FUNC
    if (!ctx->tree) return ERROR("NULL TREE");

    int result = calc_node(ctx->tree->root, ctx);

    if (result == PZ) 
    {
        fprintf(stderr, RED"NAN result of calc\n"DEFUALT);
        ctx->tree->error = CALCULATION_ERROR;
        differentia_tree_dump(ctx, "calc_error");
        return PZ;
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