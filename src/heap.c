#include "heap.h"

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <limits.h>

#include "dyntable.h"
#include "tree.h"
#include "list.h"
#include "util.h"

/**********************************************************************************
 * heap_node_t
 **********************************************************************************/

/**
 * Construire et initialiser un nouveau noeud d'un tas.
 *
 * @param[in] key
 * @param[in] data
 * @return le nouveau noeud créé
 */
static struct heap_node_t * new_heap_node(unsigned long key, void * data) {
	struct heap_node_t * node = calloc(1, sizeof(struct heap_node_t));
	if (node == NULL) {
		ShowMessage("heap:new_heap_node : The memory is full", 1);
		return NULL;
	}
	node->key = key;
	node->data = data;
	return node;
}

unsigned long get_heap_node_key(const struct heap_node_t * node) {
	assert(node);
	return node->key;
}

void * get_heap_node_data(const struct heap_node_t * node) {
	assert(node);
	return node->data;
}

unsigned int get_heap_node_dict_position(const struct heap_node_t * node) {
	assert(node);
	return node->dict_position;
}

void set_heap_node_key(struct heap_node_t * node, unsigned long newKey) {
	assert(node);
	node->key = newKey;
}

void set_heap_node_data(struct heap_node_t * node, void * newData) {
	assert(node);
	node->data = newData;
}

void set_heap_node_dict_position(struct heap_node_t * node, unsigned int newPosition){
	assert(node);
	node->dict_position = newPosition;
}

//void view_heap_node(const struct heap_node_t * node, void (*viewData)(const void *)) {}
//void delete_heap_node(struct heap_node_t * node, void (*freeData)(void *)) {}

/**********************************************************************************
 * heap_t
 **********************************************************************************/

// type =
//    0 (Dynamic Table Heap)
//    1 (Complete Binary Tree Heap)
//    2 (Ordered List Heap)
struct heap_t * new_heap(int type) {
	struct heap_t * H = calloc(1, sizeof(struct heap_t));
	if (H == NULL) {
		ShowMessage("heap:new_heap : The memory is full", 1);
		return NULL;
	}
	H->dict = new_dyn_table();
	switch (type) {
		case 0:
			H->heap = new_dyn_table();
			H->heap_insert = dyn_table_heap_insert;
			H->heap_extract_min = dyn_table_heap_extract_min;
			H->heap_increase_priority = dyn_table_heap_increase_priority;
			H->heap_is_empty = dyn_table_heap_is_empty;
			H->view_heap = view_dyn_table_heap;
			H->delete_heap = delete_dyn_table_heap;
			break;
		case 1:
			H->heap = new_tree();
			H->heap_insert = tree_heap_insert;
			H->heap_extract_min = tree_heap_extract_min;
			H->heap_increase_priority = tree_heap_increase_priority;
			H->heap_is_empty = tree_heap_is_empty;
			H->view_heap = view_tree_heap;
			H->delete_heap = delete_tree_heap;
			break;
		case 2:
			H->heap = new_list();
			H->heap_insert = list_heap_insert;
			H->heap_extract_min = list_heap_extract_min;
			H->heap_increase_priority = list_heap_increase_priority;
			H->heap_is_empty = list_heap_is_empty;
			H->view_heap = view_list_heap;
			H->delete_heap = delete_list_heap;
			break;
		default:
			ShowMessage("heap:new_heap : Unknown heap type", 1);
			return NULL;
	}
	return H;
}

void * get_heap(const struct heap_t * H) {
	assert(H);
	return H->heap;
}

struct dyn_table_t * get_heap_dictionary(const struct heap_t * H) {
	assert(H);
	return H->dict;
}


/**********************************************************************************
 * ORDERED LIST HEAP
 **********************************************************************************/

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
unsigned int list_heap_insert(struct heap_t * H, unsigned long key, void * data) {
	assert(H);
	struct heap_node_t * node = new_heap_node(key, data);
	if (node == NULL)
		return UINT_MAX;

	struct dyn_table_t * dict = H->dict;
	unsigned int dict_position = get_dyn_table_used(dict);
	set_heap_node_dict_position(node, dict_position);

	struct list_t * heap = H->heap;
	list_insert_last(heap, node);
	struct list_node_t * list_node = get_list_tail(heap);
	dyn_table_insert(dict, list_node);

	while (get_predecessor(list_node) != NULL) {
		struct list_node_t * predecessor = get_predecessor(list_node);
		struct heap_node_t * predecessor_data = get_list_node_data(predecessor);
		if (get_heap_node_key(predecessor_data) <= get_heap_node_key(node))
			break;

		list_swap_nodes_data(predecessor, list_node);
		struct heap_node_t * first = get_list_node_data(predecessor);
		struct heap_node_t * second = get_list_node_data(list_node);
		set_dyn_table_data(dict, get_heap_node_dict_position(first), predecessor);
		set_dyn_table_data(dict, get_heap_node_dict_position(second), list_node);
		list_node = predecessor;
	}

	return dict_position;
}

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
struct heap_node_t * list_heap_extract_min(struct heap_t * H) {
	assert(H);
	struct list_t * heap = H->heap;
	if (list_is_empty(heap))
		return NULL;

	struct list_node_t * first = get_list_head(heap);
	struct heap_node_t * minimum = get_list_node_data(first);
	struct list_node_t * new_head = get_successor(first);

	set_list_head(heap, new_head);
	if (new_head == NULL)
		set_list_tail(heap, NULL);
	else
		set_predecessor(new_head, NULL);
	decrease_list_size(heap);
	free(first);

	unsigned int dict_position = get_heap_node_dict_position(minimum);
	set_dyn_table_data(H->dict, dict_position, NULL);
	return minimum;
}

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
void list_heap_increase_priority(struct heap_t * H, unsigned int dict_position, unsigned long newKey) {
	assert(H);
	struct list_node_t * list_node = get_dyn_table_data(H->dict, dict_position);
	assert(list_node);
	struct heap_node_t * node = get_list_node_data(list_node);
	unsigned long old_key = get_heap_node_key(node);
	set_heap_node_key(node, newKey);

	if (newKey < old_key) {
		while (get_predecessor(list_node) != NULL) {
			struct list_node_t * predecessor = get_predecessor(list_node);
			struct heap_node_t * predecessor_data = get_list_node_data(predecessor);
			if (get_heap_node_key(predecessor_data) <= newKey)
				break;

			list_swap_nodes_data(predecessor, list_node);
			struct heap_node_t * first = get_list_node_data(predecessor);
			struct heap_node_t * second = get_list_node_data(list_node);
			set_dyn_table_data(H->dict, get_heap_node_dict_position(first), predecessor);
			set_dyn_table_data(H->dict, get_heap_node_dict_position(second), list_node);
			list_node = predecessor;
		}
	} else if (newKey > old_key) {
		while (get_successor(list_node) != NULL) {
			struct list_node_t * successor = get_successor(list_node);
			struct heap_node_t * successor_data = get_list_node_data(successor);
			if (get_heap_node_key(successor_data) >= newKey)
				break;

			list_swap_nodes_data(list_node, successor);
			struct heap_node_t * first = get_list_node_data(list_node);
			struct heap_node_t * second = get_list_node_data(successor);
			set_dyn_table_data(H->dict, get_heap_node_dict_position(first), list_node);
			set_dyn_table_data(H->dict, get_heap_node_dict_position(second), successor);
			list_node = successor;
		}
	}
}

int list_heap_is_empty(const void * H) {
	assert(H);
	return list_is_empty(((const struct heap_t *) H)->heap);
}

void view_list_heap(const struct heap_t * H, void (*viewHeapNode)(const void *)) {
	assert(H && viewHeapNode);
	const struct list_t * heap = H->heap;
	struct list_node_t * node = get_list_head(heap);
	while (node != NULL) {
		viewHeapNode(get_list_node_data(node));
		node = get_successor(node);
	}
}

void delete_list_heap(struct heap_t * H, void (*freeHeapNode)(void *)) {
	assert(H);
	delete_list(H->heap, freeHeapNode != NULL ? freeHeapNode : free);
	delete_dyn_table(H->dict, NULL);
	free(H);
}




/**********************************************************************************
 * DYNAMIC TABLE HEAP
 **********************************************************************************/

/**
 * Corrige la position de l'élément à la position \p position du tas \p H
 * en le comparant avec son père ((position -1) / 2) et en l'échangeant avec lui si nécessaire.
 * Le dictionnaire est mis à jour en même temps.
 *
 * Procédure récursive.
 *
 * @param[in] H
 * @param[in] position
 */
static void dyn_table_heap_update_upwards(struct heap_t * H, unsigned int position) {
	assert(H);
	if (position == 0)
		return;

	struct dyn_table_t * heap = H->heap;
	unsigned int parent_position = (position - 1) / 2;
	struct heap_node_t * node = get_dyn_table_data(heap, position);
	struct heap_node_t * parent = get_dyn_table_data(heap, parent_position);
	if (get_heap_node_key(node) < get_heap_node_key(parent)) {
		dyn_table_swap_nodes_data(heap, position, parent_position);
		node = get_dyn_table_data(heap, parent_position);
		parent = get_dyn_table_data(heap, position);
		*(int *) get_dyn_table_data(H->dict, get_heap_node_dict_position(node)) = (int) parent_position;
		*(int *) get_dyn_table_data(H->dict, get_heap_node_dict_position(parent)) = (int) position;
		dyn_table_heap_update_upwards(H, parent_position);
	}
}

/**
 * Corrige la position de l'élément à la position \p position en le comparant avec ses fils
 * (2*position+1, 2*position+2) et en l'échangeant avec le fils de la plus grande priorité si nécessaire.
 * Le dictionnaire est mis à jour en même temps.
 *
 * Procédure récursive.
 *
 * @param[in] H
 * @param[in] position
 */
static void dyn_table_heap_update_downwards(struct heap_t * H, unsigned int position) {
	assert(H);
	struct dyn_table_t * heap = H->heap;
	unsigned int used = get_dyn_table_used(heap);
	unsigned int left_position = 2 * position + 1;
	unsigned int right_position = left_position + 1;
	unsigned int smallest_position = position;

	if (left_position < used &&
	    get_heap_node_key(get_dyn_table_data(heap, left_position)) <
	    get_heap_node_key(get_dyn_table_data(heap, smallest_position)))
		smallest_position = left_position;
	if (right_position < used &&
	    get_heap_node_key(get_dyn_table_data(heap, right_position)) <
	    get_heap_node_key(get_dyn_table_data(heap, smallest_position)))
		smallest_position = right_position;

	if (smallest_position != position) {
		struct heap_node_t * node = get_dyn_table_data(heap, position);
		struct heap_node_t * smallest = get_dyn_table_data(heap, smallest_position);
		dyn_table_swap_nodes_data(heap, position, smallest_position);
		*(int *) get_dyn_table_data(H->dict, get_heap_node_dict_position(node)) = (int) smallest_position;
		*(int *) get_dyn_table_data(H->dict, get_heap_node_dict_position(smallest)) = (int) position;
		dyn_table_heap_update_downwards(H, smallest_position);
	}
}

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
unsigned int dyn_table_heap_insert(struct heap_t * H, unsigned long key, void * data) {
	assert(H);
	struct heap_node_t * node = new_heap_node(key, data);
	if (node == NULL)
		return UINT_MAX;

	unsigned int position = get_dyn_table_used(H->heap);
	unsigned int dict_position = get_dyn_table_used(H->dict);
	int * dict_entry = malloc(sizeof(int));
	if (dict_entry == NULL) {
		free(node);
		ShowMessage("heap:dyn_table_heap_insert : The memory is full", 1);
		return UINT_MAX;
	}

	*dict_entry = (int) position;
	set_heap_node_dict_position(node, dict_position);
	dyn_table_insert(H->dict, dict_entry);
	dyn_table_insert(H->heap, node);
	dyn_table_heap_update_upwards(H, position);
	return dict_position;
}

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
struct heap_node_t * dyn_table_heap_extract_min(struct heap_t * H) {
	assert(H);
	struct dyn_table_t * heap = H->heap;
	if (dyn_table_is_empty(heap))
		return NULL;

	struct heap_node_t * minimum = get_dyn_table_data(heap, 0);
	unsigned int last_position = get_dyn_table_used(heap) - 1;
	if (last_position > 0) {
		struct heap_node_t * last = get_dyn_table_data(heap, last_position);
		dyn_table_swap_nodes_data(heap, 0, last_position);
		*(int *) get_dyn_table_data(H->dict, get_heap_node_dict_position(last)) = 0;
	}
	dyn_table_remove(heap);

	unsigned int dict_position = get_heap_node_dict_position(minimum);
	int * dict_entry = get_dyn_table_data(H->dict, dict_position);
	free(dict_entry);
	set_dyn_table_data(H->dict, dict_position, NULL);

	if (!dyn_table_is_empty(heap))
		dyn_table_heap_update_downwards(H, 0);
	return minimum;
}

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
void dyn_table_heap_increase_priority(struct heap_t * H, unsigned int dict_position, unsigned long newKey) {
	assert(H);
	int * position = get_dyn_table_data(H->dict, dict_position);
	assert(position);
	struct heap_node_t * node = get_dyn_table_data(H->heap, (unsigned int) *position);
	unsigned long old_key = get_heap_node_key(node);
	set_heap_node_key(node, newKey);
	if (newKey < old_key)
		dyn_table_heap_update_upwards(H, (unsigned int) *position);
	else if (newKey > old_key)
		dyn_table_heap_update_downwards(H, (unsigned int) *position);
}

int dyn_table_heap_is_empty(const void * H) {
	assert(H);
	return dyn_table_is_empty(((const struct heap_t *) H)->heap);
}

void view_dyn_table_heap(const struct heap_t * H, void (*viewHeapNode)(const void *)) {
	assert(H && viewHeapNode);
	const struct dyn_table_t * heap = H->heap;
	for (unsigned int position = 0; position < get_dyn_table_used(heap); position++)
		viewHeapNode(get_dyn_table_data(heap, position));
}

void delete_dyn_table_heap(struct heap_t * H, void (*freeHeapNode)(void *)) {
	assert(H);
	delete_dyn_table(H->heap, freeHeapNode != NULL ? freeHeapNode : free);
	delete_dyn_table(H->dict, free);
	free(H);
}

/**********************************************************************************
 * COMPLETE BINARY TREE HEAP
 **********************************************************************************/

/**
 * Corrige la position du nœud à la position \p position
 * de l'arbre raciné à \p node en le comparant avec son père
 * et en l'échangeant avec lui si nécessaire.
 * Le dictionnaire est mis à jour en même temps.
 *
 * Procédure récursive. En descendant, on cherche le premier nœud
 * à corriger qui se trouve dans la position \p position (de la même façon
 * que dans insert_into_subtree). En remontant, on corrige en échangeant
 * avec le père, si besoin.
 *
 * Procédure difficile !
 *
 * @param[in] H
 * @param[in] position
 * @param[in] node
 */
static void tree_heap_update_upwards(struct heap_t * H, unsigned int position, struct tree_node_t * node) {
	assert(H && node);
	if (position == 0)
		return;

	unsigned int level_start = 0;
	unsigned int level_width = 1;
	while (position >= level_start + level_width) {
		level_start += level_width;
		level_width *= 2;
	}

	unsigned int offset = position - level_start;
	unsigned int half_width = level_width / 2;
	struct tree_node_t * child;
	unsigned int child_position;
	if (offset < half_width) {
		child = get_left(node);
		child_position = half_width - 1 + offset;
	} else {
		child = get_right(node);
		child_position = half_width - 1 + offset - half_width;
	}

	assert(child);
	tree_heap_update_upwards(H, child_position, child);

	struct heap_node_t * node_data = get_tree_node_data(node);
	struct heap_node_t * child_data = get_tree_node_data(child);
	if (get_heap_node_key(child_data) < get_heap_node_key(node_data)) {
		tree_swap_nodes_data(node, child);
		int * node_index = get_dyn_table_data(H->dict, get_heap_node_dict_position(node_data));
		int * child_index = get_dyn_table_data(H->dict, get_heap_node_dict_position(child_data));
		int temp = *node_index;
		*node_index = *child_index;
		*child_index = temp;
	}
}

/**
 * Corrige la position du nœud \p node en le comparant avec ses fils
 * et en l'échangeant avec le fils de la plus grande priorité si nécessaire.
 * Le dictionnaire est mis à jour en même temps.
 *
 * Procédure récursive.
 *
 * NB: Le sous-arbre avec racine \p node ne peut pas être vide.
 *
 * @param[in] H
 * @param[in] node
 */
static void tree_heap_update_downwards(struct heap_t * H, struct tree_node_t * node) {
	assert(H && node);
	struct tree_node_t * left = get_left(node);
	struct tree_node_t * right = get_right(node);
	struct tree_node_t * smallest = node;

	if (left != NULL &&
	    get_heap_node_key(get_tree_node_data(left)) <
	    get_heap_node_key(get_tree_node_data(smallest)))
		smallest = left;
	if (right != NULL &&
	    get_heap_node_key(get_tree_node_data(right)) <
	    get_heap_node_key(get_tree_node_data(smallest)))
		smallest = right;

	if (smallest != node) {
		struct heap_node_t * node_data = get_tree_node_data(node);
		struct heap_node_t * smallest_data = get_tree_node_data(smallest);
		tree_swap_nodes_data(node, smallest);
		int * node_index = get_dyn_table_data(H->dict, get_heap_node_dict_position(node_data));
		int * smallest_index = get_dyn_table_data(H->dict, get_heap_node_dict_position(smallest_data));
		int temp = *node_index;
		*node_index = *smallest_index;
		*smallest_index = temp;
		tree_heap_update_downwards(H, smallest);
	}
}

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
unsigned int tree_heap_insert(struct heap_t * H, unsigned long key, void * data) {
	assert(H);
	struct heap_node_t * node = new_heap_node(key, data);
	if (node == NULL)
		return UINT_MAX;

	unsigned int position = get_tree_size(H->heap);
	unsigned int dict_position = get_dyn_table_used(H->dict);
	int * dict_entry = malloc(sizeof(int));
	if (dict_entry == NULL) {
		free(node);
		ShowMessage("heap:tree_heap_insert : The memory is full", 1);
		return UINT_MAX;
	}

	*dict_entry = (int) position;
	set_heap_node_dict_position(node, dict_position);
	dyn_table_insert(H->dict, dict_entry);
	tree_insert(H->heap, node);
	tree_heap_update_upwards(H, position, get_tree_root(H->heap));
	return dict_position;
}

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
struct heap_node_t * tree_heap_extract_min(struct heap_t *H) {
	assert(H);
	struct tree_t * heap = H->heap;
	if (tree_is_empty(heap))
		return NULL;

	struct heap_node_t * minimum = get_tree_node_data(get_tree_root(heap));
	unsigned int last_position = get_tree_size(heap) - 1;
	if (last_position > 0) {
		struct tree_node_t * last_node = tree_find_node(heap, last_position);
		struct heap_node_t * last = get_tree_node_data(last_node);
		tree_remove(heap);
		set_tree_node_data(get_tree_root(heap), last);
		*(int *) get_dyn_table_data(H->dict, get_heap_node_dict_position(last)) = 0;
	} else {
		tree_remove(heap);
	}

	unsigned int dict_position = get_heap_node_dict_position(minimum);
	int * dict_entry = get_dyn_table_data(H->dict, dict_position);
	free(dict_entry);
	set_dyn_table_data(H->dict, dict_position, NULL);

	if (!tree_is_empty(heap))
		tree_heap_update_downwards(H, get_tree_root(heap));
	return minimum;
}

// N'oubliez pas à mettre à jour le dictionnaire, si besoin !
void tree_heap_increase_priority(struct heap_t * H, unsigned int dict_position, unsigned long newKey) {
	assert(H);
	int * position = get_dyn_table_data(H->dict, dict_position);
	assert(position);
	struct tree_node_t * node = tree_find_node(H->heap, (unsigned int) *position);
	struct heap_node_t * heap_node = get_tree_node_data(node);
	unsigned long old_key = get_heap_node_key(heap_node);
	set_heap_node_key(heap_node, newKey);
	if (newKey < old_key)
		tree_heap_update_upwards(H, (unsigned int) *position, get_tree_root(H->heap));
	else if (newKey > old_key)
		tree_heap_update_downwards(H, node);
}

int tree_heap_is_empty(const void * H) {
	assert(H);
	return tree_is_empty(((const struct heap_t *) H)->heap);
}

void view_tree_heap(const struct heap_t * H, void (*viewHeapNode)(const void *)) {
	assert(H && viewHeapNode);
	struct tree_t * heap = H->heap;
	for (unsigned int position = 0; position < get_tree_size(heap); position++)
		viewHeapNode(get_tree_node_data(tree_find_node(heap, position)));
}

void delete_tree_heap(struct heap_t * H, void (*freeHeapNode)(void *)) {
	assert(H);
	delete_tree(H->heap, freeHeapNode != NULL ? freeHeapNode : free);
	delete_dyn_table(H->dict, free);
	free(H);
}
