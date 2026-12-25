#include "../../MLP-lib/include/maths.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string.h>
#include <time.h>
#include <SDL3_ttf/SDL_ttf.h>

#define PI 3.1415926535897932384626433832795028841971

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

double gauss(void){
     double u1 = rando() + 0.5;
     double u2 = rando() + 0.5;
     if (u1 < 0.000001){
          u1 = 0.000001;
     }
     return sqrt(-2.0 * log(u1)) * cos(2.0 * 3.14159265 * u2);
}

void SaveRenderer(SDL_Renderer *renderer, const char *file){
     SDL_Surface *surface = SDL_RenderReadPixels(renderer, NULL);
     if (surface != NULL){
          if (!SDL_SaveBMP(surface, file)){
               SDL_Log("Erreur de sauvegarde image : %s\n", SDL_GetError());
               SDL_DestroySurface(surface);
               exit(1);
          }
          else {
               SDL_DestroySurface(surface);
          }
     }
}
void DrawFilledCircle(SDL_Renderer *renderer, int a, int b, int r){
     for (int y = -r; y <= r; y++){
          for (int x = -r; x <= r; x++){
               if ((x*x + y*y) <= r*r){
                    SDL_RenderPoint(renderer, a + x, b + y);
               }
          }
     }
}

bool DrawCenterTextH(TTF_Font *font, SDL_Renderer *rendu, const char *text, float x_center, float y, SDL_Color color){
     SDL_Surface *area = TTF_RenderText_Blended(font, text, 0, color);
     if (area == NULL){
          SDL_Log("Dessin du texte impossible : %s", SDL_GetError());
          SDL_DestroySurface(area);
          return false;
     }
     SDL_Texture *texture = SDL_CreateTextureFromSurface(rendu, area);
     if (texture == NULL){
          SDL_Log("Dessin du texte impossible : %s", SDL_GetError());
          SDL_DestroySurface(area);
          return false;
     }
     SDL_DestroySurface(area);
     float w, h;
     SDL_GetTextureSize(texture, &w, &h);
     SDL_FRect s = {x_center - w / 2.00, y, w, h};
     SDL_RenderTexture(rendu, texture, NULL, &s);
     SDL_DestroyTexture(texture);
     return true;
}

bool DrawCenterTextV(TTF_Font *font, SDL_Renderer *rendu, const char *text, float x, float y_center, SDL_Color color){
     SDL_Surface *area = TTF_RenderText_Blended(font, text, 0, color);
     if (area == NULL){
          SDL_Log("Dessin du texte impossible : %s", SDL_GetError());
          SDL_DestroySurface(area);
          return false;
     }
     SDL_Texture *texture = SDL_CreateTextureFromSurface(rendu, area);
     if (texture == NULL){
          SDL_Log("Dessin du texte impossible : %s", SDL_GetError());
          SDL_DestroySurface(area);
          return false;
     }
     SDL_DestroySurface(area);
     float w, h;
     SDL_GetTextureSize(texture, &w, &h);
     SDL_FRect s = {x - w, y_center - h / 2.00, w, h};
     SDL_RenderTexture(rendu, texture, NULL, &s);
     SDL_DestroyTexture(texture);
     return true;
}

bool DrawCenterTextHV(TTF_Font *font, SDL_Renderer *rendu, const char *text, float x_center, float y_center, SDL_Color color){
     SDL_Surface *area = TTF_RenderText_Blended(font, text, 0, color);
     if (area == NULL){
          SDL_Log("Dessin du texte impossible : %s", SDL_GetError());
          SDL_DestroySurface(area);
          return false;
     }
     SDL_Texture *texture = SDL_CreateTextureFromSurface(rendu, area);
     if (texture == NULL){
          SDL_Log("Dessin du texte impossible : %s", SDL_GetError());
          SDL_DestroySurface(area);
          return false;
     }
     SDL_DestroySurface(area);
     float w, h;
     SDL_GetTextureSize(texture, &w, &h);
     SDL_FRect s = {x_center - w / 2.00, y_center - h / 2.00, w, h};
     SDL_RenderTexture(rendu, texture, NULL, &s);
     SDL_DestroyTexture(texture);
     return true;
}

void getcolor(int classe, Uint8 *r, Uint8 *g, Uint8 *b){

     static const Uint8 palette[30] = {31, 119, 180, 255, 127, 14, 44, 160, 44, 214, 39, 40, 148, 103, 189, 140, 86, 75, 227, 119, 194, 127, 127, 127, 188, 189, 34, 23, 190, 207};

     if (classe < 10){
          *r = palette[classe * 3 + 0];
          *g = palette[classe * 3 + 1];
          *r = palette[classe * 3 + 2];
          return;
     }
     float hue = fmod(classe * 137.508f, 360.0f);
     float s = 0.8f;
     float v = 0.9f;

     float c = v * s;
     float x = c * (1 - fabsf(fmodf(hue / 60.0f, 2) - 1));
     float m = v - c;

     float rf, gf, bf;

     if (hue < 60){
          rf = c;
          gf = x;
          bf = 0;
     }
     else if (hue < 120){
          rf = x;
          gf = c;
          bf = 0;
     }
     else if (hue < 180){
          rf = 0;
          gf = c;
          bf = x;
     }
     else if (hue < 240){
          rf = 0;
          gf = x;
          bf = c;
     }
     else if (hue < 300){
          rf = x;
          gf = 0;
          bf = c;
     }
     else {
          rf = c;
          gf = 0;
          bf = x;
     }

     *r = (Uint8)((rf + m) * 255);
     *g = (Uint8)((gf + m) * 255);
     *b = (Uint8)((bf + m) * 255);
}

bool printpoints(Dataset donnees, char *title, bool grillage, bool *save){
     bool result = SDL_Init(SDL_INIT_VIDEO);
     if (result == false){
          SDL_Log("Mauvaise initialisation de l'affichage : %s\n", SDL_GetError());
          return false;
     }
     bool e_save = (save != NULL) ? *save : false;
     SDL_DisplayID ecran = SDL_GetPrimaryDisplay();
     SDL_Rect screen;
     SDL_GetDisplayUsableBounds(ecran, &screen);
     SDL_Window *fenetre = SDL_CreateWindow(title, screen.w, screen.h, SDL_WINDOW_RESIZABLE);
     if (fenetre == NULL){
          SDL_Log("Error : %s\n", SDL_GetError());
          return false;
     }
     SDL_Renderer *rendu = SDL_CreateRenderer(fenetre, NULL);
     if (rendu == NULL){
          SDL_Log("Error : %s\n", SDL_GetError());
          return false;
     }

     if (!TTF_Init()) {
          SDL_Log("TTF_Init a échoué : %s", SDL_GetError());
          return false;
     }
     TTF_Font *font = TTF_OpenFont("../Polices/Playfair/PlayfairDisplay-Regular.ttf",24.0f);
     if (font == NULL){
          SDL_Log("Police introuvable : %s", SDL_GetError());
          return false;
     }
     int d_w = screen.w, d_h = screen.h, W, H, marge_g = 80, marge_d = 10, marge_h = 20, marge_b = 40;
     bool continuer = true;
     SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);

     double min_X = donnees.X.X[0], max_X = min_X;
     double min_Y = donnees.X.X[donnees.X.columns], max_Y = min_Y;
     for (int a = 0; a < donnees.X.columns; a++){
          if (donnees.X.X[a] > max_X){
               max_X = donnees.X.X[a];
          }
          else if (donnees.X.X[a] < min_X){
               min_X = donnees.X.X[a];
          }

          if (donnees.X.X[donnees.X.columns + a] > max_Y){
               max_Y = donnees.X.X[donnees.X.columns + a];
          }
          else if (donnees.X.X[donnees.X.columns + a] < min_Y){
               min_Y = donnees.X.X[donnees.X.columns + a];
          }
     }

     double marge_X = (max_X - min_X) * 0.05;
     double marge_Y = (max_Y - min_Y) * 0.05;
     min_X = min_X - marge_X;
     max_X = max_X + marge_X;
     min_Y = min_Y - marge_Y;
     max_Y = max_Y + marge_Y;
     int sx, sy, z = 0;
     Uint8 r, g, b;

     while (continuer == true){
          SDL_Event event;
          while (SDL_PollEvent(&event)){
               if (event.type == SDL_EVENT_QUIT){
                    continuer = false;
               }
               else if (event.type == SDL_EVENT_KEY_DOWN){
                    if (event.key.key == SDLK_ESCAPE){
                         continuer = false;
                    }
               }
          }

          SDL_GetDisplayUsableBounds(ecran, &screen);
          if (screen.w != d_w || screen.h != d_h){
               SDL_SetWindowSize(fenetre, screen.w, screen.h);
               d_w = screen.w;
               d_h = screen.h;
          }
          SDL_GetWindowSizeInPixels(fenetre, &W, &H);

          double scale_x = (W - marge_g - marge_d) / (max_X - min_X);
          double scale_y = (H - marge_h - marge_b) / (max_Y - min_Y);
          
          SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
          SDL_RenderClear(rendu);
          SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
          SDL_RenderLine(rendu, marge_g, H - marge_b, W - marge_d, H - marge_b);
          SDL_RenderLine(rendu, marge_g, marge_h, marge_g, H - marge_b);
          int pas;
          if (grillage == true){
               pas = 10;
          }
          else {
               pas = 40;
          }
          SDL_SetRenderDrawColor(rendu, 0, 0, 0, 60);
          int i;
          for (i = 0; marge_g + i * pas <= (W - marge_d); i++){
               int x = marge_g + i * pas;
               SDL_RenderLine(rendu, x, marge_h, x, H - marge_b);
          }
          for (i = 0; H - marge_b - i * pas >= marge_h; i++){
               int y = H - marge_b - i * pas;
               SDL_RenderLine(rendu, marge_g, y, W - marge_d, y);
          }
          for (i = 0; i < donnees.X.columns; i++){
               sx = marge_g + (donnees.X.X[i] - min_X) * scale_x;
               sy = (H - marge_b) - (donnees.X.X[donnees.X.columns + i] - min_Y) * scale_y;
               getcolor((int)donnees.Y.X[i], &r, &g, &b);
               SDL_SetRenderDrawColor(rendu, r, g, b, 255);
               DrawFilledCircle(rendu, sx, sy, 8);
          }
          if (z == 0){
               if (e_save == true){
                    size_t size = strlen(title) + 5;
                    char *filename = malloc(size);
                    if (filename != NULL){
                          snprintf(filename, size, "%s.bmp", title);
                          SaveRenderer(rendu, filename);
                          free(filename);
                    }
               }
               z++;
          }
          SDL_RenderPresent(rendu);
          SDL_Delay(16);
     }

     SDL_DestroyRenderer(rendu);
     SDL_DestroyWindow(fenetre);
     SDL_Quit();
     return true;
}

void setlist(Liste *list, int lines, int columns){
     list->lines = lines;
     list->columns = columns;
     list->X = malloc((lines * columns) * sizeof(double));
     if (list->X == NULL){
          printf("Plus de mémoire\n");
     }
}

Dataset jampoints(double noise, int n_class, int n_x, int number){
     Dataset liste;
     setlist(&liste.X, n_x, number);
     setlist(&liste.Y, 1, number);
     double d_min = 1 / (noise * sqrt(n_class));
     double R = d_min / (2 * sin(PI / n_class));
     double sigma = 1 / (4 * sqrt(n_class));

     double *centres = calloc((n_x * n_class), sizeof(double));
     for (int c = 0; c < n_class; c++){
          centres[c * n_x + 0] = R * cos(2 * M_PI * c / n_class);
          centres[c * n_x + 1] = R * sin(2 * M_PI * c / n_class);
     }

     for (int j = 0; j < number; j++){
          int classe = j % n_class;
          for (int i = 0; i < n_x; i++){
               double centre = centres[classe * n_x + i];
               liste.X.X[i * number + j] = centre + sigma * gauss();
               liste.Y.X[j] = classe;
          }
     }
     free(centres);
     return liste;
}

bool plot(double X[], double Y[], int n, char *title, bool *save, bool grillage){
     bool result = SDL_Init(SDL_INIT_VIDEO);
     if (result == false){
          SDL_Log("Mauvaise initialisation de l'affichage : %s\n", SDL_GetError());
          return false;
     }
     bool e_save = (save != NULL) ? *save : false;
     SDL_DisplayID ecran = SDL_GetPrimaryDisplay();
     SDL_Rect screen;
     SDL_GetDisplayUsableBounds(ecran, &screen);
     SDL_Window *fenetre = SDL_CreateWindow(title, screen.w, screen.h, SDL_WINDOW_RESIZABLE);
     if (fenetre == NULL){
          SDL_Log("Error : %s\n", SDL_GetError());
          return false;
     }
     SDL_Renderer *rendu = SDL_CreateRenderer(fenetre, NULL);
     if (rendu == NULL){
          SDL_Log("Error : %s\n", SDL_GetError());
          return false;
     }
     if (!TTF_Init()) {
          SDL_Log("TTF_Init a échoué : %s", SDL_GetError());
          return false;
     }
     TTF_Font *font = TTF_OpenFont("../Polices/Roboto/Roboto-Regular.ttf",24.0f);
     if (font == NULL){
          SDL_Log("Police introuvable : %s", SDL_GetError());
          return false;
     }
     int d_w = screen.w, d_h = screen.h, W, H, marge_g = 80, marge_d = 10, marge_h = 20, marge_b = 40;
     bool continuer = true;
     SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);

     SDL_FPoint *coords = malloc(n * sizeof(SDL_FPoint));

     double min_x = X[0], max_x = min_x;
     double min_y = Y[0], max_y = min_y;

     for (int i = 1; i < n; i++){
          double a = X[i];
          double b = Y[i];
          if (min_x > a){
               min_x = a;
          }
          else if (max_x < a){
               max_x = a;
          }
          if (min_y > b){
               min_y = b;
          }
          else if (max_y < b){
               max_y = b;
          }
     }

     int len = snprintf(NULL, 0, "%.1f", max_x);
     if (len < 0){
          printf("Erreur au niveau des graduations X");
          return false;
     }
     int lan = snprintf(NULL, 0, "%.1f", max_y);
     if (lan < 0){
          printf("Erreur au niveau des graduations Y");
          return false;
     }
     char *text1 = malloc((size_t)len + 1);
     if (text1 == NULL){
          printf("Erreur au nivequ des graduations X");
          return false;
     }
     char *text2 = malloc((size_t)lan + 1);
     if (text2 == NULL){
          printf("Erreur au niveau des vafiations Y");
          return false;
     }
     snprintf(text1, (size_t)len + 1, "%.1f", max_x);
     snprintf(text2, (size_t)lan + 1, "%.1f", max_y);


     len = snprintf(NULL, 0, "%.1f", min_x);
     if (len < 0){
          printf("Erreur au niveau des graduations X");
          return false;
     }
     lan = snprintf(NULL, 0, "%.1f", min_y);
     if (lan < 0){
          printf("Erreur au niveau des graduations Y");
          return false;
     }
     char *text3 = malloc((size_t)len + 1);
     if (text3 == NULL){
          printf("Erreur au nivequ des graduations X");
          return false;
     }
     char *text4 = malloc((size_t)lan + 1);
     if (text4 == NULL){
          printf("Erreur au niveau des vafiations Y");
          return false;
     }
     snprintf(text3, (size_t)len + 1, "%.1f", min_x);
     snprintf(text4, (size_t)lan + 1, "%.1f", min_y);

     int w_min, w_max, h, h_min, h_max, w_y_min, w_y_max;

     TTF_GetStringSize(font, text1, 0, &w_max, &h);
     TTF_GetStringSize(font, text3, 0, &w_min, &h);
     int w_label, h_label;
     if (w_max > w_min){
          w_label = w_max;
     }
     else {
          w_label = w_min;
     }

     TTF_GetStringSize(font, text2, 0, &w_y_max, &h_max);
     TTF_GetStringSize(font, text4, 0, &w_y_min, &h_min);
     if (h_max > h_min){
          h_label = h_max;
     }
     else {
          h_label = h_min;
     }
     int w_y_label;
     if (w_y_max > w_y_min){
          w_y_label = w_y_max;
     }
     else {
          w_y_label = w_y_min;
     }
     if (marge_g < w_y_label + 12){
          marge_g = w_y_label + 12;
          }

     if (marge_d < w_max / 2 + 5){
          marge_d = w_max / 2 + 8;
     }
     else if (marge_d == w_max / 2 +5){
          marge_d += 3;
     }
     if (marge_g < w_y_label + 12){
          marge_g = w_y_label + 12;
     }

     free(text4);
     free(text3);
     free(text2);
     free(text1);

     int px_per_grad_h = w_label + 30;
     int px_per_grad_v = h_label + 30;

     double marge = 0.00;

     double marge_X = (max_x - min_x) * marge;
     double marge_Y = (max_y - min_y) * marge;
     min_x = min_x - marge_X;
     max_x = max_x + marge_X;
     min_y = min_y - marge_Y;
     max_y = max_y + marge_Y;
     int z = 0;
     while (continuer == true){
          SDL_Event event;
          while (SDL_PollEvent(&event)){
               if (event.type == SDL_EVENT_QUIT){
                    continuer = false;
               }
               else if (event.type == SDL_EVENT_KEY_DOWN){
                    if (event.key.key == SDLK_ESCAPE){
                         continuer = false;
                    }
               }
          }

          SDL_GetDisplayUsableBounds(ecran, &screen);
          if (screen.w != d_w || screen.h != d_h){
               SDL_SetWindowSize(fenetre, screen.w, screen.h);
               d_w = screen.w;
               d_h = screen.h;
          }
          SDL_GetWindowSizeInPixels(fenetre, &W, &H);

          double scale_x = (W - marge_g - marge_d) / (max_x - min_x);
          double scale_y = (H - marge_h - marge_b) / (max_y - min_y);

          int longueur_axe_x = W - marge_g - marge_d;
          int longueur_axe_y = H - marge_h - marge_b;

          int n_grad_x = longueur_axe_x / px_per_grad_h;
          if (n_grad_x < 2){
               n_grad_x = 2;
          }
          int n_grad_y = longueur_axe_y / px_per_grad_v;
          if (n_grad_y < 2){
               n_grad_y = 2;
          }
          
          SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
          SDL_RenderClear(rendu);
          SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
          SDL_RenderLine(rendu, marge_g, H - marge_b, W - marge_d, H - marge_b);
          SDL_RenderLine(rendu, marge_g, marge_h, marge_g, H - marge_b);
          int pas;
          if (grillage == true){
               pas = 10;
          }
          else {
               pas = 40;
          }

          float ecart_x = (float)longueur_axe_x / n_grad_x;

          SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
          double p_v_x = (max_x - min_x) / n_grad_x, p_v_y = (max_y - min_y) / n_grad_y;
          for (int i = 0; i <= n_grad_x; i++){
               float q = marge_g + i * ecart_x;
               SDL_RenderLine(rendu, q, H - marge_b - 2, q, H - marge_b + 2);
               char buffer_x[64];
               double m = min_x + i * p_v_x;
               snprintf(buffer_x, sizeof(buffer_x), "%.1f", m);
               SDL_Color col = {255, 255, 255, 255};
               DrawCenterTextH(font, rendu, buffer_x, q, H - marge_b - 4, col);
          }

          float ecart_y = (float)longueur_axe_y / n_grad_y;
          
          for (int i = 0; i >= n_grad_y; i++){
               float p = (H - marge_b) - i * ecart_y;
               SDL_RenderLine(rendu, marge_g - 2, p, marge_g + 2, p);
               char buffer_y[64];
               double o = min_y + i * p_v_y;
               snprintf(buffer_y, sizeof(buffer_y), "%.1f", o);
               SDL_Color col2 = {255, 255, 255, 255};
               DrawCenterTextV(font, rendu, buffer_y, marge_g - 6, p, col2);
          }
          SDL_SetRenderDrawColor(rendu, 255, 255, 255, 60);
          int i;
          for (i = 0; marge_g + i * pas <= (W - marge_d); i++){
               int x = marge_g + i * pas;
               SDL_RenderLine(rendu, x, marge_h, x, H - marge_b);
          }
          for (i = 0; H - marge_b - i * pas >= marge_h; i++){
               int y = H - marge_b - i * pas;
               SDL_RenderLine(rendu, marge_g, y, W - marge_d, y);
          }

          for (int t = 0; t < n; t++){
               coords[t].x = (float)(marge_g + (X[t] - min_x) * scale_x);
               coords[t].y = (float)((H - marge_b) - (Y[t] - min_y) * scale_y);
          }

          SDL_SetRenderDrawColor(rendu, 255, 255, 0, 255);
          SDL_RenderLines(rendu, coords, n);

          if (z == 0){
               if (e_save == true){
                    size_t size = strlen(title) + 5;
                    char *filename = malloc(size);
                    if (filename != NULL){
                          snprintf(filename, size, "%s.bmp", title);
                          SaveRenderer(rendu, filename);
                          free(filename);
                    }
               }
               z++;
          }
          SDL_RenderPresent(rendu);
          SDL_Delay(16);
     }

     SDL_DestroyRenderer(rendu);
     SDL_DestroyWindow(fenetre);
     SDL_Quit();
     free(coords);
     return true;
}

bool plotf(Fonction1 f, int n_points, double x_min, double x_max, char *title, bool save, bool grillage){
     double d = x_max - x_min;
     double pas = d / (n_points - 1);

     double *X = malloc(n_points * sizeof(double));
     double *Y = malloc(n_points * sizeof(double));
     for (int i = 0; i < n_points; i++){
          X[i] = x_min + i * pas;
          Y[i] = f(X[i]);
     }

    bool a = plot(X, Y, n_points, title, &save, grillage);
    if (a == false){
         printf("Graphics printing error");
         return false;
    }

    free(X);
    free(Y);

    return true;
}

double polynome(double X){
     return (-2.0 * (X * X)) + (3 * X) - 18;
}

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
