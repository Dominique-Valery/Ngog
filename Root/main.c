#include <SDL3/SDL_main.h>
#include <SDL3/SDL.h>

int main(int argc, char *argv[]){
     bool result = SDL_Init(SDL_INIT_VIDEO);
     if (result == false){
          SDL_Log("Mauvaise initialisation : %s\n", SDL_GetError());
          return 1;
     }

     SDL_DisplayID ecran = SDL_GetPrimaryDisplay();
     SDL_Rect zone;
     SDL_GetDisplayUsableBounds(ecran, &zone);
     SDL_Log("Largeur = %d, et hauteur = %d\n", zone.w, zone.h);
     SDL_Window *fenetre = SDL_CreateWindow("Première ouverture independante", zone.w, zone.h, 0);
     if (fenetre == NULL){
          SDL_Log("Impossible de charger la fenetre : %s\n", SDL_GetError());
          SDL_Quit();
          return 1;
     }
     SDL_Renderer *rendu = SDL_CreateRenderer(fenetre, NULL);
     if (rendu == NULL){
          SDL_Log("Chargement du moteur de rendu impossible : %s\n", SDL_GetError());
          SDL_Quit();
          return 1;
     }


     

     SDL_Event evenement;
     bool continuer = true;
     SDL_FRect cursor;
     int height = zone.h, weight = zone.w;
     int p_w, p_h;
     double percent1 = 1, percent2 = 1, taux = 1;

     while (continuer == true){

         if (zone.h != height || zone.x != weight){

              p_w = weight;
              p_h = height;

              if (zone.h <= zone.w){
                   weight = zone.h;
                   height = zone.w;
              }
              else {
                   weight = zone.w;
                   height = zone.h;
              }
              percent1 = (double)p_w/weight;
              percent2 = (double)p_h/height;
              if (percent1 < percent2){
                   taux = percent1;
              }
              else if (percent1 > percent2){
                   taux = percent2;
              }
              
         }

         SDL_SetRenderDrawColor(rendu, 8, 78, 180, 190);
         SDL_RenderClear(rendu);


         SDL_SetRenderDrawColor(rendu, 180, 180, 200, 255);
         SDL_RenderLine(rendu, 0, 0, weight, height);

         SDL_FRect button = {0, height - (279 * taux), 190 * taux, 80 * taux};
         SDL_SetRenderDrawColor(rendu, 250, 255, 200, 200);
         SDL_RenderFillRect(rendu, &button);

          while (SDL_PollEvent(&evenement)){
               if (evenement.type == SDL_EVENT_MOUSE_BUTTON_DOWN){
                    cursor.x = evenement.button.x - 10;
                    cursor.y = evenement.button.y - 10;
                    cursor.w = 25;
                    cursor.h = 25;

                    if (evenement.button.x >= 0 && evenement.button.y >= zone.h - 279 && evenement.button.x <= 190 && evenement.button.y <= zone.h - 199){
                         continuer = false;
                    }

               }
               if (evenement.type == SDL_EVENT_QUIT){
                    continuer = false;
               }
               
          }
          SDL_SetRenderDrawColor(rendu, 255, 68, 80, 190);
          SDL_RenderFillRect(rendu, &cursor);
          SDL_RenderPresent(rendu);
          SDL_GetDisplayUsableBounds(ecran, &zone);
          SDL_Delay(0);
     }

     SDL_Delay(1000);


     SDL_DestroyRenderer(rendu);
     SDL_DestroyWindow(fenetre);
     SDL_Quit();
     return 0;
}
