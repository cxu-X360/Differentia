#include "includes/Tree/Tree.h"
#include "src/differentia.h"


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
    DContext* differentia_context = (DContext*) calloc(1, sizeof(DContext));
    *differentia_context = (DContext) {.filename = "data/example.txt", .tree = NULL, .var_table = var_table};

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

    Tree_t* diffed_tree = diff_tree(differentia_context->tree, var_table[0]);
    tree_dump(diffed_tree, "diff_tree");

    simplify(diffed_tree);

    tree_destroy(differentia_context->tree);
    tree_destroy(diffed_tree);
    free(var_table);
    free(differentia_context);
    return 0;
}