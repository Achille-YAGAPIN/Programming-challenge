#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "node.h"
#include "astar.h"
#include "follow_line.h"

double norme2(double x,double y){
  return sqrt(x*x+y*y);
}

double euclideanDistance(int x1, int y1, int x2, int y2) {
    return norme2((double)(x2-x1),(double)(y2-y1));
}

double calculateMinHeuristic(Node node,Node* arrivees) {
    double min_distance = -1;
    Node* current = arrivees;
    
    while (current != NULL) {
        int arriveeX = current->x;
        int arriveeY = current->y;
        
        
        double distance = euclideanDistance(node.x, node.y, arriveeX, arriveeY);

        if (distance < min_distance||min_distance == -1) {
            min_distance = distance;
        }
        
        current = current->nextCell;
    }
    
    return min_distance;
}

int isInBoundGrid(int x,int y,int width ,int height){
  if((x<0)|(x>=width)){
    return 0;
  }
  else if((y<0)|(y>=height)){
    return 0;
  }
  return 1;
}

int crossRoad(int startX, int startY, Node node, Node **grid, int width, int height) {
    InfoLine line;
    Pos2Dint currentPoint;
    
    /* Initialize the line from the start to the node*/
    initLine(startX, startY, node.x, node.y, &line);
    
    /* Traverse the line and check each point*/
    while (nextPoint(&line, &currentPoint, 1) > 0) {
        if (!isInBoundGrid(currentPoint.x, currentPoint.y, width, height) || grid[currentPoint.y][currentPoint.x].type >= 2) {
            return 0; /* Line is not traversable*/
        }
    }
    return 1; /* Line is traversable*/
}

Node* astar(Node*** grid, int width, int height, int myX, int myY,Node* arrivees) {
    int x;
    int y;
    int i;
    int j;
    Node* currentCell;
    Node* listnode = NULL;
    int diag;
    addNodeToList(&listnode, (*grid)[myY][myX]);
    while (!isListNodeEmpty(listnode)) {
        currentCell = removeNodeWithLowestTotalCost(&listnode);
        y = currentCell->y;
        x = currentCell->x;
        /* Exploration des noeuds voisins et ajout dans la liste */
        if (currentCell->type == 0) {
            return currentCell;
        }
      for (i = -1; i <= 1; i++) {
            for (j = -1; j <= 1; j++) {
                if (isInBoundGrid(x + j, y + i, width, height)&&crossRoad(x,y, (*grid)[y+i][x+j],*grid,width,height)) {
                    if ((i != 0 || j != 0) && (*grid)[y + i][x + j].type < 100 && (*grid)[y + i][x + j].total_cost == -1) {   
                        if (i==j||i==-j){
                        diag = 1;
                        }else{
                        diag = 0;
                        }
                        (*grid)[y + i][x + j].costdistance = (*grid)[y + i][x + j].type + (*grid)[y][x].costdistance + diag;         
                        (*grid)[y + i][x + j].heuristic = calculateMinHeuristic((*grid)[y + i][x + j], arrivees);
                        (*grid)[y + i][x + j].total_cost = (*grid)[y + i][x + j].costdistance + (*grid)[y + i][x + j].heuristic;
                        (*grid)[y + i][x + j].parent = currentCell;
                        addNodeToList(&listnode,(*grid)[y + i][x + j]);  
                    }
                }   
            }
        }
    }
    return NULL;
}


Node* findNextCase(Node* node) {
    Node* farthestParent = node;
    
    /* Tant qu'il y a un parent, continue de remonter*/
    while (node->parent->parent != NULL) {
        farthestParent = node->parent;
        node = node->parent;
    }
    
    return farthestParent;
}

void determineAcceleration(Acceleration* accelerationList,int myX,int myY,int speedX,int speedY,Node* nextNode){
       accelerationList->accelX = nextNode->x -(myX+speedX); 
       accelerationList->accelY = nextNode->y -(myY+speedY); 
}

