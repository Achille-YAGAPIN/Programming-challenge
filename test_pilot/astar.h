#ifndef ASTAR_H
#define ASTAR_H

#include "node.h"

/**
 * @brief Structure to represent acceleration in both X and Y directions.
 */
typedef struct Acceleration {
    int accelY; 
    int accelX; 
} Acceleration;

/**
 * @brief Computes the L2 norm (Euclidean norm) of a vector.
 *
 * @param x The x-coordinate of the vector.
 * @param y The y-coordinate of the vector.
 * @return The L2 norm of the vector.
 */
double norme2(double x, double y);

/**
 * @brief Computes the Euclidean distance between two points.
 *
 * @param x1 X-coordinate of the first point.
 * @param y1 Y-coordinate of the first point.
 * @param x2 X-coordinate of the second point.
 * @param y2 Y-coordinate of the second point.
 * @return The Euclidean distance between the two points.
 */
double euclideanDistance(int x1, int y1, int x2, int y2);

/**
 * @brief Calculates the minimum heuristic value between a node and a set of destination nodes.
 *
 * @param node The current node.
 * @param arrivees Pointer to the array of destination nodes.
 * @return The minimum heuristic value.
 */
double calculateMinHeuristic(Node node, Node* arrivees);

/**
 * @brief Checks if a point is within the boundaries of the grid.
 *
 * @param x The x-coordinate of the point.
 * @param y The y-coordinate of the point.
 * @param width The width of the grid.
 * @param height The height of the grid.
 * @return 1 if the point is within the grid boundaries, otherwise 0.
 */
int isInBoundGrid(int x, int y, int width, int height);

/**
 * @brief Determines if a path crosses a road from the starting point to the given node.
 *
 * @param startX The starting X coordinate.
 * @param startY The starting Y coordinate.
 * @param node The destination node.
 * @param grid The grid representing the map.
 * @param width The width of the grid.
 * @param height The height of the grid.
 * @return 1 if the path crosses a road, 0 otherwise.
 */
int crossRoad(int startX, int startY, Node node, Node **grid, int width, int height);

/**
 * @brief Performs the A* algorithm to find the shortest path from a starting point to a destination.
 *
 * @param grid Pointer to the 2D array representing the grid.
 * @param width The width of the grid.
 * @param height The height of the grid.
 * @param myX X-coordinate of the starting point.
 * @param myY Y-coordinate of the starting point.
 * @param arrivees Pointer to the array of destination nodes.
 * @return A pointer to the first node of the shortest path.
 */
Node* astar(Node*** grid, int width, int height, int myX, int myY, Node* arrivees);

/**
 * @brief Finds the next node in the path.
 *
 * @param node The current node.
 * @return Pointer to the next node.
 */
Node* findNextCase(Node* node);

/**
 * @brief Determines the acceleration needed to reach the next node.
 *
 * @param accelerationList Pointer to the list of accelerations.
 * @param myX X-coordinate of the current position.
 * @param myY Y-coordinate of the current position.
 * @param speedX Current speed in the X direction.
 * @param speedY Current speed in the Y direction.
 * @param nextNode Pointer to the next node.
 */
void determineAcceleration(Acceleration* accelerationList, int myX, int myY, int speedX, int speedY, Node* nextNode);

#endif

