/**
 * @file llist.h
 * @author James Ogle
 * @brief linked-list library
 *
 * Since we do not have access to classes in C, we 
 * need someway to keep track of a sentinel node.
 * This is accomplished by calling `new_llist()`,
 * this will return a regular LinkList node that
 * is going to represent the sentinel of that list.
 * This will not carry any value in `val` variable
 * and `flink` will be initialized to NULL. Input
 * this node into the `list` parameter when a `list`
 * parameter input is required. The methods will treat
 * this input as the sentinel.
 *
 * Note on usage of this vs a doubly-linked list. Currently
 * no tail is implemented into the sentinel meaning prepending
 * is O(1) while appending is O(n). While you are saving 8 bytes
 * or 4 bytes (32bit vs64bit), determine if it is currently more
 * important for these operations to be fast or to save memory.
 * **/

#pragma once
#include "value.h"

#ifndef LLIST_H
#define LLIST_H

typedef struct llist {
    struct llist *flink;
    Value val;
} *LinkList;

/**
 * @name new_llist
 * @brief creates a single LinkList struct representing the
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
extern void llist_append(LinkList node, LinkList list);

/**
 * @name llist_prepend
 * @brief prepends node to the given list ( O(1) running time )
 * @parameter node The node being prepended to the list
 * @parameter list sentinel node of the list (node returned
 * from the new_llist() call
 **/
extern void llist_prepend(LinkList node, LinkList list);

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
extern int llist_rm_node(LinkList node, LinkList list);


/**
 * @name llist_empty
 * @brief checks if the list is empty or not
 * @parameter list sentinel node of the list (node returned
 * from the new_llist() call
 * @ret returns 1 on non-empty and 0 on empty
 **/
extern int llist_empty(LinkList list);

/**
 * @name llist_free
 * @brief frees the all nodes in the list. If the Values in
 * the LinkList node has malloc memory, that should be freed
 * before calling this (aka val.str should have free(val.str)
 * called before calling this).
 * @parameter list sentinel node of the list (node returned
 * from the new_llist() call
 **/
extern void llist_free(LinkList list);

#define llist_next(ll) ll->flink
#define llist_first(ll) ll->flink

#define llist_traverse(node, list) \
    for(node = llist_first(list); node != NULL; node = llist_next(node))

#endif
