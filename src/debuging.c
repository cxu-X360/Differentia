#include "differentia.h"

void print_var_table(Var_t** var_table)
{
    int i = 0;
    Var_t* cur_var = var_table[i];
    while (cur_var)
    {
        printf("%d) var_name=<%s>, var_val=%d, var_num=%d\n", 
            i, cur_var->name, cur_var->val, cur_var->num);
        i++;
        cur_var = var_table[i];
    }
}

void differentia_tree_dump(DContext* ctx, const char* dump_filename)
{
    tree_dump(ctx->tree, dump_filename);
    print_var_table(ctx->var_table);
}