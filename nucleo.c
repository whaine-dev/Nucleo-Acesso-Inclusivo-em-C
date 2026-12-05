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

int procura(int cod) {
 
    int proc = 0;
 
    rewind(pnucleo);
    fread(&nucleoAux, sizeof(nucleo), 1, pnucleo);
 
    while (feof(pnucleo) == 0) {
 
        if (nucleoAux.cod != 0 && nucleoAux.cod == cod) {
            return proc;
        } else {
            fread(&nucleoAux, sizeof(nucleo), 1,pnucleo);
            proc++;
        }
    }
    return -1;
}

void alterar(void) { 
    int matalt, conf, resp, posicao;

    do { 
        cabec();
        printf("\n\nAlterar dados do paciente\n\n\n");
        printf("Matricula que deseja alterar a media: ");
        scanf("%d", &matalt);

        posicao = procura(matalt);

        if (posicao == -1) {
            printf("\nCliente, não encontrado!!");
        } else { 
            mostre(posicao);
            printf("\n\nAlterar a media do aluno(1-sim/0-não)? ");
            scanf("%d", &conf);

            if (conf == 1) { 
                printf("\nDigite os novos dados do cliente\n\n");
                printf("Digite o código: ");
                scanf("%d", &nucleoAux.cod);
                getchar();

                printf("Novo nome: ");
                fgets(nucleoAux.nome, 100, stdin);

                printf("Nova matricula: ");
                scanf("%d", &nucleoAux.mat);

                printf("Nova idade: ");
                scanf("%d", &nucleoAux.idade);

                printf("Novo tipo de necessidade: ");
                scanf("%d", &nucleoAux.tipoN);
                getchar();

                printf("Nova adaptação solicitada: ");
                fgets(nucleoAux.recurso, 100, stdin);

                printf("Novo curso relacionado: ");
                fgets(nucleoAux.curso, 100, stdin);

                printf("Nova data de abertura: ");
                fgets(nucleoAux.dataAbertda, 11, stdin);

                printf("Novo tipo de prioridade\n");
                printf("\n1-baixa");
                printf("2-média\n");
                printf("3-alta\n");
                printf("\nEscolha o tipo de Prioridade: ");
                scanf("%d", &nucleoAux.prioridade);
                getchar();

                printf("Nova Categoria de atendimento: ");
                fgets(nucleoAux.categoria, 100, stdin);

                printf("Status 1 a 5: ");
                scanf("%d", &nucleoAux.status);
                getchar();

                printf("Observação do andamento: ");
                fgets(nucleoAux.obs, 200, stdin);

                printf("\nMedia alterada com sucesso! \n\n");
                fseek(pnucleo, posicao * sizeof(nucleo), SEEK_SET);
                fwrite(&nucleoAux, sizeof(nucleo), 1, pnucleo);
                mostre(posicao);
            } else {
                printf("\n\nAlteração cancelada!\n\n");
            }

        }
        printf("\n\nDeseja alterar outro (1-sim/0-nao)? ");
        scanf("%d", &resp);

    }while (resp ==1);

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
