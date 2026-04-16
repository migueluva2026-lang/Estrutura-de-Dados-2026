//
// Trabalho feito por: Flavio Gabriel Borges Rodrigues e Miguel de Oliveira Nascimento 
//

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
	
    int valor;
    struct No* proximo;
} No;

No* criarLista() {
	
    return NULL;
}

No* criarNo(int valor) {
	
    No* novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
    	
        printf("Erro de memoria!\n");
        return NULL;
        
    }
    novo->valor = valor;
    novo->proximo = NULL;
    
    return novo;
    
}

//  inserir no início
void inserirInicio(No** lista, int valor) {
	
    No* novo = criarNo(valor);
    if (novo == NULL) return;
    novo->proximo = *lista;
    *lista = novo;
    
}

//  inserir no final
void inserirFinal(No** lista, int valor) {
	
    No* novo = criarNo(valor);
    if (novo == NULL) return;
    if (*lista == NULL) {
    	
        *lista = novo;
        return;
        
    }
    No* temp = *lista;
    
    while (temp->proximo != NULL) {
        temp = temp->proximo;
        
    }
    temp->proximo = novo;
}

// listar
void listar(No* lista) {
    No* temp;
    if (lista == NULL) {
        printf("Lista vazia!\n");
        
        return;
    }
    temp = lista;
    
    while (temp != NULL) {
        printf("%d -> ", temp->valor);
        temp = temp->proximo;
        
        
    }
    
    printf("NULL\n");
}

// remover início
void removerInicio(No** lista) {
    No* temp;
    if (*lista == NULL) {
        printf("Lista vazia!\n");
        return;
    }
    temp = *lista;
    *lista = temp->proximo;
    free(temp);
}

// remover final
void removerFinal(No** lista) {
    No* temp;
    if (*lista == NULL) {
        printf("Lista vazia!\n");
        return;
        
    }
    if ((*lista)->proximo == NULL) {
        free(*lista);
        *lista = NULL;
        return;
        
    }
    temp = *lista;
    while (temp->proximo->proximo != NULL) {
        temp = temp->proximo;
        
    }
    free(temp->proximo);
    temp->proximo = NULL;
    
}

void inserirPosicao(No** lista, int valor, int posicao) 
{

    if (posicao <= 1 || *lista == NULL) {
        inserirInicio(lista, valor);
        return;
    }

    No* novo = criarNo(valor);
    if (novo == NULL) return;

    No* temp = *lista;
    int i = 1;

    while (i < posicao - 1 && temp->proximo != NULL) {
        temp = temp->proximo;
        i++;
    }

    novo->proximo = temp->proximo;
    temp->proximo = novo;
    printf("Valor %d inserido na posicao %d.\n", valor, i + 1);
}

// mostra o elemento na posicao escolhida (1 = primeiro)
void listarEspecifico(No* lista, int posicao) 
{

    if (lista == NULL) {
        printf("Lista vazia!\n");
        return;
    }

    if (posicao < 1) {
        printf("Posicao invalida! Informe um valor >= 1.\n");
        return;
    }

    No* temp = lista;
    int i = 1;

    while (temp != NULL && i < posicao) {
        temp = temp->proximo;
        i++;
    }

    if (temp == NULL) {
        printf("Posicao %d nao existe na lista.\n", posicao);
    } else {
        printf("Elemento na posicao %d: %d\n", posicao, temp->valor);
    }
}

// Remove o nó na posicao indicada (1 = primeiro)
void removerPosicao(No** lista, int posicao) 
{

    if (*lista == NULL) {
        printf("Lista vazia!\n");
        return;
    }

    if (posicao < 1) {
        printf("Posicao invalida! Informe um valor >= 1.\n");
        return;
    }

    if (posicao == 1) {
        removerInicio(lista);
        return;
    }

    No* temp = *lista;
    int i = 1;

    // Avanca ate o nó anterior ao que vai ser removido
    while (i < posicao - 1 && temp->proximo != NULL) {
        temp = temp->proximo;
        i++;
    }

    if (temp->proximo == NULL) {
        printf("Posicao %d nao existe na lista.\n", posicao);
        return;
    }

    No* alvo = temp->proximo;
    temp->proximo = alvo->proximo;
    printf("Elemento %d removido da posicao %d.\n", alvo->valor, posicao);
    free(alvo);
}

// Libera todos os nos da lista e a exibe vazia em seguida
void liberarLista(No** lista) 
{

    No* temp = *lista;
    No* proximo;

    while (temp != NULL) {
        proximo = temp->proximo;
        free(temp);
        temp = proximo;
    }

    *lista = NULL;
    printf("Lista liberada!\n");
    listar(*lista);
}

int main() 
{
	
    No* lista = criarLista();
    int opcao, valor, posicao;

    do {

        printf("------------------------------------------------------------------\n");
        printf("Menu de Opcoes\n");
        printf("1. Adicionar no inicio da lista\n");
        printf("2. Adicionar no final da lista\n");
        printf("3. Adicionar em um ponto especifico da lista\n");
        printf("4. Listar todos os elementos da lista\n");
        printf("5. Listar um elemento especifico da lista\n");
        printf("6. Excluir do inicio da lista\n");
        printf("7. Excluir do final da lista\n");
        printf("8. Excluir de um ponto especifico da lista\n");
        printf("9. Liberar os elementos e mostrar a lista vazia\n");
        printf("10. Terminar\n");
        printf("------------------------------------------------------------------\n");
        printf("Qual a sua opcao?\n");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                char continuar;
                do {
                    printf("Valor: ");
                    scanf("%d", &valor);
                    inserirInicio(&lista, valor);
                    printf("Deseja continuar? (s/n): ");
                    scanf(" %c", &continuar);
                } 
                while (continuar == 's');
                break;
            }
            case 2: {       
                char continuar;

                do {
                    
                    printf("Valor: ");
                    scanf("%d", &valor);
                    inserirFinal(&lista, valor);
                    printf("Deseja continuar? (s/n): ");
                    scanf(" %c", &continuar);
                }
                while (continuar == 's');
                break;
            }
            case 3:
                printf("Posicao: ");
                scanf("%d", &posicao);
                printf("Valor: ");
                scanf("%d", &valor);
                inserirPosicao(&lista, valor, posicao);
                break;
            case 4:
                listar(lista);
                
                break;
            case 5:
                printf("Posicao: ");
                scanf("%d", &posicao);
                listarEspecifico(lista, posicao);
                break;
            case 6:
                removerInicio(&lista);
                
                break;
            case 7:
                removerFinal(&lista);
                
                break;
            case 8:
                printf("Posicao: ");
                scanf("%d", &posicao);
                removerPosicao(&lista, posicao);
                break;

            case 9:
                liberarLista(&lista);
                break;
            case 10:
                break;
        }
    }while (opcao != 10);
    return 0;
}