#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

// Define a "estrutura" do nó
typedef struct Node
{
    int valor;
    struct Node *esquerda;
    struct Node *direita;
} Node;

// Cria um nó
Node *criarNode(int valor)
{
    // Aloca espaço na mamória para o novo nó
    Node *novoNode = malloc(sizeof(Node));

    // Atribui ao membro valor do novo nó o valor recebido na função
    novoNode->valor = valor;
    novoNode->esquerda = NULL;
    novoNode->direita = NULL;

    // Retorna o endereço do novo nó
    return novoNode;
}

// Insere um nó na árvore
Node *inserir(Node *raiz, int valor)
{
    /* Se a raiz/nó atual (durante recursividade) não apontar para um outro nó com valor inteiro, 
    * cria um novo nó na memória através da função criarNode passando o seu valor
    */ 
    if (raiz == NULL)
    {
        return criarNode(valor);
    }
    
    /* Se o valor a ser inserido for menor que o valor da raiz/nó atual(durante recursvidade),
    * aponta para o nó da esquerda e chama a função inserir() recursivamente até que chegue até
    * o nó que aponte para NULL (vazio), entre na condicional acima (raiz == NULL)
    * e crie um novo nó na memória através da função criarNode passando o valor.
    * O novo nó criado é armazenado no ponteiro esquerda do nó atual
    */
    if (valor < raiz->valor)
    {
        raiz->esquerda = inserir(raiz->esquerda, valor);
    }
    // Acontece a mesma coisa acima, mas apontando para a direita se o valor for maior que a raiz/nó atual
    else if (valor > raiz->valor)
    {
        raiz->direita = inserir(raiz->direita, valor);
    }

    /* Após a recursividade, ao atribuir o novo nó ao membro esquerda ou direita do nó atual,
    * a função prossegue e retorna a raiz da subárvore atual. Na chamada inicial, essa raiz corresponde à raiz original
    * da árvore, mas durante as chamadas recursivas, cada nível retorna a raiz da sua própria subárvore para que os ponteiros sejam
    * religados novamente
    * 
    */
    return raiz;
}

// Menor valor da subárvore
Node *menorValor(Node *raiz)
{
    // Atribui à variével ponteiro *atual o endereço (ponteiro) do nó atual que chamou a função (nó a ser removido)
    Node *atual = raiz;

    // Faz o loop até que não encontre mais nós à 'esquerda'
    while (atual && atual->esquerda != NULL)
    {
        atual = atual->esquerda;
    }

    // Retorna o nó mais à esquerda da subárvore, que será o menor valor da subárvore direita
    return atual;
}

// Remover nó
Node *remover(Node *raiz, int valor)
{
    // Verifica se a raiz/nó atual aponta para um endereço (nó) com valor inteiro
    if (raiz == NULL)
    {
        return NULL;
    }
    
    // Verifica por qual ramificação seguir. Se o valor a ser excluído for menor
    // que o o valor da raiz/nó atual, segue pela esquerda.
    // A condicional segue se chamando recursivamente até que o valor a ser removido
    // seja igual ao nó atual, e aí joga para a condição 'else'
    if (valor < raiz->valor)
    {
        raiz->esquerda = remover(raiz->esquerda, valor);
    }
    else if (valor > raiz->valor)
    {
        raiz->direita = remover(raiz->direita, valor);
    }
    else{
        // Caso não tenha filhos (nós esquerda e direita), simplesmente libera o nó
        // em questão (sendo que nó vai ser igual a valor) da memória e retorna NULL para que o nó anterior agora aponte
        // para NULL (vazio) 
        if (raiz->esquerda == NULL && raiz->direita == NULL)
        {
            free(raiz);
            return NULL;
        }

        // Caso o nó a ser removido tenha apenas filho à direita
        if (raiz->esquerda == NULL)
        {
            // Cria um ponteiro temporário *temp apontando para o filho da direita do nó a ser removdo. Aqui nós apenas guardamos o enderçeo
            // do filho da direita antes de liberar o nó atual
            Node *temp = raiz->direita;
            // Libera da memória o nó a ser removido, removendo-o
            free(raiz);
            // Retorna o nó criado temporariamente (com a referência aos seus filhos), que é o nó à direita do que foi removido,
            // e atribui esse nó à sua última chamada recursiva, que seria ao último nó passado como parâmetro em raiz->direita = remover(raiz->direita, valor)
            return temp;
        }

        // Caso apenas fiho à esquerda, mesma coisa que o acima
        if (raiz->direita == NULL)
        {
            Node *temp = raiz->esquerda;
            free(raiz);
            return temp;
        }

        // Caso o nó a ser removido tenha os dois filhos (direita e esquerda), cria uma variável ponteiro temp (temporária),
        // e chama a função menorValor passando o nó à direita do nó atual (ou seja, o maior valor para o qual o nó a ser removido aponta).
        // Faremos a reordenação da árvore utilizando a substituição pelo sucessor em ordem (menor valor da subárvore da direita).
        // em *temp nós receberemos o endereçodo menor nó da subárvore da direita do nó a ser removido 
        Node *temp = menorValor(raiz->direita);
        // Copia o valor do sucessor em ordem (menor valor da subárvore direita) para o membro valor do nó atual
        raiz->valor = temp->valor;
        // Faz o membro 'direita' do nó que agora substituiu o nó removido chamar a função remover() recursivamente,
        // passando como parâmetro seu membro 'direita' (ou seja, o próximo nó à sua direita) e o seu próprio valor.
        // Assim, remove o nó sucessor que teve seu valor copiado para o nó atual. O retorno de remover()
        // será usado para atualizar corretamente a ligação da subárvore direita
        raiz->direita = remover(raiz->direita, temp->valor);
    }

    // Retorna a raiz da subárvore atual para que os ponteiros se liguem corretamente
    return raiz;
}

// Busca em Pré-Ordem
void preOrdem(Node *raiz)
{
    // Verifica se a árvore está vazia
    if (raiz != NULL)
    {
        // Imprime o valor do nó atual (na primeira chamada, o primeiro valor será a raiz original da árvore)
        printf("%d ", raiz->valor);
        // Chamada recursiva da função preOrdem() passando o nó à esquerda do nó atual como argumento. Essa chamada recursiva continuará acontecendo
        // até que chegue ao úlitmo nó à esquerda. Então, vai "voltando", finalizando as chamadas das funções nível a nível e, se em algum momento um
        // nó apontar para um nó à direita (preOrdem(raiz->direita)), chama novamente recursivamente para imprimir o nó à direita do nó atual
        // Dessa forma, teremos todos os nós da subárvore esquerda impressos e depois passamos para a 1ª chamada recursiva de preOrdem(raiz->direita)
        // onde iremos começar a imprimir os nós da subárvore da direita
        preOrdem(raiz->esquerda);
        preOrdem(raiz->direita);
    }
}

// Busca Em Ordem
void emOrdem(Node *raiz)
{
    if (raiz != NULL)
    {
        emOrdem(raiz->esquerda);
        printf("%d ", raiz->valor);
        emOrdem(raiz->direita);
    }
}

// Busca em Pós-Ordem
void posOrdem(Node *raiz)
{
    if (raiz != NULL)
    {
        posOrdem(raiz->esquerda);
        posOrdem(raiz->direita);
        printf("%d ", raiz->valor);
    }
}

// Liberar memória
void liberarArvore(Node *raiz)
{
    if (raiz != NULL)
    {
        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);
        free(raiz);
    }
}

int main()
{
    setlocale(LC_ALL, "pt_BR.UTF-8");

    // Cria um ponteiro raiz da árvore sem valor
    Node *raiz = NULL;

    int opcao;
    int valor;

    do
    {
        printf("\n*** MENU DE OPÇÕES ***\n");
        printf("1 - Incluir nó\n");
        printf("2 - Remover nó\n");
        printf("3 - Buscar pré-ordem\n");
        printf("4 - Buscar em ordem\n");
        printf("5 - Buscar pós-ordem\n");
        printf("0 - Encerrar\n");
        printf("\nOpção: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
            case 1:
                printf("Valor a inserir: ");
                scanf("%d", &valor);

                raiz = inserir(raiz, valor);

                break;

            case 2:
                printf("Valor a remover: ");
                scanf("%d", &valor);

                raiz = remover(raiz, valor);

                break;

            case 3:
                printf("Pré-Ordem: ");
                preOrdem(raiz);
                printf("\n");
                break;

            case 4:
                printf("Em Ordem: ");
                emOrdem(raiz);
                printf("\n");
                break;

            case 5:
                printf("Pós-Ordem: ");
                posOrdem(raiz);
                printf("\n");
                break;

            case 0:
                printf("Programa encerrado.\n");
                break;

            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 0);

    liberarArvore(raiz);

    return 0;
}