#include "list.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "util.h"

/********************************************************************
 * list_node_t
 ********************************************************************/

/**
 * Construit et initialise un nouveau nœud d'une liste doublement chaînée.
 * Le paramètre \p data correspond à la donnée à affecter au nouveau nœud.
 * 
 * @param[in] data
 * @return le nouveau nœud créé
 */
static struct list_node_t * new_list_node(void * data) {
	struct list_node_t * node = (struct list_node_t *) malloc(sizeof(struct list_node_t));
	assert(node);
	node->data = data;
	node->successor = NULL;
	node->predecessor = NULL;
	return node;
}

void * get_list_node_data(const struct list_node_t * node) {
	assert(node);
	return node->data;
}

struct list_node_t * get_successor(const struct list_node_t* node) {
	assert(node);
	return node->successor;
}

struct list_node_t * get_predecessor(const struct list_node_t * node) {
	assert(node);
	return node->predecessor;
}

void set_list_node_data(struct list_node_t * node, void * newData) {
	assert(node);
	node->data = newData;
}

void set_successor(struct list_node_t * node, struct list_node_t * newSuccessor) {
	assert(node);
	node->successor = newSuccessor;
}

void set_predecessor(struct list_node_t * node, struct list_node_t * newPredecessor) {
	assert(node);
	node->predecessor = newPredecessor;
}

/********************************************************************
 * list_t (Double-Linked List)
 ********************************************************************/

struct list_t * new_list() {
	struct list_t * L = (struct list_t *) malloc(sizeof(struct list_t));
	assert(L);
	L->head = NULL;
	L->tail = NULL;
	L->size = 0;
	return L;
}

int list_is_empty(const struct list_t * L) {
	assert(L);
	if (L->size == 0) return 1;
	return 0;
}

unsigned int get_list_size(const struct list_t * L) {
	assert(L);
	return L->size;
}

struct list_node_t * get_list_head(const struct list_t * L) {
	assert(L);
	return L->head;
}

struct list_node_t * get_list_tail(const struct list_t * L) {
	assert(L);
	return L->tail;
}

void increase_list_size(struct list_t * L) {
	assert(L);
	L->size++;
}

void decrease_list_size(struct list_t * L) {
	assert(L);
	L->size--;
}

void set_list_size(struct list_t * L, unsigned int newSize) {
	assert(L);
	L->size = newSize;
}

void set_list_head(struct list_t * L, struct list_node_t * newHead) {
	assert(L);
	L->head = newHead;
}

void set_list_tail(struct list_t * L, struct list_node_t * newTail) {
	assert(L);
	L->tail = newTail;
}

void delete_list(struct list_t * L, void (*freeData)(void *)) {
	assert(L);
	if (freeData != NULL) {
		while (!list_is_empty(L)) {
			struct list_node_t * node = get_list_head(L);
			remove_list_first(L);
			freeData(node->data);
			free(node);
		}
	} else {
		while (!list_is_empty(L)) {
			struct list_node_t * node = get_list_head(L);
			remove_list_first(L);
			free(node);
		}
	}
	free(L);
}

void view_list(const struct list_t * L, void (*viewData)(const void *)) {
	assert(L);
	assert(viewData);
	struct list_node_t * node = get_list_head(L);
	while (node != NULL) {
		viewData(node->data);
		node = get_successor(node);
	}
}

void list_insert_first(struct list_t * L, void * data) {
	assert(L);
	struct list_node_t * newHead = new_list_node(data);
	if (list_is_empty(L)) {
		set_list_head(L, newHead);
		set_list_tail(L, newHead);
	} else {
		struct list_node_t * oldHead = get_list_head(L);
		set_successor(newHead, oldHead);
		set_predecessor(oldHead, newHead);
		set_list_head(L, newHead);
	}
	increase_list_size(L);
}

void list_insert_last(struct list_t * L, void * data) {
	assert(L);
	struct list_node_t * newTail = new_list_node(data);
	if (list_is_empty(L)) {
		set_list_head(L, newTail);
		set_list_tail(L, newTail);
	} else {
		struct list_node_t * oldTail = get_list_tail(L);
		set_successor(oldTail, newTail);
		set_predecessor(newTail, oldTail);
		set_list_tail(L, newTail);
	}
	increase_list_size(L);
}

void list_insert_after(struct list_t * L, void * data, struct list_node_t * node) {
	assert(L && node);
	struct list_node_t * newNode = new_list_node(data);
	struct list_node_t * temp = node->successor;
	set_successor(node, newNode);
	set_predecessor(newNode, node);
	set_predecessor(temp, newNode);
	set_successor(newNode, temp);
}

void * list_remove_first(struct list_t * L) {
	assert(L);
	struct list_node_t * temp = get_list_head(L);
	struct list_node_t * newHead = get_successor(temp);
	set_list_head(L, newHead);
	set_predecessor(newHead, NULL);
	set_successor(temp, NULL);
}

void * list_remove_last(struct list_t * L) {
	assert(L);
	struct list_node_t * temp = get_list_tail(L);
	struct list_node_t * newTail = get_predecessor(temp);
	set_list_head(L, newTail);
	set_successor(newTail, NULL);
	set_predecessor(temp, NULL);
}

void * list_remove_node(struct list_t * L, struct list_node_t * node) {
	assert(L && node);
	struct list_node_t * pred = get_predecessor(node);
}

void list_swap_nodes_data(struct list_node_t * node1, struct list_node_t * node2) {
	assert(node1 && node2);
	void * tempData = get_list_node_data(node1);
	set_list_node_data(node1, get_list_node_data(node2));
	set_list_node_data(node2, tempData);
}

int list_data_exist(struct list_t * L, void * data) {
	assert(L && data);
	struct list_node_t * node = get_list_head(L);
	while (node != NULL) {
		if (node->data == data) {
			return 1;
		}
		node = get_successor(node);
	}
	return 0;
}