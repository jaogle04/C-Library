/**
 * @file llist.h
 * @author James Ogle
 * @brief linked-list library
 *
 * Simple linked-list API library that works with
 * the catch-all type implemented through the value.h
 * libray. ll_node will represent typical node in a
 * linked-list while ll_list will be used as the 
 * sentinel node of the list. Should only ever be
 * one ll_list per a list creation and these values
 * should not be edited by the user, and only through
 * the procedure calls associated with the library.
 * **/

#pragma once
#include "value.h"

#ifndef LLIST_H
#define LLIST_H

typedef struct ll_node {
    struct ll_node *flink;
    Value val;
} *LlNode;

typedef struct ll_list {
    LlNode head;
    LlNode tail;
    int size;
} *LinkList;

/**
 * @name new_llist
 * @brief creates a single LlNode struct representing the
 * sentinel of the list
 * @ret the sentinel node of the list
 **/
extern LinkList new_llist(void);

/**
 * @name llist_append
 * @brief appends node to the given list ( O(n) running time )
 * @parameter node The node being appended to the list
 * @parameter list sentinel node of the list (node returned
 * from the new_llist() call
 **/
extern void llist_append(LlNode node, LinkList list);

/**
 * @name llist_prepend
 * @brief prepends node to the given list ( O(1) running time )
 * @parameter node The node being prepended to the list
 * @parameter list sentinel node of the list (node returned
 * from the new_llist() call
 **/
extern void llist_prepend(LlNode node, LinkList list);

/**
 * @name llist_rm_node
 * @brief Removes a node from the given list. Note if the
 * node.val contains allcotated memory, that memory should
 * be freed before calling this.
 * @parameter node The node being removed from the list
 * @parameter list sentinel node of the list (node returned
 * from the new_llist() call
 * @ret returns 0 on successful removal and 1 for unsuccessful
 **/
extern int llist_rm_node(LlNode node, LinkList list);


/**
 * @name llist_empty
 * @brief checks if the list is empty or not
 * @parameter list sentinel node of the list (node returned
 * from the new_llist() call
 * @ret returns 1 on non-empty and 0 on empty
 **/
extern int llist_size(LinkList list);

/**
 * @name llist_free
 * @brief frees the all nodes in the list. If the Values in
 * the LlNode node has malloc memory, that should be freed
 * before calling this (aka val.str should have free(val.str)
 * called before calling this).
 * @parameter list sentinel node of the list (node returned
 * from the new_llist() call
 **/
extern void llist_free(LinkList list);

#define llist_next(ln) ln->flink
#define llist_first(ll) ll->head
#define llist_last(ll) ll->tail

#define llist_traverse(node, list) \
    for(node = llist_first(list); node != NULL; node = llist_next(node))

#endif
