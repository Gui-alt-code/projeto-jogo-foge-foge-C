// Evita que este arquivo seja incluído mais de uma vez
#ifndef _MAPA_H
#define _MAPA_H

// Definições dos símbolos usados no mapa
#define HEROI '@'                 // Representa o herói no jogo
#define VAZIO '.'                 // Espaço vazio no mapa
#define PAREDE_VERTICAL '|'       // Parede vertical
#define PAREDE_HORIZONTAL '-'     // Parede horizontal
#define FANTASMA 'F'              // Representa um fantasma
#define PILULA 'P'                // Representa uma pílula

// Estrutura que representa o mapa do jogo
struct mapa {
    char** matriz;               // Matriz de caracteres representando o mapa
    int linhas;                  // Número de linhas do mapa
    int colunas;                 // Número de colunas do mapa
};

// Tipo MAPA definido como struct mapa
typedef struct mapa MAPA;

// Estrutura que representa uma posição no mapa (coordenadas)
struct posicao {
    int x;                       // Linha (posição vertical)
    int y;                       // Coluna (posição horizontal)
};

// Tipo POSICAO definido como struct posicao
typedef struct posicao POSICAO;

// Libera a memória alocada para o mapa
void liberamapa(MAPA* m);

// Lê o mapa de um arquivo ou entrada e preenche a estrutura MAPA
void lemapa(MAPA* m);

// Aloca memória dinamicamente para a matriz do mapa
void alocamapa(MAPA* m);

// Encontra a posição de um caractere específico (ex: o herói) no mapa
// Retorna 1 se encontrar e preenche a posição, 0 caso contrário
int encontramapa(MAPA* m, POSICAO* p, char c);

// Verifica se uma posição (x, y) está dentro dos limites do mapa
int ehvalida(MAPA* m, int x, int y);

// Verifica se uma posição (x, y) está vazia (sem obstáculos ou personagens)
int ehvazia(MAPA* m, int x, int y);

// Move um elemento do mapa de uma posição de origem para uma de destino
void andanomapa(MAPA* m, int xorigem, int yorigem, int xdestino, int ydestino);

// Copia um mapa inteiro de origem para destino
void copiamapa(MAPA* destino, MAPA* origem);

// Verifica se um personagem pode se mover para a posição (x, y)
// Considera se a posição é válida e se não está ocupada por algo que bloqueia o movimento
int podeandar(MAPA* m, char personagem, int x, int y);

// Verifica se a posição (x, y) contém uma parede
int ehparede(MAPA* m, int x, int y);

// Verifica se um determinado personagem está na posição (x, y)
int ehpersonagem(MAPA* m, char personagem, int x, int y);

// Fim da proteção contra inclusões múltiplas
#endif
