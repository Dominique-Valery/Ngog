#include "../../MLP-lib/include/maths.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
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

bool jampointscreen(Dataset donnees, int n_class, char *title, bool grillage
     bool result = SDL_Init(SDL_INIT_VIDEO);
     if (result == false){
          SLD_Log("Mauvaise initialisation de l'affichage : %s\n", SDL_GetError());
          return false;
     }
     SDL_DisplayID ecran = SDL_GetPrimaryDisplay();
     SDL_Rect screen;
     SDL_GetDisplayUsableBounds(ecran, &screen);
     SDL_Window *fenetre = SDL_CreateWindow(title, screen.w, screen.h, SDL_WINDOW_RESIZABLE);
     if (fenetre == NULL){
          SLD_Log("Error : %s\n", SDL_GetError());
          return false;
     }
     SDL_Renderer *rendu = SDL_CreateRenderer(fenetre, NULL);
     if (rendu == NULL){
          SDL_Log("Error : %s\n", SDL_GetError());
          return false;
     }
     int height = screen.h, widht = screen.w;
     SDL_SetRenderLogicalPresentation(rendu, screen.w, screen.h, SDL_LOGICAL_PRESENTATION_LETTERBOX);
     bool continuer = true;
     SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
     
     while (continuer == true){
          SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
          SDL_RenderLine(rendu, 30, screen.h - 30, screen.w - 10, screen.h - 30);
          SDL_RenderLine(rendu, 30, 10, 30, screen.h - 30);
          int pas;
          if (grillage == true){
               pas = 10;
          }
          else {
               pas = 40;
          }
          SDL_SetRenderDrawColor(rendu, 0, 0, 0, 100);
          int i;
          for (i = 0; 30 + i * pas <= (screen.h - 10); i++){
               int x = 30 + i * p;
               SDL_RenderLine(rendu, x, 10, x, screen.h - 30);
          }
          for (i = 0; screen.h - 30 - i * p >= 10; i++){
               int y = screen.h - 30 - i * p;
               SDL_RenderLine(rendu, 30, y, screen.w - 10, y);
          }
          


void setlist(Liste *list, int lines, int columns){
     list->lines = lines;
     list->columns = columns;
     list->X = malloc((lines * columns) * sizeof(double));
     if (list->X == NULL){
          printf("Plus de mémoire\n");
     }
}

Dataset jampoints(double noise, int n_class, int n_x, int number, bool draw){
     Dataset liste;
     setlist(&liste.X, n_x, number);
     setlist(&liste.Y, 1, number);
     double d_min = 1 / (noise * sqrt(number));
}
