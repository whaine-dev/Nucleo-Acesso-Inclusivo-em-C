#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void linha(void);
void cabec(void);
void abre_arquivo(void);

void inserir(void);
void leRegistro(int pos);
void remover(void);
int  procura(int cod);
void alterar(void);

const char *textoNecessidade(int n);
const char *textoPrioridade(int p);
const char *textoCategoria(int c);
const char *textoStatus(int s);

void listagemGeral(void);
void listagemNecessidade(void);
void listagemCategoria(void);
void prioridade(void);
void listagemStatus(void);
void indicadores(void);


void titulo(const char *texto);
void pausa(void);

int procura(int cod);

typedef struct{ 
    int cod; 
    char nome[100]; 
    int mat; 
    int idade; 
    int tipoN; 
    char recurso[100]; 
    char curso[100]; 
    char dataAberta[12]; 
    int prioridade; 
    int categoria;
    int categoria2;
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

int main(void){ 

    int op;
    abre_arquivo();

    do{ 
        cabec();
        printf("\n\n\n");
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
            listagemGeral();
            break;

        case 5:
            listagemNecessidade();
            break;

        case 6:
            listagemCategoria();
            break;

        case 7:
            prioridade();
            break;
        
        case 8:
            listagemStatus();
            break;
        
        case 9:
            indicadores();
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


void cabec(void) { 
    linha();
    printf(" NÚCLEO ACESSO INCLUSIVO ");
    linha();
}

void abre_arquivo(void) { 
   pnucleo = fopen("nucleo.txt", "r+b");
    if (pnucleo == NULL) {
        pnucleo = fopen("nucleo.txt", "w+b");
    }
    if(pnucleo == NULL) {
        printf("Erro ap abrir ou criar o arquivo");
        exit(1);
    }
}

void inserir(void) {

    int rep, rep2;

    do {
        do {
            printf("\nDigite o codigo da solicitacao: ");
            scanf("%d", &nucleoAux.cod);
            getchar();
            
        if (nucleoAux.cod == 0){
                printf("codigo invalido, tente novamente\n ");
            }    
            } while (nucleoAux.cod <= 0);

        printf("Digite o nome da pessoa solicitante: ");
        fgets(nucleoAux.nome, 100, stdin);
        nucleoAux.nome[strcspn(nucleoAux.nome, "\n")] = '\0';

        printf("Digite sua matricula ou identificador institucional (0 caso nao tenha): ");
        scanf("%d", &nucleoAux.mat);
        getchar();

        do{
            printf("Faixa étaria \n");
            printf("1- 12 a 17 anos \n");
            printf("2- 18 a 29 anos \n");
            printf("3- 30 a 59 anos \n");
            printf("4- 60 mais \n");

            printf("Escolha uma opção:");
            scanf("%d", &nucleoAux.idade);

            if (nucleoAux.idade <1 || nucleoAux.idade > 4){
                printf("Opção Invalida! escolha outra \n");

            }

        } while (nucleoAux.idade < 1 || nucleoAux.idade > 4 );

        do {
            printf("\nTipo de necessidade de acessibilidade:\n");
            printf("1 - Mobilidade\n");
            printf("2 - Visual\n");
            printf("3 - Auditiva\n");
            printf("4 - Intelectual/Aprendizagem\n");
            printf("5 - Comunicacao\n");
            printf("6 - Outra\n\n");

            printf("Escolha uma opcao: ");
            scanf("%d", &nucleoAux.tipoN);
            getchar();

            if(nucleoAux.tipoN < 0 || nucleoAux.tipoN > 6) {
                printf("Opção invalida, Tente novamente!\n\n");
            }

        } while (nucleoAux.tipoN < 1 || nucleoAux.tipoN > 6);

        printf("\nRecurso ou adaptacao solicitada: ");
        fgets(nucleoAux.recurso, 100, stdin);

        printf("Setor/curso relacionado: ");
        fgets(nucleoAux.curso, 100, stdin);

        printf("Data de abertura (DD/MM/AAAA): ");
        fgets(nucleoAux.dataAberta, 11, stdin);

        do {
            printf("\nPrioridade:\n");
            printf("1 - Baixa\n");
            printf("2 - Media\n");
            printf("3 - Alta\n");

            printf("Escolha a prioridade: ");
            scanf("%d", &nucleoAux.prioridade);

            if(nucleoAux.prioridade < 0 || nucleoAux.prioridade > 3) {
                printf("Opção invalida, Tente novamente!\n\n");
            }

        } while (nucleoAux.prioridade < 1 || nucleoAux.prioridade > 3);

        do {
            printf("\n\nCategoria de atendimento\n");
            printf("1 - Tecnologia assistiva\n");
            printf("2 - Acessibilidade Física\n");
            printf("3 - Material Acessível\n");
            printf("4 - Comunicação Acessível\n");
            printf("5 - Adaptação Pedagógica\n");
            printf("6 - Atendimento Especializado\n\n");
            printf("Escolha a Categoria:");
            scanf("%d", &nucleoAux.categoria);
            getchar();
            
            if(nucleoAux.categoria < 1 || nucleoAux.categoria > 6) {
                printf("Opção invalida, Tente novamente!\n\n");
            }
        } while(nucleoAux.categoria < 1 || nucleoAux.categoria > 6);
        
        do {
                printf("Escolha outra categoria (0 se nao tiver): ");
                scanf("%d", &nucleoAux.categoria2);
            } while (nucleoAux.categoria2 < 0 || nucleoAux.categoria2 > 6 || nucleoAux.categoria2 == nucleoAux.categoria);


        do {
            printf("\n\nStatus 1 a 5\n");
            printf("1 - Recebida\n");
            printf("2 - Em análise\n");
            printf("3 - Em atedimento\n");
            printf("4 - Concluído\n");
            printf("5 - Indeferida\n\n");
            printf("Escolha o Status: ");
            scanf("%d", &nucleoAux.status);
            getchar();

            if(nucleoAux.status < 1 || nucleoAux.status > 5) {
                printf("Opção invalida, Tente Novamente!\n\n");
            }
        }while (nucleoAux.status < 1 || nucleoAux.status > 5);

        printf("Observação do andamento: ");
        fgets(nucleoAux.obs, 200, stdin);
        
        fseek(pnucleo, 0, SEEK_END);
        fwrite(&nucleoAux, sizeof(nucleo), 1, pnucleo);

        printf("\nSolicitacao cadastrada com sucesso!\n");
        printf("\nDeseja cadastrar outra solicitacao? (1-sim/0-nao): ");
        scanf("%d", &rep);

    } while (rep == 1);

}

void leRegistro(int pos) {
 
    fseek(pnucleo, pos*sizeof(nucleo), SEEK_SET);
    fread(&nucleoAux, sizeof(nucleo), 1, pnucleo);
}
void remover(void) { 
    int codrem, op, op2, resp, posicao, mudou;

    do {
        cabec();
        printf("\n\nRemover dados da solicitação\n\n");
        printf("Digite o código da solicitação: ");
        scanf("%d", &codrem);
        posicao = procura(codrem);

        if (posicao == -1) {
            printf("\nSolicitação não encontrada!\n");
        } else {
            leRegistro(posicao);
            printf("\nSolicitação encontrada: %05d - %s\n", nucleoAux.cod, nucleoAux.nome);

            mudou = 0;

            printf("\nO que deseja remover?\n\n");
            printf("1 - Tipo de necessidade\n");
            printf("2 - Categoria\n");
            printf("3 - Prioridade\n");
            printf("4 - Status\n");
            printf("0 - Cancelar\n\n");
            printf("Escolha: ");
            scanf("%d", &op);

            switch (op) {
                case 1:
                    nucleoAux.tipoN = 0;
                    mudou = 1;
                    break;

                case 2:
                    printf("\nQual categoria deseja remover?\n\n");
                    printf("1 - A primeira: %s\n", textoCategoria(nucleoAux.categoria));
                    printf("2 - A segunda\n");
                    printf("3 - As duas\n");
                    printf("0 - Cancelar\n\n");
                    printf("Escolha: ");
                    scanf("%d", &op2);

                    if (op2 == 1) {
                        // se existir a segunda, ela passa a ser a principal
                        if (nucleoAux.categoria2 != 0) {
                            nucleoAux.categoria = nucleoAux.categoria2;
                            nucleoAux.categoria2 = 0;
                        } else {
                            nucleoAux.categoria = 0;
                        }
                        mudou = 1;
                    } else if (op2 == 2) {
                        if (nucleoAux.categoria2 == 0) {
                            printf("\nEssa solicitação não tem segunda categoria!\n");
                        } else {
                            nucleoAux.categoria2 = 0;
                            mudou = 1;
                        }
                    } else if (op2 == 3) {
                        nucleoAux.categoria = 0;
                        nucleoAux.categoria2 = 0;
                        mudou = 1;
                    }
                    break;

                case 3:
                    nucleoAux.prioridade = 0;
                    mudou = 1;
                    break;

                case 4:
                    nucleoAux.status = 0;
                    mudou = 1;
                    break;

                default:
                    break;
            }

            if (mudou == 1) {
                fseek(pnucleo, posicao * sizeof(nucleo), SEEK_SET);
                fwrite(&nucleoAux, sizeof(nucleo), 1, pnucleo);
                printf("\nDado removido com sucesso!\n");
            } else {
                printf("\nNenhuma remoção feita.\n");
            }
        }

        printf("\nDeseja remover outro dado (1-sim/0-nao)? ");
        scanf("%d", &resp);

    } while (resp == 1);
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
    int codalt, op, op2, nova, i, rep, posicao, mudou;

    do {
        cabec();

        printf("\n\nAlterar dados da solicitação\n\n");
        printf("Digite o código da solicitação que deseja alterar: ");
        scanf("%d", &codalt);
        posicao = procura(codalt);

        if (posicao == -1) {
            printf("\nSolicitação não encontrada!\n");
        } else {
            leRegistro(posicao);
            printf("\nSolicitação encontrada: %05d - %s\n", nucleoAux.cod, nucleoAux.nome);

            mudou = 0;

            printf("\nO que deseja alterar?\n\n");
            printf("1 - Tipo de necessidade\n");
            printf("2 - Categoria\n");
            printf("3 - Prioridade\n");
            printf("4 - Status\n");
            printf("0 - Cancelar\n\n");
            printf("Escolha: ");
            scanf("%d", &op);

            switch (op) {
                case 1:
                    do {
                        printf("\nTipo de necessidade:\n");
                        for (i = 1; i <= 6; i++)
                            printf("%d - %s\n", i, textoNecessidade(i));
                        printf("Escolha o novo tipo: ");
                        scanf("%d", &nucleoAux.tipoN);

                        if (nucleoAux.tipoN < 1 || nucleoAux.tipoN > 6)
                            printf("Opção inválida, tente novamente!\n");

                    } while (nucleoAux.tipoN < 1 || nucleoAux.tipoN > 6);
                    mudou = 1;
                    break;

                case 2:
                    printf("\nQual categoria deseja alterar?\n\n");
                    printf("1 - A primeira: %s\n", textoCategoria(nucleoAux.categoria));
                    printf("2 - A segunda\n");
                    printf("3 - As duas\n");
                    printf("0 - Cancelar\n\n");
                    printf("Escolha: ");
                    scanf("%d", &op2);

                    if (op2 == 1 || op2 == 3) {
                        do {
                            printf("\nCategoria de atendimento:\n");
                            for (i = 1; i <= 6; i++)
                                printf("%d - %s\n", i, textoCategoria(i));
                            printf("Escolha a nova primeira categoria: ");
                            scanf("%d", &nova);

                            if (nova < 1 || nova > 6 || nova == nucleoAux.categoria2)
                                printf("Opção inválida, tente novamente!\n");

                        } while (nova < 1 || nova > 6 || nova == nucleoAux.categoria2);
                        nucleoAux.categoria = nova;
                        mudou = 1;
                    }

                    if (op2 == 2 || op2 == 3) {
                        do {
                            printf("\nCategoria de atendimento:\n");
                            for (i = 1; i <= 6; i++)
                                printf("%d - %s\n", i, textoCategoria(i));
                            printf("Escolha a nova segunda categoria (0 para nenhuma): ");
                            scanf("%d", &nova);

                            if (nova < 0 || nova > 6 || (nova != 0 && nova == nucleoAux.categoria))
                                printf("Opção inválida, tente novamente!\n");

                        } while (nova < 0 || nova > 6 || (nova != 0 && nova == nucleoAux.categoria));
                        nucleoAux.categoria2 = nova;
                        mudou = 1;
                    }
                    break;

                case 3:
                    do {
                        printf("\nPrioridade:\n");
                        for (i = 1; i <= 3; i++)
                            printf("%d - %s\n", i, textoPrioridade(i));
                        printf("Escolha a nova prioridade: ");
                        scanf("%d", &nucleoAux.prioridade);

                        if (nucleoAux.prioridade < 1 || nucleoAux.prioridade > 3)
                            printf("Opção inválida, tente novamente!\n");

                    } while (nucleoAux.prioridade < 1 || nucleoAux.prioridade > 3);
                    mudou = 1;
                    break;

                case 4:
                    do {
                        printf("\nStatus:\n");
                        for (i = 1; i <= 5; i++)
                            printf("%d - %s\n", i, textoStatus(i));
                        printf("Escolha o novo status: ");
                        scanf("%d", &nucleoAux.status);

                        if (nucleoAux.status < 1 || nucleoAux.status > 5)
                            printf("Opção inválida, tente novamente!\n");

                    } while (nucleoAux.status < 1 || nucleoAux.status > 5);
                    mudou = 1;
                    break;

                default:
                    break;
            }

            if (mudou == 1) {
                fseek(pnucleo, posicao * sizeof(nucleo), SEEK_SET);
                fwrite(&nucleoAux, sizeof(nucleo), 1, pnucleo);
                printf("\nDado alterado com sucesso!\n");
            } else {
                printf("\nNenhuma alteração feita.\n");
            }
        }

        printf("\nDeseja alterar outro dado (1-sim/0-nao)? ");
        scanf("%d", &rep);

    } while (rep == 1);
}

const char *textoNecessidade(int n) {
    switch(n) {
        case 1:
            return "Mobilidade";
        case 2:
            return "Visual";
        case 3:
            return "Auditiva";
        case 4:
            return "Intelectual";
        case 5:
            return "Comunicação";
        case 6:
            return "Outra";
        default:
            return "Desconhecido";
    }
}

const char *textoPrioridade(int p) {
    switch(p) {
        case 1:
             return "Baixa";
        case 2:
            return "Media";
        case 3:
            return "Alta";
        default:
            return "Desconhecido";
    }
}
const char *textoCategoria(int c) {
    switch(c) {
        case 1:
            return "Tecnologia assistiva";
        case 2:
            return "Acessibilidade física";
        case 3:
            return "Material acessível";
        case 4:
            return "Comunicação Acessível";
        case 5:
            return "Adaptação pedagógica";
        case 6:
            return "Atendiento Especializado";
        default:
            return "Desconhecido";
    }
}
const char *textoStatus(int s) {
    switch(s) {
        case 1:
            return "Recebida";
        case 2:
            return "Em analise";
        case 3:
            return "Em atendimento";
        case 4:
            return "Concluida";
        case 5:
            return "Indeferida";
        default:
            return "Desconhecido";
    }
}

void listagemGeral(void) {
    int cont = 0;

    printf("\n=========== LISTAGEM GERAL ===========\n");

    rewind(pnucleo);

    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {

        if (nucleoAux.cod != 0) {

            printf("\n================== %d° SOLICITAÇÃO ==================\n", cont + 1);
            printf("Código: %d\n", nucleoAux.cod);
            printf("Nome: %s\n", nucleoAux.nome);
            printf("Matrícula: %d\n", nucleoAux.mat);
            printf("Tipo de necessidade: %s\n", textoNecessidade(nucleoAux.tipoN));
            printf("Prioridade: %s\n", textoPrioridade(nucleoAux.prioridade));
            printf("Categoria: %s\n", textoCategoria(nucleoAux.categoria));
            if (nucleoAux.categoria2 != 0) {
                printf("Categoria: %s\n", textoCategoria(nucleoAux.categoria2));
            }
            printf("Status: %s\n", textoStatus(nucleoAux.status));
            printf("======================================================\n");

            cont++;
        }
    }

    if (cont == 0) {
        printf("\nNenhuma solicitação cadastrada.\n");
    }

    printf("\nTotal de solicitações: %d\n", cont);
}

void listagemNecessidade(void) {
    int cont = 0;
    int tipoEscolhido;

    printf("\n=========== LISTAGEM POR TIPO DE NECESSIDADE ===========\n");
    printf("1 - Mobilidade\n");
    printf("2 - Visual\n");
    printf("3 - Auditiva\n");
    printf("4 - Intelectual/Aprendizagem\n");
    printf("5 - Comunicação\n");
    printf("6 - Outra\n");

    do {
        printf("\nEscolha o tipo de necessidade desejado: ");

        if (scanf("%d", &tipoEscolhido) != 1) {
            printf("Entrada inválida! Digite um número.\n");

            while (getchar() != '\n');
            tipoEscolhido = 0;
        }

        if (tipoEscolhido < 1 || tipoEscolhido > 6) {
            printf("Tipo inválido! Escolha de 1 a 6.\n");
        }

    } while (tipoEscolhido < 1 || tipoEscolhido > 6);

    rewind(pnucleo);

    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {

        if (nucleoAux.cod != 0 && nucleoAux.tipoN == tipoEscolhido) {

            printf("\n================== %d° SOLICITAÇÃO ==================\n", cont + 1);
            printf("Código: %d\n", nucleoAux.cod);
            printf("Nome: %s\n", nucleoAux.nome);
            printf("Matrícula: %d\n", nucleoAux.mat);
            printf("Tipo de necessidade: %s\n", textoNecessidade(nucleoAux.tipoN));
            printf("======================================================\n");

            cont++;
        }
    }

    if (cont == 0) {
        printf("\nNenhuma solicitação encontrada nesse tipo de necessidade.\n");
    }

    printf("\nTotal de solicitações encontradas: %d\n", cont);
}

void listagemCategoria(void) {
    int cont = 0;
    int categoriaEscolhida;

    printf("\n=========== LISTAGEM POR CATEGORIA ===========\n");
    printf("1 - Tecnologia assistiva\n");
    printf("2 - Acessibilidade Física\n");
    printf("3 - Material Acessível\n");
    printf("4 - Comunicação Acessível\n");
    printf("5 - Adaptação Pedagógica\n");
    printf("6 - Atendimento Especializado\n");

    do {
        printf("\nEscolha a categoria desejada: ");

        if (scanf("%d", &categoriaEscolhida) != 1) {
            printf("Entrada inválida! Digite um número.\n");

            while (getchar() != '\n');
            categoriaEscolhida = 0;
        }

        if (categoriaEscolhida < 1 || categoriaEscolhida > 6) {
            printf("Categoria inválida! Escolha de 1 a 6.\n");
        }

    } while (categoriaEscolhida < 1 || categoriaEscolhida > 6);

    rewind(pnucleo);

    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {

        if (nucleoAux.cod != 0 &&
            (nucleoAux.categoria == categoriaEscolhida ||
             nucleoAux.categoria2 == categoriaEscolhida)) {

            printf("\n================== %d° SOLICITAÇÃO ==================\n", cont + 1);
            printf("Código: %d\n", nucleoAux.cod);
            printf("Nome: %s\n", nucleoAux.nome);
            printf("Matrícula: %d\n", nucleoAux.mat);
            printf("Categoria: %s\n", textoCategoria(categoriaEscolhida));
            printf("======================================================\n");

            cont++;
        }
    }

    if (cont == 0) {
        printf("\nNenhuma solicitação encontrada nessa categoria.\n");
    }

    printf("\nTotal de solicitações encontradas: %d\n", cont);
} 

void prioridade(void) {
    int cont = 0;
    int prioridadeEscolhida;

    printf("\n=========== LISTAGEM POR PRIORIDADE ===========\n");
    printf("1 - Baixa\n");
    printf("2 - Média\n");
    printf("3 - Alta\n");

    do {
        printf("\nEscolha a prioridade desejada: ");

        if (scanf("%d", &prioridadeEscolhida) != 1) {
            printf("Entrada inválida! Digite um número.\n");

            while (getchar() != '\n');
            prioridadeEscolhida = 0;
        }

        if (prioridadeEscolhida < 1 || prioridadeEscolhida > 3) {
            printf("Prioridade inválida! Escolha de 1 a 3.\n");
        }

    } while (prioridadeEscolhida < 1 || prioridadeEscolhida > 3);

    rewind(pnucleo);

    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {

        if (nucleoAux.cod != 0 && nucleoAux.prioridade == prioridadeEscolhida) {

            printf("\n================== %d° SOLICITAÇÃO ==================\n", cont + 1);
            printf("Código: %d\n", nucleoAux.cod);
            printf("Nome: %s\n", nucleoAux.nome);
            printf("Matrícula: %d\n", nucleoAux.mat);
            printf("Prioridade: %s\n", textoPrioridade(nucleoAux.prioridade));
            printf("======================================================\n");

            cont++;
        }
    }

    if (cont == 0) {
        printf("\nNenhuma solicitação encontrada com essa prioridade.\n");
    }

    printf("\nTotal de solicitações encontradas: %d\n", cont);
}

void listagemStatus(void) {
    int cont = 0;
    int statusEscolhido;

    printf("\n=========== LISTAGEM POR STATUS ===========\n");
    printf("1 - Recebida\n");
    printf("2 - Em análise\n");
    printf("3 - Em atendimento\n");
    printf("4 - Concluída\n");
    printf("5 - Indeferida\n");

    do {
        printf("\nEscolha o status desejado: ");

        if (scanf("%d", &statusEscolhido) != 1) {
            printf("Entrada inválida! Digite um número.\n");

            while (getchar() != '\n');
            statusEscolhido = 0;
        }

        if (statusEscolhido < 1 || statusEscolhido > 5) {
            printf("Status inválido! Escolha de 1 a 5.\n");
        }

    } while (statusEscolhido < 1 || statusEscolhido > 5);

    rewind(pnucleo);

    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {

        if (nucleoAux.cod != 0 && nucleoAux.status == statusEscolhido) {

            printf("\n================== %d° SOLICITAÇÃO ==================\n", cont + 1);
            printf("Código: %d\n", nucleoAux.cod);
            printf("Nome: %s\n", nucleoAux.nome);
            printf("Matrícula: %d\n", nucleoAux.mat);
            printf("Status: %s\n", textoStatus(nucleoAux.status));
            printf("======================================================\n");

            cont++;
        }
    }

    if (cont == 0) {
        printf("\nNenhuma solicitação encontrada com esse status.\n");
    }

    printf("\nTotal de solicitações encontradas: %d\n", cont);
}

void indicadores(void) {

    int total = 0, abertas = 0, concluidas = 0, indeferidas = 0;
    float percentual = 0.0;

    printf("\n=========== Status ===========\n");

    rewind(pnucleo);
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {
        if (nucleoAux.cod != 0) {
            total++;
            if (nucleoAux.status >= 1 && nucleoAux.status <= 3) {
                abertas++;
            }
            if (nucleoAux.status == 4) {
                concluidas++;
            }
            if (nucleoAux.status == 5){
                indeferidas++;
            }
        }
    }
    if (total > 0) {
        percentual = (float)concluidas / total * 100;   
    }
   
    printf("INDICADOR                  RESULTADO\n");
    printf("Total de solicitações:        %d\n", total);
    printf("Solicitações em aberto:       %d\n", abertas);
    printf("Solicitações concluídas:      %d\n", concluidas);
    printf("Solicitações indeferidas:      %d\n", indeferidas);
    printf("Percentual de conclusão:    %.2f\n", percentual);
}
