#pragma once
#ifndef NGOGPLOT
#define NGOGPLOT

#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

typedef struct {
     int lines;
     int columns;
     double *X;
}Liste;

typedef struct {
     Liste X;
     Liste Y;
}Dataset;

typedef double (*Fonction1)(double);
typedef double (*Fonction2)(void);

double gauss(void);
void SaveRenderer(SDL_Renderer *renderer, const char *file);
void DrawFilledCircle(SDL_Renderer *renderer, int a, int b, int r);
bool DrawCenterTextH(TTF_Font *font, SDL_Renderer *rendu, const char *text, float x_center, float y, SDL_Color color);
bool DrawCenterTextV(TTF_Font *font, SDL_Renderer *rendu, const char *text, float x, float y_center, SDL_Color color);
bool DrawCenterTextHV(TTF_Font *font, SDL_Renderer *rendu, const char *text, float x_center, float y_center, SDL_Color color);
void getcolor(int classe, Uint8 *r, Uint8 *g, Uint8 *b);
bool printpoints(Dataset donnees, char *title, bool grillage, bool *save);
void setlist(Liste *list, int lines, int columns);
Dataset jampoints(double noise, int n_class, int n_x, int number);
bool plot(double X[], double Y[], int n, char *title, bool *save, bool grillage);
bool plotf(Fonction1 f, int n_points, double x_min, double x_max, char *title, bool save, bool grillage);

#endif
