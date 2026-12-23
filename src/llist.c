#include "llist.h"
#include <stdlib.h>

LinkList new_llist(void) {
    struct llist* list;
    list = (struct llist*) malloc(sizeof(struct llist));
    list->flink = NULL;
    return list;
}

void llist_append(LinkList node, LinkList list) {
    LinkList ln;
    // assuming list is sentinel node
    llist_traverse(ln, list) {
        if (ln->flink == NULL) {
            ln->flink = node;
            node->flink = NULL;
        }
    } 
    return;
}

void llist_prepend(LinkList node, LinkList list) {
    LinkList tmpNode;
    // assuming list is sentinel
    tmpNode = list->flink;
    list->flink = node;
    node->flink = tmpNode;
    return;
}

int llist_rm_node(LinkList node, LinkList list) {
    LinkList ln, prev;
    prev = list; // setting prev to sentinel node in-case first node in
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
    if (list->flink == NULL) return 1;
    return 0;
}

void llist_free(LinkList list) {
    LinkList ln;
    LinkList ln_next;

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
