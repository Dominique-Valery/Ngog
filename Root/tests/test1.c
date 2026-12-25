#include "../include/ngogplot.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(int argc, char *argv[]){
      (void)argc;
      (void)argv;
      srand((unsigned int)time(NULL));
      Dataset d = jampoints(5, 2, 2, 100);
      printpoints(d, "Jam", false, &(bool){false});
      free(d.X.X);
      free(d.Y.X);
      double *X = malloc(1000 * sizeof(double));
      double *Y = malloc(1000 * sizeof(double));
      for (int i = 0; i < 1000; i++){
           X[i] = i - 500;
           Y[i] = (X[i]) * (X[i]);
      }
      plot(X, Y, 1000, "First", &(bool){false}, true);

      for (int i = 0; i < 1000; i++){
           X[i] = i * PI / 180;
           Y[i] = sin(X[i]);
      }
      plot(X, Y, 1000, "Second", &(bool){false}, true);
      free(X);
      free(Y);

      plotf(polynome, 400, 0, 600, "First", false, true);
      return 0;
}
