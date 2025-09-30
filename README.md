# Codificador de Imagens Binárias com Quadtree

Este projeto é uma implementação em linguagem C de um codificador de imagens binárias (preto e branco) que utiliza o algoritmo de **Quadtree**. O programa transforma uma matriz de pixels (0s e 1s) em uma string de caracteres que representa a imagem de forma comprimida.

## Sobre o Projeto: O Algoritmo de Quadtree

A Quadtree é uma estrutura de dados de árvore usada para particionar um espaço bidimensional, como uma imagem. O algoritmo funciona de forma recursiva:

1.  A imagem inteira é analisada.
2.  **Se a imagem for homogênea** (contendo apenas pixels pretos ou apenas pixels brancos), ela é representada por um único caractere:
    * `P` para uma imagem toda preta (pixels de valor 1).
    * `B` para uma imagem toda branca (pixels de valor 0).
3.  **Se a imagem não for homogênea**, ela é considerada "mista" e representada pelo caractere `X`. Em seguida, a imagem é dividida em quatro quadrantes (subimagens).
4.  O mesmo processo é aplicado recursivamente a cada um dos quatro quadrantes. O código final é a concatenação do caractere 'X' com os códigos de cada quadrante, na ordem: superior-esquerdo, superior-direito, inferior-esquerdo e inferior-direito.

## Funcionalidades

* **Codificação Recursiva:** Implementa o algoritmo de Quadtree para gerar um código representativo da imagem.
* **Interface de Linha de Comando:** O programa é operado via argumentos no terminal.
* **Criação Manual de Imagens:** Permite que o usuário defina as dimensões e os pixels de uma nova imagem manualmente.
* **Banco de Imagens:** Inclui 5 imagens pré-registradas para testes rápidos.
* **Gerenciamento de Memória:** Utiliza alocação dinâmica de memória (`malloc` e `free`) para manipular as imagens e suas subdivisões.
