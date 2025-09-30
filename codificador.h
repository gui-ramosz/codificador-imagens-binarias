#ifndef codificador_h
#define codificador_h

void imprimeIMG(int** img, int lin, int col);

int** criaIMG(int* lin, int* col);

int** bancoIMG(int escolha, int* linhas, int* colunas);

void ajuda();

char* codificarImagem(int** imagem, int largura, int altura);

char verificarHomogeneidade(int** imagem, int largura, int altura);

void dividirImagem(int** imagem, int largura, int altura,
                   int*** q1, int*** q2, int*** q3, int*** q4,
                   int* l1, int* a1, int* l2, int* a2,
                   int* l3, int* a3, int* l4, int* a4);


void liberarImagem(int** imagem, int altura);

#endif
