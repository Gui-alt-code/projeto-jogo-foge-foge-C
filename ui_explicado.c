#include <stdio.h>
#include <stdlib.h>
#include "ui.h"      // Arquivo de cabeçalho com funções e definições relacionadas à interface
#include "mapa.h"    // Arquivo de cabeçalho com a estrutura do mapa e constantes dos elementos

// Desenho da parede (cada linha representa uma "faixa" do desenho)
char desenhoparede[4][7] = {
    {"......" },
    {"......" },
    {"......" },
    {"......" }
};

// Desenho do fantasma (representado em 4 linhas de até 6 caracteres cada)
char desenhofantasma[4][7] = {
    {" .-.  " },
    {"| OO| " },
    {"|   | " },
    {"'^^^' " }
};

// Desenho do herói
char desenhoheroi[4][7] = {
    {" .--. "  },
    {"/ _.-'"  },
    {"\\  '-." },
    {" '--' "  }
};

// Desenho da pílula (item que o herói pode pegar)
char desenhopilula[4][7] = {
    {"      "},
    {" .-.  "},
    {" '-'  "},
    {"      "}
};

// Representação de espaço vazio (sem nada)
char desenhovazio[4][7] = {
    {"      "},
    {"      "},
    {"      "},
    {"      "}
};

// Função que imprime uma parte específica (linha) de um desenho
void imprimeparte(char desenho[4][7], int parte) {
    printf("%s", desenho[parte]);
}

// Função que imprime o mapa inteiro na tela com os desenhos dos elementos
void imprimemapa(MAPA* m) {
    // Percorre cada linha do mapa
    for(int i = 0; i < m->linhas; i++) {

        // Para cada linha de desenho (0 a 3)
        for(int parte = 0; parte < 4; parte++) {

            // Percorre cada coluna da linha atual do mapa
            for(int j = 0; j < m->colunas; j++) {

                // Verifica o tipo de elemento na posição [i][j] da matriz e imprime a parte correspondente
                switch(m->matriz[i][j]) {
                    case FANTASMA:
                        imprimeparte(desenhofantasma, parte);
                        break;
                    
                    case HEROI:
                        imprimeparte(desenhoheroi, parte);
                        break;

                    case PILULA:
                        imprimeparte(desenhopilula, parte);
                        break;

                    case PAREDE_VERTICAL:
                    case PAREDE_HORIZONTAL: 
                        imprimeparte(desenhoparede, parte);
                        break;

                    case VAZIO:
                        imprimeparte(desenhovazio, parte);
                        break;
                }
            }

            // Pula para a próxima linha do terminal após imprimir uma parte de todos os elementos da linha
            printf("\n");
        }
    }
}
