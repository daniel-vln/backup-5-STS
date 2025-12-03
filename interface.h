#ifndef INTERFACE_H
#define INTERFACE_H

#include <allegro5/allegro_font.h>
#include "structs.h"

// Desenha tudo na tela
void DesenharHUD(GameState* gs, int carta_sel, int inimigo_sel, ALLEGRO_FONT* fonte);

// Telas especiais
void DesenharVitoria(ALLEGRO_FONT* fonte);
void DesenharGameOver(ALLEGRO_FONT* fonte);
void DesenharTransicao(int combates_vencidos, ALLEGRO_FONT* fonte);

#endif