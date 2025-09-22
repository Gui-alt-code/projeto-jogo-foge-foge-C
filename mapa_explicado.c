#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mapa.h"  // Arquivo de cabeçalho com definições de MAPA, POSICAO, constantes, etc.

// Copia o conteúdo de um mapa para outro
void copiamapa(MAPA* destino, MAPA* origem) {
    destino->linhas = origem->linhas;
    destino->colunas = origem->colunas;

    // Aloca memória para o mapa destino
    alocamapa(destino);

    // Copia cada linha da matriz
    for(int i = 0; i < origem->linhas; i++) {
        strcpy(destino->matriz[i], origem->matriz[i]);
    }
}

// Move o personagem de uma posição para outra no mapa
void andanomapa(MAPA* m, int xorigem, int yorigem, int xdestino, int ydestino) {
    char personagem = m->matriz[xorigem][yorigem];

    // Coloca o personagem na nova posição
    m->matriz[xdestino][ydestino] = personagem;

    // Define a posição antiga como vazia
    m->matriz[xorigem][yorigem] = VAZIO;
}

// Verifica se a posição está dentro dos limites do mapa
int ehvalida(MAPA* m, int x, int y) {
    if(x >= m->linhas) 
        return 0;
    if(y >= m->colunas)
        return 0;

    return 1;    
}

// Verifica se a posição está vazia
int ehvazia(MAPA* m, int x, int y) {
    return m->matriz[x][y] == VAZIO;
}

// Encontra a posição de um caractere específico no mapa
int encontramapa(MAPA* m, POSICAO* p, char c) {
    for(int i = 0; i < m->linhas; i++) {
        for(int j = 0; j < m->colunas; j++) {
            if(m->matriz[i][j] == c) {
                // Armazena a posição encontrada
                p->x = i;
                p->y = j;
                return 1;
            }
        }
    }
    return 0;
}

// Verifica se a posição é uma parede
int ehparede(MAPA* m, int x, int y) {
    return m->matriz[x][y] == PAREDE_VERTICAL ||
           m->matriz[x][y] == PAREDE_HORIZONTAL;
}

// Verifica se existe o personagem na posição (x, y)
int ehpersonagem(MAPA* m, char personagem, int x, int y) {
    return m->matriz[x][y] == personagem;
}

// Verifica se o personagem pode andar para a posição (x, y)
int podeandar(MAPA* m, char personagem, int x, int y) {
    return 
        ehvalida(m, x, y) &&       // A posição está dentro dos limites?
        !ehparede(m, x, y) &&      // A posição não é uma parede?
        !ehpersonagem(m, personagem, x, y); // Não há outro personagem igual na posição?
}

// Libera a memória alocada para o mapa
void liberamapa(MAPA* m) {
    for(int i = 0; i < m->linhas; i++) {
        free(m->matriz[i]); // Libera cada linha da matriz
    }
    free(m->matriz); // Libera o vetor de ponteiros
}

// Aloca memória para o mapa de acordo com o número de linhas e colunas
void alocamapa(MAPA* m) {
    m->matriz = malloc(sizeof(char*) * m->linhas); // Aloca linhas
    for(int i = 0; i < m->linhas; i++) {
        m->matriz[i] = malloc(sizeof(char) * (m->colunas + 1)); // Aloca colunas (+1 para o '\0')
    }
}

// Lê o mapa de um arquivo chamado "mapas.txt"
void lemapa(MAPA* m) {
    FILE* f;
    f = fopen("mapas.txt", "r"); // Abre o arquivo para leitura

    if(f == 0) {
        printf("Erro na leitura do mapa\n");
        exit(1); // Encerra o programa se não conseguir abrir o arquivo
    }

    // Lê as dimensões do mapa
    fscanf(f, "%d %d", &(m->linhas), &(m->colunas));

    // Aloca a matriz com as dimensões lidas
    alocamapa(m);

    // Lê o conteúdo do mapa (assume 5 linhas fixas)
    for(int i = 0; i < 5; i++) {
        fscanf(f, "%s", m->matriz[i]);
    }   

    fclose(f); // Fecha o arquivo
}
