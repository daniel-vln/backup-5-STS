#include <stdio.h>
#include <stdlib.h>
#include "constants.h"
#include "utils.h"
#include "structs.h"

int calcular_efeito(int custo) {
    if (custo == 0) return 1 + (rand() % 5);
    if (custo == 1) return 5 + (rand() % 6); 
    if (custo == 2) return 10 + (rand() % 6);
    if (custo == 3) return 15 + (rand() % 16);
    return 0; 
}

void inicializa_baralho(GameState* gs) {
    int i = 0;
    int id_counter = 0;
    int custos_atk_fixos[] = {0, 1, 1, 1, 2, 3};
    int custos_def_fixos[] = {0, 1, 1, 1, 2, 3};

    // ATAQUE FIXAS
    for (int k = 0; k < 6; k++) {
        gs->baralho[i].tipo = ATAQUE;
        gs->baralho[i].custo = custos_atk_fixos[k];
        gs->baralho[i].valor = calcular_efeito(custos_atk_fixos[k]);
        gs->baralho[i].id = id_counter++;
        i++; 
    }

    // ATAQUE ALEATÓRIAS
    for (int k = 0; k < 4; k++) {
        int custo_sorteado = rand() % 4;
        gs->baralho[i].tipo = ATAQUE;
        gs->baralho[i].custo = custo_sorteado;
        gs->baralho[i].valor = calcular_efeito(custo_sorteado);
        gs->baralho[i].id = id_counter++;
        i++;
    }

    // DEFESA FIXAS
    for (int k = 0; k < 6; k++) {
        gs->baralho[i].tipo = DEFESA;
        gs->baralho[i].custo = custos_def_fixos[k];
        gs->baralho[i].valor = calcular_efeito(custos_def_fixos[k]);
        gs->baralho[i].id = id_counter++;
        i++;
    }

    // DEFESA ALEATÓRIAS
    for (int k = 0; k < 2; k++) {
        int custo_sorteado = rand() % 3;
        gs->baralho[i].tipo = DEFESA;
        gs->baralho[i].custo = custo_sorteado;
        gs->baralho[i].valor = calcular_efeito(custo_sorteado);
        gs->baralho[i].id = id_counter++;
        i++;
    }

    // CARTAS ESPECIAIS
    for (int k = 0; k < 2; k++) {
        gs->baralho[i].tipo = ESPECIAL;
        gs->baralho[i].custo = 0;
        gs->baralho[i].valor = 0;
        gs->baralho[i].id = id_counter++;
        i++;
    }

    gs->qtd_baralho = 20; 
}

void embaralhar_compra(GameState* gs) {
    for (int i = gs->qtd_compra - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Carta temp = gs->compra[i];
        gs->compra[i] = gs->compra[j];
        gs->compra[j] = temp;
    }
}

void comprar_cartas(GameState* gs, int qtd) {
    for (int i = 0; i < qtd; i++) {
        if (gs->qtd_mao >= 20) {
            printf("Mao cheia!\n");
            break;
        }

        if (gs->qtd_compra == 0) {
            if (gs->qtd_descarte == 0) {
                printf("Sem cartas!\n");
                break;
            }
            
            printf("Reciclando descarte...\n");
            for (int j = 0; j < gs->qtd_descarte; j++) {
                gs->compra[j] = gs->descarte[j];
            }
            gs->qtd_compra = gs->qtd_descarte;
            gs->qtd_descarte = 0;
            embaralhar_compra(gs);
        }

        gs->mao[gs->qtd_mao] = gs->compra[gs->qtd_compra - 1];
        gs->qtd_mao++;
        gs->qtd_compra--;
    }
}