#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <stdio.h>
#include "structs.h"

/* ===== CORES ===== */
#define COR_FUNDO al_map_rgb(40, 40, 50)
#define COR_TEXTO al_map_rgb(255, 255, 255)
#define COR_ATAQUE al_map_rgb(200, 50, 50)
#define COR_DEFESA al_map_rgb(50, 100, 200)
#define COR_ESPECIAL al_map_rgb(150, 50, 200)

/* ===== DESENHAR CARTA ===== */
void DesenharCarta(Carta* carta, int x, int y, int selecionada, ALLEGRO_FONT* fonte) {
    // Se selecionada, sobe um pouco
    if (selecionada) y -= 20;
    
    // Escolhe cor baseada no tipo
    ALLEGRO_COLOR cor;
    if (carta->tipo == ATAQUE) cor = COR_ATAQUE;
    else if (carta->tipo == DEFESA) cor = COR_DEFESA;
    else cor = COR_ESPECIAL;
    
    // Desenha retângulo da carta
    al_draw_filled_rectangle(x, y, x + 80, y + 120, cor);
    al_draw_rectangle(x, y, x + 80, y + 120, COR_TEXTO, 2);
    
    // Mostra custo e valor
    char texto[20];
    sprintf(texto, "Custo: %d", carta->custo);
    al_draw_text(fonte, COR_TEXTO, x + 40, y + 30, ALLEGRO_ALIGN_CENTER, texto);
    
    if (carta->tipo != ESPECIAL) {
        sprintf(texto, "Valor: %d", carta->valor);
        al_draw_text(fonte, COR_TEXTO, x + 40, y + 70, ALLEGRO_ALIGN_CENTER, texto);
    } else {
        al_draw_text(fonte, COR_TEXTO, x + 40, y + 70, ALLEGRO_ALIGN_CENTER, "REFILL");
    }
}

/* ===== DESENHAR MÃO ===== */
void DesenharMao(GameState* gs, int carta_selecionada, ALLEGRO_FONT* fonte) {
    int x_inicial = 300;
    int y = 900;
    
    for (int i = 0; i < gs->qtd_mao; i++) {
        int x = x_inicial + (i * 90);
        DesenharCarta(&gs->mao[i], x, y, (i == carta_selecionada), fonte);
    }
}

/* ===== DESENHAR PILHAS ===== */
void DesenharPilhas(GameState* gs, ALLEGRO_FONT* fonte) {
    char texto[20];
    
    // Pilha de compra
    al_draw_filled_rectangle(50, 900, 130, 1020, al_map_rgb(100, 100, 150));
    al_draw_rectangle(50, 900, 130, 1020, COR_TEXTO, 2);
    al_draw_text(fonte, COR_TEXTO, 90, 930, ALLEGRO_ALIGN_CENTER, "COMPRA");
    sprintf(texto, "%d", gs->qtd_compra);
    al_draw_text(fonte, COR_TEXTO, 90, 970, ALLEGRO_ALIGN_CENTER, texto);
    
    // Pilha de descarte
    al_draw_filled_rectangle(150, 900, 230, 1020, al_map_rgb(150, 100, 100));
    al_draw_rectangle(150, 900, 230, 1020, COR_TEXTO, 2);
    al_draw_text(fonte, COR_TEXTO, 190, 930, ALLEGRO_ALIGN_CENTER, "DESC");
    sprintf(texto, "%d", gs->qtd_descarte);
    al_draw_text(fonte, COR_TEXTO, 190, 970, ALLEGRO_ALIGN_CENTER, texto);
}

/* ===== DESENHAR JOGADOR COM BARRA DE VIDA PROPORCIONAL ===== */
void DesenharJogador(GameState* gs, ALLEGRO_FONT* fonte) {
    char texto[30];
    
    // Círculo do jogador
    al_draw_filled_circle(250, 400, 80, al_map_rgb(100, 150, 255));
    al_draw_circle(250, 400, 80, COR_TEXTO, 3);
    
    // BARRA DE VIDA PROPORCIONAL
    int largura_max = 160; // Largura máxima da barra
    int largura_atual = (gs->hp_jogador * largura_max) / 100;
    int x_barra = 170;
    int y_barra = 495;
    int altura_barra = 20;
    
    // Fundo da barra (cinza escuro)
    al_draw_filled_rectangle(x_barra, y_barra, x_barra + largura_max, y_barra + altura_barra, 
                              al_map_rgb(50, 50, 50));
    
    // Barra de vida proporcional (verde ou vermelho)
    ALLEGRO_COLOR cor_vida = (gs->hp_jogador > 30) ? al_map_rgb(0, 200, 0) : al_map_rgb(200, 0, 0);
    if (largura_atual > 0) {
        al_draw_filled_rectangle(x_barra, y_barra, x_barra + largura_atual, y_barra + altura_barra, 
                                  cor_vida);
    }
    
    // Contorno da barra
    al_draw_rectangle(x_barra, y_barra, x_barra + largura_max, y_barra + altura_barra, 
                      COR_TEXTO, 2);
    
    // Texto da vida centralizado na barra
    sprintf(texto, "%d/100", gs->hp_jogador);
    al_draw_text(fonte, COR_TEXTO, x_barra + largura_max/2, y_barra + 2, 
                 ALLEGRO_ALIGN_CENTER, texto);
    
    // Escudo (se tiver)
    if (gs->escudo_jogador > 0) {
        sprintf(texto, "ESCUDO: %d", gs->escudo_jogador);
        al_draw_text(fonte, al_map_rgb(100, 200, 255), 250, 525, ALLEGRO_ALIGN_CENTER, texto);
    }
}

/* ===== DESENHAR INIMIGO COM BARRA DE VIDA PROPORCIONAL ===== */
void DesenharInimigo(Inimigo* inimigo, int x, int y, int selecionado, ALLEGRO_FONT* fonte) {
    if (!inimigo->vivo) return;
    
    char texto[30];
    
    // Se selecionado, sobe um pouco
    if (selecionado) y -= 15;
    
    // Círculo (vermelho=forte, marrom=fraco)
    ALLEGRO_COLOR cor = (inimigo->tipo == 2) ? al_map_rgb(200, 50, 50) : al_map_rgb(150, 100, 50);
    int raio = (inimigo->tipo == 2) ? 100 : 70;
    
    al_draw_filled_circle(x, y, raio, cor);
    al_draw_circle(x, y, raio, selecionado ? al_map_rgb(255, 255, 0) : COR_TEXTO, 3);
    
    // BARRA DE VIDA PROPORCIONAL
    int largura_max = (inimigo->tipo == 2) ? 180 : 120; // Maior para inimigos fortes
    int largura_atual = (inimigo->hp_atual * largura_max) / inimigo->hp_max;
    int x_barra = x - largura_max/2;
    int y_barra = y + raio + 15;
    int altura_barra = 18;
    
    // Fundo da barra
    al_draw_filled_rectangle(x_barra, y_barra, x_barra + largura_max, y_barra + altura_barra,
                              al_map_rgb(50, 50, 50));
    
    // Barra de vida proporcional
    ALLEGRO_COLOR cor_vida = (inimigo->hp_atual > inimigo->hp_max/3) ? 
                              al_map_rgb(200, 0, 0) : al_map_rgb(150, 0, 0);
    if (largura_atual > 0) {
        al_draw_filled_rectangle(x_barra, y_barra, x_barra + largura_atual, y_barra + altura_barra,
                                  cor_vida);
    }
    
    // Contorno da barra
    al_draw_rectangle(x_barra, y_barra, x_barra + largura_max, y_barra + altura_barra,
                      COR_TEXTO, 2);
    
    // Texto da vida
    sprintf(texto, "%d/%d", inimigo->hp_atual, inimigo->hp_max);
    al_draw_text(fonte, COR_TEXTO, x, y_barra + 1, ALLEGRO_ALIGN_CENTER, texto);
    
    // Escudo
    if (inimigo->escudo > 0) {
        sprintf(texto, "ESC: %d", inimigo->escudo);
        al_draw_text(fonte, al_map_rgb(100, 200, 255), x, y_barra + 25, ALLEGRO_ALIGN_CENTER, texto);
    }
    
    // Próxima ação
    if (inimigo->qtd_acoes > 0) {
        Carta* acao = &inimigo->acoes[inimigo->proxima_acao];
        ALLEGRO_COLOR cor_acao = (acao->tipo == ATAQUE) ? COR_ATAQUE : COR_DEFESA;
        
        al_draw_filled_rectangle(x - 40, y - raio - 50, x + 40, y - raio - 10, cor_acao);
        sprintf(texto, "%d", acao->valor);
        al_draw_text(fonte, COR_TEXTO, x, y - raio - 40, ALLEGRO_ALIGN_CENTER, texto);
    }
}

/* ===== DESENHAR ENERGIA ===== */
void DesenharEnergia(GameState* gs, ALLEGRO_FONT* fonte) {
    al_draw_text(fonte, COR_TEXTO, 100, 50, ALLEGRO_ALIGN_CENTER, "ENERGIA");
    
    for (int i = 0; i < 3; i++) {
        int x = 40 + (i * 40);
        ALLEGRO_COLOR cor = (i < gs->energia_jogador) ? al_map_rgb(255, 200, 0) : al_map_rgb(80, 80, 80);
        al_draw_filled_circle(x, 100, 15, cor);
        al_draw_circle(x, 100, 15, COR_TEXTO, 2);
    }
}

/* ===== FUNÇÃO PRINCIPAL ===== */
void DesenharHUD(GameState* gs, int carta_sel, int inimigo_sel, ALLEGRO_FONT* fonte) {
    al_clear_to_color(COR_FUNDO);
    
    DesenharJogador(gs, fonte);
    DesenharInimigo(&gs->inimigos[0], 1400, 400, (inimigo_sel == 0), fonte);
    DesenharInimigo(&gs->inimigos[1], 1650, 400, (inimigo_sel == 1), fonte);
    DesenharEnergia(gs, fonte);
    DesenharPilhas(gs, fonte);
    DesenharMao(gs, carta_sel, fonte);
    
    // Instruções
    al_draw_text(fonte, COR_TEXTO, 1700, 20, ALLEGRO_ALIGN_LEFT, "Q-Sair ESC-Turno");
}

/* ===== TELA DE VITÓRIA ===== */
void DesenharVitoria(ALLEGRO_FONT* fonte) {
    al_clear_to_color(al_map_rgb(0, 100, 0));
    al_draw_text(fonte, COR_TEXTO, 960, 400, ALLEGRO_ALIGN_CENTER, "=== VITORIA! ===");
    al_draw_text(fonte, COR_TEXTO, 960, 450, ALLEGRO_ALIGN_CENTER, "Voce venceu 10 combates!");
    al_draw_text(fonte, COR_TEXTO, 960, 500, ALLEGRO_ALIGN_CENTER, "Pressione Q para sair");
}

/* ===== TELA DE GAME OVER ===== */
void DesenharGameOver(ALLEGRO_FONT* fonte) {
    al_clear_to_color(al_map_rgb(100, 0, 0));
    al_draw_text(fonte, COR_TEXTO, 960, 400, ALLEGRO_ALIGN_CENTER, "=== GAME OVER ===");
    al_draw_text(fonte, COR_TEXTO, 960, 450, ALLEGRO_ALIGN_CENTER, "Sua vida chegou a zero!");
    al_draw_text(fonte, COR_TEXTO, 960, 500, ALLEGRO_ALIGN_CENTER, "Pressione Q para sair");
}

/* ===== TELA DE TRANSIÇÃO ===== */
void DesenharTransicao(int combates_vencidos, ALLEGRO_FONT* fonte) {
    al_clear_to_color(al_map_rgb(50, 50, 100));
    char texto[50];
    sprintf(texto, "Combate %d vencido!", combates_vencidos);
    al_draw_text(fonte, COR_TEXTO, 960, 400, ALLEGRO_ALIGN_CENTER, texto);
    al_draw_text(fonte, COR_TEXTO, 960, 450, ALLEGRO_ALIGN_CENTER, "Pressione ENTER para continuar");
}