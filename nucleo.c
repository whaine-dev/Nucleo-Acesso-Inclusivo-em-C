void linhaGeral(void) {
    printf("+-------+------------------------------+----------------------+---------------------------+------------+----------------+\n");
}

void listagemGeral() {

    rewind(pnucleo);

    linhaGeral();
    printf("| %-5s | %-28s | %-20s | %-25s | %-10s | %-14s |\n",
           "COD", "NOME", "TIPO", "CATEGORIA", "PRIORIDADE", "STATUS");
    linhaGeral();

    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {

        if (nucleoAux.cod != 0) {

            printf("| %05d | %-28.28s | %-20.20s | %-25.25s | %-10.10s | %-14.14s |\n",
                   nucleoAux.cod,
                   nucleoAux.nome,
                   textoNecessidade(nucleoAux.tipoN),
                   textoCategoria(nucleoAux.categoria),
                   textoPrioridade(nucleoAux.prioridade),
                   textoStatus(nucleoAux.status));

            //so para informar que essa parte é caso o solicitante escolha outra categoria
            if (nucleoAux.categoria2 != 0) {
                printf("| %-5s | %-28s | %-20s | %-25.25s | %-10s | %-14s |\n",
                       "", "", "", textoCategoria(nucleoAux.categoria2), "", "");
            }
        }
    }

    linhaGeral();
}
