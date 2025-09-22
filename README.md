#  👉 Jogo Foge Foge - Projeto Alura C

# 🌟 Descrição do Projeto:

Este é um projeto de jogo "Foge Foge" desenvolvido como parte do curso de C da Alura. O objetivo principal é demonstrar o uso da linguagem C em um projeto prático, abordando conceitos como manipulação de structs, funções, arquivos de cabeçalho (headers), diretivas de compilação e separação de responsabilidades.

O jogo consiste em um labirinto onde o jogador (herói) deve se movimentar, coletar pílulas e evitar fantasmas. O mapa do jogo é lido de um arquivo e a interface do usuário é construída utilizando caracteres ASCII para representar os elementos do jogo.

# 🛠️ Ferramentas e Tecnologias Utilizadas:

*   **Linguagem C:** A linguagem de programação principal utilizada no desenvolvimento do jogo.
*   **GCC (GNU Compiler Collection):** Utilizado para compilar o código C.
*   **Make (Opcional):** Pode ser utilizado para automatizar o processo de compilação.
*   **Editor de Texto/IDE:** Utilizado para escrever e editar o código (ex: VSCode, Code::Blocks, etc.).
*   **Bibliotecas Padrão C:** Utilizadas para operações de entrada e saída (stdio.h), alocação de memória (stdlib.h) e manipulação de tempo (time.h).

## 📢 Funcionalidades:

*   **Leitura do Mapa:** O mapa do jogo é lido de um arquivo externo, permitindo a criação de diferentes labirintos.
*   **Movimentação do Herói:** O jogador pode controlar o herói através do mapa.
*   **Visualização do Jogo:** O mapa e os personagens são exibidos na tela utilizando caracteres ASCII.
*   **Diretivas de Compilação:** Utilização de `ifndef` para evitar múltiplas declarações.

# ✅ Pré-requisitos:

Você precisa de um compilador C instalado, como o GCC.

# 🔧 Como Testar o Código:

1) Em primeiro lugar, abra o Prompt de Comando de seu computador e certifique-se que está na pasta do projeto, por meio do seguinte código:




   `C:\Users\SeuUsuario>cd "C:\Users\SeuUsuario\OneDrive\Área de Trabalho\JOGO-DO-PAC-MAN-EM-C"`


   

    Exemplo do código acima em meu Prompt de Comando:




   `C:\Users\guilh>cd "C:\Users\guilh\OneDrive\Área de Trabalho\JOGO-DO-PAC-MAN-EM-C"`

2) Após isso, compile o código por meio do comando a seguir:




   `gcc fogefoge.c mapa.c ui.c -o fogefoge`


   

   Exemplo do código acima em meu Prompt de Comando:




   `C:\Users\guilh\OneDrive\Área de Trabalho\Jogo-do-Pac-Man-em-C>gcc fogefoge.c mapa.c ui.c -o fogefoge`

4) Posteriormente, digite o código a seguir no terminal e aproveite o jogo!



   `fogefoge`

   Exemplo do código acima em meu Prompt de Comando:


   

   `C:\Users\guilh\OneDrive\Área de Trabalho\Jogo-do-Pac-Man-em-C>fogefoge`

# 🎮 Jogando:

1.  **Controles:**
    *   `W`: Mover para cima
    *   `A`: Mover para a esquerda
    *   `S`: Mover para baixo
    *   `D`: Mover para a direita

2.  **Objetivo:**
    *   Colete todas as pílulas (`.`) no mapa, evitando os fantasmas (`F`).
    *   O jogo termina quando o herói (`@`) é capturado por um fantasma.

3.  **Dicas:**
    *   Planeje seus movimentos para evitar os fantasmas.
    *   Tente coletar as pílulas de forma eficiente para maximizar sua pontuação.
    *   Use as paredes como proteção contra os fantasmas.


# 📄 Licença

Este projeto é de livre uso para fins educacionais. Sinta-se à vontade para modificar, adaptar ou expandir!
