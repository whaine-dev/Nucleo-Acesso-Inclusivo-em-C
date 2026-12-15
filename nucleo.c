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

                }while (nucleoAux.idade < 1 || nucleoAux.idade > 4 );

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
                fgets(nucleoAux.dataAberta, 11, stdin);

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
                    printf("Escolha outra categoria (0 se nao tiver): ");
                    scanf("%d", &nucleoAux.categoria2);
                } while (nucleoAux.categoria2 < 0 || nucleoAux.categoria2 > 6 || nucleoAux.categoria2 == nucleoAux.categoria);
                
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

void listagemGeral() {
        int cont = 0;

    printf("\n=========== Geral ===========\n");

    rewind(pnucleo);
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {

        if (nucleoAux.cod !=0){
                printf("================== %d° solicitação ==================\n", cont + 1);
                printf("Código: %d\n", nucleoAux.cod);
                printf("Nome: %s\n", nucleoAux.nome);
                printf("Matrícula: %d\n", nucleoAux.mat);
                printf("Tipo de necessidade: %s\n", textoNecessidade(nucleoAux.tipoN));
                printf("Prioridade: %s\n", textoPrioridade(nucleoAux.prioridade)); 
                printf("Categoria: %s\n", textoCategoria(nucleoAux.categoria));
                if(nucleoAux.categoria2 != 0) {
                    printf("Categoria: %s\n", textoCategoria(nucleoAux.categoria2));
                }
                printf("Status: %s\n", textoStatus(nucleoAux.status));
                printf("================================================\n\n\n");
                cont++;
        }
    }
    
}

void listagemNecessidade(void) {
    int cont = 0;

    printf("\n=========== Tipo de Necessidade ===========\n");

    rewind(pnucleo);
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {
        if (nucleoAux.cod != 0) {
                printf("================== %d° solicitação ==================\n", cont + 1);
                printf("Código: %d\n", nucleoAux.cod);
                printf("Nome: %s\n", nucleoAux.nome);
                printf("Matrícula: %d\n", nucleoAux.mat);
                printf("Prioridade: %s\n", textoNecessidade(nucleoAux.tipoN)); 
                printf("================================================\n\n\n");
                cont++;
        }
    }
   
}

void listagemCategoria(){

    rewind(pnucleo);
    int cont = 0; 

    printf("\n=========== Categoria ===========\n");
    
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {  
        if (nucleoAux.cod != 0) {
                printf("================== %d° solicitação ==================\n", cont + 1);
                printf("Código: %d\n", nucleoAux.cod);
                printf("Nome: %s\n", nucleoAux.nome);
                printf("Matrícula: %d\n", nucleoAux.mat);
                printf("Categoria: %s\n", textoCategoria(nucleoAux.categoria));
                if(nucleoAux.categoria2 != 0) {
                    printf("Categoria: %s\n", textoCategoria(nucleoAux.categoria2));
                }
                printf("================================================\n\n\n");
                cont++;
        }
    }
}

void prioridade(){
    int cont = 0; 

    rewind(pnucleo);
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {
        if (nucleoAux.cod != 0) {
                printf("================== %d° solicitação ==================\n", cont + 1);
                printf("Código: %d\n", nucleoAux.cod);
                printf("Nome: %s\n", nucleoAux.nome);
                printf("Matrícula: %d\n", nucleoAux.mat);
                printf("Prioridade: %s\n", textoPrioridade(nucleoAux.prioridade));
                printf("================================================\n\n\n");
                cont++; 
        }
    } 
}

void listagemStatus(void) {
 
    int cont = 0;

    printf("\n=========== Prioridade ===========\n");
 
    rewind(pnucleo);
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) { 
        if (nucleoAux.cod != 0) {
            printf("================== %d° solicitação ==================\n", cont + 1);
            printf("Código: %d\n", nucleoAux.cod);
            printf("Nome: %s\n", nucleoAux.nome);
            printf("Matrícula: %d\n", nucleoAux.mat);
            printf("Status: %s\n", textoStatus(nucleoAux.status));
            printf("================================================\n\n\n");
            cont++;
        }
    }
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
