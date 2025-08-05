#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "follow_line.h"
#include "node.h"
#include "astar.h"
#include "acceleration.h"

#define BOOSTS_AT_START 5
#define MAX_LINE_LENGTH 1024

/**
 * @brief Compute the gas consumption of a requested acceleration
 *
 * CAUTION: Even an illegal move will result in gas consumption. Producing
 * illegal moves should be prevented as much as possible!
 *
 * @param accX Acceleration x component
 * @param accY Acceleration y component
 * @param speedX Speed x component
 * @param speedY Speed y component
 * @param inSand (boolean)
 * @return Number of gas units consumed
 */


int gasConsumption(int accX, int accY, int speedX, int speedY, int inSand)
{
  int gas = accX * accX + accY * accY;
  gas += (int)(sqrt(speedX * speedX + speedY * speedY) * 3.0 / 2.0);
  if (inSand) {
    gas += 1;
  }
  return -gas;
}
 

int main()
{
  Node** arrivees;
  
  char ** map;
  Node *** grid;
  Node *solution;
  
  Node* nextCase;
  Acceleration* newacceleration;
  
  int oldcostmy;
  int oldcostsecond;
  int oldcostthird;
  
  int i;
  int row;
  int width, height;
  int gasLevel;
  int boosts = BOOSTS_AT_START;
  int round = 0;
  int accelerationX = 0;
  int accelerationY = 0;
  int speedX = 0; 
  int speedY = 0;
  char action[100];
  
  char line_buffer[MAX_LINE_LENGTH];
  boosts = boosts;                       /* Prevent warning "unused variable" */
  fgets(line_buffer, MAX_LINE_LENGTH, stdin);      /* Read gas level at Start */
  sscanf(line_buffer, "%d %d %d", &width, &height, &gasLevel);
  /*fprintf(stderr, "=== >Map< ===\n");*/
  fprintf(stderr, "Size %d x %d\n", width, height);
  fprintf(stderr, "Gas at start %d \n\n", gasLevel);
  /*create the map and map of distance */
  arrivees = (Node**)malloc(sizeof(Node*));
  newacceleration = (Acceleration*)malloc(sizeof(Acceleration*));
  
  grid = (Node***)malloc(sizeof(Node**));
  
  map=(char **)malloc(sizeof(char*)*height);
  for(i=0;i<height;i++){
    map[i]=(char *)malloc(sizeof(char)*width);
  }
  for (row = 0; row < height; ++row) {        /* Read map data, line per line */
    fgets(map[row], MAX_LINE_LENGTH, stdin);
  }
  
  *grid = init_node_matrix(map,width,height,arrivees);

  fflush(stderr);
  fprintf(stderr, "\n=== Race start ===\n");
  
  /*the program run */
  /*the map is set but not the map_of_distance !!! */
  while (!feof(stdin)) {
    int myX, myY, secondX, secondY, thirdX, thirdY;
    round++;

    fprintf(stderr, "=== ROUND %d\n", round);
    fflush(stderr);
    fgets(line_buffer, MAX_LINE_LENGTH, stdin);   /* Read positions of pilots */
    sscanf(line_buffer, "%d %d %d %d %d %d",
           &myX, &myY, &secondX, &secondY, &thirdX, &thirdY);
    fprintf(stderr, "    Positions: Me(%d,%d)  A(%d,%d), B(%d,%d)\n",
            myX, myY, secondX, secondY, thirdX, thirdY);
    fflush(stderr);
     
    oldcostmy = (*grid)[myY][myX].type;
     oldcostsecond = (*grid)[secondY][secondX].type;
     oldcostthird = (*grid)[thirdY][thirdX].type;
     
      
    /* Gas consumption cannot be accurate here. */   
    initializeNodeGridTurn(grid,width,height,myX, myY,secondX,secondY,thirdX,thirdY);
    solution = astar(grid,width,height,myX,myY,*arrivees);

    if (solution != NULL){
    nextCase = findNextCase(solution);
    determineAcceleration(newacceleration,myX,myY,speedX,speedY,nextCase);
    accelerationX = newacceleration->accelX;
    accelerationY = newacceleration->accelY;
    
    }
    else{
    accelerationX = -speedX;
    accelerationY = -speedY;
    
    }
    
    (*grid)[myY][myX].type = oldcostmy;
  (*grid)[secondY][secondX].type = oldcostsecond;
  (*grid)[thirdY][thirdX].type = oldcostthird;


    gasLevel += gasConsumption(accelerationX, accelerationY, speedX, speedY, 0);
    speedX += accelerationX;
    speedY += accelerationY;
    
    sprintf(action, "%d %d", accelerationX, accelerationY);    
    /* Write the acceleration request to the race manager (stdout). */
    fprintf(stdout, "%s", action);
    fflush(stdout);                         /* CAUTION : This is necessary */    
    fprintf(stderr, "    Action: %s  Gas remaining: %d\n", action, gasLevel);
    fflush(stderr);
    
    if (0 && round > 4) { /* (DISABLED) Force a segfault for testing purpose */
      int * p = NULL;
      fprintf(stderr, "Good Bye!\n");
      fflush(stderr);
      *p = 0;
    }
  }
  return EXIT_SUCCESS;
}


