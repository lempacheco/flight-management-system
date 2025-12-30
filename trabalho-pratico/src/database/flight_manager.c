#include "../../include/database/flight_manager.h"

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
    AVLFlightsByAirport* flights_by_airport;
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

int max_count_between(AVLFlightsByAirport* flights_by_airport, Datetime* from, Datetime* to, char* max_code) {
    if (!flights_by_airport || !max_code) return 0;

    int max_count = 0;
    max_code[0] = '\0'; // ensure empty string if no flights

    for (int i = 0; i < flights_by_airport->size; i++) {
        AVLTree* tree = flights_by_airport->flights[i];
        int count = avl_count_between(tree, from, to);

        if (count > max_count) {
            max_count = count;
            snprintf(max_code, 4, "%s", tree->code);
        }
        else if (count == max_count && count > 0) {
            // In case of tie, choose lexicographically smaller code
            if (strcmp(tree->code, max_code) < 0) {
                snprintf(max_code, 4, "%s", tree->code);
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

    AVLFlightsByAirport* flights_by_airport = malloc(sizeof(struct avlFlightsByAirport));
    flights_by_airport->size = 0;
    flights_by_airport->capacity = 1;
    flights_by_airport->flights = malloc(flights_by_airport->capacity * sizeof(AVLTree*));

    flight_manager->flights_by_airport = flights_by_airport;

    return flight_manager;
}

void add_flight(FlightManager* flight_manager, Flight* flight){
    int i, r=-1;

    char* id = g_strdup(get_flight_id(flight));
    g_hash_table_insert(flight_manager->flight_by_id, id, flight);


    char* code = get_flight_origin(flight);
    AVLFlightsByAirport* flights_by_airport = flight_manager->flights_by_airport;
    //procura se ja tem o aeroporto
    for (i=0; r==-1 && i<flight_manager->flights_by_airport->size; i++) {
        if (strcmp(flight_manager->flights_by_airport->flights[i]->code, code) == 0) {
            r=i;
        }
    }

    if (r == -1){ //arvore do aeroporto ainda nao existe
        //realloc, se for preciso
        if (flights_by_airport->capacity <= flights_by_airport->size){
            flights_by_airport->capacity *= 2;
            flights_by_airport->flights = realloc(flight_manager->flights_by_airport->flights, flight_manager->flights_by_airport->capacity * sizeof(AVLTree*));
        }

        //insere
        flights_by_airport->size++;
        AVLTree* tree = avl_create_tree();
        snprintf(tree->code, 4, "%s", code);
        avl_insert(tree, flight, datetime_cmp);
        flights_by_airport->flights[flights_by_airport->size-1] = tree;
    }else{ //arvore do aeroporte já existe
        AVLTree* tree = flights_by_airport->flights[r];
        avl_insert(tree, flight, datetime_cmp);
    }
}

GHashTable* get_all_flights_by_id(FlightManager* flight_manager){
    return flight_manager->flight_by_id;
}

Flight* get_flight_by_id(FlightManager* flight_manager, char* id){
   return (Flight*)g_hash_table_lookup(flight_manager->flight_by_id, id);
}

AVLFlightsByAirport* get_all_flights_by_airport(FlightManager* flight_manager){
    return flight_manager->flights_by_airport;
}

AVLTree* get_flights_by_airport(FlightManager* flight_manager, char* code){
    int i, r=-1;
    for (i=0; r==-1 && i<flight_manager->flights_by_airport->size; i++) {
        if (strcmp(flight_manager->flights_by_airport->flights[i]->code, code) == 0) {
            r=i;
        }
    }

    if (r==-1) return NULL;
    else return flight_manager->flights_by_airport->flights[r];
}

void destroy_flight_manager(FlightManager* flight_manager){
    g_hash_table_destroy(flight_manager->flight_by_id);

    int i;
    for (i=0; i < flight_manager->flights_by_airport->size; i++) {
        avl_destroy_tree(flight_manager->flights_by_airport->flights[i]);
    }
    free(flight_manager->flights_by_airport->flights);
    free(flight_manager->flights_by_airport);

    free(flight_manager);
}
