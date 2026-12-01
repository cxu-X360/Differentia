#include "Node.h"
#include <stdio.h>
#define DEBUG
#include "Tree.h"


int tree_verificator(Tree_t* tree)
{
    if (tree == HUYNA)
    {
        fprintf(stderr, RED"HUYNA ptr tree\n"DEFUALT);
        tree->error = HUYNA_PTR_TREE;
        return tree->error;
    }

    
    printf("tree_root = [%p]\n", tree->root);
    if (tree->root == HUYNA)
    {
        fprintf(stderr, RED"\033[31m HUYNA ptr on root\n \033[0m"DEFUALT);
        tree->error = HUYNA_PTR_ROOT;
        return tree->error;
    }  

    return 0;
}

void make_tex_file(const char* file_name, Tree_t* tree)
{
    FILE* tex_file = fopen(file_name, "w");

    fprintf(tex_file, "\\documentclass[12pt,a4paper]{article}\n"
                                     "\\begin{document}\n");

    fprint_tree(tex_file, tree, LATEX);
    
    fprintf(tex_file, "\\end{document}\n");
        
    fclose(tex_file);
}

void tree_dump(Tree_t* tree, const char* dump_filename)
{
    START_FUNC
    FILE* log_file = fopen("logs/text_logs/log.txt", "a");
    
    assert(log_file);

    fprintf(log_file, "cur_tree[%p] ", tree);

    if (tree) 
    {
        if (tree->error) fprintf(log_file, "error = <%d>\n", tree->error);
        if (tree->root) 
        {
            fprintf(log_file, "root[%p].val = <", tree->root);
            fprint_node_val(tree->root, log_file); 
            fprintf(log_file, ">\n");
        }    
    }
    fprint_tree(log_file, tree, CLASSIC);

    int d_num = 0;
    graph_script_geenrate(tree, dump_filename);

    make_tex_file("logs/text_logs/ctoks.tex", tree);

    fclose(log_file);
    END_FUNC
}



