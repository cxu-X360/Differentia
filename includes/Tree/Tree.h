#ifndef TREE_H
#define TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include <ctype.h>
#include "Node.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define HUYNA NULL
#define RED "\033[31m"
#define DEFUALT "\033[0m"
#define PZ -167904


#ifdef DEBUG
    #define $(...) __VA_ARGS__
    #define START_FUNC printf("%s started\n", __FUNCTION__);
    #define END_FUNC printf("%s ended\n", __FUNCTION__);
    #define CHECK(tree, s)  do {\
                                if (tree_verificator((tree))) tree_dump(tree, s); \
                                assert(!((tree)->error));\
                            } while(0)
#else
    #define $(...) 
    #define START_FUNC ;
    #define END_FUNC ;
    #define CHECK(tree, s) do {tree_verificator((tree)); assert(!((tree)->error));} while(0)
#endif


typedef enum 
{
    HUYNA_PTR_TREE = -1,
    HUYNA_PTR_ROOT = -2,
    PARENT_NULL_PTR = -3,
    WRONG_LINK_SIDE = -4,
    CALCULATION_ERROR = -5,

    COUNT_ERRORS,
} Tree_err;

typedef enum
{
    PREORDER = 0,
    INORDER,
    POSTORDER,
    CLASSIC,
    LATEX,
    COUNT_MODES,
} TREE_IO_MODE;

typedef struct 
{
    Node_t* root;
    Tree_err error;
    int height;
} Tree_t;

Tree_t* tree_create();
int tree_init(Tree_t* tree, N_TYPE type, N_VAL val);
void tree_destroy(Tree_t* tree);

void fprint_tree(FILE* stream, Tree_t* tree, TREE_IO_MODE mode);

int tree_verificator(Tree_t* tree);
void tree_dump(Tree_t* tree, const char*);
void graph_script_geenrate(Tree_t* tree, const char*);

Tree_t* fread_tree(const char* file_name, TREE_IO_MODE mode);


#endif