#include <stdio.h>
#include <stdlib.h>
#include "structs.h"
#include "baralho.h"

void criar_acoes_inimigo(Inimigo* inimigo) {
    if (inimigo->tipo == 1) { // FRACO
        // 1 ou 2 ações
        inimigo->qtd_acoes = 1 + (rand() % 2);
        
        // Primeira ação (sempre ataque, conforme enunciado)
        inimigo->acoes[0].tipo = ATAQUE;
        int custo0 = rand() % 2; // Custo 0 ou 1
        inimigo->acoes[0].valor = calcular_efeito(custo0);
        
        // Segunda ação (se tiver)
        if (inimigo->qtd_acoes == 2) {
            inimigo->acoes[1].tipo = (rand() % 2) ? ATAQUE : DEFESA;
            int custo1 = rand() % 2; // Custo 0 ou 1
            inimigo->acoes[1].valor = calcular_efeito(custo1);
        }
        
    } else { // FORTE
        // 2 ou 3 ações
        inimigo->qtd_acoes = 2 + (rand() % 2);
        
        int acoes_custo1 = 0; // Contador para garantir no máximo 1 de custo 1
        
        for (int i = 0; i < inimigo->qtd_acoes; i++) {
            // Garantir pelo menos uma ação de ataque
            if (i == 0) {
                inimigo->acoes[i].tipo = ATAQUE;
            } else {
                inimigo->acoes[i].tipo = (rand() % 2) ? ATAQUE : DEFESA;
            }
            
            // Definir custo (1, 2 ou 3), mas no máximo uma de custo 1
            int custo;
            if (acoes_custo1 == 0 && (rand() % 3) == 0) {
                custo = 1;
                acoes_custo1++;
            } else {
                custo = 2 + (rand() % 2); // 2 ou 3
            }
            
            inimigo->acoes[i].valor = calcular_efeito(custo);
        }
    }
    inimigo->proxima_acao = 0;
}

void inicializa_inimigos(GameState* gs) {
    int tem_forte = (rand() % 100) < 5; // 5% de chance
    
    // Inimigo 1 (sempre fraco)
    gs->inimigos[0].id = 0;
    gs->inimigos[0].tipo = 1;
    gs->inimigos[0].hp_max = 10 + (rand() % 21);
    gs->inimigos[0].hp_atual = gs->inimigos[0].hp_max;
    gs->inimigos[0].escudo = 0;
    gs->inimigos[0].vivo = 1;
    criar_acoes_inimigo(&gs->inimigos[0]);
    
    // Inimigo 2
    gs->inimigos[1].id = 1;
    gs->inimigos[1].tipo = tem_forte ? 2 : 1;
    gs->inimigos[1].hp_max = tem_forte ? (40 + rand() % 61) : (10 + rand() % 21);
    gs->inimigos[1].hp_atual = gs->inimigos[1].hp_max;
    gs->inimigos[1].escudo = 0;
    gs->inimigos[1].vivo = 1;
    criar_acoes_inimigo(&gs->inimigos[1]);
}

void setup_inicial(GameState* gs) {
    // Cria baralho
    inicializa_baralho(gs);
    
    // Jogador
    gs->hp_jogador = 100;
    gs->energia_jogador = 3;
    gs->escudo_jogador = 0;
    gs->qtd_mao = 0;
    gs->qtd_descarte = 0;
    
    // Copia baralho para pilha de compra
    for(int i = 0; i < gs->qtd_baralho; i++) {
        gs->compra[i] = gs->baralho[i];
    }
    gs->qtd_compra = gs->qtd_baralho;
    
    // Inimigos
    inicializa_inimigos(gs);
}
