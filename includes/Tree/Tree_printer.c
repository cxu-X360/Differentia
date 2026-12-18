#include "Node.h"
#include <asm-generic/errno-base.h>
#include <stdio.h>
#define DEBUG
#include "Tree.h"


void fprint_node_val(Node_t* node, FILE* stream)
{
    switch (node->type) 
    {
        case NOT_TYPE: 
            fprintf(stderr, RED"NO TYPE, SORRY(\n"DEFUALT);
            return;

        case CONST:
            fprintf(stream, "%d", node->val.val);
            return;

        case VAR:
            fprintf(stream, "%s | num=%d | val=%d", 
                    node->val.var->name, node->val.var->num, node->val.var->val);
            return;

        case OP:
            fprintf(stream, "%s(%s)", op_table[node->val.op_type], op_type_names[node->val.op_type]);
            return;
        
        case PROG:
            fprintf(stream, "MAIN_PROG");
            return;
        
        case INITS:
            fprintf(stream, "INITS");
            return;

    }
}

static void _node_viz_print(Node_t* node, FILE* stream $(, int level))
{
    if (!node) return;

    _node_viz_print(node->right, stream, level+1);

    if(level > 0) fputc('|', stream);
    for (int i = 0; i < 4*level; i++) fputc(' ', stream);
    fprintf(stream, "----");
    fprint_node_val(node, stream);
    fprintf(stream, "\n");
    
    _node_viz_print(node->left, stream, level+1);

}

static void _node_fprint_preorder(Node_t* node, FILE* stream $(, int level))
{
    if (!node) {fprintf(stream, "{nil}"); return;}

    fputc('{', stream);

        fprint_node_val(node, stream);
        _node_fprint_preorder(node->left, stream, level);
        _node_fprint_preorder(node->right, stream, level);

    fputc('}', stream);
}

static void _node_fprint_inorder(Node_t* node, FILE* stream $(, int level))
{
    if (!node) {fprintf(stream, "{nil}"); return;}

    fputc('{', stream);

        _node_fprint_inorder(node->left, stream, level);
        fprint_node_val(node, stream);
        _node_fprint_inorder(node->right, stream, level);

    fputc('}', stream);
}
static void _node_fprint_postorder(Node_t* node, FILE* stream $(, int level))
{
    if (!node) {fprintf(stream, "{nil}"); return;}

    fputc('{', stream);

        _node_fprint_postorder(node->left, stream, level);
        _node_fprint_postorder(node->right, stream, level);
        fprint_node_val(node, stream);

    fputc('}', stream);
}

static void _node_latex_fprint(Node_t* node, FILE* stream $(, int level))
{
    if (!node) return;

    fputc('{', stream);

        _node_latex_fprint(node->left, stream, level);

        if (node->type == OP)
        {
            if (node->val.op_type == DIV) fprintf(stream, "\\over");
            else if (node->val.op_type == MUL) fprintf(stream, "\\cdot");
            else fprintf(stream, op_table[node->val.op_type]);

        }
        
        else fprint_node_val(node, stream);

        _node_latex_fprint(node->right, stream, level);

    fputc('}', stream);
}

static void (*_node_fprint_funcs[])(Node_t*, FILE* $(, int)) = 
{
    _node_fprint_preorder, 
    _node_fprint_inorder, 
    _node_fprint_postorder,
    _node_viz_print,
    _node_latex_fprint,
};

void fprint_tree(FILE* stream, Tree_t* tree, TREE_IO_MODE mode)
{
    START_FUNC
    //CHECK(tree);

    if (mode < 0 || mode >= COUNT_MODES)
    {
        fprintf(stderr, RED"WRONG PRINT mode <%d>, try again later one of this variants:\n"
                                          "\t0 - PREORDER;\n"
                                          "\t1 - INORDER;\n"
                                          "\t2 - POSTOORDER;\n"
                                          "\t3 - CLASSIC;"
                                          "\t4 - LATEX;\n", mode);
    }

    if (mode == LATEX) fprintf(stream, "$$ ");

    int start_level = 0;
    if (tree) _node_fprint_funcs[mode](tree->root, stream, start_level);
    else fprintf(stream, "NO tree\n");

    if (mode == LATEX) fprintf(stream, " $$");
    fputc('\n', stream);
    END_FUNC
    return;
}

