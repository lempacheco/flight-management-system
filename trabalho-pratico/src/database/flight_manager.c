#include "../../include/database/flight_manager.h"
#include "glib.h"

typedef struct avlNode {
    Flight* data;
    struct avlNode* left;
    struct avlNode* right;
    int height;
} AVLNode;

typedef struct avlTree{
    struct avlNode* root;
    int size;
    char code[4];
}AVLTree;

typedef struct avlFlightsByAirport{
    struct avlTree** flights;
    int size;
    int capacity;
}AVLFlightsByAirport;

typedef struct flightManager{
    GHashTable* flight_by_id;
    GHashTable* flights_by_airport; // key: airport code, value: AVLTree*
}FlightManager;

int max(int a, int b) {
    return (a > b) ? a : b;
}

int height(AVLNode* node) {
    return node ? node->height : 0;
}


AVLTree* avl_create_tree() {
    AVLTree* tree = (AVLTree*)malloc(sizeof(AVLTree));
    tree->root = NULL;
    tree->size = 0;
    tree->code[0] = '\0';
    return tree;
}

AVLNode* avl_create_node(Flight* data) {
    AVLNode* node = (AVLNode*)malloc(sizeof(AVLNode));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

int avl_balance_factor(AVLNode* node) {
    if (!node) return 0;
    return height(node->left) - height(node->right);
}

AVLNode* rotate_right(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* t2 = x->right;

    x->right = y;
    y->left = t2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

AVLNode* rotate_left(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* t2 = y->left;

    y->left = x;
    x->right = t2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

int flight_cmp(Flight *a, Flight *b) {
    int c = datetime_cmp(
        get_flight_actual_departure(a),
        get_flight_actual_departure(b)
    );
    if (c != 0) return c;

    return strcmp(
        get_flight_id(a),
        get_flight_id(b)
    );
}

AVLNode* avl_insert_node(
    AVLNode* node,
    Flight* data,
    int (*cmp)(Datetime*, Datetime*),
    int* inserted
) {
    if (!node) {
        *inserted = 1;
        return avl_create_node(data);
    }

    int c = flight_cmp(data, node->data);

    /* tie-breaker on flight_id */
    if (c == 0) {
        c = strcmp(
            get_flight_id(data),
            get_flight_id(node->data)
        );
    }

    if (c < 0) {
        node->left = avl_insert_node(node->left, data, cmp, inserted);
    }
    else if (c > 0) {
        node->right = avl_insert_node(node->right, data, cmp, inserted);
    }
    else {
        *inserted = 0;   // duplicate
        return node;
    }

    /* normal AVL rebalancing */
    node->height = 1 + max(height(node->left), height(node->right));

    int balance = avl_balance_factor(node);

    if (balance > 1 && flight_cmp(data, node->left->data) < 0)
        return rotate_right(node);

    if (balance < -1 && flight_cmp(data, node->right->data) > 0)
        return rotate_left(node);

    if (balance > 1 && flight_cmp(data, node->left->data) > 0) {
        node->left = rotate_left(node->left);
        return rotate_right(node);
    }

    if (balance < -1 && flight_cmp(data, node->right->data) < 0) {
        node->right = rotate_right(node->right);
        return rotate_left(node);
    }

    return node;
}

void avl_insert(AVLTree* tree, Flight* data, int (*cmp)(Datetime*, Datetime*)) {
    int inserted = 0;
    tree->root = avl_insert_node(tree->root, data, cmp, &inserted);

    if (inserted)
        tree->size++;
}

void avl_free_nodes(AVLNode* node) {
    if (!node) return;
    avl_free_nodes(node->left);
    avl_free_nodes(node->right);
    free(node);
}

void avl_destroy_tree(AVLTree* tree) {
    avl_free_nodes(tree->root);
    free(tree);
}

int count_between_nodes(
    AVLNode* node,
    Datetime* from,
    Datetime* to,
    int (*cmp)(Datetime*, Datetime*)
) {
    if (!node) return 0;

    int count = 0;
    Datetime* dep = get_flight_actual_departure(node->data);

    int cmp_from = cmp(dep, from);
    int cmp_to   = cmp(dep, to);

    /* dep < from → only right subtree */
    if (cmp_from < 0) {
        return count_between_nodes(node->right, from, to, cmp);
    }

    /* dep > to → only left subtree */
    if (cmp_to > 0) {
        return count_between_nodes(node->left, from, to, cmp);
    }

    /* dep ∈ [from, to] */
    if (get_flight_status(node->data) != CANCELLED) {
        count++;
    }

    count += count_between_nodes(node->left, from, to, cmp);
    count += count_between_nodes(node->right, from, to, cmp);

    return count;
}





int avl_count_between(AVLTree* tree, Datetime* from, Datetime* to) {
    if (!tree || !tree->root || !from || !to) return 0;
    return count_between_nodes(tree->root, from, to, datetime_cmp);
}

int max_count_between(GHashTable* flights_by_airport, Datetime* from, Datetime* to, char* max_code) {
    if (!flights_by_airport || !max_code) return 0;

    int max_count = 0;
    max_code[0] = '\0';

    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, flights_by_airport);

    while (g_hash_table_iter_next(&iter, &key, &value)) {
        char* code = (char*)key;
        AVLTree* tree = (AVLTree*)value;
        int count = avl_count_between(tree, from, to);

        if (count > max_count) {
            max_count = count;
            snprintf(max_code, 4, "%s", code);
        } else if (count == max_count && count > 0) {
            if (strcmp(code, max_code) < 0) {
                snprintf(max_code, 4, "%s", code);
            }
        }
    }

    return max_count;
}



FlightManager* create_flight_manager(){
    FlightManager* flight_manager = malloc(sizeof(struct flightManager));
    GHashTable* flight_by_id = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_flight
    );
    flight_manager->flight_by_id = flight_by_id;

    flight_manager->flights_by_airport = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,      // free airport code string
        (GDestroyNotify)avl_destroy_tree // free AVLTree* when removing
    );


    return flight_manager;
}

void add_flight(FlightManager* flight_manager, Flight* flight){
    char* id = g_strdup(get_flight_id(flight));
    g_hash_table_insert(flight_manager->flight_by_id, id, flight);

    char* code = get_flight_origin(flight); // airport code
    AVLTree* tree = g_hash_table_lookup(flight_manager->flights_by_airport, code);

    if (!tree) {
        // Tree does not exist for this airport, create it
        tree = avl_create_tree();
        snprintf(tree->code, 4, "%s", code);
        g_hash_table_insert(flight_manager->flights_by_airport, g_strdup(code), tree);
    }

    // Insert the flight into the AVL tree
    avl_insert(tree, flight, datetime_cmp);
}


GHashTable* get_all_flights_by_id(FlightManager* flight_manager){
    return flight_manager->flight_by_id;
}

Flight* get_flight_by_id(FlightManager* flight_manager, char* id){
   return (Flight*)g_hash_table_lookup(flight_manager->flight_by_id, id);
}

GHashTable* get_all_flights_by_airport(FlightManager* flight_manager){
    return flight_manager->flights_by_airport;
}

AVLTree* get_flights_by_airport(FlightManager* flight_manager, char* code){
    return g_hash_table_lookup(flight_manager->flights_by_airport, code);
}


void destroy_flight_manager(FlightManager* flight_manager){
    g_hash_table_destroy(flight_manager->flight_by_id);
    g_hash_table_destroy(flight_manager->flights_by_airport);

    free(flight_manager);
}
