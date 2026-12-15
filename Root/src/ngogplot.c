#include "../../MLP-lib/include/maths.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>


typedef struct {
     int lines;
     int columns;
     double *X;
}Liste;

typedef struct {
     Liste X;
     Liste Y;
}Dataset;

void setlist(Liste *list, int lines, int columns){
     list->lines = lines;
     list->columns = columns;
     list->X = malloc((lines * columns) * sizeof(double));
     if (list->X == NULL){
          printf("Plus de mémoire");
}

Dataset jampoints(double noise, int n_class, int n_x, int number){
     Dataset liste;
     setlist(&liste.X, n_x, number);
     setlist(&liste.Y, 1, number);
     double d_min = 1 / (noise * sqrt(number));
}
