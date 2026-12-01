#include "includes/Tree/Tree.h"
#include "src/differentia.h"

int main()
{
    Tree_t* main_tree = fread_tree("data/example.txt", INORDER);

    graph_script_geenrate(main_tree, "main_tree");

    for (int i = 0; i < 58; i++)
    {
        printf("var_num = <%d>, var_char = <%c>, var_val = <%lg>\n", 
            i, VAR_NUM_TO_CHAR(i), var_table[i]);

    }

    printf("result = <%lg>\n", calculate_tree(main_tree));

    Tree_t* diffed_tree = diff_tree(main_tree);

    tree_dump(diffed_tree, "diff_tree");

    return 0;
}