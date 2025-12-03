#include "renderer.h"
#include "interface.h"
#include <allegro5/allegro_primitives.h>
#include "constants.h"
#include "utils.h"

void FillRenderer(Renderer* renderer) {
  al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
  al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
  al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

  renderer->display = al_create_display(DISPLAY_WIDTH, DISPLAY_HEIGHT);
  must_init(renderer->display, "display");

  renderer->display_buffer = al_create_bitmap(DISPLAY_BUFFER_WIDTH, DISPLAY_BUFFER_HEIGHT);
  must_init(renderer->display_buffer, "display buffer");

  renderer->font = al_create_builtin_font();
  must_init(renderer->font, "font");
  
  renderer->game_state = NULL;
  renderer->carta_selecionada = -1;
  renderer->inimigo_selecionado = -1;
  renderer->estado_jogo = 0;
  renderer->combates_vencidos = 0;
}

void Render(Renderer* renderer) {
  al_set_target_bitmap(renderer->display_buffer);
  
  if (renderer->estado_jogo == 2) {
    DesenharVitoria(renderer->font);
  } else if (renderer->estado_jogo == 3) {
    DesenharGameOver(renderer->font);
  } else if (renderer->estado_jogo == 1) {
    DesenharTransicao(renderer->combates_vencidos, renderer->font);
  } else if (renderer->game_state != NULL) {
    DesenharHUD(renderer->game_state, 
                renderer->carta_selecionada, 
                renderer->inimigo_selecionado, 
                renderer->font);
  } else {
    al_clear_to_color(al_map_rgb(0, 0, 0));
  }
  
  al_set_target_backbuffer(renderer->display);
  al_draw_scaled_bitmap(renderer->display_buffer, 0, 0, DISPLAY_BUFFER_WIDTH,
                        DISPLAY_BUFFER_HEIGHT, 0, 0, DISPLAY_WIDTH,
                        DISPLAY_HEIGHT, 0);
  al_flip_display();
}

void ClearRenderer(Renderer* renderer) {
  al_destroy_display(renderer->display);
  al_destroy_bitmap(renderer->display_buffer);
  al_destroy_font(renderer->font);
}