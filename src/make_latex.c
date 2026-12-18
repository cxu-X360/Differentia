#include <stdio.h>
#define DEBUG
#include "differentia.h"

#define PARTIAL "\\frac{\\partial f}{\\partial %s}"

void fprint_tex_val(FILE* stream, Node_t* node)
{
    START_FUNC 
    
    $(printf("Node type for tex-val <%s>\n", n_type_names[node->type]));
    switch (node->type) 
    {
        case NOT_TYPE: 
            fprintf(stderr, RED"NO TYPE, SORRY(\n"DEFUALT);
            return;

        case CONST:
            fprintf(stream, "%d", node->val.val);
            return;

        case VAR:
            $(printf("Varname for var in tex-out <%s>\n", node->val.var->name);)
            fprintf(stream, "%s", node->val.var->name);
            return;

        case OP:
            if (node->val.op_type == DIV) fprintf(stream, "\\over");
            else if (node->val.op_type == MUL) fprintf(stream, "\\cdot");
            else fprintf(stream, "%s", op_table[node->val.op_type]);
            return;
        
        case PROG:
            return;
        
        case INITS:
            return;

    }
}

int is_breakets(Node_t* node, SIDE side)
{   
    if (!node) return 0;


    if (node->type == OP)
    {
        if (node->val.op_type == POW && side == LEFT) return 1;

        if (node->val.op_type == MUL)
        {
            if (side == LEFT)
            {
                if (node->left->type == OP && 
                    (node->left->val.op_type == ADD || 
                    node->left->val.op_type == SUB)) return 1;
                
                return 0;
            }
            
            if (side == RIGHT)
            {
                if (node->right->type == OP &&
                    (node->right->val.op_type == ADD || 
                    node->right->val.op_type == SUB)) return 1;
                
                return 0;
            }
            
        }
    }

    return 0;
}

void fprint_tex_node(FILE* stream, Node_t* node, int need_brackets)
{
    START_FUNC

    if (!node) return;

    if (node->type == PROG) {fprint_tex_node(stream, node->right, 0); return;}

    int need_br_on_left = is_breakets(node, LEFT);
    int need_br_on_right = is_breakets(node, RIGHT);

    fprintf(stream, "{");
    if (need_brackets) fprintf(stream, "\\left(");

        fprint_tex_node(stream, node->left, need_br_on_left);
        fprint_tex_val(stream, node);
        fprint_tex_node(stream, node->right, need_br_on_right);

    if (need_brackets) fprintf(stream, "\\right)");
    fprintf(stream, "}");
}

void fprint_tex_tree(FILE* stream, Tree_t* tree)
{
    START_FUNC

    if (tree) fprint_tex_node(stream, tree->root, 0);
    else fprintf(stream, "NO tree\n");

    fputs("$\\\\\n\n\n\n", stream);
   
    END_FUNC
    return;
}

void fprint_full_differential(FILE* stream, DContext* ctx)
{
    fprintf(stream, "{\\Huge The full differential of equation: \\\\}");

    fprintf(stream, "$df = ");
    fprintf(stream, "%d d%s ", ctx->diff_val_table[0], ctx->var_table[0]->name);
    
    for (int i = 1; i < MAX_VAR_COUNT; i++)
    {
        if (ctx->var_table[i] == NULL) break;

        fprintf(stream, " + %d d%s ", ctx->diff_val_table[i], ctx->var_table[i]->name);
    }

    fputs("$\\\\", stream);
}

void fprint_titlepage(FILE* stream)
{
    fprintf(stream, "\\begin{titlepage}\n"
                    "\\centering\n"
                    "\\textbf{MIPT DREC}\\\\[1.5em]\n"
                    "\\vfill\n"
                    "{\\Large\\textbf{Differentia}}\\\\[0.5em]\n"
                    "\\vfill\n"
                    "\\begin{flushright}\n"
                        "Autor: The Great R. E. Samsonov\\\\\n"
                        "Mentor: A. AI. Murugov\n"
                    "\\end{flushright}\n"
                    "\\vfill\n"
                    "Ufa, 2026\n"
                    "\\end{titlepage}\n");
}

void make_latex_file(DContext* ctx)
{   
    START_FUNC

    FILE* tex_file = fopen("logs/text_logs/ctoks.tex", "w");
    fprintf(tex_file, "\\documentclass[72pt]{article}\n\\begin{document}\n\\begin{huge}\n");

    fprint_titlepage(tex_file);

    fprintf(tex_file, "{\\Huge Partial derivative of every variable in equation: \\\\\\\\}");

    int i = 0;
    Var_t* cur_var = ctx->var_table[i];
    print_var_table(ctx->var_table);

    fprintf(tex_file, "\\begin{Huge} \\\\\n");
    while (cur_var)
    {
        $(printf("var is <%s>\n", cur_var->name));
        fputc('$', tex_file);
        fprintf(tex_file, PARTIAL" = ", cur_var->name);
        Tree_t* diffed_tree = diff_tree(ctx->tree, cur_var);
        tree_dump(diffed_tree, cur_var->name);

        fprint_tex_tree(tex_file, diffed_tree);
        fputs("\n", tex_file);

        int differential = calc_node(diffed_tree->root, ctx);
        if (differential == PZ) {ERROR("Huyna calced valus"); return;}
        ctx->diff_val_table[cur_var->num] = differential;

        i++;
        cur_var = ctx->var_table[i];
        tree_destroy(diffed_tree);
    }
    fprintf(tex_file, "\\end{Huge} \n");

    fprint_full_differential(tex_file, ctx);


    fprintf(tex_file, "\n\\end{huge}\n\\end{document}");
    fclose(tex_file);
    END_FUNC
}