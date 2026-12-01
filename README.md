# 🐍 Jogo da Cobrinha em C

Implementação modular do jogo da cobrinha (*Snake*) em **C**, desenvolvida e testada no **OnlineGDB**, dividida em três arquivos (`jogo.h`, `jogo.c` e `main.c`).

## 📚 Assuntos e conceitos utilizados

- **Modularização em C:** organização com arquivo de cabeçalho (`jogo.h` com *include guards*), implementação (`jogo.c`) e ponto de entrada (`main.c`).
- **`struct` e `typedef`:** modelagem de `Posicao` (`x`, `y`) e `Cobrinha` (vetor do corpo, tamanho e direção).
- **Matrizes e vetores:** grade do mapa (`LINHAS` x `COLUNAS`) e vetor estático de segmentos da cobra (`TAMANHO_MAX`).
- **Ponteiros:** passagem por referência para atualizar estado do jogo, pontuação e posições nas funções.
- **Números aleatórios:** `srand` e `rand` para gerar posições livres de comida (`🍎`) e veneno (`💣`) evitando colisões iniciais/sobreposições.
- **Captura de teclas e controle de direção:** leitura de `WASD` e setas sem exigir `Enter` (com suporte a `termios`/`unistd` no Linux/OnlineGDB e `conio.h` no Windows), para impedir giro de 180° direto sobre o corpo.
- **Regras do jogo e laços:** loop principal `do...while`, detecção de colisão com paredes, corpo e veneno, crescimento da cobra e soma de pontuação.

## 📁 Estrutura do projeto

```text
├── src/
│   ├── jogo.h      - Constantes, structs e assinaturas das funções
│   ├── jogo.c      - Implementação da lógica, desenho do mapa e leitura de teclas
│   └── main.c      - Loop principal, fluxo do jogo e telas de início/game over
└── README.md
```

## ▶️ Como executar

### No OnlineGDB
1. Crie um projeto em **C** no OnlineGDB.
2. Adicione os arquivos `jogo.h`, `jogo.c` e `main.c` na mesma pasta/projeto.
3. Clique em **Run** para compilar e jogar no terminal interativo.

### No terminal (GCC)
```bash
gcc src/main.c src/jogo.c -o cobrinha
./cobrinha
```

## 👩‍💻 Tecnologias

- Linguagem **C**
- **OnlineGDB** / **GCC**
- Bibliotecas padrão (`stdio.h`, `stdlib.h`, `time.h`, `ctype.h`) e controle de terminal (`termios.h` / `unistd.h` / `conio.h`)
