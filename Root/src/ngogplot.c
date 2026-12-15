#include "../../MLP-lib/include/maths.h"
#include <stdio.h>
#include <stdlib.h>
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
}DataSet;

void setlist(Liste *list, int lines, int columns){
     list->lines = lines;
     list->columns = columns;
     list->X = malloc((lines * columns) * sizeof(double));
}

DataSet jampoints(double noise, int n_class, int n_x, int number){
     Dataset liste;
     setlist(&liste.X, n_x, number
}
