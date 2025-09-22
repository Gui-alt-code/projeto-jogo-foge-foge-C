// Verifica se o cabeçalho já foi incluído anteriormente.
// Se não foi, define a macro _UI_H_ para evitar inclusões múltiplas.
#ifndef _UI_H_
#define _UI_H_

// Inclui o cabeçalho que define a estrutura do mapa (provavelmente MAPA e suas funções).
#include "mapa.h"

// Declaração da função que imprime o mapa inteiro na tela.
// Recebe como parâmetro um ponteiro para uma estrutura do tipo MAPA.
void imprimemapa(MAPA* m);

// Declaração da função que imprime uma parte de um desenho (como um personagem, inimigo ou objeto).
// Recebe uma matriz de caracteres representando o desenho (4 linhas por 7 colunas)
// e um número inteiro indicando qual parte (linha) do desenho será impressa.
void imprimeparte(char desenho[4][7], int parte);

// Fim da proteção contra múltiplas inclusões do cabeçalho.
#endif
