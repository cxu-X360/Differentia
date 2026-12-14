#include "includes/Tree/Tree.h"
#include "src/differentia.h"



int main()
{
    Tree_t* main_tree = NULL;
    Var_t** var_table = (Var_t**) calloc(MAX_VAR_COUNT, sizeof(Var_t*));
    PContext* parser_context = (PContext*) calloc(1, sizeof(PContext));
    *parser_context = (PContext) {.filename = "data/example.txt", .tree = main_tree, .var_table = var_table};

    if (read_programm(parser_context))
    {
        tree_dump(main_tree, "wrong programm");
        return -1;
    }
    main_tree = parser_context->tree;
    
    graph_script_geenrate(main_tree, "main_tree");

    printf("result = <%lg>\n", calculate_tree(main_tree));

    //Tree_t* diffed_tree = diff_tree(main_tree);
    //tree_dump(diffed_tree, "diff_tree");

    free(var_table);
    free(parser_context);
    free(main_tree);
    return 0;
}