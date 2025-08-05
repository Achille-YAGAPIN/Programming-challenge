#ifndef NODE_H
#define NODE_H

typedef struct Node {
    int x;
    int y;
    int direction;
    int type; /* Coût et type de la case */
    int costdistance;/* Coût du chemin jusqu'à ce nœud depuis le départ*/
    double heuristic;
    double total_cost;
    struct Node *nextCell;
    struct Node *parent;
}Node;

/**
 * @brief Adds a node to the linked list of nodes.
 *
 * @param nodelistPtr Pointer to the head pointer of the linked list of nodes.
 * @param newNode The node to be added to the list.
 */
void addNodeToList(Node **nodelistPtr,Node newNode);


/**
 * @brief Checks if the linked list of nodes is empty.
 *
 * @param nodelist The linked list of nodes.
 * @return 1 if the list is empty, 0 otherwise.
 */
int isListNodeEmpty(Node* nodelist);

/**
 * @brief Removes and returns the node with the lowest total cost from the linked list of nodes.
 *
 * @param nodelistPtr Pointer to the head pointer of the linked list of nodes.
 * @return The node with the lowest total cost.
 */
Node* removeNodeWithLowestTotalCost(Node** nodelistPtr);

/**
 * @brief Initializes a matrix of nodes based on the provided map.
 *
 * This function takes a character map and converts it into a matrix of Node structures.
 *
 * @param map The character map representing the grid.
 * @param width The width of the grid.
 * @param height The height of the grid.
 * @param arrivalsline Pointer to the array of arrival nodes.
 * @return A pointer to the initialized matrix of nodes.
 */
Node** init_node_matrix(char** map, int width, int height, Node** arrivalsline);

/**
 * @brief Initializes the node grid with turn information.
 *
 * This function sets up the node grid with turn information based on the provided coordinates.
 *
 * @param grid Pointer to the node grid.
 * @param width The width of the grid.
 * @param height The height of the grid.
 * @param myX X-coordinate of the first point.
 * @param myY Y-coordinate of the first point.
 * @param secondX X-coordinate of the second point.
 * @param secondY Y-coordinate of the second point.
 * @param thirdX X-coordinate of the third point.
 * @param thirdY Y-coordinate of the third point.
 */
void initializeNodeGridTurn(Node ***grid, int width, int height, int myX, int myY, int secondX, int secondY, int thirdX, int thirdY);

#endif
