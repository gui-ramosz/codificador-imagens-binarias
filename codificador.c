#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codificador.h"


void imprimeIMG(int** img, int lin, int col) {
    for (int i = 0; i < lin; i++) {
        for (int j = 0; j < col; j++) {
            printf("%d ", img[i][j]);
        }
        printf("\n");
    }
}

int** criaIMG(int* lin, int* col) {
    printf("Digite a largura da imagem: ");
    scanf("%d", col);  // ← largura = colunas

    printf("Digite a altura da imagem: ");
    scanf("%d", lin);  // ← altura = linhas

    // Aloca matriz [lin][col]
    int** img = malloc((*lin) * sizeof(int*));
    for (int i = 0; i < *lin; i++) {
        img[i] = malloc((*col) * sizeof(int));
    }

    printf("Agora digite os pixels (0 para branco, 1 para preto):\n");
    for (int i = 0; i < *lin; i++) {
        for (int j = 0; j < *col; j++) {
            printf("img[%d][%d]: ", i, j);
            scanf("%d", &img[i][j]);
        }
    }

    return img;
}



int** bancoIMG(int escolha, int* linhas, int* colunas) {
    int** img = NULL;

    switch (escolha) {
        case 1: 
            *linhas = 3; *colunas = 5;
            break;
        case 2: 
            *linhas = 4; *colunas = 3;
            break;
        case 3: 
            *linhas = 4; *colunas = 4;
            break;
        case 4:
            *linhas = 6; *colunas = 8;
            break;
        case 5:  // Novo símbolo
            *linhas = 8;
            *colunas = 8;
            break;
        default:
            return NULL;
    }

    img = malloc(*linhas * sizeof(int*));
    for (int i = 0; i < *linhas; i++) {
        img[i] = malloc(*colunas * sizeof(int));
    }

    if (escolha == 1) {  
        int temp[3][5] = {
            {1, 1, 0, 0, 0},
            {1, 1, 0, 1, 0},
            {1, 1, 0, 0, 0}
        };
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 5; j++)
                img[i][j] = temp[i][j];
    }

    else if (escolha == 2) {  
        int temp[4][3] = {
            {1, 0, 0},
            {1, 0, 0},
            {1, 0, 0},
            {1, 1, 1}
        };
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 3; j++)
                img[i][j] = temp[i][j];
    }

    else if (escolha == 3) {  
        int temp[4][4] = {
            {1, 0, 0, 0},
            {1, 1, 1, 0},
            {1, 0, 0, 0},
            {1, 0, 0, 0}
        };
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                img[i][j] = temp[i][j];
    }

    else if (escolha == 4) {  // Figura 8c
        int temp[6][8] = {
            {0, 0, 0, 0, 0, 0, 1, 0},
            {0, 0, 0, 0, 0, 0, 1, 0},
            {0, 0, 0, 0, 0, 0, 1, 0},
            {1, 1, 1, 0, 1, 1, 1, 0},
            {1, 0, 0, 0, 1, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0}
        };
        for (int i = 0; i < 6; i++)
            for (int j = 0; j < 8; j++)
                img[i][j] = temp[i][j];
    }
    else if (escolha == 5){
        int temp[8][8] = {
                    {0,1,1,0,0,1,1,0},
                    {1,0,0,1,1,0,0,1},
                    {1,0,0,0,0,0,0,1},
                    {1,0,1,0,0,1,0,1},
                    {1,0,0,0,0,0,0,1},
                    {1,0,0,1,1,0,0,1},
                    {0,1,1,0,0,1,1,0},
                    {0,0,0,0,0,0,0,0}
                };
                for (int i = 0; i < *linhas; i++)
                    for (int j = 0; j < *colunas; j++)
                        img[i][j] = temp[i][j];
            }
    return img;
}


void ajuda(){
    printf("-?: exibe essa ajuda\n -m : inserir manualmente a imagem\n -r (1 a 5): utilizar uma das 5 imagens já registradas");
}


void dividirImagem(int** imagem, int largura, int altura,
                   int*** q1, int*** q2, int*** q3, int*** q4,
                   int* l1, int* a1, int* l2, int* a2,
                   int* l3, int* a3, int* l4, int* a4) {

    // Proteção extra contra entrada inválida
    if (largura == 0 || altura == 0) {
        *q1 = *q2 = *q3 = *q4 = NULL;
        *l1 = *l2 = *l3 = *l4 = 0;
        *a1 = *a2 = *a3 = *a4 = 0;
        return;
    }

    int meioH = altura / 2;
    int meioV = largura / 2;

    int linhasSup = (altura % 2 == 0) ? meioH : meioH + 1;
    int linhasInf = altura - linhasSup;
    int colsEsq = (largura % 2 == 0) ? meioV : meioV + 1;
    int colsDir = largura - colsEsq;

    // Subimagem 1: superior esquerda
    if (linhasSup > 0 && colsEsq > 0) {
        *q1 = malloc(linhasSup * sizeof(int*));
        for (int i = 0; i < linhasSup; i++) {
            (*q1)[i] = malloc(colsEsq * sizeof(int));
            for (int j = 0; j < colsEsq; j++) {
                (*q1)[i][j] = imagem[i][j];
            }
        }
    } else {
        *q1 = NULL;
    }

    // Subimagem 2: superior direita
    if (linhasSup > 0 && colsDir > 0) {
        *q2 = malloc(linhasSup * sizeof(int*));
        for (int i = 0; i < linhasSup; i++) {
            (*q2)[i] = malloc(colsDir * sizeof(int));
            for (int j = 0; j < colsDir; j++) {
                (*q2)[i][j] = imagem[i][j + colsEsq];
            }
        }
    } else {
        *q2 = NULL;
    }

    // Subimagem 3: inferior esquerda
    if (linhasInf > 0 && colsEsq > 0) {
        *q3 = malloc(linhasInf * sizeof(int*));
        for (int i = 0; i < linhasInf; i++) {
            (*q3)[i] = malloc(colsEsq * sizeof(int));
            for (int j = 0; j < colsEsq; j++) {
                (*q3)[i][j] = imagem[i + linhasSup][j];
            }
        }
    } else {
        *q3 = NULL;
    }

    // Subimagem 4: inferior direita
    if (linhasInf > 0 && colsDir > 0) {
        *q4 = malloc(linhasInf * sizeof(int*));
        for (int i = 0; i < linhasInf; i++) {
            (*q4)[i] = malloc(colsDir * sizeof(int));
            for (int j = 0; j < colsDir; j++) {
                (*q4)[i][j] = imagem[i + linhasSup][j + colsEsq];
            }
        }
    } else {
        *q4 = NULL;
    }

    *l1 = colsEsq; *a1 = linhasSup;
    *l2 = colsDir; *a2 = linhasSup;
    *l3 = colsEsq; *a3 = linhasInf;
    *l4 = colsDir; *a4 = linhasInf;
}



char verificarHomogeneidade(int** imagem, int largura, int altura) {
    int primeiro = imagem[0][0];

    for (int i = 0; i < altura; i++) {
        for (int j = 0; j < largura; j++) {
            if (imagem[i][j] != primeiro) {
                return 'X'; // não homogênea
            }
        }
    }
    return (primeiro == 1) ? 'P' : 'B'; // homogênea preta ou branca
}

char* codificarImagem(int** imagem, int largura, int altura) {
    if (imagem == NULL || largura <= 0 || altura <= 0) {
        return strdup("-");
    }

    char tipo = verificarHomogeneidade(imagem, largura, altura);
    if (tipo == 'P' || tipo == 'B') {
        char* codigo = malloc(2);
        codigo[0] = tipo;
        codigo[1] = '\0';
        return codigo;
    }

    // Se não pode dividir mais, retorna 'X'
    if (largura == 1 || altura == 1) {
        return strdup("X");
    }

    // Divisão
    int **q1 = NULL, **q2 = NULL, **q3 = NULL, **q4 = NULL;
    int l1 = 0, a1 = 0, l2 = 0, a2 = 0, l3 = 0, a3 = 0, l4 = 0, a4 = 0;

    dividirImagem(imagem, largura, altura,
                  &q1, &q2, &q3, &q4,
                  &l1, &a1, &l2, &a2, &l3, &a3, &l4, &a4);

    // Recursão segura
    char *c1 = (q1 && l1 > 0 && a1 > 0) ? codificarImagem(q1, l1, a1) : strdup("");
    char *c2 = (q2 && l2 > 0 && a2 > 0) ? codificarImagem(q2, l2, a2) : strdup("");
    char *c3 = (q3 && l3 > 0 && a3 > 0) ? codificarImagem(q3, l3, a3) : strdup("");
    char *c4 = (q4 && l4 > 0 && a4 > 0) ? codificarImagem(q4, l4, a4) : strdup("");

    // Alocação segura do resultado
    size_t total = strlen(c1) + strlen(c2) + strlen(c3) + strlen(c4) + 2;
    char* resultado = malloc(total);
    if (!resultado) exit(1); // Falha de memória

    resultado[0] = 'X';
    resultado[1] = '\0';

    strcat(resultado, c1);
    strcat(resultado, c2);
    strcat(resultado, c3);
    strcat(resultado, c4);

    // Libera tudo
    for (int i = 0; i < a1 && q1; i++) free(q1[i]); if (q1) free(q1);
    for (int i = 0; i < a2 && q2; i++) free(q2[i]); if (q2) free(q2);
    for (int i = 0; i < a3 && q3; i++) free(q3[i]); if (q3) free(q3);
    for (int i = 0; i < a4 && q4; i++) free(q4[i]); if (q4) free(q4);

    free(c1); free(c2); free(c3); free(c4);

    return resultado;
}

void liberarImagem(int** imagem, int altura) {
    for (int i = 0; i < altura; i++) {
        free(imagem[i]);  // Libera cada linha (vetor de colunas)
    }
    free(imagem);         // Libera o vetor de ponteiros (linhas)
}