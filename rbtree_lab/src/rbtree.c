#include "rbtree.h"
#include <stdio.h>
#include <stdlib.h>

void delete_node(rbtree *t, node_t *node)
{
    if (node == t->nil)
    {
        return;
    }
    delete_node(t, node->left);
    delete_node(t, node->right);
    free(node);
}

void delete_rbtree(rbtree *t)
{
    delete_node(t, t->root);
    free(t->nil);
    free(t);
}

int maxlevel(rbtree *t, node_t *node)
{
    if (node == t->nil)
        return 0;
    int left = maxlevel(t, node->left);
    int right = maxlevel(t, node->right);
    return (left > right ? left + 1 : right + 1);
}

char *tostring(color_t color)
{
    if (color == RBTREE_BLACK)
        return "BLACK";
    return " RED ";
}

void printlevel(rbtree *t, node_t *node, int level)
{
    if (node == t->nil)
        return;
    if (level == 1 && node->parent != t->nil)
        printf("%s%4d | left:%4d | right:%4d | parent:%4d\n", tostring(node->color), node->key, node->left->key, node->right->key, node->parent->key);
    if (level == 1 && node->parent == t->nil)
        printf("%s%4d | left:%4d | right:%4d | parent: nil\n", tostring(node->color), node->key, node->left->key, node->right->key);
    if (level > 1)
    {
        printlevel(t, node->left, level - 1);
        printlevel(t, node->right, level - 1);
    }
}

void levelorder_traversal(rbtree *t)
{
    node_t *node = t->root;
    int level = maxlevel(t, node);
    for (int i = 1; i <= level; i++)
    {
        printf("--------- level %d -----------------------------\n", i - 1);
        printlevel(t, node, i);
    }
}

void left_rotate(rbtree *t, node_t *node)
{
    if (node == t->nil || node->right == t->nil)
        return;
    node_t *temp = node->right;
    node_t *parent = node->parent;
    int is_left_child = node == parent->left ? 1 : 0;

    temp->parent = parent;
    if (is_left_child)
        parent->left = temp;
    else
        parent->right = temp;

    node->right = temp->left;
    if (temp->left != t->nil)
        temp->left->parent = node;

    temp->left = node;
    node->parent = temp;

    if (node == t->root)
    {
        t->root = temp;
    }
}

void right_rotate(rbtree *t, node_t *node)
{
    if (node == t->nil || node->left == t->nil)
        return;
    node_t *temp = node->left;
    node_t *parent = node->parent;
    int is_left_child = node == parent->left ? 1 : 0;

    temp->parent = parent;
    if (is_left_child)
        parent->left = temp;
    else
        parent->right = temp;

    node->left = temp->right;
    if (temp->right != t->nil)
        temp->right->parent = node;

    temp->right = node;
    node->parent = temp;

    if (node == t->root)
    {
        t->root = temp;
    }
}

void insert_fixup(rbtree *t, node_t *node)
{
    while (node->parent->color == RBTREE_RED)
    {
        node_t *parent = node->parent;
        node_t *grand_parent = node->parent->parent;
        node_t *uncle = t->nil;
        if (grand_parent == t->nil)
        {
            parent->color = RBTREE_BLACK;
            return;
        }
        if (parent == grand_parent->left)
            uncle = grand_parent->right;
        else
            uncle = grand_parent->left;

        int is_left_child = node == parent->left ? 1 : 0;
        int is_uncle_left_child = uncle == grand_parent->left ? 1 : 0;

        if (parent->color == RBTREE_RED && uncle->color == RBTREE_RED)
        {
            parent->color = RBTREE_BLACK;
            uncle->color = RBTREE_BLACK;
            grand_parent->color = RBTREE_RED;
            node = grand_parent;
        }
        else if (parent->color == RBTREE_RED && uncle->color == RBTREE_BLACK)
        {
            if (is_left_child == is_uncle_left_child)
            {
                if (is_left_child)
                    right_rotate(t, parent);
                else
                    left_rotate(t, parent);
                node = parent;
            }
            if (is_left_child != is_uncle_left_child)
            {
                parent->color = RBTREE_BLACK;
                grand_parent->color = RBTREE_RED;

                if (is_left_child)
                    right_rotate(t, grand_parent);
                else
                    left_rotate(t, grand_parent);
            }
        }
        t->root->color = RBTREE_BLACK;
    }
}

void fill_arr(const rbtree *t, node_t *node, key_t *arr, const size_t n, size_t *cnt)
{
    if (node == t->nil)
        return;
    fill_arr(t, node->left, arr, n, cnt);
    if (*cnt < n)
        arr[(*cnt)++] = node->key;
    fill_arr(t, node->right, arr, n, cnt);
    return;
}

void delete_fixup(rbtree *t, node_t *node)
{
    while (node != t->root && node->color == RBTREE_BLACK)
    {
        if (node == node->parent->left)
        {
            node_t *sibling = node->parent->right;
            if (sibling == t->nil)
                break;

            if (sibling->color == RBTREE_RED)
            {
                sibling->color = RBTREE_BLACK;
                node->parent->color = RBTREE_RED;
                left_rotate(t, node->parent);
                sibling = node->parent->right;
            }

            if (sibling->left->color == RBTREE_BLACK && sibling->right->color == RBTREE_BLACK)
            {
                sibling->color = RBTREE_RED;
                node = node->parent;
            }
            else
            {
                if (sibling->right->color == RBTREE_BLACK)
                {
                    sibling->left->color = RBTREE_BLACK;
                    sibling->color = RBTREE_RED;
                    right_rotate(t, sibling);
                    sibling = node->parent->right;
                }

                sibling->color = node->parent->color;
                node->parent->color = RBTREE_BLACK;
                sibling->right->color = RBTREE_BLACK;
                left_rotate(t, node->parent);
                node = t->root;
            }
        }
        else
        {
            node_t *sibling = node->parent->left;
            if (sibling == t->nil)
                break;

            if (sibling->color == RBTREE_RED)
            {
                sibling->color = RBTREE_BLACK;
                node->parent->color = RBTREE_RED;
                right_rotate(t, node->parent);
                sibling = node->parent->left;
            }

            if (sibling->right->color == RBTREE_BLACK && sibling->left->color == RBTREE_BLACK)
            {
                sibling->color = RBTREE_RED;
                node = node->parent;
            }
            else
            {
                if (sibling->left->color == RBTREE_BLACK)
                {
                    sibling->right->color = RBTREE_BLACK;
                    sibling->color = RBTREE_RED;
                    left_rotate(t, sibling);
                    sibling = node->parent->left;
                }

                sibling->color = node->parent->color;
                node->parent->color = RBTREE_BLACK;
                sibling->left->color = RBTREE_BLACK;
                right_rotate(t, node->parent);
                node = t->root;
            }
        }
    }
    node->color = RBTREE_BLACK;
}

rbtree *new_rbtree(void)
{
    rbtree *p = (rbtree *)calloc(1, sizeof(rbtree));
    node_t *nil = (node_t *)malloc(sizeof(node_t));
    p->root = nil;
    p->nil = nil;
    nil->color = RBTREE_BLACK;
    nil->key = 0;
    nil->parent = nil;
    nil->left = nil;
    nil->right = nil;
    return p;
}

node_t *rbtree_insert(rbtree *t, const key_t key)
{
    node_t *new = (node_t *)malloc(sizeof(node_t));
    new->color = RBTREE_RED;
    new->key = key;
    new->left = t->nil;
    new->right = t->nil;

    node_t *cur = t->root;
    node_t *parent = t->nil;

    while (cur != t->nil)
    {
        parent = cur;
        if (key >= cur->key)
            cur = cur->right;
        else
            cur = cur->left;
    }
    new->parent = parent;

    if (parent != t->nil)
    {
        if (key >= parent->key)
            parent->right = new;
        else
            parent->left = new;
    }
    else if (parent == t->nil)
    {
        t->root = new;
    }
    insert_fixup(t, new);
    return t->root;
}

node_t *rbtree_find(const rbtree *t, const key_t key)
{
    node_t *node = t->root;
    while (node != t->nil)
    {
        if (key > node->key)
            node = node->right;
        else if (key < node->key)
            node = node->left;
        else
            return node;
    }
    return NULL;
}

node_t *rbtree_min(const rbtree *t)
{
    node_t *node = t->root;
    while (node->left != t->nil)
    {
        node = node->left;
    }
    return node;
}

node_t *rbtree_max(const rbtree *t)
{
    node_t *node = t->root;
    while (node->right != t->nil)
    {
        node = node->right;
    }
    return node;
}

int rbtree_erase(rbtree *t, node_t *p)
{
    node_t *parent = p->parent;
    int is_left_child = p == parent->left ? 1 : 0;
    int is_black = p->color == RBTREE_BLACK ? 1 : 0;

    if (p->left != t->nil && p->right != t->nil)
    {
        node_t *successor = p->right;
        while (successor->left != t->nil)
        {
            successor = successor->left;
        }
        int key = successor->key;
        color_t color = successor->color;

        successor->key = p->key;
        successor->color = p->color;

        p->key = key;
        p->color = color;

        if (successor->right != t->nil)
        {
            successor->right->parent = successor->parent;
            if (successor == successor->parent->left)
                successor->parent->left = successor->right;
            else
                successor->parent->right = successor->right;
        }
        else
        {
            if (successor == successor->parent->left)
                successor->parent->left = t->nil;
            else
                successor->parent->right = t->nil;
        }
        p = successor;
    }
    else
    {
        if (p->left == t->nil && p->right == t->nil)
        {
            if (parent == t->nil)
                t->root = t->nil;
            else
            {
                if (is_left_child)
                    parent->left = t->nil;
                else
                    parent->right = t->nil;
            }
        }
        if (p->right != t->nil)
        {
            if (parent == t->nil)
                t->root = p->right;
            else
            {
                if (is_left_child)
                    parent->left = p->right;
                else
                    parent->right = p->right;
            }

            p->right->parent = parent;
        }
        if (p->left != t->nil)
        {
            if (parent == t->nil)
                t->root = p->left;
            else
            {
                if (is_left_child)
                    parent->left = p->left;
                else
                    parent->right = p->left;
            }
            p->left->parent = parent;
        }
    }

    if (is_black)
    {
        delete_fixup(t, p);
    }
    free(p);
    return 0;
}

int rbtree_to_array(const rbtree *t, key_t *arr, const size_t n)
{
    size_t cnt = 0;
    fill_arr(t, t->root, arr, n, &cnt);
    return 0;
}
