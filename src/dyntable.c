#include "dyntable.h"

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "util.h"

/********************************************************************
 * dyn_table_t (Dynamic Table)
 ********************************************************************/
struct dyn_table_t * new_dyn_table() {
	struct dyn_table_t * table = (struct dyn_table_t *) malloc(sizeof(struct dyn_table_t));
	assert(table);
	table->T = (void **) malloc(sizeof(void *) * 1);
	table->size = 1;
	table->used = 0;
	return table;
}

void * get_dyn_table_data(const struct dyn_table_t * table, unsigned int position) {
	assert(table);
	assert(position < table->used);
	return table->T[position];
}

unsigned int get_dyn_table_size(const struct dyn_table_t * table) {
	assert(table);
	return table->size;
}

unsigned int get_dyn_table_used(const struct dyn_table_t * table) {
	assert(table);
	return table->used;
}

int dyn_table_is_empty(const struct dyn_table_t * table) {
	assert(table);
	return table->used == 0;
}

int dyn_table_is_full(const struct dyn_table_t * table) {
	assert(table);
	return table->used == table->size;
}
int dyn_table_is_quasi_empty(const struct dyn_table_t * table) {
	assert(table);
	return table->used == 0;
}

void set_dyn_table_data(struct dyn_table_t * table, unsigned int position, void * newData) {
	assert(table);
	assert(position < table->used);
	table->T[position] = newData;
}

void set_dyn_table_size(struct dyn_table_t * table, unsigned int newSize) {
	assert(table);
	table->size = newSize;
}

void increase_dyn_table_used(struct dyn_table_t * table) {
	assert(table);
	table->used++;
}

void decrease_dyn_table_used(struct dyn_table_t * table) {
	assert(table);
	table->used--;
}


void view_dyn_table(const struct dyn_table_t * table, void (*viewData)(const void *)) {
	assert(table);
	assert(viewData);
	for (unsigned int i = 0; i < table->used; i++) {
		viewData(table->T[i]);
	}
}

void delete_dyn_table(struct dyn_table_t * table, void (*freeData)(void *)) {
	assert(table);
	assert(freeData);
	for (unsigned int i = 0; i < table->used; i++) {
		freeData(table->T[i]);
	}
	free(table->T);
	free(table);
}

/**
 * Dédoubler la taille du tableau dynamique \p table.
 *
 * @param table
 */
static void scale_up(struct dyn_table_t * table) {
	table->size *= 2;
}


/**
 * Diviser par 2 la taille du tableau dynamique \p table.
 *
 * @param table
 */
static void scale_down(struct dyn_table_t * table) {
	table->size /= 2;
}


void dyn_table_insert(struct dyn_table_t * table, void *data) {
	// TO DO
}

void * dyn_table_remove(struct dyn_table_t * table) {
	// TO DO
}

void dyn_table_swap_nodes_data(struct dyn_table_t * table, unsigned int pos1, unsigned int pos2) {
	// TO DO
}