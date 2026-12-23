#include "llist.h"
#include <stdlib.h>

LinkList new_llist(void) {
    struct ll_list* list;
    list = (struct ll_list*) malloc(sizeof(struct ll_list));
    list->head = NULL;
    list->tail = NULL;
    return list;
}

void llist_append(LlNode node, LinkList list) {
    LlNode ln;

    ln = list->tail;
    ln->flink = node;
    list->tail = node;
    node->flink = NULL;
 
    return;
}

void llist_prepend(LlNode node, LinkList list) {
    LlNode tmpNode;
    // assuming list is sentinel
    tmpNode = list->head;
    list->head = node;
    node->flink = tmpNode;
    return;
}

int llist_rm_node(LlNode node, LinkList list) {
    LlNode ln, prev;
    prev = list->head; // setting prev to sentinel node in-case first node in
                       // list is the one being removed
    llist_traverse(ln, list) {
        if (ln != node) {
            prev = ln;
            continue;
        } 
        prev->flink = node->flink;
        free(node);
        break;
    }
    return 0;
}

int llist_empty(LinkList list) {
    if (list->head->flink == NULL) return 1;
    return 0;
}

void llist_free(LinkList list) {
    LlNode ln;
    LlNode ln_next;

    for(ln = llist_first(list); ln != NULL; ln = ln_next) {
        if (ln->flink == NULL) {
            ln_next = ln->flink;
            free(ln);
            continue;
        }
        ln_next = ln->flink;
        free(ln);
    }

    return;
}
