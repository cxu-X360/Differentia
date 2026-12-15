#include "includes/Tree/Tree.h"
#include "src/differentia.h"

int main()
{
    Tree_t* main_tree = NULL;
    Var_t** var_table = (Var_t**) calloc(MAX_VAR_COUNT, sizeof(Var_t*));
    DContext* differentia_context = (DContext*) calloc(1, sizeof(DContext));
    *differentia_context = (DContext) {.filename = "data/example.txt", .tree = main_tree, .var_table = var_table};

    if (read_programm(differentia_context))
    {
        differentia_tree_dump(differentia_context, "wrong parse");
        return ERROR("Parse error");
    }
    
    graph_script_geenrate(differentia_context->tree, "main_tree");

    if (evaluate_tree(differentia_context))
    {
        differentia_tree_dump(differentia_context, "wrong_evaluate");
        return ERROR("Eval error");
    }

    int result = calculate_tree(differentia_context);
    if (result == PZ)
    {   
        differentia_tree_dump(differentia_context, "wrong_calculate");
        return ERROR("Calculating error");
    } 

    printf("------->>result = <%d><<---------", result);

    //Tree_t* diffed_tree = diff_tree(main_tree);
    //tree_dump(diffed_tree, "diff_tree");

    free(var_table);
    free(differentia_context);
    free(main_tree);
    return 0;
}