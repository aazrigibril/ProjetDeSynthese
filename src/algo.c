#include "algo.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include <stdbool.h>

#include "util.h"
#include "dyntable.h"
#include "list.h"
#include "heap.h"
#include "graph.h"

#define INFINITY ULONG_MAX

static void view_dijkstra_heap_node(const void * node) {
	assert(node);
	struct heap_node_t * heap_node = (struct heap_node_t *) node;
	printf("(%lu, %s)", get_heap_node_key(heap_node), get_vertex_id(get_heap_node_data(heap_node)));
}

void Dijkstra(graph G, const char * source_name, int heap_type) {
	switch (heap_type) {
		case 0:
			struct dyn_table_t * visited = dyn_table_create();
			for (int i = 0; i < get_graph_vertex_count(G); i++) {
				struct vertex_t * id = get_vertex_by_index(G, i);
				set_vertex_total_distance(id, INFINITY);
				dyn_table_set(visited, id->id, false);
				set_vertex_predecessor(id, NULL);
			}	
			set_vertex_total_distance(get_vertex_by_id(G, source_name), 0);

			for (int i=0; i < get_graph_vertex_count(G); i++) {
				struct vertex_t * u = get_vertex_with_min_total_distance(G, visited);
				dyn_table_set(visited, u->id, true);

				for (int j=0; j < get_vertex_adjacent_count(u); j++) {
					struct vertex_t * v = get_vertex_adjacent(u, j);
					if (!dyn_table_get(visited, v->id)) {
						unsigned long alt = get_vertex_total_distance(u) + get_edge_weight(u, v);
						if (alt < get_vertex_total_distance(v)) {
							set_vertex_total_distance(v, alt);
							set_vertex_predecessor(v, u);
						}
					}
				}
			}
			for (int i=0; i < get_graph_vertex_count(G); i++) {
				struct vertex_t * v = get_vertex_by_index(G, i);
				if (get_vertex_total_distance(v) == INFINITY) {
					printf("Vertex %s is unreachable from source %s\n", get_vertex_id(v), source_name);
				}
				 else {
					printf("Vertex %s: total distance = %lu, predecesseur = %s\n", get_vertex_id(v), get_vertex_total_distance(v), get_vertex_predecessor(v) ? get_vertex_id(get_vertex_predecessor(v)) : "NULL");
				}
			}
			break;				
		case 1:
			struct tree_t * visited_tree = tree_create();
			for (int i = 0; i < get_graph_vertex_count(G); i++) {
				struct vertex_t * id = get_vertex_by_index(G, i);
				set_vertex_total_distance(id, INFINITY);
				tree_set(visited_tree, id->id, false);
				set_vertex_predecessor(id, NULL);
			}	
			set_vertex_total_distance(get_vertex_by_id(G, source_name), 0);

			for (int i=0; i < get_graph_vertex_count(G); i++) {
				struct vertex_t * u = get_vertex_with_min_total_distance(G, visited);
				tree_set(visited_tree, u->id, true);

				for (int j=0; j < get_vertex_adjacent_count(u); j++) {
					struct vertex_t * v = get_vertex_adjacent(u, j);
					if (!tree_get(visited_tree, v->id)) {
						unsigned long alt = get_vertex_total_distance(u) + get_edge_weight(u, v);
						if (alt < get_vertex_total_distance(v)) {
							set_vertex_total_distance(v, alt);
							set_vertex_predecessor(v, u);
						}
					}
				}
			}
			for (int i=0; i < get_graph_vertex_count(G); i++) {
				struct vertex_t * v = get_vertex_by_index(G, i);
				if (get_vertex_total_distance(v) == INFINITY) {
					printf("Vertex %s is unreachable from source %s\n", get_vertex_id(v), source_name);
				}
				 else {
					printf("Vertex %s: total distance = %lu, predecesseur = %s\n", get_vertex_id(v), get_vertex_total_distance(v), get_vertex_predecessor(v) ? get_vertex_id(get_vertex_predecessor(v)) : "NULL");
				}
			}
			break;
		case 2:
		
			break;
		}
	}

void view_solution(graph G, const char * source_name) {
	// TO DO
}

void save_solution(const char * out_filename, graph G, const char * source_name) {
	// TO DO
}