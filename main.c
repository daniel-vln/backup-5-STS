#include <allegro5/allegro5.h>
#include <allegro5/allegro_primitives.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "constants.h"
#include "renderer.h"
#include "utils.h"
#include "structs.h"
#include "baralho.h"
#include "gamestate.h"
#include "interface.h"

int main() { 
    srand(time(NULL));

    must_init(al_init(), "allegro");
    must_init(al_init_primitives_addon(), "primitives");
    must_init(al_install_keyboard(), "keyboard");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "queue");

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_timer_event_source(timer));
    
    unsigned char key[ALLEGRO_KEY_MAX];
    ClearKeyboardKeys(key);
    ALLEGRO_EVENT event;

    Renderer renderer;
    FillRenderer(&renderer);
    al_register_event_source(queue, al_get_display_event_source(renderer.display));

    // Inicializar jogo
    GameState gs;
    setup_inicial(&gs);
    embaralhar_compra(&gs);
    comprar_cartas(&gs, 5);
    
    renderer.game_state = &gs;
    renderer.carta_selecionada = 0;
    renderer.inimigo_selecionado = 0;
    renderer.estado_jogo = 0;
    renderer.combates_vencidos = 0;
    
    int modo = 0; // 0=seleciona carta, 1=seleciona inimigo
    int combates_vencidos = 0;
    int vitoria = 0;
    int game_over = 0;

    al_start_timer(timer);
    
    while (1) {
        al_wait_for_event(queue, &event);
        int sair = 0, redraw = 0;

        if (event.type == ALLEGRO_EVENT_TIMER) {
            redraw = 1;
            
            // SAIR
            if (key[ALLEGRO_KEY_Q]) sair = 1;
            
            // Verifica game over
            if (gs.hp_jogador <= 0 && !game_over) {
                game_over = 1;
                renderer.estado_jogo = 3; // Tela de game over
                printf("\n=== GAME OVER! Sua vida chegou a zero! ===\n");
            }
            
            // Verifica se venceu o combate atual (SÓ UMA VEZ)
            if (renderer.estado_jogo == 0 && !vitoria && !game_over && 
                !gs.inimigos[0].vivo && !gs.inimigos[1].vivo) {
                
                combates_vencidos++;
                renderer.combates_vencidos = combates_vencidos;
                printf("\n=== Combate %d vencido! ===\n", combates_vencidos);
                
                if (combates_vencidos >= 10) {
                    vitoria = 1;
                    renderer.estado_jogo = 2; // Tela de vitória
                    printf("=== PARABENS! Voce venceu o jogo! ===\n");
                } else {
                    renderer.estado_jogo = 1; // Tela de transição
                }
            }
            
            // Se está na tela de transição, espera ENTER
            if (renderer.estado_jogo == 1) {
                if (key[ALLEGRO_KEY_ENTER] & GAME_KEY_SEEN) {
                    // Próximo combate
                    inicializa_inimigos(&gs);
                    
                    gs.qtd_mao = 0;
                    gs.qtd_descarte = 0;
                    gs.qtd_compra = 0;
                    
                    for(int i = 0; i < gs.qtd_baralho; i++) {
                        gs.compra[i] = gs.baralho[i];
                    }
                    gs.qtd_compra = gs.qtd_baralho;
                    
                    // CORREÇÃO: Embaralhar antes de comprar (conforme enunciado)
                    embaralhar_compra(&gs);
                    comprar_cartas(&gs, 5);
                    
                    gs.energia_jogador = 3;
                    gs.escudo_jogador = 0;
                    
                    renderer.carta_selecionada = 0;
                    renderer.inimigo_selecionado = 0;
                    renderer.estado_jogo = 0; // Volta ao jogo
                    modo = 0;
                }
                
                for (int i = 0; i < ALLEGRO_KEY_MAX; i++) {
                    key[i] &= ~GAME_KEY_SEEN;
                }
                continue;
            }
            
            // Se game over ou vitória, só pode sair
            if (game_over || vitoria) {
                for (int i = 0; i < ALLEGRO_KEY_MAX; i++) {
                    key[i] &= ~GAME_KEY_SEEN;
                }
                continue;
            }
            
            // DEBUG - Matar inimigos
            if (key[ALLEGRO_KEY_SPACE] & GAME_KEY_SEEN) {
                gs.inimigos[0].hp_atual = 0;
                gs.inimigos[0].vivo = 0;
                gs.inimigos[1].hp_atual = 0;
                gs.inimigos[1].vivo = 0;
            }
            
            // DEBUG - Reduzir vida do jogador para 1
            if (key[ALLEGRO_KEY_X] & GAME_KEY_SEEN) {
                gs.hp_jogador = 1;
            }
            
            // FIM DE TURNO
            if (key[ALLEGRO_KEY_ESCAPE] & GAME_KEY_SEEN) {
                // Descarta mão
                for (int i = 0; i < gs.qtd_mao; i++) {
                    gs.descarte[gs.qtd_descarte++] = gs.mao[i];
                }
                gs.qtd_mao = 0;
                
                // Inimigos atacam
                for (int i = 0; i < 2; i++) {
                    if (gs.inimigos[i].vivo && gs.inimigos[i].qtd_acoes > 0) {
                        Carta* acao = &gs.inimigos[i].acoes[gs.inimigos[i].proxima_acao];
                        
                        if (acao->tipo == ATAQUE) {
                            int dano = acao->valor;
                            if (gs.escudo_jogador > 0) {
                                int d = (dano > gs.escudo_jogador) ? gs.escudo_jogador : dano;
                                gs.escudo_jogador -= d;
                                dano -= d;
                            }
                            gs.hp_jogador -= dano;
                        } else {
                            gs.inimigos[i].escudo += acao->valor;
                        }
                        
                        gs.inimigos[i].proxima_acao = (gs.inimigos[i].proxima_acao + 1) % gs.inimigos[i].qtd_acoes;
                    }
                }
                
                // Novo turno
                gs.energia_jogador = 3;
                gs.escudo_jogador = 0;
                gs.inimigos[0].escudo = 0;
                gs.inimigos[1].escudo = 0;
                comprar_cartas(&gs, 5);
            }
            
            // NAVEGAÇÃO
            if (modo == 0) { // Selecionando carta
                if (key[ALLEGRO_KEY_LEFT] & GAME_KEY_SEEN) {
                    if (renderer.carta_selecionada > 0) renderer.carta_selecionada--;
                }
                if (key[ALLEGRO_KEY_RIGHT] & GAME_KEY_SEEN) {
                    if (renderer.carta_selecionada < gs.qtd_mao - 1) renderer.carta_selecionada++;
                }
                
                // ENTER - Jogar carta
                if (key[ALLEGRO_KEY_ENTER] & GAME_KEY_SEEN && gs.qtd_mao > 0) {
                    Carta* c = &gs.mao[renderer.carta_selecionada];
                    
                    if (gs.energia_jogador >= c->custo) {
                        if (c->tipo == ATAQUE) {
                            modo = 1; // Vai selecionar inimigo
                        } else if (c->tipo == DEFESA) {
                            gs.escudo_jogador += c->valor;
                            gs.energia_jogador -= c->custo;
                            gs.descarte[gs.qtd_descarte++] = *c;
                            // Remove carta da mão
                            for (int i = renderer.carta_selecionada; i < gs.qtd_mao - 1; i++) {
                                gs.mao[i] = gs.mao[i + 1];
                            }
                            gs.qtd_mao--;
                            if (renderer.carta_selecionada >= gs.qtd_mao && gs.qtd_mao > 0) {
                                renderer.carta_selecionada = gs.qtd_mao - 1;
                            }
                        } else { // ESPECIAL
                            for (int i = 0; i < gs.qtd_mao; i++) {
                                gs.descarte[gs.qtd_descarte++] = gs.mao[i];
                            }
                            gs.qtd_mao = 0;
                            comprar_cartas(&gs, 5);
                            renderer.carta_selecionada = 0;
                        }
                    }
                }
                
            } else { // Selecionando inimigo
                if (key[ALLEGRO_KEY_LEFT] & GAME_KEY_SEEN) {
                    renderer.inimigo_selecionado = 0;
                }
                if (key[ALLEGRO_KEY_RIGHT] & GAME_KEY_SEEN) {
                    renderer.inimigo_selecionado = 1;
                }
                
                // ENTER - Atacar
                if (key[ALLEGRO_KEY_ENTER] & GAME_KEY_SEEN) {
                    if (gs.inimigos[renderer.inimigo_selecionado].vivo) {
                        Carta* c = &gs.mao[renderer.carta_selecionada];
                        Inimigo* alvo = &gs.inimigos[renderer.inimigo_selecionado];
                        
                        int dano = c->valor;
                        if (alvo->escudo > 0) {
                            int d = (dano > alvo->escudo) ? alvo->escudo : dano;
                            alvo->escudo -= d;
                            dano -= d;
                        }
                        alvo->hp_atual -= dano;
                        if (alvo->hp_atual <= 0) {
                            alvo->hp_atual = 0;
                            alvo->vivo = 0;
                        }
                        
                        gs.energia_jogador -= c->custo;
                        gs.descarte[gs.qtd_descarte++] = *c;
                        
                        // Remove carta
                        for (int i = renderer.carta_selecionada; i < gs.qtd_mao - 1; i++) {
                            gs.mao[i] = gs.mao[i + 1];
                        }
                        gs.qtd_mao--;
                        if (renderer.carta_selecionada >= gs.qtd_mao && gs.qtd_mao > 0) {
                            renderer.carta_selecionada = gs.qtd_mao - 1;
                        }
                        
                        modo = 0; // Volta a selecionar carta
                    }
                }
            }

            for (int i = 0; i < ALLEGRO_KEY_MAX; i++) {
                key[i] &= ~GAME_KEY_SEEN;
            }
        }
        else if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
            key[event.keyboard.keycode] = GAME_KEY_SEEN | GAME_KEY_DOWN;
        }
        else if (event.type == ALLEGRO_EVENT_KEY_UP) {
            key[event.keyboard.keycode] &= ~GAME_KEY_DOWN;
        }
        else if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            sair = 1;
        }
        
        if (sair) break;
        
        if (redraw) {
            Render(&renderer);
        }
    }
    
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);
    ClearRenderer(&renderer);
    
    return 0;
}