# Dungeon of Kily

**Dungeon of Kily** é um jogo estilo **Dungeon Crawler** desenvolvido em **linguagem C**, com visual em terminal usando caracteres ASCII.

O jogador controla o personagem **Malco**, explora uma vila inicial, escolhe uma classe e entra em uma masmorra dividida em três andares para enfrentar o boss final: **O Compilador Sombrio**.

---

## Desenvolvedor

- **Kilian Soares Vacher**

---

## História do jogo

Malco é um aventureiro que chega à **Vila de Kily** antes de entrar em uma misteriosa masmorra.

Na vila, ele conversa com NPCs, escolhe sua classe e recebe uma chave para acessar a entrada principal da masmorra.

Dentro da masmorra, Malco precisa avançar por três andares, coletando chaves, abrindo portas, destruindo caixas, evitando espinhos, acionando botões e enfrentando monstros.

No final, ele encontra **O Compilador Sombrio**, uma criatura formada por vários símbolos `Z`. Ao derrotá-lo, Malco descobre que talvez a linguagem C não fosse sua verdadeira inimiga, mas sim uma preparação para desafios ainda maiores.

---

## Como jogar

O jogo é executado no terminal do Windows.

### Controles

| Tecla | Ação |
|------|------|
| `W` | Move/olha para cima |
| `A` | Move/olha para a esquerda |
| `S` | Move/olha para baixo |
| `D` | Move/olha para a direita |
| `I` | Interage com o objeto à frente |
| `O` | Ataca a área à frente |

O jogador sempre interage ou ataca de acordo com a direção para onde está olhando.

---

## Objetivo

O objetivo principal é atravessar a vila, entrar na masmorra, completar os três andares e derrotar o boss final.

Cada andar possui uma quantidade obrigatória de chaves e portas:

| Andar | Chaves | Portas fechadas |
|------|--------|-----------------|
| 1º andar | 1 chave | 1 porta |
| 2º andar | 2 chaves | 2 portas |
| 3º andar | 3 chaves | 3 portas |

---

## Classes

Durante a vila, o jogador deve escolher uma classe obrigatoriamente.

| Classe | Vida | Arma | Ataque |
|-------|------|------|--------|
| Guerreiro | 150 HP | Espada | Ataca uma área 3x2 à frente |
| Arqueiro | 100 HP | Arco e flecha | Ataca 4 células em linha reta |
| Mago | 85 HP | Cajado | Ataca as 8 células ao redor |

---

## Sistema de vida

O jogador possui **3 tentativas gerais**.

Além disso, cada classe possui uma quantidade própria de HP:

- Guerreiro: 150 HP
- Arqueiro: 100 HP
- Mago: 85 HP

Quando o HP chega a zero, o jogador perde uma tentativa e volta para o início da fase atual.

Se as três tentativas acabarem, o jogo exibe a tela de **Game Over**.

Os espinhos (`#`) causam morte instantânea da tentativa atual.

---

## Símbolos do jogo

| Símbolo | Significado |
|--------|-------------|
| `<` | Jogador olhando para a esquerda |
| `>` | Jogador olhando para a direita |
| `^` | Jogador olhando para cima |
| `v` | Jogador olhando para baixo |
| `*` | Parede |
| `#` | Espinho |
| `k` | Caixa destrutível |
| `O` | Botão |
| `D` | Porta fechada |
| `@` | Chave |
| `=` | Porta aberta |
| `L` | Escada |
| `N` | NPC de escolha de classe |
| `P` | NPC do pão/chave |
| `X` | Monstro tipo 1 |
| `Y` | Monstro tipo 2 |
| `Z` | Boss final |
| espaço vazio | Chão |

---

## Monstros

### Monstro tipo 1: `X`

O monstro `X` possui movimento aleatório.

A cada turno, ele tenta se mover para uma direção aleatória.

### Monstro tipo 2: `Y`

O monstro `Y` persegue o jogador de forma simples.

Ele compara sua posição com a do jogador e tenta se aproximar na horizontal ou vertical.

### Boss final: `Z`

O boss final é **O Compilador Sombrio**.

Diferente dos monstros comuns, ele é formado por várias células `Z`, possui mais HP, cria espinhos temporários e pode causar ataques mais fortes.

---

## Estrutura do jogo

O jogo possui:

1. **Menu principal**
   - Jogar
   - Tutorial
   - Sair
   <img width="321" height="180" alt="image" src="https://github.com/user-attachments/assets/276cd604-a447-4c57-8f71-bac7373b7b76" />


2. **Vila**
   - Escolha de classe
   - NPC do pão/chave
   - Entrada da masmorra
   <img width="487" height="323" alt="image" src="https://github.com/user-attachments/assets/61c0586c-b342-42c1-843c-f891c0d7412d" />


3. **Masmorra**
   - Primeiro andar: tutorial de ataque, caixas, chave e porta
   - Segundo andar: espinhos, botões e monstros tipo `X`
   - Terceiro andar: monstros tipo `Y`, botões, espinhos e boss final

   `P.1`

   <img width="520" height="326" alt="image" src="https://github.com/user-attachments/assets/2562286c-2216-4336-beca-6c00bec3ad28" />
   
   `P.2`

   <img width="543" height="419" alt="image" src="https://github.com/user-attachments/assets/4e061073-ce7c-4f1b-94aa-6163235da84c" />

   `P.3`

   <img width="537" height="538" alt="image" src="https://github.com/user-attachments/assets/ba67aba7-65ec-44ff-be08-7648730e855b" />



5. **Tela de vitória**
   - Mostra a classe escolhida, tentativas restantes, vida final e desenvolvedor.
   <img width="353" height="340" alt="image" src="https://github.com/user-attachments/assets/e5d0f3b3-2fad-4a16-acde-5b0cec5f0ba0" />


---

## Bibliotecas utilizadas

O projeto foi feito para rodar no **Windows**.

| Biblioteca | Uso |
|-----------|-----|
| `stdio.h` | Entrada e saída de dados, principalmente `printf` |
| `stdlib.h` | Uso de `rand`, `srand` e `exit` |
| `string.h` | Manipulação de strings e memória, como `strncpy`, `memset` e `snprintf` |
| `time.h` | Geração de semente para números aleatórios |
| `ctype.h` | Conversão de letras com `tolower` |
| `conio.h` | Leitura de tecla sem precisar apertar Enter, usando `_getch()` |
| `windows.h` | Pausas nas cutscenes usando `Sleep()` |

---

## Organização do código

O arquivo principal é:

```txt
dungeonofkily.c
```

O código foi organizado em partes como:

- constantes do jogo;
- structs;
- protótipos de funções;
- menu principal;
- criação da vila;
- criação dos andares;
- movimentação do jogador;
- interação com objetos;
- ataques;
- inteligência dos monstros;
- comportamento do boss;
- game over;
- cutscene final;
- tela de vitória.

---

## Principais estruturas usadas

O código usa `struct` para organizar melhor os dados do jogo.

Exemplos:

- `Jogador`: guarda posição, vida, classe, chaves e estado do personagem.
- `Monstro`: guarda posição, tipo, vida e estado dos monstros.
- `Boss`: guarda vida, posição central, turno e espinhos temporários.
- `Fase`: guarda mapa, monstros, boss, botões e informações do andar.

Isso evita criar muitas variáveis soltas e deixa o jogo mais organizado.

---

## Declaração sobre uso de IA generativa

Durante o desenvolvimento deste projeto, foi utilizado apoio pontual de IA generativa para auxiliar na organização de ideias, revisão de lógica e explicação de trechos mais complexos do código.

O uso da IA foi principalmente para:

- estruturar melhor a documentação;
- revisar possíveis problemas de lógica;
- ajudar a explicar conceitos de `struct`, `ponteiros` e `matrizes`;
- sugerir formas de organizar funções maiores;
- auxiliar na descrição de trechos mais difíceis, como movimentação de monstros, uso de ponteiros em funções e lógica do boss.

A implementação final foi revisada e adaptada por mim (o desenvolvedor), incluindo mudanças manuais no código, nos textos, na organização visual, e em outras partes do funcionamento do jogo.
