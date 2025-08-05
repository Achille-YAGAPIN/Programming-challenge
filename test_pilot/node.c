#include <stdio.h>
#include <stdlib.h>

#include "node.h"



void addNodeToList(Node **nodelistPtr,Node newNode) {

    Node* newNodePtr = (Node *)malloc(sizeof(Node));
    if (newNodePtr == NULL) {
        return ;
    }
    *newNodePtr = newNode;
    newNodePtr->nextCell = *nodelistPtr;
    *nodelistPtr = newNodePtr;
}

int isListNodeEmpty(Node* nodelist) {
    return nodelist == NULL;
}

Node* removeNodeWithLowestTotalCost(Node** nodelistPtr) {
    Node* current;
    Node* prev;
    Node* minNode;
    Node* prevMinNode;
    double minCost;

    if (isListNodeEmpty(*nodelistPtr)) {
        return NULL;
    }

    current = *nodelistPtr;
    prev = NULL;
    minNode = *nodelistPtr;
    prevMinNode = NULL;
    minCost = minNode->total_cost;

    while (current != NULL) {
        if (current->total_cost < minCost) {
            minCost = current->total_cost;
            prevMinNode = prev;
            minNode = current;
        }
        prev = current;
        current = current->nextCell;
    }

    if (prevMinNode != NULL) {
        prevMinNode->nextCell = minNode->nextCell;
    } else {
        *nodelistPtr = minNode->nextCell;
    }
    return minNode;
}


Node** init_node_matrix(char** map, int width, int height,Node** arrivalsline) {
    int i, j;
    Node** node_matrix = (Node**)malloc(sizeof(Node*) * height);   
    for (i = 0; i < height; i++) {
        node_matrix[i] = (Node*)malloc(sizeof(Node) * width);
        for (j = 0; j < width; j++) {
            node_matrix[i][j].x = j;
            node_matrix[i][j].y = i;
            switch (map[i][j]) {
                case '.':
                    node_matrix[i][j].type = 100;
                    break;
                case '#':
                    node_matrix[i][j].type = 1;
                    break;
                case '~':
                    node_matrix[i][j].type = 5;
                    break;
                case '=':
                    node_matrix[i][j].type = 0;
                    node_matrix[i][j].heuristic = 0;
                    addNodeToList(arrivalsline,node_matrix[i][j]);            
                    break;
                default:
                    node_matrix[i][j].type = 100;
                    break;
            }
            
        }
    }
    return node_matrix;
}

void initializeNodeGridTurn(Node ***grid, int width, int height, int myX, int myY, int secondX, int secondY, int thirdX, int thirdY) {
    int i, j;

    (*grid)[myY][myX].type = 101;
    (*grid)[secondY][secondX].type = 102;
    (*grid)[thirdY][thirdX].type = 103;
    
    for (i = 0; i < height; ++i) {
        for (j = 0; j < width; ++j) {
            (*grid)[i][j].costdistance = 0;
            (*grid)[i][j].total_cost = -1;
            if ((*grid)[i][j].type!=0){
            (*grid)[i][j].heuristic = -1;
            (*grid)[i][j].nextCell = NULL;
            (*grid)[i][j].parent = NULL;
            }
        }
    }
}













