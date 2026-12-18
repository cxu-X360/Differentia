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


int find_vars(Node_t* node)
{
    if (!node) return 0;
    if (node->type == CONST) return 0;
    if (node->type == VAR) return 1;

    return find_vars(node->right) || find_vars(node->left);
}

Node_t* traverse_calculated(Node_t* node, int* is_changed)
{
    if (!node) return NULL;

    if (node->type == CONST) return node;
    if (node->type == VAR) return node;
    if (node->type == OP)
    {
        if (!find_vars(node))
        {
            *is_changed = 1;
            return  _NUM(calc_node(node, NULL));
        }
        node->left = traverse_calculated(node->left, is_changed);
        node->right = traverse_calculated(node->right, is_changed);
        return node;
    }

    return NULL;
}

Node_t* delete_identities(Node_t* node, int* is_changed)
{
    if (!node) return NULL;
    if (node->type == CONST) return node;
    if (node->type == VAR) return node;
    if (node->type == OP)
    {
        switch (node->val.op_type)
        {
            case ADD:
                if (node->left->type == CONST && node->left->val.val == 0) {*is_changed = 1; return delete_identities(node->right, is_changed);}
                if (node->right->type == CONST && node->right->val.val == 0) {*is_changed = 1; return delete_identities(node->left, is_changed);}
                break;

            case SUB:
                if (node->right->type == CONST && node->right->val.val == 0) {*is_changed = 1; return delete_identities(node->left, is_changed);}
                break;

            case MUL:
                if (node->left->type == CONST)
                {
                    if (node->left->val.val == 1) {*is_changed = 1; return delete_identities(node->right, is_changed);}
                    if (node->left->val.val == 0) {*is_changed = 1; return _NUM(0);}
                }
                if (node->right->type == CONST)
                {
                    if (node->right->val.val == 1) {*is_changed = 1; return delete_identities(node->left, is_changed);}
                    if (node->right->val.val == 0) {*is_changed = 1; return _NUM(0);}
                }
                break;

            case DIV:
                if (node->left->type == CONST && node->left->val.val == 0) {*is_changed = 1; return _NUM(0);}
                if (node->right->type == CONST && node->right->val.val == 1) {*is_changed = 1; return delete_identities(node->left, is_changed);}
                break;

            case POW:
                if (node->left->type == CONST && node->left->val.val == 0) {*is_changed = 1; return _NUM(0);}
                if (node->left->type == CONST && node->left->val.val == 1) {*is_changed = 1; return _NUM(1);}
                if (node->right->type == CONST && node->right->val.val == 1) {*is_changed = 1; return delete_identities(node->left, is_changed);}
                break;
            default: break;

        }
        node->left = delete_identities(node->left, is_changed);
        node->right = delete_identities(node->right, is_changed);
        return node;
    }

    return NULL;
}


int simplify(Tree_t* tree)
{
    int is_changed = 1;
    while (is_changed)
    {
        is_changed = 0;

        tree->root = traverse_calculated(tree->root, &is_changed);
        tree->root = delete_identities(tree->root, &is_changed);
    }

    return 0;
}

