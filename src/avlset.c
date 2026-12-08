#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    int32_t key;
    struct Node *left;
    struct Node *right;
    int height;
} Node;

struct AvlSet {
    Node *root;
};

static int height(const Node *n) {
    return n ? n->height : 0;
}

static void update(Node *n) {
    int hl = height(n->left);
    int hr = height(n->right);
    n->height = (hl > hr ? hl : hr) + 1;
}

static Node *new_node(int32_t key) {
    Node *n = malloc(sizeof(Node));
    if (!n)
        return NULL;
    n->key = key;
    n->left = NULL;
    n->right = NULL;
    n->height = 1;
    return n;
}

static void free_tree(Node *n) {
    if (!n)
        return;
    free_tree(n->left);
    free_tree(n->right);
    free(n);
}

static Node *rotate_right(Node *y) {
    Node *x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}

static Node *rotate_left(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
}

static Node *balance(Node *n) {
    update(n);
    int diff = height(n->left) - height(n->right);

    if (diff > 1) {
        if (height(n->left->left) < height(n->left->right))
            n->left = rotate_left(n->left);
        return rotate_right(n);
    }
    if (diff < -1) {
        if (height(n->right->right) < height(n->right->left))
            n->right = rotate_right(n->right);
        return rotate_left(n);
    }
    return n;
}

static Node *insert_node(Node *n, int32_t key) {
    if (!n)
        return new_node(key);
    if (key < n->key) {
        Node *res = insert_node(n->left, key);
        if (!res)
            return n;
        n->left = res;
    } else if (key > n->key) {
        Node *res = insert_node(n->right, key);
        if (!res)
            return n;
        n->right = res;
    } else {
        return n;
    }
    return balance(n);
}

static Node *remove_min(Node *n, Node **min) {
    if (!n->left) {
        *min = n;
        return n->right;
    }
    n->left = remove_min(n->left, min);
    return balance(n);
}

static Node *delete_node(Node *n, int32_t key) {
    if (!n)
        return NULL;
    if (key < n->key) {
        n->left = delete_node(n->left, key);
    } else if (key > n->key) {
        n->right = delete_node(n->right, key);
    } else {
        Node *l = n->left;
        Node *r = n->right;
        if (!l || !r) {
            free(n);
            return l ? l : r;
        }
        Node *m = NULL;
        r = remove_min(r, &m);
        m->left = l;
        m->right = r;
        free(n);
        n = m;
    }
    return balance(n);
}

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (!set)
        return;
    free_tree(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    set->root = insert_node(set->root, key);
}

void avlset_delete(AvlSet *set, int32_t key) {
    set->root = delete_node(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    const Node *n = set->root;
    while (n) {
        if (key < n->key)
            n = n->left;
        else if (key > n->key)
            n = n->right;
        else
            return true;
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    const Node *n = set->root;
    const Node *best = NULL;
    while (n) {
        if (n->key > key) {
            best = n;
            n = n->left;
        } else {
            n = n->right;
        }
    }
    if (!best)
        return false;
    *result = best->key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    const Node *n = set->root;
    const Node *best = NULL;
    while (n) {
        if (n->key < key) {
            best = n;
            n = n->right;
        } else {
            n = n->left;
        }
    }
    if (!best)
        return false;
    *result = best->key;
    return true;
}