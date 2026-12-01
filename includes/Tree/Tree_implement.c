#include "Node.h"
#include <asm-generic/errno-base.h>
#include <stddef.h>
#define DEBUG
#include "Tree.h"


Node_t* _node_create()
{
    //START_FUNC

    Node_t* node_ptr = (Node_t*) calloc(1, sizeof(Node_t));
    if (!node_ptr)
    {
        fprintf(stderr, RED"HUYNA PTR of node\n"DEFUALT);
        return HUYNA;
    }

    *node_ptr = (Node_t) {.val.val = NAN, .left = HUYNA, .right = HUYNA};

    //END_FUNC
    return node_ptr;
}

Tree_t* tree_create()
{
    START_FUNC

    Tree_t* tree = (Tree_t*) calloc(1, sizeof(Tree_t));

    if (tree == HUYNA)
    {
        fprintf(stderr, RED"HUYNA ptr tree\n"DEFUALT);
        tree->error = HUYNA_PTR_TREE;
        return HUYNA;
    }
    
    tree->root = NULL;

    END_FUNC
    return tree;
}

int _node_init(Node_t* node, N_TYPE type, N_VAL val)
{
    START_FUNC

    if(!node)
    {
        fprintf(stderr, RED"Cannot inti node cause of NULL ptr in it\n"DEFUALT); 
        return -1;
    }

    node->type = type;
    node->val = val;

    return 0;

    END_FUNC
}

int tree_init(Tree_t* tree, N_TYPE type, N_VAL val)
{
    START_FUNC

    if (!tree)
    {
        fprintf(stderr, RED"Cannot init tree cause of NULL ptr on it\n"DEFUALT); 
        return HUYNA_PTR_TREE;
    }

    Node_t* root = _node_create();
    if (_node_init(root, type, val))
    {
        fprintf(stderr, RED"Cannot create a root of tree(\n"DEFUALT);
        return HUYNA_PTR_ROOT;
    }

    tree->root = root; 
    tree->height = 1;
    
    END_FUNC

    return 0;
}

int _node_destroy(Node_t* node)
{
    START_FUNC
    

    if (!node) {$(printf("node_destroy ended with HUYNA arg\n");) return 0;}

    _node_destroy(node->left);
    _node_destroy(node->right);

    $(printf("node to destroy: [ptr = [%p], val = <%lg>, left = [%p], right = [%p]\n", 
        node, (node) ? node->val.val : NAN, (node) ? node->left : HUYNA, (node) ? node->right : HUYNA); )
    
    free(node);

    return 0;
    END_FUNC    
}

void tree_destroy(Tree_t* tree)
{
    START_FUNC

    CHECK(tree, "error in destroy");
    
    if (!tree) return;
    _node_destroy(tree->root);
    $(printf("all node_destroy ended\n");)
    free(tree);

    END_FUNC
}

int _node_link(Node_t* parent, Node_t* child, SIDE side)
{
    if (!parent)
    {
        fprintf(stderr, RED"Can`t link a node cause null ptr parent\n"DEFUALT);
        return PARENT_NULL_PTR;  
    }

    if (side == LEFT) parent->left = child;
    else if (side == RIGHT) parent->right = child;
    else
    {
        fprintf(stderr, RED"Wrong side\n"DEFUALT);
        return WRONG_LINK_SIDE;
    }

    return 0;
}

int _node_clear(Node_t *node)
{
    if (!node) {fprintf(stderr, RED"NULL node to clear\n"DEFUALT); return -1;}
    node->left = NULL;
    node->right = NULL;
    return 0;
}

