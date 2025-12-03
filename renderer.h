#ifndef _RENDERER_H_
#define _RENDERER_H_

#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include "structs.h"

typedef struct {
  ALLEGRO_DISPLAY* display;
  ALLEGRO_BITMAP* display_buffer;
  ALLEGRO_FONT* font;
  
  GameState* game_state;
  int carta_selecionada;
  int inimigo_selecionado;
  
  int estado_jogo; // 0=jogando, 1=transicao, 2=vitoria, 3=game_over
  int combates_vencidos;
  
} Renderer;

void FillRenderer(Renderer* renderer);
void Render(Renderer* renderer);
void ClearRenderer(Renderer* renderer);

#endif