#include <stdio.h>
#include <string.h>

int procura(int cod);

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
    int categoria; 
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

void linhaIndicadores(void) {
    printf("+----------------------------------+------------+\n");
}

void linhatabela() {
    printf("+---------+--------------------------------+------------+---------------------------+\n");
}

void linhaGeral(void) {
    printf("+-------+------------------------------+----------------------+---------------------------+------------+----------------+\n");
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

}

//========================== Função de Guilherme =====================
void inserir(void) {

    int rep, rep2;

    do {
        printf("\nDigite o codigo da solicitacao: ");
        scanf("%d", &nucleoAux.cod);
        getchar();

        printf("Digite o nome da pessoa solicitante: ");
        fgets(nucleoAux.nome, 100, stdin);
        nucleoAux.nome[strcspn(nucleoAux.nome, "\n")] = '\0';

        printf("Digite sua matricula ou identificador institucional (0 caso nao tenha): ");
        scanf("%d", &nucleoAux.mat);
        getchar();

        printf("Digite sua idade: ");
        scanf("%d", &nucleoAux.idade);
        getchar();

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

            if(nucleoAux.tipoN <=0 || nucleoAux.tipoN >=7) {
                printf("Opção invalida, Tente novamente!\n\n");
            }

        } while (nucleoAux.tipoN < 1 || nucleoAux.tipoN > 6);

        printf("\nRecurso ou adaptacao solicitada: ");
        fgets(nucleoAux.recurso, 100, stdin);

        printf("Setor/curso relacionado: ");
        fgets(nucleoAux.curso, 100, stdin);

        printf("Data de abertura (DD/MM/AAAA): ");
        fgets(nucleoAux.dataAbertda, 11, stdin);

        do {
            printf("\nPrioridade:\n");
            printf("1 - Baixa\n");
            printf("2 - Media\n");
            printf("3 - Alta\n");

            printf("Escolha a prioridade: ");
            scanf("%d", &nucleoAux.prioridade);

            if(nucleoAux.prioridade <=0 || nucleoAux.prioridade >=7) {
                printf("Opção invalida, Tente novamente\n\n!");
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
            printf("Escolha a Categotia:");
            scanf("%d", &nucleoAux.categoria);

            if(nucleoAux.categoria <=0 || nucleoAux.categoria >=7) {
                printf("Opção invalida, Tente novamente!\n\n");
            }

        } while(nucleoAux.categoria < 1 || nucleoAux.categoria > 6);

        do {
            printf("\n\nStatus 1 a 5");
            printf("1 - Recebida\n");
            printf("2 - Em análise\n");
            printf("3 - Em atedimento\n");
            printf("4 - Concluído\n");
            printf("5 - Indeferida\n\n");
            printf("Escolha o Status: ");
            scanf("%d", &nucleoAux.status);
            getchar();

            if(nucleoAux.status <= 0 || nucleoAux.status >= 7) {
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
//========================================================================

//========================== função de whaine ============================

void leRegistro(int pos) {
 
    fseek(pnucleo, pos*sizeof(nucleo), SEEK_SET);
    fread(&nucleoAux, sizeof(nucleo), 1, pnucleo);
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
            leRegistro(posicao);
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
    int codalt, conf, rep, posicao;

    do {
        cabec();

        printf("\n\nAlterar dados da solicitacao\n\n");
        printf("Digite o Código da solicitacao que deseja alterar: ");
        scanf("%d", &codalt);

        posicao = procura(codalt);

        if (posicao == -1) {
            printf("\nSolicitacão nao encontrada!\n");
        } else {
            leRegistro(posicao);

            printf("\n\nDeseja alterar os dados desta solicitacão? (1-sim/0-nao): ");
            scanf("%d", &conf);

            if (conf == 1) {

                printf("\nDigite os novos dados da solicitacão\n\n");

                printf("Digite o codigo da solicitacao: ");
                scanf("%d", &nucleoAux.cod);
                getchar();

                printf("Digite o nome da pessoa solicitante: ");
                fgets(nucleoAux.nome, 100, stdin);
                nucleoAux.nome[strcspn(nucleoAux.nome, "\n")] = '\0';

                printf("Digite sua matricula ou identificador institucional (0 caso nao tenha): ");
                scanf("%d", &nucleoAux.mat);
                getchar();

                printf("Digite sua idade: ");
                scanf("%d", &nucleoAux.idade);
                getchar();

                do {
                    printf("\nTipo de necessidade de acessibilidade:\n");
                    printf("1 - Mobilidade\n");
                    printf("2 - Visual\n");
                    printf("3 - Auditiva\n");
                    printf("4 - Intelectual/Aprendizagem\n");
                    printf("5 - Comunicacao\n");
                    printf("6 - Outra\n\n");

                    printf("Escolha uma opcão: ");
                    scanf("%d", &nucleoAux.tipoN);

                    if (nucleoAux.tipoN < 1 || nucleoAux.tipoN > 6) {
                        printf("Opcão invalida, tente novamente!\n\n");
                    }

                } while (nucleoAux.tipoN < 1 || nucleoAux.tipoN > 6);
                getchar();

                printf("\nRecurso ou adaptacão solicitada: ");
                fgets(nucleoAux.recurso, 100, stdin);

                printf("Setor/curso relacionado: ");
                fgets(nucleoAux.curso, 100, stdin);

                printf("Data de abertura (DD/MM/AAAA): ");
                fgets(nucleoAux.dataAbertda, 11, stdin);

                do {
                    printf("\nPrioridade:\n");
                    printf("1 - Baixa\n");
                    printf("2 - Media\n");
                    printf("3 - Alta\n");

                    printf("Escolha a prioridade: ");
                    scanf("%d", &nucleoAux.prioridade);

                    if (nucleoAux.prioridade < 1 || nucleoAux.prioridade > 3) {
                        printf("Opcão invalida, tente novamente!\n\n");
                    }

                } while (nucleoAux.prioridade < 1 || nucleoAux.prioridade > 3);

                do {
                    printf("\nCategoria de atendimento:\n");
                    printf("1 - Tecnologia assistiva\n");
                    printf("2 - Acessibilidade Fisica\n");
                    printf("3 - Material Acessivel\n");
                    printf("4 - Comunicacao Acessivel\n");
                    printf("5 - Adaptacao Pedagogica\n");
                    printf("6 - Atendimento Especializado\n\n");

                    printf("Escolha a categoria: ");
                    scanf("%d", &nucleoAux.categoria);

                    if (nucleoAux.categoria < 1 || nucleoAux.categoria > 6) {
                        printf("Opcão invalida, tente novamente!\n\n");
                    }

                } while (nucleoAux.categoria < 1 || nucleoAux.categoria > 6);

                do {
                    printf("\nStatus:\n");
                    printf("1 - Recebida\n");
                    printf("2 - Em analise\n");
                    printf("3 - Em atendimento\n");
                    printf("4 - Concluida\n");
                    printf("5 - Indeferida\n\n");

                    printf("Escolha o status: ");
                    scanf("%d", &nucleoAux.status);

                    if (nucleoAux.status < 1 || nucleoAux.status > 5) {
                        printf("Opcão invalida, tente novamente!\n\n");
                    }

                } while (nucleoAux.status < 1 || nucleoAux.status > 5);
                getchar();

                printf("\nObservacao do andamento: ");
                fgets(nucleoAux.obs, 200, stdin);

                printf("\nDados alterados com sucesso!\n\n");

                fseek(pnucleo, posicao * sizeof(nucleo), SEEK_SET);
                fwrite(&nucleoAux, sizeof(nucleo), 1, pnucleo);

                leRegistro(posicao);

            } else {
                printf("\n\nAlteracão cancelada!\n\n");
            }
        }

        printf("\nDeseja atualizar outra solicitacao? (1-sim/0-nao): ");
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
             return "Prioridade Baixa";
        case 2:
            return "Prioridade Media";
        case 3:
            return "Prioridade Alta";
        default:
            return "Desconhecido";
    }
}
const char *textoCategoria(int c) {
    switch(c) {
        case 1:
            return "Tecnologia de atendiemnto";
        case 2:
            return "Acessibilidade física";
        case 3:
            return "Material acessível";
        case 4:
            return "Comunicação Acessível";
        case 5:
            return "Adaptação Especializada";
        case 6:
            return "Atendiemnto Especializado";
        default:
            return "Desconhecido";
    }
}
const char *textoStatus(int s) {
    switch(s) {
        case 1:
            return "Receber";
        case 2:
            return "Em analise";
        case 3:
            return "Em atendimento";
        case 4:
            return "Concluida";
        case 5:
            return "Indefenido";
        default:
            return "Desconhecido";
    }
}

//========================================================================

//========================== Funnção de Álvaro ==================
void listagemGeral() {
        int encontrou = 0;
    rewind(pnucleo);

            linhaGeral();
            printf("| %-5s | %-28s | %-20s | %-25s | %-27.27s | %-14.14s |\n",
                   "COD", "NOME", "TIPO", "CATEGORIA", "PRIORIDADE", "STATUS");
            linhaGeral();

    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {

        if (nucleoAux.cod !=0){
            encontrou++;

            printf("| %-5d | %-28.28s | %-20.20s | %-25.25s | %-27.27s | %-14.14s |\n", 
                    nucleoAux.cod,
                    nucleoAux.nome, 
                    textoNecessidade(nucleoAux.tipoN), 
                    textoPrioridade(nucleoAux.prioridade), 
                    textoCategoria(nucleoAux.categoria), 
                    textoStatus(nucleoAux.status));
        }
    }
    linhaGeral();
}

void listagemNecessidade(void) {

    linhatabela();
    printf("| %-7s | %-30s | %-10s | %-25s |\n", "COD", "NOME", "MATRICULA", "NECESSIDADE");
    linhatabela();

    rewind(pnucleo);
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {
        if (nucleoAux.cod != 0) {
            if (nucleoAux.tipoN == 1) {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Mobilidade");
            } else if (nucleoAux.tipoN == 2) {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Visual");
            } else if (nucleoAux.tipoN == 3) {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Auditiva");
            } else if (nucleoAux.tipoN == 4) {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Intelectual/Aprendizagem");
            } else if (nucleoAux.tipoN == 5) {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Comunicacao");
            } else if (nucleoAux.tipoN == 6) {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Outra");
            } else {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Invalido");
            }
        }
    }
    linhatabela();
}
//================================================================

//========================== Função de Ítalo =====================

void listagemCategoria(){

                linhatabela();
                printf("| %-7s | %-30s | %-11s | %-25s |\n", "COD", "NOME", "MATRÌCULA", "CATEGORIA");
                linhatabela();
    rewind(pnucleo);                                        
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {  
        if (nucleoAux.cod != 0) {
            if(nucleoAux.categoria == 1) {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Tecnologia assistiva");
            } else if(nucleoAux.categoria == 2){
                printf("| %-7d | %-30.30s | %-10d | %-26s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Acessibilidade Física");
            } else if(nucleoAux.categoria == 3){
                printf("| %-7d | %-30.30s | %-10d | %-26s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Material Acessível");
            } else if(nucleoAux.categoria == 4){
                printf("| %-7d | %-30.30s | %-10d | %-28s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Comunicação Acessível");
            } else if(nucleoAux.categoria == 5){
                printf("| %-7d | %-30.30s | %-10d | %-28s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Adaptação Pedagógica");
            } else if(nucleoAux.categoria == 6){
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Atendimento Especializado");
            } else {
                printf("Categoria inválida\n");
            }
        }
    }
    linhatabela();
}

void prioridade(){
       
                linhatabela();
                printf("| %-7s | %-30s | %-11s | %-25s |\n", "COD", "NOME", "MATRÌCULA", "PRIORIDADE");
                linhatabela();
    rewind(pnucleo);
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {
        if (nucleoAux.cod != 0) {
            if (nucleoAux.prioridade == 1) {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Prioridade Baixa");
            } else if (nucleoAux.prioridade == 2) {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Prioridade Media");
            } else if (nucleoAux.prioridade == 3) {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Prioridade Alta");
            } else {
                printf("| %-7d | %-30.30s | %-10d | %-25s |\n", nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Prioridade Invalida");
            }
        }
    }
    linhatabela();
}

//================================================================
//======================== Função de Felipe ======================
void listagemStatus(void) {
 
    int encontrou = 0;
 
            linhatabela();
            printf("| %-7s | %-30s | %-11s | %-25s |\n", "COD", "NOME", "MATRÌCULA", "STATUS");
            linhatabela();
    rewind(pnucleo);
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {
 
        if (nucleoAux.cod != 0) {
    if (nucleoAux.status == 1) {
        printf("| %-7d | %-30.30s | %-11d | %-25s |\n",
            nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Recebida");
    } else if (nucleoAux.status == 2) {
        printf("| %-7d | %-30.30s | %-11d | %-25s |\n",
            nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Em análise");
    } else if (nucleoAux.status == 3) {
        printf("| %-7d | %-30.30s | %-11d | %-25s |\n",
            nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Em atendimento");
    } else if (nucleoAux.status == 4) {
        printf("| %-7d | %-30.30s | %-11d | %-25s |\n",
            nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Concluída");
    } else if (nucleoAux.status == 5) {
        printf("| %-7d | %-30.30s | %-11d | %-25s |\n",
            nucleoAux.cod, nucleoAux.nome, nucleoAux.mat, "Indeferida");
    } else {
        printf("Status desconhecido.\n");
    }

    encontrou++;
}  
    }
    if (encontrou == 0) {
        printf("Nenhuma solicitação cadastrada.\n");
    }
}

void indicadores(void) {

    int total = 0, abertas = 0, concluidas = 0;
    float percentual = 0.0;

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
        }
    }
    if (total > 0) {
        percentual = (float)concluidas / total * 100;
    }
    linhaIndicadores();
    printf("| %-32s | %-10s |\n", "INDICADOR", "RESULTADO");
    linhaIndicadores();
    printf("| %-32s | %-10d |\n", "Total de solicitações", total);
    printf("| %-32s | %-10d |\n", "Solicitações em aberto", abertas);
    printf("| %-32s | %-10d |\n", "Solicitações concluídas", concluidas);
    printf("| %-32s | %-9.2f%% |\n", "Percentual de conclusão", percentual);
    linhaIndicadores();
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
