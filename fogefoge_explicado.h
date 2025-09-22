// Evita que o conteúdo do arquivo seja incluído mais de uma vez no mesmo projeto
#ifndef _FOGEFOGE_H_
#define _FOGEFOGE_H_

// Define as teclas utilizadas para mover o personagem no jogo
#define CIMA 'w'      // Tecla para mover para cima
#define BAIXO 's'     // Tecla para mover para baixo
#define DIREITA 'd'   // Tecla para mover para a direita
#define ESQUERDA 'a'  // Tecla para mover para a esquerda
#define BOMBA 'b'     // Tecla para soltar bomba ou pilula

// Função que move o personagem na direção passada (CIMA, BAIXO, DIREITA, ESQUERDA)
void move(char direcao);

// Retorna 1 se o jogo acabou (fim do jogo), ou 0 se ainda está em andamento
int acabou();

// Verifica se o caractere passado representa uma direção válida (w, a, s, d)
// Retorna 1 se for uma direção, 0 caso contrário
int ehdirecao(char direcao);

// Função que atualiza o movimento dos fantasmas no mapa
void fantasmas();

// Decide para onde o fantasma deve ir a partir de sua posição atual
// Parâmetros:
//   xatual, yatual: posição atual do fantasma
//   xdestino, ydestino: ponteiros para armazenar a próxima posição para onde o fantasma vai
// Retorna 1 se conseguiu determinar um destino válido, 0 caso contrário
int praondeofantasmavai(int xatual, int yatual, int* xdestino, int* ydestino);

// Inicia a explosão da pílula (bomba) na posição do jogador
void explodepilula();

// Função recursiva que realiza a explosão da pílula em uma direção específica
// Parâmetros:
//   x, y: posição inicial
//   somax, somay: direção da explosão (ex: 1,0 para direita; -1,0 para esquerda)
//   qtd: quantidade de casas que a explosão deve alcançar
void explodepilula2(int x, int y, int somax, int somay, int qtd);

// Fim do bloco de proteção contra múltiplas inclusões
#endif
