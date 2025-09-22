#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "fogefoge.h" // Funções relacionadas ao jogo principal
#include "mapa.h"     // Funções e estruturas do mapa
#include "ui.h"       // Funções para interface (como imprimir o mapa)

// Estrutura do mapa do jogo
MAPA m;
// Posição atual do herói
POSICAO heroi;
// Flag que indica se o herói tem uma pílula
int tempilula = 0;

/*
Função que escolhe aleatoriamente para onde o fantasma vai se mover.
Recebe a posição atual do fantasma (xatual, yatual) e retorna a nova posição (xdestino, ydestino).
Tenta até 10 vezes encontrar uma posição válida.
*/
int praondeofantasmavai(int xatual, int yatual, int* xdestino, int* ydestino) {
    int opcoes[4][2] = {
        { xatual   , yatual+1 }, // direita
        { xatual+1 , yatual   }, // baixo
        { xatual   , yatual-1 }, // esquerda
        { xatual-1 , yatual   }  // cima
    };
    
    for(int i = 0; i < 10; i++) {
        int posicao = rand() % 4; // Escolhe aleatoriamente uma direção

        if(podeandar(&m, FANTASMA, opcoes[posicao][0], opcoes[posicao][1])) {
            *xdestino = opcoes[posicao][0];
            *ydestino = opcoes[posicao][1];

            return 1; // Achou posição válida
        }
    }

    return 0; // Não achou posição válida
}

/*
Função que move todos os fantasmas no mapa.
Cria uma cópia do mapa para evitar conflitos ao mover múltiplos fantasmas.
*/
void fantasmas() {
    MAPA copia;
    copiamapa(&copia, &m);

    for(int i = 0; i < m.linhas; i++) {
        for(int j = 0; j < m.colunas; j++) {
            if(copia.matriz[i][j] == FANTASMA) {
                int xdestino;
                int ydestino;

                int encontrou = praondeofantasmavai(i, j, &xdestino, &ydestino);

                if(encontrou) {
                    andanomapa(&m, i, j, xdestino, ydestino);
                }
            }
        }
    }

    liberamapa(&copia); // Libera memória da cópia
}

/*
Função que verifica se o jogo acabou.
Retorna 1 se o herói perdeu (foi eliminado) ou ganhou (eliminou todos os fantasmas).
*/
int acabou() {
    POSICAO pos;

    int perdeu = !encontramapa(&m, &pos, HEROI);     // Herói foi eliminado
    int ganhou = !encontramapa(&m, &pos, FANTASMA);  // Todos os fantasmas foram eliminados

    return ganhou || perdeu;		
}

/*
Verifica se a tecla digitada é uma direção válida: w (cima), s (baixo), a (esquerda), d (direita).
*/
int ehdirecao(char direcao) {
    return
        direcao == 'a' || 
        direcao == 'w' ||
        direcao == 's' ||
        direcao == 'd';
}

/*
Função que move o herói de acordo com a direção pressionada.
Se o herói encontrar uma pílula, marca que ele agora tem uma.
*/
void move(char direcao) {
    int x;
    int y;
    
    if(!ehdirecao(direcao)) 
        return; // Ignora teclas inválidas
    
    int proximox = heroi.x;
    int proximoy = heroi.y;

    // Define a nova posição com base na direção
    switch (direcao)
    {
    case ESQUERDA:
        proximoy--;
        break;

    case CIMA:
        proximox--;
        break;

    case BAIXO:
        proximox++;
        break;
    
    case DIREITA:
        proximoy++;
        break;
    }

    // Verifica se pode andar para a nova posição
    if(!podeandar(&m, HEROI, proximox, proximoy))
        return;

    // Se tiver uma pílula na nova posição, coleta
	if(ehpersonagem(&m, PILULA, proximox, proximoy)) {
		tempilula = 1;
	}
    
    // Move o herói para a nova posição
    andanomapa(&m, heroi.x, heroi.y, proximox, proximoy);
    heroi.x = proximox;
    heroi.y = proximoy;
}

/*
Função que aciona a explosão da pílula em 4 direções a partir da posição do herói.
Só explode se o herói tiver uma pílula.
*/
void explodepilula() {

    if(!tempilula) return;

    // Explode em 4 direções: direita, esquerda, baixo, cima
    explodepilula2(heroi.x, heroi.y, 0, 1, 3);
    explodepilula2(heroi.x, heroi.y, 0, -1, 3);
    explodepilula2(heroi.x, heroi.y, 1, 0, 3);
    explodepilula2(heroi.x, heroi.y, -1, 0, 3);

    tempilula = 0; // Gasta a pílula
}

/*
Função recursiva que aplica a explosão da pílula em linha reta.
- x, y: posição inicial
- somax, somay: direção da explosão
- qtd: quantidade de casas a percorrer
*/
void explodepilula2(int x, int y, int somax, int somay, int qtd) {

    if(qtd == 0) return;

    int novox = x + somax;
    int novoy = y + somay;

    if(!ehvalida(&m, novox, novoy)) return;    // Fora do mapa
    if(ehparede(&m, novox, novoy)) return;     // Não explode parede

	m.matriz[novox][novoy] = VAZIO; // Remove o que tiver na posição
    explodepilula2(novox, novoy, somax, somay, qtd - 1); // Chama para próxima casa
}

/*
Função principal do jogo. Executa o loop principal e chama as funções conforme o comando do jogador.
*/
int main() {
	srand(time(0)); // Inicializa gerador de números aleatórios

    lemapa(&m); // Lê o mapa do jogo
    encontramapa(&m, &heroi, HEROI); // Encontra a posição inicial do herói

    do {
        // Mostra se o herói tem uma pílula
	    printf("Tem pílula: %s\n", (tempilula ? "SIM" : "NÃO"));
        imprimemapa(&m); // Imprime o mapa na tela

        char comando;
        scanf(" %c", &comando); // Lê comando do jogador

        move(comando); // Move o herói

        // Se apertar a tecla da bomba, explode a pílula
	    if(comando == BOMBA) 
            explodepilula();

        fantasmas(); // Move os fantasmas

    } while (!acabou()); // Repete até o jogo acabar

    liberamapa(&m); // Libera a memória do mapa
}
