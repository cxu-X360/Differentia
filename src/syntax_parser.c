#include "../includes/Tree/Tree.h"
#include "differentia.h"
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <assert.h>
// #include <fcntl.h>
// #include <unistd.h>
// #include <sys/stat.h>

#define CUR_CHAR ctx->string[ctx->ptr]
#define ERROR(s) -fprintf(stderr, RED"%s\n"DEFUALT, s)
#define _EOEX '$'
#define _EOAS ';'
#define NEXT_PTR do { while (isspace(CUR_CHAR)) ctx->ptr++;} while(0);
#define STX_ERR return (ERROR("Error while parsing"), NULL);
#define PZ -16457



typedef struct
{
    char* string;
    uint ptr;
    Var_t** var_table;
    int var_count;
} EContext;

Node_t* parse_expression(EContext* ctx);

static size_t get_file_size(const char* filename)
{
    struct stat file_info = {};

    if (stat(filename, &file_info)) {fprintf(stderr, "cant get stat of file\n"); return 0;}

    return (size_t) file_info.st_size;
}

Node_t* parse_num(EContext* ctx)
{
    int val = 0;
    uint old_ptr = ctx->ptr;

    while (CUR_CHAR >= '0' && CUR_CHAR <= '9')
    {
        val = val * 10 + CUR_CHAR - '0';
        ctx->ptr++;
    }
    if (old_ptr != ctx->ptr) STX_ERR;

    return _NUM((double) val);
}

Var_t* add_to_table(char* var_name, EContext* ctx)
{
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
    return ctx->var_table[ctx->var_count - 1];
}


Node_t* parse_var(EContext* ctx)
{
    char* var_name = NULL;
    int offset = 0;

    sscanf(&(ctx->string[ctx->ptr]), "%m[A-Za-z_]%n", &var_name, &offset);
    for (int i = 0; i < offset; i++) NEXT_PTR;

    Var_t* cur_var = add_to_table(var_name, ctx);
    if (!cur_var) return NULL;
    
    return _VAR(cur_var);
}

Node_t* parse_term1(EContext* ctx)
{
    if (CUR_CHAR == '(')
    {
        NEXT_PTR;

        Node_t* node = parse_expression(ctx);
        if (CUR_CHAR != ')') STX_ERR;

        NEXT_PTR;
        return node;
    }
    if (('A' <= CUR_CHAR && CUR_CHAR <= 'Z') ||
        ('a' <= CUR_CHAR && CUR_CHAR <= 'z') ||
        ('_' == CUR_CHAR)) 
        return parse_var(ctx);
    
    if ('0' <= CUR_CHAR && CUR_CHAR <= '9') 
        return parse_num(ctx);

    STX_ERR;
}

Node_t* parse_term2(EContext* ctx)
{
    Node_t* node = parse_term1(ctx);
    
    while (CUR_CHAR == '*' || CUR_CHAR == '/')
    {
        char op = CUR_CHAR;
        NEXT_PTR;

        Node_t* other_node = parse_term1(ctx);
        if (op == '*') node = _MUL(node, other_node);
        else if (op == '/') node = _DIV(node, other_node);
        else STX_ERR;
    }

    return node;
}

Node_t* parse_expression(EContext* ctx)
{
    Node_t* node = parse_term2(ctx);
    
    while (CUR_CHAR == '+' || CUR_CHAR == '-')
    {
        char op = CUR_CHAR;
        NEXT_PTR;

        Node_t* other_node = parse_term2(ctx);
        if (op == '+') node = _ADD(node, other_node);
        else if (op == '-') node = _SUB(node, other_node);
        else STX_ERR;
    }

    return node;
}

Node_t* parse_gram(EContext* ctx)
{
    Node_t* node = parse_expression(ctx);
    if (CUR_CHAR != _EOEX) STX_ERR;
    return node;
}



int read_programm(const char* file_name, Tree_t** syntax_tree, Var_t** var_table)
{
    FILE* data = fopen(file_name, "r");
    if (!data) return ERROR("NO such file");

    size_t file_size = get_file_size("data/example_descent.txt");
    if (!file_size) return ERROR("Can`t get filesize");

    char* buffer = calloc(file_size + 10, sizeof(char));
    if (!buffer) return ERROR("Can`t create buffer");

    fread(buffer, sizeof(char),file_size , data); 
    fclose(data);

    EContext expr_context = {.string = buffer, .ptr = 0, 
        .var_table = var_table, .var_count = 0};

    Node_t* root = parse_gram(&expr_context);
    if (!root) return ERROR("Error while parsing");
    (*syntax_tree)->root = root;


    free(buffer);
    return 0;
}

