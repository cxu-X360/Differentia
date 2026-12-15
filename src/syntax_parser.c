#include <stdio.h>
//#define DEBUG
#include "../includes/Tree/Tree.h"
#include "differentia.h"

#define CUR_CHAR ctx->string[ctx->ptr]
#define _EOEX '$'
#define _EOAS ';'
#define NEXT_PTR do {$(printf("Cur char was <%c>\n", CUR_CHAR);) ctx->ptr++; while (isspace(CUR_CHAR)) ctx->ptr++; $(printf("Cur char is <%c>\n", CUR_CHAR);)} while(0);
#define STX_ERR(s) return (ERROR(s), syntax_error_dump(ctx), NULL);

static void syntax_error_dump(EContext* ctx)
{
    fprintf(stderr, "whole string <%s>\n", ctx->string);
    fprintf(stderr, "cur ptr = [%d], cur_char = <%c>\n", ctx->ptr, CUR_CHAR);
}

static size_t get_file_size(const char* filename)
{
    struct stat file_info = {};

    if (stat(filename, &file_info)) {fprintf(stderr, "cant get stat of file\n"); return 0;}

    return (size_t) file_info.st_size;
}

Node_t* parse_num(EContext* ctx)
{
    START_FUNC

    int val = 0;
    uint old_ptr = ctx->ptr;

    while (CUR_CHAR >= '0' && CUR_CHAR <= '9')
    {
        val = val * 10 + CUR_CHAR - '0';
        NEXT_PTR
    }
    if (old_ptr == ctx->ptr) STX_ERR("No number");


    END_FUNC
    return _NUM(val);
}

Var_t* add_to_table(char* var_name, EContext* ctx)
{
    START_FUNC

    Var_t* var = calloc(1, sizeof(Var_t));
    *var = (Var_t) {.name = var_name, .val = PZ, .num = ctx->var_count};
    for (int i = 0; i < ctx->var_count; i++)
    {
        if (!strcmp(ctx->var_table[i]->name, var_name)) 
            return ctx->var_table[i];
    }

    ctx->var_table[ctx->var_count] = var;
    ctx->var_count++; 

    if (ctx->var_count >= MAX_VAR_COUNT) return (ERROR("More variables than allowed"), NULL);

    END_FUNC
    return ctx->var_table[ctx->var_count - 1];
}


Node_t* parse_var(EContext* ctx)
{
    START_FUNC

    char* var_name = NULL;
    int offset = 0;

    sscanf(&(ctx->string[ctx->ptr]), "%m[A-Za-z_]%n", &var_name, &offset);
    
    $(printf("offset = %d\n", offset));
    for (int i = 0; i < offset; i++) NEXT_PTR;


    Var_t* cur_var = add_to_table(var_name, ctx);
    if (!cur_var) return NULL;
    
    END_FUNC

    $(for (int i = 0; i < ctx->var_count; i++)
    {
        printf("%d) var_name=<%s>, var_val=%d, var_num=%d\n", 
            i, ctx->var_table[i]->name, ctx->var_table[i]->val, ctx->var_table[i]->num);
    })

    return _VAR(cur_var);
}

Node_t* parse_term1(EContext* ctx)
{
    START_FUNC

    if (CUR_CHAR == '(')
    {
        NEXT_PTR;

        Node_t* node = parse_expression(ctx);
        if (CUR_CHAR != ')') STX_ERR("No close breaket");

        NEXT_PTR;
        return node;
    }
    if (('A' <= CUR_CHAR && CUR_CHAR <= 'Z') ||
        ('a' <= CUR_CHAR && CUR_CHAR <= 'z') ||
        ('_' == CUR_CHAR)) 
        return parse_var(ctx);
    
    if ('0' <= CUR_CHAR && CUR_CHAR <= '9') 
        return parse_num(ctx);

    STX_ERR("Wrong expression");
}

Node_t* parse_term3(EContext* ctx)
{
    START_FUNC

    Node_t* node = parse_term2(ctx);
    
    while (CUR_CHAR == '*' || CUR_CHAR == '/')
    {
        char op = CUR_CHAR;
        NEXT_PTR;

        Node_t* other_node = parse_term2(ctx);
        if (op == '*') node = _MUL(node, other_node);
        else if (op == '/') node = _DIV(node, other_node);
    }

    END_FUNC
    return node;
}

Node_t* parse_term2(EContext* ctx)
{
    START_FUNC

    Node_t* node = parse_term1(ctx);
    
    while (CUR_CHAR == '^')
    {
        NEXT_PTR;

        Node_t* other_node = parse_term1(ctx);
        node = _POW(node, other_node);
    }

    END_FUNC
    return node;
}

Node_t* parse_expression(EContext* ctx)
{
    START_FUNC

    Node_t* node = parse_term3(ctx);
    
    while (CUR_CHAR == '+' || CUR_CHAR == '-')
    {
        char op = CUR_CHAR;
        NEXT_PTR;

        Node_t* other_node = parse_term3(ctx);
        if (op == '+') node = _ADD(node, other_node);
        else if (op == '-') node = _SUB(node, other_node);
    }

    END_FUNC
    return node;
}

Node_t* parse_func(EContext* ctx)
{
    START_FUNC

    Node_t* node = parse_expression(ctx);
    printf("FINAL CHAR = <%c>\n", CUR_CHAR);
    if (CUR_CHAR != _EOEX) STX_ERR("Wrong function");

    END_FUNC
    return node;
}

Node_t* parse_assignment(EContext* ctx)
{
    START_FUNC

    Node_t* lval_node = parse_var(ctx);
    if (CUR_CHAR != '=') STX_ERR("Wrong assignment (NO rvalue)");
    NEXT_PTR;

    Node_t* rval_node = parse_expression(ctx);
    if (CUR_CHAR != ';') STX_ERR("Wrong assignment (No End of ass)");
    NEXT_PTR;

    Node_t* ass_node = new_node(OP, (N_VAL) {.op_type = ASS}, lval_node, rval_node);

    END_FUNC
    return ass_node;
}

Node_t* parse_inits(EContext* ctx)
{
    START_FUNC

    int offset = 0;
    char temp = 0;
    if (sscanf(&ctx->string[ctx->ptr], "close%n%c", &offset, &temp) > 0) return NULL;

    Node_t* ass_node = parse_assignment(ctx);
    if (!ass_node) STX_ERR("Wrog vars initialisation");

    Node_t* next_node = parse_inits(ctx);
    
    return new_node(INITS, (N_VAL) {.op_type = NOT_OP}, ass_node, next_node);    

}

Node_t* parse_grammar(EContext* ctx)
{
    START_FUNC

    int offset = 0;
    char temp = 0;
    if (sscanf(&ctx->string[ctx->ptr], "init%n%c", &offset, &temp) <= 0) STX_ERR("No Start of init segment");
    for (int i = 0; i < offset; i++) NEXT_PTR;

    Node_t* inits_node = parse_inits(ctx);

    if (sscanf(&ctx->string[ctx->ptr], "close%n%c", &offset, &temp) <= 0) STX_ERR("No Close of init segment");
    for (int i = 0; i < offset; i++) NEXT_PTR;

    Node_t* func_node = parse_func(ctx);
    if (!func_node) STX_ERR("Wrong function");

    END_FUNC
    return new_node(PROG, (N_VAL) {.op_type = NOT_OP}, inits_node, func_node);
}



int read_programm(DContext* prs_ctx)
{
    START_FUNC

    FILE* data = fopen(prs_ctx->filename, "r");
    if (!data) return ERROR("NO such file");

    size_t file_size = get_file_size(prs_ctx->filename);
    if (!file_size) return ERROR("Can`t get filesize");

    char* buffer = calloc(file_size + 10, sizeof(char));
    if (!buffer) return ERROR("Can`t create buffer");

    fread(buffer, sizeof(char),file_size , data); 
    fclose(data);

    EContext expr_context = {.string = buffer, .ptr = 0, 
        .var_table = prs_ctx->var_table, .var_count = 0};

    Node_t* root = parse_grammar(&expr_context);
    if (!root) return ERROR("Error while parsing");
    prs_ctx->tree = tree_create();
    prs_ctx->tree->root = root;

    free(buffer);

    END_FUNC
    return 0;
}

