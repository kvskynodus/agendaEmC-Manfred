#include <stdio.h>
#include <string.h>

#define MAX 100
#define ARQUIVO "contatos.txt"

// um contato: nome e telefone guardados juntos
typedef struct{
    char nome[50];
    char telefone[20];
}Contato;

// apaga a tela e leva o cursor para o canto (sequencia ANSI, portavel)
void limparTela(void){
    printf("\033[2J\033[H");
}

// barra de titulo: negrito, letra branca, fundo azul
void titulo(void){
    printf("\033[1;37;44m           AGENDA DE CONTATOS           \033[0m\n");
}

// mostra o menu numa moldura, com a barra de status embaixo
void menu(int total){
    printf("\033[36m");
    printf("+--------------------------------------+\n");
    printf("|  1 - Incluir contato                 |\n");
    printf("|  2 - Listar contatos                 |\n");
    printf("|  3 - Consultar contato pelo nome     |\n");
    printf("|  4 - Excluir contato                 |\n");
    printf("|  5 - Sair                            |\n");
    printf("+------------ %3i de %3i contatos -----+\n", total, MAX);
    printf("\033[0m");
    printf("Opcao: ");
}

// le os contatos do arquivo e devolve quantos foram lidos
int carregar(Contato agenda[]){
    // variaveis
    FILE *arq;
    int total = 0;

    // entrada
    arq = fopen(ARQUIVO, "r");
    if(arq == NULL){
        // primeira execucao: o arquivo ainda nao existe
        return 0;
    }

    // processamento: cada contato ocupa duas linhas (nome, depois telefone)
    while(total < MAX && fscanf(arq, " %49[^\n] %19[^\n]", agenda[total].nome, agenda[total].telefone) == 2){
        total++;
    }
    fclose(arq);

    return total;
}

// grava todos os contatos no arquivo, apagando a versao anterior
void gravar(Contato agenda[], int total){
    // variaveis
    FILE *arq;
    int i;

    arq = fopen(ARQUIVO, "w");
    if(arq == NULL){
        printf("\033[31mErro ao gravar o arquivo.\033[0m\n");
        return;
    }

    // saida
    for(i = 0; i < total; i++){
        fprintf(arq, "%s\n%s\n", agenda[i].nome, agenda[i].telefone);
    }
    fclose(arq);
}

// inclui um contato no fim do vetor e devolve a nova quantidade
int incluir(Contato agenda[], int total){
    if(total >= MAX){
        printf("\033[31mAgenda cheia\033[0m\n");
        return total;
    }

    // entrada
    printf("Nome: ");
    scanf(" %49[^\n]", agenda[total].nome);
    printf("Telefone: ");
    scanf(" %19[^\n]", agenda[total].telefone);

    // saida
    printf("\033[32mContato incluido.\033[0m\n");
    return total + 1;
}

// mostra todos os contatos, na ordem em que entraram
void listar(Contato agenda[], int total){
    // variaveis
    int i;

    if(total == 0){
        printf("\033[33mAgenda vazia.\033[0m\n");
        return;
    }

    // saida
    printf("\033[1mContatos cadastrados:\033[0m\n");
    for(i = 0; i < total; i++){
        printf("%3i) %s - %s\n", i + 1, agenda[i].nome, agenda[i].telefone);
    }
}

// mostra todos os contatos com o nome informado
void consultar(Contato agenda[], int total){
    // variaveis
    char busca[50];
    int i;
    int achados = 0;

    // entrada
    printf("Nome: ");
    scanf(" %49[^\n]", busca);

    // processamento e saida
    for(i = 0; i < total; i++){
        if(strcmp(agenda[i].nome, busca) == 0){
            printf("%s - %s\n", agenda[i].nome, agenda[i].telefone);
            achados++;
        }
    }
    if(achados == 0){
        printf("\033[31mContato nao encontrado\033[0m\n");
    }
}

// exclui o primeiro contato com o nome informado e devolve a nova quantidade
int excluir(Contato agenda[], int total){
    // variaveis
    char busca[50];
    int i;
    int pos = -1;

    // entrada
    printf("Nome: ");
    scanf(" %49[^\n]", busca);

    // processamento: procura a posicao
    for(i = 0; i < total && pos == -1; i++){
        if(strcmp(agenda[i].nome, busca) == 0){
            pos = i;
        }
    }
    if(pos == -1){
        printf("\033[31mContato nao encontrado\033[0m\n");
        return total;
    }

    // quem vem depois anda uma posicao para tras (struct copia tudo de uma vez)
    for(i = pos; i < total - 1; i++){
        agenda[i] = agenda[i + 1];
    }

    // saida
    printf("\033[32mContato excluido.\033[0m\n");
    return total - 1;
}

int main(void){
    // variaveis
    Contato agenda[MAX];
    int total;
    char opcao;

    // entrada: recupera o que foi gravado na execucao anterior
    total = carregar(agenda);

    limparTela();
    titulo();
    do{
        menu(total);
        scanf(" %c", &opcao);
        limparTela();
        titulo();

        // processamento
        switch(opcao){
            case '1':
                total = incluir(agenda, total);
                gravar(agenda, total);
                break;
            case '2':
                listar(agenda, total);
                break;
            case '3':
                consultar(agenda, total);
                break;
            case '4':
                total = excluir(agenda, total);
                gravar(agenda, total);
                break;
            case '5':
                printf("Saindo...\n");
                break;
            default:
                printf("\033[31mOpcao invalida.\033[0m\n");
        }
    }while(opcao != '5');

    return 0;
}
