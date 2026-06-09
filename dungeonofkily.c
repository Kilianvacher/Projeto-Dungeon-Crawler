#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <conio.h>
#include <windows.h>
#define MAX_MAPA 25
#define MAX_MONSTROS 20
#define MSG_TAM 220
#define C_N 0
#define C_G 1
#define C_AQ 2
#define C_MG 3
#define D_G 40
#define D_AQ 30
#define D_MG 25
#define HP_G 150
#define HP_AQ 100
#define HP_MG 85
#define HP_MX 30
#define HP_MY 60
#define HP_BOSS 250
#define DANO_MX 17
#define DANO_MY 26
#define D_B_N 34
#define D_B_P 60

typedef struct {
    int linha;
    int coluna;
    char direcao;
    int tentativas;
    int hp;
    int hpMax;
    int classe;
    int chaves;
    int temPergaminho;
    int chaveVila;
    int portaVilaAberta;
} Jogador;

typedef struct {
    int linha;
    int coluna;
    char tipo;
    int hp;
    int ativo;
} Monstro;

typedef struct {
    int centroLinha;
    int centroColuna;
    int hp;
    int ativo;
    int turno;
    int espinhos[MAX_MAPA][MAX_MAPA];
} Boss;

typedef struct {
    int linhas;
    int colunas;
    char mapa[MAX_MAPA][MAX_MAPA];
    Monstro monstros[MAX_MONSTROS];
    int qtdMonstros;
    Boss boss;
    int andar;
    int botaoDanoBossUsado;
    int botaoEspinhosUsado;
    int botaoPassagemUsado;
    int inicioLinha;
    int inicioColuna;
} Fase;
 
const char NOME_BOSS[] = "O Compilador Sombrio";
const char NOME_AUTOR[] = "Kilian Soares Vacher";

char lerTecla(void);
void definirMensagem(char mensagem[], const char texto[]);
const char *nomeClasse(int classe);

void menuPrincipal(void);
void mostrarTutorial(void);
void mostrarCreditos(void);
void jogar(void);
void jogarVila(Jogador *jogador);
int jogarAndar(Fase *fase, Jogador *jogador);
void telaGameOver(void);
void telaVitoria(Jogador *jogador);
void cutsceneFinal(void);

void inicializarJogador(Jogador *jogador);
void configurarClasse(Jogador *jogador, int classe);
void perderHP(Jogador *jogador, int dano, char mensagem[]);
int perderTentativa(Jogador *jogador, int linhaInicio, int colunaInicio, char mensagem[]);

void prepararMapaVazio(Fase *fase, int linhas, int colunas);
void colocarBordas(Fase *fase);
void colocarParedeHorizontal(Fase *fase, int linha, int colunaInicial, int colunaFinal);
void colocarParedeVertical(Fase *fase, int coluna, int linhaInicial, int linhaFinal);
void inicializarVila(Fase *fase);
void inicializarAndar(Fase *fase, int andar);
void adicionarMonstro(Fase *fase, int linha, int coluna, char tipo);

void desenharFase(Fase *fase, Jogador *jogador, const char mensagem[]);
char simboloNaTela(Fase *fase, Jogador *jogador, int linha, int coluna);
int posicaoDentro(Fase *fase, int linha, int coluna);
void calcularFrente(Jogador *jogador, int *linha, int *coluna);
int existeMonstroEm(Fase *fase, int linha, int coluna);
int obterIndiceMonstro(Fase *fase, int linha, int coluna);
int celulaDoBoss(Boss *boss, int linha, int coluna);
int celulaBloqueiaJogador(Fase *fase, int linha, int coluna);
int celulaBloqueiaMonstro(Fase *fase, int linha, int coluna);

void processarComandoJogador(Fase *fase, Jogador *jogador, char comando, char mensagem[], int *mudouAndar, int *venceu);
void moverJogador(Fase *fase, Jogador *jogador, int dl, int dc, char novaDirecao, char mensagem[]);
void interagir(Fase *fase, Jogador *jogador, char mensagem[], int *mudouAndar, int *venceu);
void atacar(Fase *fase, Jogador *jogador, char mensagem[]);
void aplicarAtaqueCelula(Fase *fase, int linha, int coluna, int dano, char mensagem[]);

void acionarBotao(Fase *fase, Jogador *jogador, int linha, int coluna, char mensagem[]);
void removerEspinhosArea(Fase *fase, int l1, int c1, int l2, int c2);
void desenharEscadaBonita(void);

void turnoMonstros(Fase *fase, Jogador *jogador, char mensagem[]);
void moverMonstroAleatorio(Fase *fase, int indice);
void moverMonstroPerseguidor(Fase *fase, int indice, Jogador *jogador);
int adjacenteAoJogador(Monstro *m, Jogador *jogador);

void turnoBoss(Fase *fase, Jogador *jogador, char mensagem[]);
void atualizarEspinhosBoss(Fase *fase);
void criarEspinhosBoss(Fase *fase, Jogador *jogador);
void moverBossLento(Fase *fase, Jogador *jogador);
int bossPodeMover(Fase *fase, int novoCentroLinha, int novoCentroColuna, Jogador *jogador);
int jogadorPertoDoBoss(Fase *fase, Jogador *jogador, int distancia);
char lerTecla(void) {
    return (char)_getch();
}
void definirMensagem(char mensagem[], const char texto[]) {
    strncpy(mensagem, texto, MSG_TAM - 1);
    mensagem[MSG_TAM - 1] = '\0';
}
const char *nomeClasse(int classe) {
    if (classe == C_G) return "Guerreiro";
    if (classe == C_AQ) return "Arqueiro";
    if (classe == C_MG) return "Mago";
    return "Nenhuma";
}


int main(void) {
    srand((unsigned int)time(NULL));
    menuPrincipal();
    return 0;
}

void menuPrincipal(void) {
    char opcao;

    do {
        system("cls");
        printf("========================================\n");
        printf("|            DUNGEON OF KILY           | \n");
        printf("========================================\n\n");
        printf("\t1. Jogar\n");
        printf("\t2. Tutorial\n");
        printf("\t3. Sair\n");
        printf("\t\nEscolha uma opcao: ");

        opcao = lerTecla();
        switch(opcao){
            case '1':
            jogar(); //Linha 244
            break;
            case '2':
            mostrarTutorial();
            break;
            case '3':
            mostrarCreditos();
            break;
        }
    } while (opcao != '3');
}

void mostrarTutorial(void) {
    system("cls");
    printf("================ TUTORIAL ================\n\n");
    printf("Historia:\n");
    printf("Voce entra em uma masmorra para enfrentar %s, sendo um bravo \nguerreiro chamado Malco. Podendo escolher entre 3 classes \npara derrotar %s, e assim, descobrir novos \nsegredos por tras dessa grande masmorra.\n\n", NOME_BOSS, NOME_BOSS);

    printf("Controles:\n");
    printf("W = mover/olhar para cima\n");
    printf("A = mover/olhar para esquerda\n");
    printf("S = mover/olhar para baixo\n");
    printf("D = mover/olhar para direita\n");
    printf("I = interagir com o objeto a frente\n");
    printf("O = atacar a area a frente\n\n");

    printf("Simbolos:\n");
    printf("< > ^ v = Jogador olhando para uma direcao\n");
    printf("* = Parede\n");
    printf("# = Espinho: morte instantanea da tentativa atual\n");
    printf("k = Caixa destrutivel\n");
    printf("O = Botao\n");
    printf("D = Porta fechada\n");
    printf("@ = Chave\n");
    printf("= = Porta aberta, precisa interagir para atravessar/entrar\n");
    printf("L = Escada\n");
    printf("N = NPC da classe\n");
    printf("P = NPC do pao/chave\n");
    printf("X = Monstro tipo 1, movimento aleatorio\n");
    printf("Y = Monstro tipo 2, perseguidor simples\n");
    printf("Z = Boss final formado por varios Z\n");
    printf("Espaco vazio = chao\n\n");

    printf("Classes:\n");
    printf("Guerreiro: 150 HP, espada, ataque 3x2 na frente.\n");
    printf("Arqueiro: 100 HP, flecha em linha reta de 4 celulas.\n");
    printf("Mago: 85 HP, cajado nas 8 celulas ao redor.\n\n");

    printf("Regras importantes:\n");
    printf("- Para interagir, olhe para o objeto e aperte 'I'.\n");
    printf("- Atacar conta como um turno.\n");
    printf("- Monstros tambem agem depois do seu turno.\n");
    printf("- Cada andar tem chaves proprias para as portas daquele andar.\n");

    printf("\nPressione qualquer tecla para continuar...");
    lerTecla();
}

void mostrarCreditos(void) {
    system("cls");
    printf("================ CREDITOS ================\n\n");
    printf("Dungeon of Kily\n");
    printf("Autor/Desenvolvedor: %s\n", NOME_AUTOR);
    printf("Linguagem: C\n");
    printf("Formato: Dungeon Crawler ASCII no terminal\n\n");
    printf("Obrigado por jogar!\n");
    printf("\nPressione qualquer tecla para continuar...");
    lerTecla();
}


void jogar(void) {
    Jogador jogador;
    inicializarJogador(&jogador);
    jogarVila(&jogador); // Linha 278
}

void inicializarJogador(Jogador *jogador) {
    jogador->linha = 1;
    jogador->coluna = 1;
    jogador->direcao = 'v';
    jogador->tentativas = 3;
    jogador->hp = 0;
    jogador->hpMax = 0;
    jogador->classe = C_N;
    jogador->chaves = 0;
    jogador->temPergaminho = 0;
    jogador->chaveVila = 0;
    jogador->portaVilaAberta = 0;
}

void configurarClasse(Jogador *jogador, int classe) {
    jogador->classe = classe;

    if (classe == C_G) {
        jogador->hpMax = HP_G;
    } else if (classe == C_AQ) {
        jogador->hpMax = HP_AQ;
    } else if (classe == C_MG) {
        jogador->hpMax = HP_MG;
    }

    jogador->hp = jogador->hpMax;
}

void jogarVila(Jogador *jogador) {
    Fase vila;
    char comando;
    char mensagem[MSG_TAM] = "Fale com N para escolher sua classe.";
    int entrouNaMasmorra = 0;
    int venceu = 0;

    inicializarVila(&vila); //linha 327
    jogador->linha = vila.inicioLinha;
    jogador->coluna = vila.inicioColuna;
    jogador->direcao = '>';

    while (!entrouNaMasmorra) {
        desenharFase(&vila, jogador, mensagem); //Linha 537
        comando = (char)tolower(lerTecla());

        if (comando == 'w') moverJogador(&vila, jogador, -1, 0, '^', mensagem);
        else if (comando == 'a') moverJogador(&vila, jogador, 0, -1, '<', mensagem);
        else if (comando == 's') moverJogador(&vila, jogador, 1, 0, 'v', mensagem);
        else if (comando == 'd') moverJogador(&vila, jogador, 0, 1, '>', mensagem);
        else if (comando == 'i') interagir(&vila, jogador, mensagem, &entrouNaMasmorra, &venceu);
        else if (comando == 'o') definirMensagem(mensagem, "Voce balanca sua arma no ar. Ainda nao ha perigo na vila.");
        else definirMensagem(mensagem, "Comando invalido. Use W A S D, I ou O.");

        if (jogador->tentativas <= 0) {
            telaGameOver(); // Linha 1293
            return;
        }
    }

    if (entrouNaMasmorra) {
        int andar;
        int resultado = 1;

        jogador->tentativas = 3;
        jogador->hp = jogador->hpMax;

        for (andar = 1; andar <= 3 && resultado; andar++) {
            Fase fase;
            inicializarAndar(&fase, andar); // Linha 352
            jogador->linha = fase.inicioLinha;
            jogador->coluna = fase.inicioColuna;
            jogador->direcao = '>';
            jogador->chaves = 0;
            resultado = jogarAndar(&fase, jogador); // Linha 607
        }
    }
}

void inicializarVila(Fase *fase) {
    memset(fase, 0, sizeof(Fase));
    prepararMapaVazio(fase, 10, 10);
    fase->andar = 0;
    fase->inicioLinha = 8;
    fase->inicioColuna = 1;
    colocarBordas(fase);

    fase->mapa[1][1] = 'N';
    fase->mapa[5][2] = 'P';
    fase->mapa[1][8] = 'D';

    fase->mapa[3][4] = '*';
    fase->mapa[3][5] = '*';
    
    fase->mapa[5][4] = '*';
    fase->mapa[6][4] = '*';
    fase->mapa[7][4] = '*';

    fase->mapa[6][5] = '*';
    fase->mapa[5][6] = '*';
    fase->mapa[7][6] = '*';

}

void inicializarAndar(Fase *fase, int andar) {
    int i;

    memset(fase, 0, sizeof(Fase));

    fase->qtdMonstros = 0;
    fase->boss.ativo = 0;
    fase->boss.hp = 0;
    fase->boss.turno = 0;
    fase->andar = andar;
    fase->botaoDanoBossUsado = 0;
    fase->botaoEspinhosUsado = 0;
    fase->botaoPassagemUsado = 0;

    for (i = 0; i < MAX_MAPA; i++) {
        int j;
        for (j = 0; j < MAX_MAPA; j++) {
            fase->boss.espinhos[i][j] = 0;
        }
    }

    if (andar == 1) {
        prepararMapaVazio(fase, 10, 10); // Linha 486
        colocarBordas(fase); // Linha 499
        fase->inicioLinha = 1;
        fase->inicioColuna = 1;

        colocarParedeHorizontal(fase, 4, 1, 8); // Linha 511
        fase->mapa[4][5] = 'D';

        fase->mapa[2][2] = '@';
        fase->mapa[1][4] = 'k';
        fase->mapa[2][4] = 'k';
        fase->mapa[3][4] = 'k';
        fase->mapa[6][3] = 'k';
        fase->mapa[6][4] = 'k';
        fase->mapa[6][5] = 'k';
        fase->mapa[8][7] = 'L';
    }

    else if (andar == 2) {
        prepararMapaVazio(fase, 15, 15); // Linha 486
        colocarBordas(fase); // Linha 499
        fase->inicioLinha = 1;
        fase->inicioColuna = 1;

        colocarParedeHorizontal(fase, 5, 1, 13); // Linha 511
        colocarParedeHorizontal(fase, 10, 1, 13); // Linha 511
        fase->mapa[5][7] = 'D';
        fase->mapa[10][8] = 'D';

        fase->mapa[1][12] = '@';
        fase->mapa[7][2] = '@';

        fase->mapa[3][12] = 'O';
        fase->mapa[8][11] = 'O';

        fase->mapa[2][5] = '#';
        fase->mapa[2][6] = '#';
        fase->mapa[3][6] = '#';
        fase->mapa[7][8] = '#';
        fase->mapa[8][8] = '#';
        fase->mapa[9][8] = '#';
        fase->mapa[12][5] = '#';
        fase->mapa[12][6] = '#';
        fase->mapa[12][7] = '#';

        fase->mapa[2][3] = 'k';
        fase->mapa[3][3] = 'k';
        fase->mapa[7][5] = 'k';
        fase->mapa[8][5] = 'k';

        fase->mapa[13][12] = 'L';

        adicionarMonstro(fase, 3, 9, 'X'); // Linha 525
        adicionarMonstro(fase, 8, 12, 'X'); // Linha 525
    }

    else {
        prepararMapaVazio(fase, 25, 25); // Linha 486
        colocarBordas(fase); // Linha 499
        fase->inicioLinha = 1;
        fase->inicioColuna = 1;

        colocarParedeHorizontal(fase, 5, 1, 23); // Linha 511
        colocarParedeHorizontal(fase, 11, 1, 23); // Linha 511
        colocarParedeHorizontal(fase, 17, 1, 23); // Linha 511
        fase->mapa[5][12] = 'D';
        fase->mapa[11][6] = 'D';
        fase->mapa[17][18] = 'D';

        fase->mapa[3][3] = '@';
        fase->mapa[8][21] = '@';
        fase->mapa[14][4] = '@';

        fase->mapa[2][8] = 'k';
        fase->mapa[2][9] = 'k';
        fase->mapa[3][8] = 'k';
        fase->mapa[7][13] = 'k';
        fase->mapa[8][13] = 'k';
        fase->mapa[9][13] = 'k';
        fase->mapa[13][8] = 'k';
        fase->mapa[14][8] = 'k';
        fase->mapa[15][8] = 'k';

        fase->mapa[4][18] = '#';
        fase->mapa[4][19] = '#';
        fase->mapa[4][20] = '#';
        fase->mapa[9][4] = '#';
        fase->mapa[9][5] = '#';
        fase->mapa[10][5] = '#';
        fase->mapa[13][16] = '#';
        fase->mapa[14][16] = '#';
        fase->mapa[15][16] = '#';
        fase->mapa[19][7] = '#';
        fase->mapa[20][7] = '#';
        fase->mapa[21][7] = '#';

        fase->mapa[3][21] = 'O';
        fase->mapa[14][20] = 'O';
        fase->mapa[19][3] = 'O';

        adicionarMonstro(fase, 7, 8, 'Y'); // Linha 525
        adicionarMonstro(fase, 9, 18, 'Y'); // Linha 525
        adicionarMonstro(fase, 14, 12, 'Y'); // Linha 525
        adicionarMonstro(fase, 20, 18, 'Y'); // Linha 525

        fase->boss.ativo = 1;
        fase->boss.hp = HP_BOSS;
        fase->boss.centroLinha = 21;
        fase->boss.centroColuna = 12;
    }
}

void prepararMapaVazio(Fase *fase, int linhas, int colunas) {
    int l, c;
    fase->linhas = linhas;
    fase->colunas = colunas;
    fase->qtdMonstros = 0;

    for (l = 0; l < MAX_MAPA; l++) {
        for (c = 0; c < MAX_MAPA; c++) { //Cria o map, aí nao preciso desenhar ent
            fase->mapa[l][c] = ' ';
        }
    }
}

void colocarBordas(Fase *fase) {
    int l, c;
    for (l = 0; l < fase->linhas; l++) {
        fase->mapa[l][0] = '*';
        fase->mapa[l][fase->colunas - 1] = '*';
    }
    for (c = 0; c < fase->colunas; c++) {
        fase->mapa[0][c] = '*';
        fase->mapa[fase->linhas - 1][c] = '*';
    }
}

void colocarParedeHorizontal(Fase *fase, int linha, int colunaInicial, int colunaFinal) {
    int c;
    for (c = colunaInicial; c <= colunaFinal; c++) {
        fase->mapa[linha][c] = '*';
    }
}

void colocarParedeVertical(Fase *fase, int coluna, int linhaInicial, int linhaFinal) {
    int l;
    for (l = linhaInicial; l <= linhaFinal; l++) {
        fase->mapa[l][coluna] = '*';
    }
}

void adicionarMonstro(Fase *fase, int linha, int coluna, char tipo) {
    if (fase->qtdMonstros >= MAX_MONSTROS) return;

    fase->monstros[fase->qtdMonstros].linha = linha;
    fase->monstros[fase->qtdMonstros].coluna = coluna;
    fase->monstros[fase->qtdMonstros].tipo = tipo;
    fase->monstros[fase->qtdMonstros].ativo = 1;
    fase->monstros[fase->qtdMonstros].hp = (tipo == 'X') ? HP_MX : HP_MY; // Ternário usado até no primeiro jogo
    fase->qtdMonstros++;
}


void desenharFase(Fase *fase, Jogador *jogador, const char mensagem[]) {
    int l, c;
    system("cls");

    if (fase->andar == 0) {
        printf("VILA DE KILY\n");
    } else {
        printf("MASMORRA - ANDAR %d\n", fase->andar);
    }

    if (fase->andar == 0) {
        if (jogador->classe == C_N) {
            printf("Tentativas: %d | HP: --/-- | Classe: %s | Chave da vila: %s\n",
                   jogador->tentativas, nomeClasse(jogador->classe),
                   jogador->chaveVila ? "Sim" : "Nao");
        } else {
            printf("Tentativas: %d | HP: %d/%d | Classe: %s | Chave da vila: %s\n",
                   jogador->tentativas, jogador->hp, jogador->hpMax,
                   nomeClasse(jogador->classe), jogador->chaveVila ? "Sim" : "Nao");
        }
    } else if (jogador->classe == C_N) {
        printf("Tentativas: %d | HP: --/-- | Classe: %s | Chaves do andar: %d\n",
               jogador->tentativas, nomeClasse(jogador->classe), jogador->chaves);
    } else {
        printf("Tentativas: %d | HP: %d/%d | Classe: %s | Chaves do andar: %d\n",
               jogador->tentativas, jogador->hp, jogador->hpMax,
               nomeClasse(jogador->classe), jogador->chaves);
    }

    if (fase->andar == 3 && fase->boss.ativo) {
        printf("Boss: %s | HP: %d/%d\n", NOME_BOSS, fase->boss.hp, HP_BOSS);
    }

    printf("Comandos: W A S D mover | I interagir | O atacar\n\n");

    for (l = 0; l < fase->linhas; l++) {
        for (c = 0; c < fase->colunas; c++) {
            putchar(simboloNaTela(fase, jogador, l, c));
        }
        putchar('\n');
    }

    printf("\nMensagem: %s\n", mensagem);
}

char simboloNaTela(Fase *fase, Jogador *jogador, int linha, int coluna) {
    int i;

    if (jogador->linha == linha && jogador->coluna == coluna) {
        return jogador->direcao;
    }

    if (fase->boss.ativo && celulaDoBoss(&fase->boss, linha, coluna)) {
        return 'Z';
    }

    if (fase->boss.espinhos[linha][coluna] > 0) {
        return '#';
    }

    for (i = 0; i < fase->qtdMonstros; i++) {
        if (fase->monstros[i].ativo && fase->monstros[i].linha == linha && fase->monstros[i].coluna == coluna) {
            return fase->monstros[i].tipo;
        }
    }

    return fase->mapa[linha][coluna];
}


int jogarAndar(Fase *fase, Jogador *jogador) {
    char comando;
    char mensagem[MSG_TAM];
    int mudouAndar = 0;
    int venceu = 0;

    snprintf(mensagem, MSG_TAM, "Voce chegou ao andar %d da masmorra.", fase->andar);

    while (!mudouAndar && !venceu) {
        desenharFase(fase, jogador, mensagem);
        comando = (char)tolower(lerTecla());

        processarComandoJogador(fase, jogador, comando, mensagem, &mudouAndar, &venceu);

        if (comando == 'w' || comando == 'a' || comando == 's' || comando == 'd' || comando == 'i' || comando == 'o') {
            if (!mudouAndar && !venceu && jogador->tentativas > 0) {
                turnoMonstros(fase, jogador, mensagem);
            }
            if (!mudouAndar && !venceu && jogador->tentativas > 0 && fase->andar == 3) {
                turnoBoss(fase, jogador, mensagem);
            }
        }

        if (jogador->tentativas <= 0) {
            telaGameOver(); // Linha 1293
            return 0;
        }

        if (fase->andar == 3 && fase->boss.ativo == 0) {
            venceu = 1;
        }
    }

    if (venceu) {
        cutsceneFinal();
        telaVitoria(jogador);
        return 0;
    }

    return 1;
}

void processarComandoJogador(Fase *fase, Jogador *jogador, char comando, char mensagem[], int *mudouAndar, int *venceu) {
    if (comando == 'w') moverJogador(fase, jogador, -1, 0, '^', mensagem);
    else if (comando == 'a') moverJogador(fase, jogador, 0, -1, '<', mensagem);
    else if (comando == 's') moverJogador(fase, jogador, 1, 0, 'v', mensagem);
    else if (comando == 'd') moverJogador(fase, jogador, 0, 1, '>', mensagem);
    else if (comando == 'i') interagir(fase, jogador, mensagem, mudouAndar, venceu);
    else if (comando == 'o') atacar(fase, jogador, mensagem);
    else definirMensagem(mensagem, "Comando invalido. Use W A S D, I ou O.");
}


void moverJogador(Fase *fase, Jogador *jogador, int dl, int dc, char novaDirecao, char mensagem[]) {
    int novaLinha = jogador->linha + dl;
    int novaColuna = jogador->coluna + dc;

    jogador->direcao = novaDirecao;

    if (!posicaoDentro(fase, novaLinha, novaColuna)) {
        definirMensagem(mensagem, "Voce nao pode sair do mapa.");
        return;
    }

    if (fase->boss.espinhos[novaLinha][novaColuna] > 0 || fase->mapa[novaLinha][novaColuna] == '#') {
        jogador->linha = novaLinha;
        jogador->coluna = novaColuna;
        definirMensagem(mensagem, "Voce pisou em espinhos! Perdeu uma tentativa.");
        perderTentativa(jogador, fase->inicioLinha, fase->inicioColuna, mensagem);
        return;
    }

    if (celulaBloqueiaJogador(fase, novaLinha, novaColuna)) {
        definirMensagem(mensagem, "Caminho bloqueado. Talvez voce precise interagir ou atacar.");
        return;
    }

    jogador->linha = novaLinha;
    jogador->coluna = novaColuna;
    definirMensagem(mensagem, "Voce se moveu.");
}

int posicaoDentro(Fase *fase, int linha, int coluna) {
    return linha >= 0 && linha < fase->linhas && coluna >= 0 && coluna < fase->colunas;
}

int celulaBloqueiaJogador(Fase *fase, int linha, int coluna) {
    char celula = fase->mapa[linha][coluna];

    if (celula == '*' || celula == 'k' || celula == 'D' || celula == '@' ||
        celula == 'O' || celula == 'L' || celula == '=' || celula == 'N' || celula == 'P') {
        return 1;
    }

    if (existeMonstroEm(fase, linha, coluna)) return 1;
    if (fase->boss.ativo && celulaDoBoss(&fase->boss, linha, coluna)) return 1;

    return 0;
}

void calcularFrente(Jogador *jogador, int *linha, int *coluna) {
    *linha = jogador->linha;
    *coluna = jogador->coluna;

    if (jogador->direcao == '^') (*linha)--;
    else if (jogador->direcao == 'v') (*linha)++;
    else if (jogador->direcao == '<') (*coluna)--;
    else if (jogador->direcao == '>') (*coluna)++;
}


void interagir(Fase *fase, Jogador *jogador, char mensagem[], int *mudouAndar, int *venceu) {
    int l, c;
    char celula;

    calcularFrente(jogador, &l, &c);

    if (!posicaoDentro(fase, l, c)) {
        definirMensagem(mensagem, "Nao ha nada para interagir nessa direcao.");
        return;
    }

    celula = fase->mapa[l][c];

    if (fase->andar == 0) {
        if (celula == 'N') {
            char escolha;
            system("cls");
            printf("NPC N: Bem-vindo, aventureiro! Escolha sua classe:\n\n");
            printf("1. Guerreiro - 150 HP - Espada 3x2\n");
            printf("2. Arqueiro   - 100 HP - Flecha de 4 celulas\n");
            printf("3. Mago      - 85 HP  - Cajado ao redor\n\n");
            printf("Escolha obrigatoria: ");
            escolha = lerTecla();

            if (escolha == '1') configurarClasse(jogador, C_G);
            else if (escolha == '2') configurarClasse(jogador, C_AQ);
            else if (escolha == '3') configurarClasse(jogador, C_MG);
            else {
                definirMensagem(mensagem, "O NPC nao entendeu sua escolha. Tente novamente.");
                return;
            }

            jogador->temPergaminho = 1;
            definirMensagem(mensagem, "Classe escolhida! Voce recebeu o Pergaminho Lendario do Pao Mitico.");
            return;
        }

        if (celula == 'P') {
            if (jogador->classe == C_N) {
                definirMensagem(mensagem, "NPC P: Eu preciso do Pergaminho Lendario para jogar o jogo do pao.\nEntão por favor, fale com o NPC N para pegar o Pergaminho Lendario.");
            }  else if (!jogador->chaveVila) {
                jogador->chaveVila = 1;
                definirMensagem(mensagem, "NPC P: A receita e perfeita! Tome a chave da entrada da masmorra.");
            } else {
                definirMensagem(mensagem, "NPC P: Boa sorte na masmorra, guardiao do pao mitico!");
            }
            return;
        }

        if (celula == 'D') {
            if (jogador->chaveVila) {
                jogador->chaveVila = 0;
                jogador->portaVilaAberta = 1;
                fase->mapa[l][c] = '=';
                definirMensagem(mensagem, "A porta da masmorra foi aberta. Interaja com = para entrar.");
            } else {
                definirMensagem(mensagem, "A porta esta fechada. Voce precisa da chave do NPC P.");
            }
            return;
        }

        if (celula == '=') {
            char escolha;
            system("cls");
            printf("A entrada da masmorra esta aberta.\n");
            printf("Voce realmente quer entrar?\n\n");
            printf("1. Sim\n");
            printf("2. Nao\n\n");
            printf("Escolha: ");
            escolha = lerTecla();
            if (escolha == '1') {
                *mudouAndar = 1;
                definirMensagem(mensagem, "Voce entrou na masmorra.");
            } else {
                definirMensagem(mensagem, "Voce decidiu ficar mais um pouco na vila.");
            }
            return;
        }
    }

    if (celula == '@') {
        jogador->chaves++;
        fase->mapa[l][c] = ' ';
        definirMensagem(mensagem, "Voce pegou uma chave deste andar.");
        return;
    }

    if (celula == 'D') {
        if (jogador->chaves > 0) {
            jogador->chaves--;
            fase->mapa[l][c] = '=';
            definirMensagem(mensagem, "Voce usou uma chave e abriu a porta.");
        } else {
            definirMensagem(mensagem, "A porta esta fechada. Procure uma chave deste andar.");
        }
        return;
    }

    if (celula == '=') {
        jogador->linha = l;
        jogador->coluna = c;
        definirMensagem(mensagem, "Voce atravessou a porta aberta.");
        return;
    }

    if (celula == 'L') {
        char escolha;
        system("cls");
        desenharEscadaBonita();
        printf("\nVoce encontrou a escada. Subir para o proximo andar?\n\n");
        printf("1. Sim\n");
        printf("2. Nao\n\n");
        printf("Escolha: ");
        escolha = lerTecla();
        if (escolha == '1') {
            *mudouAndar = 1;
            definirMensagem(mensagem, "Voce subiu a escada.");
        } else {
            definirMensagem(mensagem, "Voce decidiu continuar explorando este andar.");
        }
        return;
    }

    if (celula == 'O') {
        acionarBotao(fase, jogador, l, c, mensagem);
        return;
    }

    if (fase->boss.ativo && celulaDoBoss(&fase->boss, l, c)) {
        definirMensagem(mensagem, "O corpo do boss pulsa com energia. Talvez seja melhor atacar!");
        return;
    }

    if (venceu != NULL) {
        *venceu = 0;
    }
    definirMensagem(mensagem, "Nao ha nada importante para interagir nessa direcao.");
}

void desenharEscadaBonita(void) {
    printf("        L\n");
    printf("       LL\n");
    printf("      L L\n");
    printf("     L  L\n");
    printf("    LLLLL\n");
    printf("   L    L\n");
    printf("  L     L\n");
    printf(" LLLLLLLLL\n");
}

void acionarBotao(Fase *fase, Jogador *jogador, int linha, int coluna, char mensagem[]) {
    (void)jogador;
    (void)linha;
    (void)coluna;

    if (fase->andar == 2) {
        if (!fase->botaoEspinhosUsado) {
            removerEspinhosArea(fase, 7, 8, 13, 8);
            fase->botaoEspinhosUsado = 1;
            fase->mapa[linha][coluna] = ' ';
            definirMensagem(mensagem, "O botao removeu uma fileira de espinhos.");
        } else if (!fase->botaoPassagemUsado) {
            fase->mapa[12][5] = ' ';
            fase->mapa[12][6] = ' ';
            fase->mapa[12][7] = ' ';
            fase->botaoPassagemUsado = 1;
            fase->mapa[linha][coluna] = ' ';
            definirMensagem(mensagem, "O segundo botao liberou o caminho ate a escada.");
        } else {
            definirMensagem(mensagem, "O botao ja foi usado.");
        }
        return;
    }

    if (fase->andar == 3) {
        if (!fase->botaoPassagemUsado) {
            removerEspinhosArea(fase, 19, 7, 21, 7);
            fase->botaoPassagemUsado = 1;
            fase->mapa[linha][coluna] = ' ';
            definirMensagem(mensagem, "O botao abriu uma rota mais segura no andar final.");
        } else if (!fase->botaoEspinhosUsado) {
            removerEspinhosArea(fase, 13, 16, 15, 16);
            fase->botaoEspinhosUsado = 1;
            fase->mapa[linha][coluna] = ' ';
            definirMensagem(mensagem, "Os espinhos proximos foram desativados.");
        } else if (!fase->botaoDanoBossUsado && fase->boss.ativo) {
            fase->boss.hp -= 50;
            if (fase->boss.hp < 0) fase->boss.hp = 0;
            fase->botaoDanoBossUsado = 1;
            fase->mapa[linha][coluna] = ' ';
            definirMensagem(mensagem, "O mecanismo antigo feriu o Compilador Sombrio em 50 HP!");
            if (fase->boss.hp <= 0) fase->boss.ativo = 0;
        } else {
            definirMensagem(mensagem, "Nada mais acontece.");
        }
        return;
    }

    definirMensagem(mensagem, "O botao nao parece estar conectado a nada.");
}

void removerEspinhosArea(Fase *fase, int l1, int c1, int l2, int c2) {
    int l, c;
    for (l = l1; l <= l2; l++) {
        for (c = c1; c <= c2; c++) {
            if (posicaoDentro(fase, l, c) && fase->mapa[l][c] == '#') {
                fase->mapa[l][c] = ' ';
            }
        }
    }
}


void atacar(Fase *fase, Jogador *jogador, char mensagem[]) {
    int dano = D_MG;
    int l, c;

    if (jogador->classe == C_G) dano = D_G;
    else if (jogador->classe == C_AQ) dano = D_AQ;
    else if (jogador->classe == C_MG) dano = D_MG;
    else {
        definirMensagem(mensagem, "Voce ainda nao escolheu uma classe.");
        return;
    }

    definirMensagem(mensagem, "Voce atacou, mas nao acertou nada importante.");

    if (jogador->classe == C_G) {
        int profundidade, largura;
        for (profundidade = 1; profundidade <= 2; profundidade++) {
            for (largura = -1; largura <= 1; largura++) {
                if (jogador->direcao == '^') {
                    l = jogador->linha - profundidade;
                    c = jogador->coluna + largura;
                } else if (jogador->direcao == 'v') {
                    l = jogador->linha + profundidade;
                    c = jogador->coluna + largura;
                } else if (jogador->direcao == '>') {
                    l = jogador->linha + largura;
                    c = jogador->coluna + profundidade;
                } else {
                    l = jogador->linha + largura;
                    c = jogador->coluna - profundidade;
                }
                aplicarAtaqueCelula(fase, l, c, dano, mensagem);
            }
        }
    }

    else if (jogador->classe == C_AQ) {
        int passo;
        for (passo = 1; passo <= 4; passo++) {
            l = jogador->linha;
            c = jogador->coluna;

            if (jogador->direcao == '^') l -= passo;
            else if (jogador->direcao == 'v') l += passo;
            else if (jogador->direcao == '<') c -= passo;
            else if (jogador->direcao == '>') c += passo;

            if (!posicaoDentro(fase, l, c)) break;
            if (fase->mapa[l][c] == '*') {
                definirMensagem(mensagem, "A flecha bateu em uma parede.");
                break;
            }

            aplicarAtaqueCelula(fase, l, c, dano, mensagem);
        }
    }

    else if (jogador->classe == C_MG) {
        int dl, dc;
        for (dl = -1; dl <= 1; dl++) {
            for (dc = -1; dc <= 1; dc++) {
                if (dl != 0 || dc != 0) {
                    aplicarAtaqueCelula(fase, jogador->linha + dl, jogador->coluna + dc, dano, mensagem);
                }
            }
        }
    }
}

void aplicarAtaqueCelula(Fase *fase, int linha, int coluna, int dano, char mensagem[]) {
    int idx;

    if (!posicaoDentro(fase, linha, coluna)) return;
    if (fase->mapa[linha][coluna] == '*') return;

    if (fase->mapa[linha][coluna] == 'k') {
        fase->mapa[linha][coluna] = ' ';
        definirMensagem(mensagem, "Voce destruiu uma caixa.");
        return;
    }

    idx = obterIndiceMonstro(fase, linha, coluna);
    if (idx >= 0) {
        fase->monstros[idx].hp -= dano;
        if (fase->monstros[idx].hp <= 0) {
            fase->monstros[idx].ativo = 0;
            definirMensagem(mensagem, "Voce derrotou um monstro.");
        } else {
            definirMensagem(mensagem, "Voce acertou um monstro, mas ele ainda esta de pe.");
        }
        return;
    }

    if (fase->boss.ativo && celulaDoBoss(&fase->boss, linha, coluna)) {
        fase->boss.hp -= dano;
        if (fase->boss.hp <= 0) {
            fase->boss.hp = 0;
            fase->boss.ativo = 0;
            definirMensagem(mensagem, "Voce derrotou o Compilador Sombrio!");
        } else {
            definirMensagem(mensagem, "Voce atingiu uma parte do corpo do boss!");
        }
    }
}

void turnoMonstros(Fase *fase, Jogador *jogador, char mensagem[]) {
    int i;

    for (i = 0; i < fase->qtdMonstros; i++) {
        if (!fase->monstros[i].ativo) continue;

        if (adjacenteAoJogador(&fase->monstros[i], jogador)) {
            if (fase->monstros[i].tipo == 'X') {
                perderHP(jogador, DANO_MX, mensagem);
            } else {
                perderHP(jogador, DANO_MY, mensagem);
            }

            if (jogador->hp <= 0) {
                perderTentativa(jogador, fase->inicioLinha, fase->inicioColuna, mensagem);
                if (jogador->tentativas <= 0) return;
            }
        } else {
            if (fase->monstros[i].tipo == 'X') moverMonstroAleatorio(fase, i);
            else moverMonstroPerseguidor(fase, i, jogador);
        }
    }
}

void moverMonstroAleatorio(Fase *fase, int indice) {
    int dir = rand() % 4;
    int dl = 0, dc = 0;
    int nl, nc;

    if (dir == 0) dl = -1;
    else if (dir == 1) dl = 1;
    else if (dir == 2) dc = -1;
    else dc = 1;

    nl = fase->monstros[indice].linha + dl;
    nc = fase->monstros[indice].coluna + dc;

    if (!posicaoDentro(fase, nl, nc)) return;
    if (!celulaBloqueiaMonstro(fase, nl, nc)) {
        fase->monstros[indice].linha = nl;
        fase->monstros[indice].coluna = nc;
    }
}

void moverMonstroPerseguidor(Fase *fase, int indice, Jogador *jogador) {
    int dl = 0, dc = 0;
    int difL = jogador->linha - fase->monstros[indice].linha;
    int difC = jogador->coluna - fase->monstros[indice].coluna;
    int nl, nc;

    if (abs(difL) > abs(difC)) {
        dl = (difL > 0) ? 1 : -1;
    } else {
        dc = (difC > 0) ? 1 : -1;
    }

    nl = fase->monstros[indice].linha + dl;
    nc = fase->monstros[indice].coluna + dc;

    if (!posicaoDentro(fase, nl, nc)) return;

    if (fase->mapa[nl][nc] == 'k') {
        fase->mapa[nl][nc] = ' ';
        return;
    }

    if (!celulaBloqueiaMonstro(fase, nl, nc)) {
        fase->monstros[indice].linha = nl;
        fase->monstros[indice].coluna = nc;
    }
}

int celulaBloqueiaMonstro(Fase *fase, int linha, int coluna) {
    char celula = fase->mapa[linha][coluna];

    if (celula == '*' || celula == 'k' || celula == 'D' || celula == '@' || celula == 'O' || celula == 'L' || celula == '#' || celula == 'N' || celula == 'P') {
        return 1;
    }

    if (existeMonstroEm(fase, linha, coluna)) return 1;
    if (fase->boss.ativo && celulaDoBoss(&fase->boss, linha, coluna)) return 1;
    if (fase->boss.espinhos[linha][coluna] > 0) return 1;

    return 0;
}

int adjacenteAoJogador(Monstro *m, Jogador *jogador) {
    int distancia = abs(m->linha - jogador->linha) + abs(m->coluna - jogador->coluna);
    return distancia == 1;
}

int existeMonstroEm(Fase *fase, int linha, int coluna) {
    return obterIndiceMonstro(fase, linha, coluna) >= 0;
}

int obterIndiceMonstro(Fase *fase, int linha, int coluna) {
    int i;
    for (i = 0; i < fase->qtdMonstros; i++) {
        if (fase->monstros[i].ativo && fase->monstros[i].linha == linha && fase->monstros[i].coluna == coluna) {
            return i;
        }
    }
    return -1;
}


int celulaDoBoss(Boss *boss, int linha, int coluna) {
    int dl = linha - boss->centroLinha;
    int dc = coluna - boss->centroColuna;

    if (!boss->ativo) return 0;

    if (dl == -1 && dc >= -1 && dc <= 1) return 1;
    if (dl == 0 && dc >= -2 && dc <= 2) return 1;
    if (dl == 1 && dc >= -1 && dc <= 1) return 1;

    return 0;
}

void turnoBoss(Fase *fase, Jogador *jogador, char mensagem[]) {
    if (!fase->boss.ativo) return;

    fase->boss.turno++;
    atualizarEspinhosBoss(fase);

    if (jogadorPertoDoBoss(fase, jogador, 1)) {
        if (fase->boss.turno % 3 == 0) {
            perderHP(jogador, D_B_P, mensagem);
            definirMensagem(mensagem, "O boss usou um ataque pesado de compilacao!");
        } else {
            perderHP(jogador, D_B_N, mensagem);
            definirMensagem(mensagem, "O boss te atingiu com um erro de sintaxe sombrio!");
        }

        if (jogador->hp <= 0) {
            perderTentativa(jogador, fase->inicioLinha, fase->inicioColuna, mensagem);
        }
        return;
    }

    if (fase->boss.turno % 4 == 0) {
        criarEspinhosBoss(fase, jogador);
        definirMensagem(mensagem, "O boss criou espinhos temporarios ao redor do corpo dele.");
    }

    if (fase->boss.turno % 2 == 0) {
        moverBossLento(fase, jogador);
    }
}

void atualizarEspinhosBoss(Fase *fase) {
    int l, c;
    for (l = 0; l < fase->linhas; l++) {
        for (c = 0; c < fase->colunas; c++) {
            if (fase->boss.espinhos[l][c] > 0) {
                fase->boss.espinhos[l][c]--;
            }
        }
    }
}

void criarEspinhosBoss(Fase *fase, Jogador *jogador) {
    int l, c;
    int centroL = fase->boss.centroLinha;
    int centroC = fase->boss.centroColuna;

    for (l = centroL - 3; l <= centroL + 3; l++) {
        for (c = centroC - 3; c <= centroC + 3; c++) {
            if (!posicaoDentro(fase, l, c)) continue;
            if (l == jogador->linha && c == jogador->coluna) continue;
            if (fase->mapa[l][c] != ' ') continue;
            if (celulaDoBoss(&fase->boss, l, c)) continue;

            if ((abs(l - centroL) == 3 || abs(c - centroC) == 3) && (rand() % 2 == 0)) {
                fase->boss.espinhos[l][c] = 2;
            }
        }
    }
}

void moverBossLento(Fase *fase, Jogador *jogador) {
    int novoL = fase->boss.centroLinha;
    int novoC = fase->boss.centroColuna;
    int difL = jogador->linha - fase->boss.centroLinha;
    int difC = jogador->coluna - fase->boss.centroColuna;

    if (abs(difL) > abs(difC)) novoL += (difL > 0) ? 1 : -1;
    else novoC += (difC > 0) ? 1 : -1;

    if (bossPodeMover(fase, novoL, novoC, jogador)) {
        fase->boss.centroLinha = novoL;
        fase->boss.centroColuna = novoC;
    }
}

int bossPodeMover(Fase *fase, int novoCentroLinha, int novoCentroColuna, Jogador *jogador) {
    int dl, dc, l, c;

    for (dl = -1; dl <= 1; dl++) {
        for (dc = -2; dc <= 2; dc++) {
            int pertence = 0;
            if (dl == -1 && dc >= -1 && dc <= 1) pertence = 1;
            if (dl == 0 && dc >= -2 && dc <= 2) pertence = 1;
            if (dl == 1 && dc >= -1 && dc <= 1) pertence = 1;
            if (!pertence) continue;

            l = novoCentroLinha + dl;
            c = novoCentroColuna + dc;

            if (!posicaoDentro(fase, l, c)) return 0;
            if (fase->mapa[l][c] != ' ' && fase->mapa[l][c] != '=') return 0;
            if (l == jogador->linha && c == jogador->coluna) return 0;
            if (existeMonstroEm(fase, l, c)) return 0;
        }
    }
    return 1;
}

int jogadorPertoDoBoss(Fase *fase, Jogador *jogador, int distancia) {
    int l, c;
    for (l = 0; l < fase->linhas; l++) {
        for (c = 0; c < fase->colunas; c++) {
            if (celulaDoBoss(&fase->boss, l, c)) {
                int d = abs(jogador->linha - l) + abs(jogador->coluna - c);
                if (d <= distancia) return 1;
            }
        }
    }
    return 0;
}

void perderHP(Jogador *jogador, int dano, char mensagem[]) {
    jogador->hp -= dano;
    if (jogador->hp < 0) jogador->hp = 0;
    snprintf(mensagem, MSG_TAM, "Voce recebeu %d de dano.", dano);
}

int perderTentativa(Jogador *jogador, int linhaInicio, int colunaInicio, char mensagem[]) {
    if (jogador->tentativas > 0) {
        jogador->tentativas--;
    }

    if (jogador->tentativas <= 0) {
        jogador->tentativas = 0;
        jogador->hp = 0;
        definirMensagem(mensagem, "Suas tentativas acabaram.");
        return 0;
    }

    jogador->hp = jogador->hpMax;
    jogador->linha = linhaInicio;
    jogador->coluna = colunaInicio;
    jogador->direcao = '>';
    definirMensagem(mensagem, "Voce perdeu uma tentativa e voltou ao inicio da fase atual.");
    return 1;
}

void telaGameOver(void) {
    char opcao;
    system("cls");
    printf("========================================\n");
    printf("                GAME OVER               \n");
    printf("========================================\n\n");
    printf("Suas tres tentativas acabaram.\n\n");
    printf("1. Voltar ao menu principal\n");
    printf("2. Sair\n\n");
    printf("Escolha: ");

    opcao = lerTecla();
    if (opcao == '2') {
        mostrarCreditos();
        exit(0);
    }
}

void cutsceneFinal(void) {
    int pisca;
    const char *python[6] = {
        "  ____        _   _                 ",
        " |  _ \\ _   _| |_| |__   ___  _ __ ",
        " | |_) | | | | __| '_ \\ / _ \\| '_ \\",
        " |  __/| |_| | |_| | | | (_) | | | |",
        " |_|    \\__, |\\__|_| |_|\\___/|_| |_|",
        "        |___/                         "
    };
    const char *java[6] = {
        "       _                 ",
        "      | | __ ___   ____ _",
        "   _  | |/ _` \\ \\ / / _` |",
        "  | |_| | (_| |\\ V / (_| |",
        "   \\___/ \\__,_| \\_/ \\__,_|",
        "                         "
    };
    const char *javascript[6] = {
        "      _                  ____            _       _   ",
        "     | | __ ___   ____ _/ ___|  ___ _ __(_)_ __ | |_ ",
        "  _  | |/ _` \\ \\ / / _` \\___ \\ / __| '__| | '_ \\| __|",
        " | |_| | (_| |\\ V / (_| |___) | (__| |  | | |_) | |_ ",
        "  \\___/ \\__,_| \\_/ \\__,_|____/ \\___|_|  |_| .__/ \\__|",
        "                                             |_|        "
    };

    system("cls");
    printf("Voce derrotou a linguagem C...\n\n");
    Sleep(1500);
    printf("Mas antes de desaparecer, %s sussurra:\n\n", NOME_BOSS);
    Sleep(1500);
    printf("\"Eu nao era seu inimigo...\"\n");
    Sleep(1500);
    printf("\"Eu apenas estava tentando te proteger...\"\n");
    Sleep(1500);
    printf("\"Os verdadeiros demonios estao vindo.\"\n");
    Sleep(1500);

    for (pisca = 0; pisca < 3; pisca++) {
        int linha;
        system("cls");
        printf("PYTHON                         JAVA                       JAVASCRIPT\n\n");
        for (linha = 0; linha < 6; linha++) {
            printf("%-34s  %-25s  %s\n", python[linha], java[linha], javascript[linha]);
        }
        Sleep(500);
        system("cls");
        Sleep(500);
    }

    printf("O verdadeiro desafio ainda esta por vir...\n");
    Sleep(1200);
    printf("\nPressione qualquer tecla para ver a tela de vitoria.");
    lerTecla();
}

void telaVitoria(Jogador *jogador) {
    char opcao = '0';

    while (opcao != '1' && opcao != '2') {
        system("cls");
        printf("========================================\n");
        printf("              FIM DO JOGO               \n");
        printf("========================================\n\n");
        printf("Voce derrotou %s.\n\n", NOME_BOSS);
        printf("Classe escolhida: %s\n", nomeClasse(jogador->classe));
        printf("Tentativas restantes: %d\n", jogador->tentativas);
        printf("Vida final: %d/%d\n", jogador->hp, jogador->hpMax);
        printf("Andares concluidos: 3\n\n");
        printf("Desenvolvedor:\n");
        printf("- %s\n\n", NOME_AUTOR);
        printf("1. Voltar ao menu principal\n");
        printf("2. Sair\n\n");
        printf("Escolha: ");

        opcao = lerTecla();
    }

    if (opcao == '2') {
        mostrarCreditos();
        exit(0);
    }
}
