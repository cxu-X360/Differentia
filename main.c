#include "includes/Tree/Tree.h"
#include "src/differentia.h"
#include <stdio.h>

void free_vartable(DContext* ctx)
{
    int i = 0;
    Var_t* cur_var = ctx->var_table[i];
    while (cur_var)
    {
        free(cur_var);
        i++;
        cur_var = ctx->var_table[i];
    }
    free(ctx->var_table);
}


int main()
{
    Var_t** var_table = (Var_t**) calloc(MAX_VAR_COUNT, sizeof(Var_t*));
    int* diff_values_table = (int*) calloc(MAX_VAR_COUNT, sizeof(int));
    DContext* differentia_context = (DContext*) calloc(1, sizeof(DContext));

    if (!var_table) return ERROR("CAn`t alloc var_table");
    if (!diff_values_table) return ERROR("Can`t alloc diff_values_table");
    if (!differentia_context) return ERROR("Can`t alloc differentia");

    *differentia_context = (DContext) {.filename = "data/example.txt", .tree = NULL, .var_table = var_table, .diff_val_table = diff_values_table};
    
    if (read_programm(differentia_context))
    {
        differentia_tree_dump(differentia_context, "wrong parse");
        return ERROR("Parse error");
    }
    
    if (evaluate_tree(differentia_context))
    {
        differentia_tree_dump(differentia_context, "wrong_evaluate");
        return ERROR("Eval error");
    }

    graph_script_geenrate(differentia_context->tree, "main_tree");


    int result = calculate_tree(differentia_context);
    if (result == PZ)
    {   
        differentia_tree_dump(differentia_context, "wrong_calculate");
        return ERROR("Calculating error");
    } 

    printf("------->>result = <%d><<---------", result);
   
    make_latex_file(differentia_context);

    tree_destroy(differentia_context->tree);
    free(var_table);
    free(differentia_context);
    return 0;
}