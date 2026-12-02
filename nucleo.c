#include <stdio.h>

typedef struct{ 
    int cod; //Código da solicitação
    char nome[100]; //Nome da pessoa solicitante
    int mat; //matricula
    int idade; //idade
    int tipoN; //tipo da necessidade
    char recurso[100]; //Recurso/adaptação solicitada
    char curso[100]; //Setor/curso relacionado
    char dataAbertda[11]; //Data de abertura
    int prioridade; //Prioridade (1-baixa/2-média/3-alta)
    char categoria[100]; //Categoria(s) de atendimento
    int status; //Status (1 a 5)
    char obs[200]; //Observação do andamento:

} nucleo;

FILE *pnucleo;

nucleo nucleoAux, nucleoNulo;

void linha(void){
    int i;  

    for (i=1; i<=40; i++) {
        printf("=");
    }
    
}

void cabec(void) { 
    linha();
    printf(" Nucleo de Acessibilidade ");
    linha();
}

void abre_arquivo(void) { 
   pnucleo = fopen("nucleo.txt", "r+b");
    if (pnucleo == NULL) {
        pnucleo = fopen("nucleo.txt", "w+b");
    }

}

int main(void){ 

    int op;
    abre_arquivo();

    do{ 
        cabec();
        printf("\n\nOpcoes: \n\n\n");
        printf(" 1- Cadastrar solicitação\n\n");
        printf(" 2- Editar solicitação\n\n");
        printf(" 3- Remover Solicitação\n\n");
        printf(" 4- Listagem geral\n\n");
        printf(" 5- Listagem por tipo de necessidade\n\n");
        printf(" 6- Listagem por categoria de atendimento\n\n");
        printf(" 7- Listagem por prioridade\n\n");
        printf(" 8- Listagem por status\n\n");
        printf(" 9- Consultar indicadores\n\n");
        printf(" 0- Sair\n\n");
        linha();

        printf("\nInforme a opcao desejada: ");
        scanf("%d", &op);

        switch(op){ 
        case 1: 
            inserir(); 
            break;

        case 2: 
            alterar(); 
            break;

        case 3: 
            remover(); 
            break;

        case 4: 
            break;

        case 5: 
            break;

        case 6:
            break;

        case 7:
            break;
        
        case 8:
            break;
        
        case 9:
            break;


        case 0:
            break;
        
        default: 
            printf("\n\n\aOpcão invalida!");
            break;
    }

    } while (op != 0);

return 0;
}
