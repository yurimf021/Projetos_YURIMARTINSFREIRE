#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <locale.h>

#define N 4
#define SUB_N 2
#define VAZIO 0

#define ARQUIVO_CONFIG "sudoku_iniciais.txt" 
#define LIMITE_JOGOS 100 


void imprimirTabuleiro(int tab[N][N]);
void limparBuffer();
int usadoNaLinha(int tab[N][N], int linha, int num);
int usadoNaColuna(int tab[N][N], int coluna, int num);
int usadoNoBloco(int tab[N][N], int linha, int coluna, int num);
int ehValido(int tab[N][N], int linha, int coluna, int num);
int completo(int tab[N][N]);
int correto(int tab[N][N]);
int carregarConfiguracaoArquivo(int tab[N][N]);
int mainLoop(int tab[N][N], int original[N][N]);
void executarJogo();
void exibirMenu();  

//Funções Auxiliares

void limparBuffer() {
    int c; 
    while ((c = getchar()) != '\n' && c != EOF){}
}

int usadoNaLinha(int tab[N][N], int linha, int num) {
    for (int col = 0; col < N; col++) {
        if (tab[linha][col] == num) {
            return 1; 
        }
    }
    return 0; 
}

int usadoNaColuna(int tab[N][N], int coluna, int num) {
    for (int lin = 0; lin < N; lin++)  
        if (tab[lin][coluna] == num) {
            return 1;
        } 
        return 0;
}

int usadoNoBloco(int tab[N][N], int linha, int coluna, int num) {
    int linhaInicio = linha - (linha % SUB_N);
    int colunaInicio = coluna - (coluna % SUB_N);
    for (int i = 0; i < SUB_N; i++)
        for (int j = 0; j < SUB_N; j++)
            if (tab[linhaInicio + i][colunaInicio + j] == num) {
                return 1;
            }
    return 0;
}

int ehValido(int tab[N][N], int linha, int coluna, int num) {
    return !usadoNaLinha(tab, linha, num) &&
           !usadoNaColuna(tab, coluna, num) &&
           !usadoNoBloco(tab, linha, coluna, num);
}

int completo(int tab[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (tab[i][j] == VAZIO) {
                return 0; 
            }
        }
    }
    return 1; 
}
int correto(int tab[N][N]) {
    if (!completo(tab)) return 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int valor = tab[i][j];
            tab[i][j] = VAZIO; 
            if (!ehValido(tab, i, j, valor)) { 
                tab[i][j] = valor; return 0; 
            }
            tab[i][j] = valor;
        }
    }
    return 1;
}

void imprimirTabuleiro(int tab[N][N]) {
    printf("\n");
    printf("     1 2   3 4\n");
    printf("   X=====X=====X\n");
    for (int i = 0; i < N; i++) {
        printf(" %d |", i + 1);
        for (int j = 0; j < N; j++) {
            if (tab[i][j] == VAZIO) printf(" ?");
            else printf(" %d", tab[i][j]);
            if (j == 1) printf(" |");
        }
        printf(" |\n");
        if (i == 1) printf("   X=====X=====X\n");
    }
    printf("   X=====X=====X\n");
}

int carregarConfiguracaoArquivo(int tab[N][N]) {
    FILE *arq = fopen(ARQUIVO_CONFIG, "r");
    if (arq == NULL) {
        printf("\n[ERRO] Nao foi possivel abrir o arquivo '%s'.\n", ARQUIVO_CONFIG);
        printf("Verifique se o arquivo esta na pasta correta.\n");
        return 0;
    }

    int bufferNumeros[LIMITE_JOGOS * N * N];
    int cont = 0;
    char c;

    while ((c = fgetc(arq)) != EOF) {
        if (isdigit(c)) {
            int n = c - '0';
            if (n >= 0 && n <= 4 && cont < LIMITE_JOGOS * N * N) {
                bufferNumeros[cont++] = n;
            }
        }
    }
    fclose(arq);

    int qtdJogos = cont / (N * N);
    if (qtdJogos == 0) {
        printf("\n[ERRO] O arquivo nao contem jogos validos suficientes.\n");
        return 0;
    }

    int indiceSorteado = rand() % qtdJogos;
    int inicioArray = indiceSorteado * (N * N);
    int k = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            tab[i][j] = bufferNumeros[inicioArray + k];
            k++;
        }
    }
    return 1;
}

//o jogo em si
int mainLoop(int tab[N][N], int original[N][N]) {
    int l, c, num;
    
    while (!completo(tab)) {
        imprimirTabuleiro(tab);
        printf("\nJogada (Linha Coluna Numero) [0 0 0 para voltar ao menu]: ");
        
        if (scanf("%d %d %d", &l, &c, &num) != 3) { 
            limparBuffer(); 
            printf("Erro: Digite 3 numeros (Ex: 1 1 4).\n"); 
            continue; 
        }

        if (l == 0 && c == 0 && num == 0) return 0;

        l--; c--;

        if (l < 0 || l >= N || c < 0 || c >= N || num < 1 || num > N) { 
            printf("Erro: Valores devem ser entre 1 e 4.\n"); continue; 
        }
        if (original[l][c] != VAZIO) { 
            printf("Erro: Essa posicao e fixa.\n"); continue; 
        }
        if (!ehValido(tab, l, c, num)) { 
            printf("Erro: Jogada invalida (numero repetido).\n"); continue; 
        }
        
        tab[l][c] = num;
        printf("Jogada Aceita.\n");
    }

    imprimirTabuleiro(tab);
    if (correto(tab)) {
        printf("\n=== P A R A B E N S   V O C E   V E N C E U ! ===\n\n");

    } else {
        printf("\n=== FIM DE JOGO: Tabuleiro incorreto ===\n\n");
    } 
    
    printf("Pressione ENTER para voltar ao menu...");
    limparBuffer(); getchar();
    
    return 1;
}

// Função que prepara e inicia uma partida
void executarJogo() {
    int tab[N][N], orig[N][N];
    
    printf("\nCarregando novo jogo...\n");
    
    if (!carregarConfiguracaoArquivo(tab)) {
        printf("Retornando ao menu...\n");
        return;
    }

    //cópia de segurança
    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            orig[i][j] = tab[i][j];
        }
    }
    mainLoop(tab, orig);
}

void exibirMenu() {
    printf("\n=================================\n");
    printf("      BEM-VINDO AO SUDOKU 4x4    \n");
    printf("Alunos: Gabriel Antonio vieira \n");
    printf("        Yuri Martins Freire\n");
    printf("=================================\n");
    printf("  1 - Entrar no Jogo\n");
    printf("  2 - Sair\n");
    printf("=================================\n");
    printf("Escolha uma opcao: ");
}

int main() {
    setlocale(LC_ALL,"");
    int opcao;
    srand(time(NULL));

    do {
        exibirMenu();
        
        // Verifica se o usuário digitou um número
        if (scanf("%d", &opcao) != 1) {
            limparBuffer(); 
            printf("\n>>> Opcao Invalida! Por favor, digite 1 ou 2. <<<\n");
            continue; 
        }

        switch (opcao) {
            case 1:
                executarJogo();
                break;
            case 2:
                printf("\nObrigado por Jogar! Ate logo.\n");
                break;
            default:
                    printf("\n>>> Opcao Invalida! Digite apenas 1 ou 2. <<<\n");
            }

    } while (opcao != 2);       

    return 0;
}