#define DEBUG
#include "../includes/Tree/Tree.h"
#include "differentia.h"

#define CUR_CHAR ctx->string[ctx->ptr]
#define _EOEX '$'
#define _EOAS ';'
#define NEXT_PTR do {printf("Cur char was <%c>\n", CUR_CHAR); ctx->ptr++; while (isspace(CUR_CHAR)) ctx->ptr++; printf("Cur char is <%c>\n", CUR_CHAR);} while(0);
#define STX_ERR return (ERROR("Error while parsing"), NULL);
#define PZ -16457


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
        ctx->ptr++;
    }
    if (old_ptr == ctx->ptr) STX_ERR;


    END_FUNC
    return _NUM((double) val);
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
    return _VAR(cur_var);
}

Node_t* parse_term1(EContext* ctx)
{
    START_FUNC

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
    START_FUNC

    Node_t* node = parse_term1(ctx);
    
    while (CUR_CHAR == '*' || CUR_CHAR == '/')
    {
        char op = CUR_CHAR;
        NEXT_PTR;

        Node_t* other_node = parse_term1(ctx);
        if (op == '*') node = _MUL(node, other_node);
        else if (op == '/') node = _DIV(node, other_node);
    }

    END_FUNC
    return node;
}

Node_t* parse_term3(EContext* ctx)
{
    START_FUNC

    Node_t* node = parse_term2(ctx);
    
    while (CUR_CHAR == '^')
    {
        NEXT_PTR;

        Node_t* other_node = parse_term2(ctx);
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

Node_t* parse_gram(EContext* ctx)
{
    START_FUNC

    Node_t* node = parse_expression(ctx);
    if (CUR_CHAR != _EOEX) STX_ERR;

    END_FUNC
    return node;
}



int read_programm(PContext* prs_ctx)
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

    Node_t* root = parse_gram(&expr_context);
    if (!root) return ERROR("Error while parsing");
    prs_ctx->tree = tree_create();
    prs_ctx->tree->root = root;

    free(buffer);

    END_FUNC
    return 0;
}

