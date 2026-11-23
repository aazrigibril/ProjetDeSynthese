#include "tree.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#include "util.h"

/********************************************************************
 * tree_node_t
 ********************************************************************/

/**
 * Construit et initialise un nouveau noeud d'un arbre binaire.
 * Le paramètre \p data correspond à la donnée à affecter au nouveau nœud.
 *
 * @param[in] data
 * @return le nouveau nœud créé
 */
static struct tree_node_t * new_tree_node(void * data) {
	struct tree_node_t * noeud = (struct tree_node_t *) malloc(sizeof(struct tree_node_t));
	noeud->data=data;
	noeud->left=NULL;
	noeud->right=NULL;
	return noeud;
}

void * get_tree_node_data(const struct tree_node_t * node) {
	return node->data;
}

struct tree_node_t * get_left(const struct tree_node_t * node) {
	return node->left;
}

struct tree_node_t * get_right(const struct tree_node_t * node) {
	return node->right;
}

void set_tree_node_data(struct tree_node_t * node, void * newData) {
	node->data=newData;
}

void set_left(struct tree_node_t * node, struct tree_node_t * newLeft) {
	node->left=newLeft;
}

void set_right(struct tree_node_t * node, struct tree_node_t * newRight) {
	node->right=newRight;
}

/********************************************************************
 * tree_t (Complete Binary Tree)
 ********************************************************************/

struct tree_t * new_tree() {
	struct tree_t * arbre = (struct tree_t *) malloc(sizeof(struct tree_t));
	arbre->root=NULL;
	arbre->size=NULL;
	return arbre;
}

int tree_is_empty(const struct tree_t * T) {
	if (T->root == NULL && T->size == NULL)
		return 1;
	return 0;
}

unsigned int get_tree_size(const struct tree_t * T) {
	return T->size;
}

struct tree_node_t * get_tree_root(const struct tree_t * T) {
	return T->root;
}

void increase_tree_size(struct tree_t * T) {
	T->size=T->size+1;
}

void decrease_tree_size(struct tree_t * T) {
	T->size=T->size-1;
}

void set_tree_root(struct tree_t * T, struct tree_node_t * newRoot) {
	T->root=newRoot;
}

/**
 * Libère récursivement le sous-arbre raciné au nœud \p node.
 * Dans le cas où le pointeur de fonction \p freeData n'est pas NULL,
 * la mémoire de la donnée du nœud actuel est aussi libérée.
 * NB : procédure récursive.
 * 
 * @param[in] node 
 * @param[in] freeData 
 */
static void free_subtree(struct tree_node_t * node, void (*freeData)(void *)) {
	//cas de base
	if (freeData!=NULL){
		if (node->left==NULL && node->right==NULL){
			free(node->data);
			free(node);
		}
		free_subtree(node->left, 1);
		free_subtree(node->right, 1);
	} else if (freeData == NULL){
		if (node->left==NULL && node->right==NULL){
			free(node);
		}
		free_subtree(node->left, 1);
		free_subtree(node->right, 1);
	}
}

/**
 * NB : Utilisez la procédure récursive free_subtree.
 */
void delete_tree(struct tree_t * T, void (*freeData)(void *)) {
	free_subtree( T->root->left, freeData);
	free_subtree( T->root->right, freeData);
	free(T->root);
	free(T->size);
	free(T);
}

/**
 * Affiche les éléments du sous-arbre raciné au nœud \p node
 * en réalisant un parcours préfixé.
 * Les données de chaque nœud sont afficher en utilisant le
 * pointer de fonction \p viewData.
 * 
 * @param[in] node 
 * @param[in] viewData 
 */
static void view_preorder(const struct tree_node_t * node, void (*viewData)(const void *)) {
	if (node == NULL)
        return;
	
	viewData(node);
	if (!tree_is_empty(node->left))
		view_preorder(node->left, viewData);
	if (!tree_is_empty(node->right))
		view_preorder(node->right, viewData);
}

/**
 * Affiche les éléments du sous-arbre raciné au nœud \p node
 * en réalisant un parcours infixé.
 * Les données de chaque nœud sont afficher en utilisant le
 * pointer de fonction \p viewData.
 * 
 * @param[in] node 
 * @param[in] viewData 
 */
static void view_inorder(const struct tree_node_t * node, void (*viewData)(const void *)) {
	if (node == NULL)
        return;
	
	if (!tree_is_empty(node->left))
		view_inorder(node->left, viewData);
	viewData(node);
	if (!tree_is_empty(node->right))
		view_inorder(node->right, viewData);
}

/**
 * Affiche les éléments du sous-arbre raciné au nœud \p node
 * en réalisant un parcours post-fixé.
 * Les données de chaque nœud sont afficher en utilisant le
 * pointer de fonction \p viewData.
 * 
 * @param[in] node 
 * @param[in] viewData 
 */
static void view_postorder(const struct tree_node_t * node, void (*viewData)(const void *)) {
	if (node == NULL)
        return;

	if (!tree_is_empty(node->left))
		view_inorder(node->left, viewData);
	if (!tree_is_empty(node->right))
		view_inorder(node->right, viewData);
	viewData(node);
}

static void view_level_order(const struct tree_node_t * node, void (*viewData)(const void *), int level) {
    if (node == NULL)
        return;

    if (level == 0) {
        viewData(node->data);
        return;
    }

    view_level_order(node->left, viewData, level - 1);
    view_level_order(node->right, viewData, level - 1);

	
}

/**
 * NB : Utilisez les procédures récursives view_preorder, view_inorder et view_postorder.
 * Rappel : order = 0 (view_preorder), 1 (view_postorder), 2 (view_inorder)
 */
void view_tree(const struct tree_t * T, void (*viewData)(const void *), int order) {
	if (order==0)
		view_preorder(T->root, viewData);
	else if (order==1)
		view_postorder(T->root, viewData);
	else if (order==2)
		view_inorder(T->root, viewData);
	else
		ShowMessage("Erreur : l'ordre d'affichage doit être 0, 1 ou 2.", 1);
}

/**
 * Insère récursivement un nouveau nœud de donnée \p data
 * dans le sous-arbre raciné au nœud \p node.
 * La position (par rapport à la racine \p node) où le nouveau nœud
 * va être insérer est indiquée par le paramètre \p position
 * (voir la figure ci-dessous pour la définition de la position d'un sous-arbre).
 *  
 *          0
 *       /     \
 *      1       2
 *     / \     / \
 *    3   4   5   6
 *   / \
 *  7  ...
 * 
 * @param[in] node
 * @param[in] position
 * @param[in] data
 * @return le nœud \p node mis à jour
 */
static struct tree_node_t * insert_into_subtree(struct tree_node_t * node, unsigned int position, void * data) {
    assert(position >= 0);
    if (node == NULL){
        struct tree_node_t * newNode =malloc(sizeof(struct tree_node_t));
        assert(newNode);
        newNode->data = data;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (position % 2 == 1) {
        node->left = insert_into_subtree(node->left,(position - 1)/2, data);
    }
    else {
        node->right = insert_into_subtree(node->right, (position - 2)/2, data);
    }
    return node;
}


/**
 * NB : Utilisez la fonction récursive insert_into_subtree afin de lancer l'insertion.
 */
void tree_insert(struct tree_t * T, void* data) {
	T->root = insert_into_subtree(T->root, T->size, data);
	T->size++;
}

/**
 * Supprime récursivement le dernier nœud du sous-arbre raciné au nœud \p node.
 * La position (par rapport à la racine \p node) du nœud à supprimer
 * est indiquée par le paramètre \p position
 * (voir la figure ci-dessous pour la définition de la position d'un sous-arbre).
 * La mémoire du dernier nœud est libérée mais pas la mémoire de sa donnée qui est restituée.
 *  
 *          0
 *       /     \
 *      1       2
 *     / \     / \
 *    3   4   5   6
 *   / \
 *  7  ...
 * 
 * @param[in] node
 * @param[in] position
 * @param[out] data
 * @return le nœud \p node mis à jour
 */
static struct tree_node_t * remove_from_subtree(struct tree_node_t * node, unsigned int position, void** data) {
	assert(node);
    if (position == 0){
		*data = node->data;
        free(node);
        return NULL;
    }

    if (position % 2 == 1) {
        node->left = insert_into_subtree(node->left,(position - 1)/2, data);
    }
    else {
        node->right = insert_into_subtree(node->right, (position - 2)/2, data);
    }
    return node;
}

/**
 * NB : Utilisez la fonction récursive remove_from_subtree afin de lancer la suppression.
 */
void * tree_remove(struct tree_t * T) {
	assert(T->size > 0);
	void * data=NULL;
	T->root = remove_from_subtree(T->root, T->size - 1, &data);
	T->size--;
	return data;
}

/**
 * Restitue récursivement le nœud du sous-arbre raciné au nœud \p node
 * qui se trouve à \p position.
 * Cette position est définie par rapport à la racine \p node
 * (voir la figure ci-dessous pour la définition de la position d'un sous-arbre).
 *  
 *          0
 *       /     \
 *      1       2
 *     / \     / \
 *    3   4   5   6
 *   / \
 *  7  ...
 * 
 * @param node
 * @param position
 * @return le dernier nœud de l'arbre
 */
static struct tree_node_t * get_tree_node_at_position(struct tree_node_t * node, unsigned int position) {
	assert(node);
    if (position == 0) {
        return node;
    }

    if (position % 2 == 1) {
        return get_tree_node_at_position(node->left, (position - 1) / 2);
    }
    else {
        return get_tree_node_at_position(node->right, (position - 2) / 2);
    }
}

/**
 * NB : Utilisez la fonction récursive get_tree_node_at_position afin de lancer la recherche.
 */
struct tree_node_t * tree_find_node(struct tree_t * T, unsigned int position) {
	assert(position < T->size);
	return get_tree_node_at_position(T->root, position);
}

void tree_swap_nodes_data(struct tree_node_t * node1, struct tree_node_t * node2) {
	assert(node1);
	assert(node2);
	void*temp=node1->data;
	node1->data=node2->data;
	node2->data=temp;
}