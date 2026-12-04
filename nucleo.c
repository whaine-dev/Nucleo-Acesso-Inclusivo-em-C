#include <stdio.h>

typedef struct{ 
    int cod; 
    char nome[100]; 
    int mat; 
    int idade; 
    int tipoN; 
    char recurso[100]; 
    char curso[100]; 
    char dataAbertda[11]; 
    int prioridade; 
    char categoria[100]; 
    int status; 
    char obs[200];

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

void remover(void) { 
    int matrem, conf, resp, posicao;

    nucleoNulo.cod = 0;

    do{ 
        cabec();
        printf("\n\nRemover Cliente\n\n\n");
        printf("Digite o Código do cliente ");
        scanf("%d", &matrem);
        posicao = procura(matrem);

        if (posicao == -1)
        printf("\nCliente não encontrado!!");

        else { 
            mostre(posicao);
            printf("\n\nDeseja remover o Cliente(1-sim/0-nao)? ");
            scanf("%d", &conf);

            if (conf == 1){ 
                fseek(pnucleo,posicao*sizeof(nucleo),SEEK_SET);
                fwrite ( &nucleoNulo,sizeof(nucleo), 1, pnucleo);
                printf("\n\nCliente removido com sucesso!");
            }
                else
                printf("\nRemocão cancelada!");
        }

        printf("\n\n\nDeseja remover outro(1-sim/0-nao)? ");
        scanf("%d", &resp);

    } while (resp ==1);
}


/*=====================================================================*/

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
