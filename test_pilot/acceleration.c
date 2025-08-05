#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "node.h"
#include "acceleration.h"
#include "follow_line.h"
#include "astar.h"

#define MAX_SPEED_NORM 5.0
#define EAST 1
#define SOUTH_EAST 2
#define SOUTH 3
#define SOUTH_WEST 4
#define WEST 5
#define NORTH_WEST 6
#define NORTH 7
#define NORTH_EAST 8



int testNewSpeedNorm(int speedX,int speedY, int accelX, int accelY){
  return(norme2((double)(speedX+accelX),(double)(speedY+accelY))<=MAX_SPEED_NORM);
 }

int isValidAcceleration(int accelerationX, int accelerationY) {
    int validValues[] = {-1, 0, 1};
    int numValidValues = sizeof(validValues) / sizeof(validValues[0]);
    
    int i;
    int xValid = 0;
    int yValid = 0;
    
    for (i = 0; i < numValidValues; ++i) {
        if (accelerationX == validValues[i]) {
            xValid = 1;
        }
        if (accelerationY == validValues[i]) {
            yValid = 1;
        }
    }
    
    return xValid && yValid;
}

int calculateDelta(int x1, int x2) {
    if (x2 > x1) {
        return 1;
    } else if (x2 < x1) {
        return -1;
    } else {
        return 0;
    }
}


int checkCollisionAvoidance(int startX, int startY,int speedX,int speedY, int accelX, int accelY, Node **grid, int width, int height) {

    int deltaX = calculateDelta(startX,startX + speedX + accelX);
    int deltaY = calculateDelta(startY,startY + speedY + accelY);
    
    int nX = abs(speedX + accelX);
    int nY = abs(speedY + accelY);

    int finalX = startX + deltaX*(int)((nX*(nX+1))/2);
    int finalY = startY + deltaY*(int)((nY*(nY+1))/2);
    
    if (!crossRoad(startX, startY,grid[finalY][finalX], grid, width, height)) {
        return 0; /* Il y a un obstacle sur la trajectoire finale*/
    }
    return 1;
}


void adddirection(Node* solution){
	Node* currentCell = solution;
	while(currentCell != NULL && currentCell->parent != NULL){
	int xdelta  = calculateDelta(currentCell->parent->x,currentCell->x);
	int ydelta  = calculateDelta(currentCell->parent->y,currentCell->y);
	if(xdelta ==0 && ydelta == 1){
		currentCell->parent->direction = 3;
	}
	if(xdelta ==0 && ydelta == -1){
		currentCell->parent->direction = 7;
	}
	if(xdelta ==-1 && ydelta == 1){
		currentCell->parent->direction = 4;
	}
	if(xdelta ==-1 && ydelta == 0){
		currentCell->parent->direction = 5;
	}
	if(xdelta ==-1 && ydelta == -1){
		currentCell->parent->direction = 6;
	}
	if(xdelta ==1 && ydelta == 1){
		currentCell->parent->direction = 1;
	}
	if(xdelta ==1 && ydelta == 0){
		currentCell->parent->direction = 1;
	}
	if(xdelta ==1 && ydelta == -1){
		currentCell->parent->direction = 8;
	}
	if(xdelta ==1 && ydelta == 1){
		currentCell->parent->direction = 2;
	}
	currentCell = currentCell->parent;	
	}
}

Node* reverseAStarPath(Node* astarPath) {
    Node* reversedPath = NULL;
    Node* current = astarPath;

    while (current != NULL) {
        addNodeToList(&reversedPath, *current);
        current = current->parent;
    }

    return reversedPath;
}

Node* findNodeWhereDirectionChangesInReversedPath(Node* reversedPath) {
    Node* current = reversedPath;
    
    while (current != NULL && current->nextCell != NULL) {
        if (current->direction != current->nextCell->direction) {
            return current;
        }
        current = current->nextCell;
    }

    return NULL;
}

int generateAccelerations(Node *path, Acceleration *acceleration, int myX, int myY, int speedX, int speedY, Node **grid, int width, int height,int gasLevel) {
    int potentielgas = gasLevel;
    Node* currentNode = path;
    int gasrequired = 1;
    /* Parcourir chaque case du chemin*/
    while (currentNode->parent != NULL) {
        /* Vérifier si la case est accessible et obtenir les coordonnées de l'accélération nécessaire*/
        if (crossRoad(myX, myY, *currentNode, grid, width, height)) {
            /*ici ce sera l'acceleration requis pour aller a cette nouvelle case a partir de ce qu'on a*/
            int accelX = currentNode->x - (myX + speedX); 
            int accelY = currentNode->y - (myY + speedY);
	        /*ici on verifie que cette nouvelle acceleration respecte les norme */	         	        
	        if (testNewSpeedNorm(speedX, speedY, accelX, accelY) && isValidAcceleration(accelX, accelY) && checkCollisionAvoidance(myX,myY,speedX,speedY,accelX,accelY,grid,width,height)
) {
    	            acceleration->accelY = accelY;
                    acceleration->accelX = accelX;
                    return 1;
    	        }
        }
        
        /* Passer à la prochaine case du chemin*/
        gasrequired = gasrequired + calculateDelta(currentNode->parent->y,currentNode->y)+ calculateDelta(currentNode->parent->x,currentNode->x);
        currentNode = currentNode->parent;
        potentielgas++;
        }
    return 0;/*c'est un echec ici*/
}

