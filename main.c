#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codificador.h"  

int main(int argc, char* argv[]) {

    if (argc < 2) {
        ajuda();  // funcao 2
        return 1;
    }

    int** imagem = NULL;
    int largura = 0, altura = 0;

    if (strcmp(argv[1], "-?") == 0 || strcmp(argv[1], "--help") == 0) {
        ajuda();
        return 0;
    }
    else if (strcmp(argv[1], "-m") == 0 || strcmp(argv[1], "--manual") == 0) {
        imagem = criaIMG(&altura, &largura);
    }
    else if (strcmp(argv[1], "-r") == 0 || strcmp(argv[1], "--registered") == 0) {
        if (argc < 3) {
            printf("Erro: voce deve informar o numero da imagem registrada (1 a 5).\n");
            return 1;
        }
        int numero = atoi(argv[2]);
        if (numero < 1 || numero > 5) {
            printf("Error: Number only between 1 and 5.\n");
            return 1;
        }
        imagem = bancoIMG(numero, &altura, &largura);
    }
    else {
        printf("Erro: argumento invalido.\n");
        ajuda();
        return 1;
    }

    if (imagem == NULL) {
        printf("Erro ao carregar a imagem.\n");
        return 1;
    }

    printf("Imagem (%dx%d):\n", largura, altura);
    imprimeIMG(imagem, altura, largura);

    char* codigo = codificarImagem(imagem, largura, altura);

    if (codigo == NULL) {
        printf("Erro: codigo retornado eh NULL.\n");
    } else if (strlen(codigo) == 0) {
        printf("Erro: codigo retornado esta vazio.\n");
    } else {
        printf("Codigo gerado: %s\n", codigo);
    }

    liberarImagem(imagem, altura);
    free(codigo);

    return 0;
}