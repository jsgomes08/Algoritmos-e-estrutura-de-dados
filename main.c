#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include "cabecalho.h"

int main(void){
	printf("----------------------- \n");
	printf("Bem-vindo a loja WiFone! \n");
	printf("----------------------- \n");
	
	loja = (Loja *)malloc(sizeof(Loja));
    if (loja == NULL) {
        fprintf(stderr, "Erro ao alocar memoria para a loja\n");
        return 1;
    }
	
	unidades = 0;
	totalValor = 0;
	totalValorRealizado = 0;
	precoAtual = 0;
	carrinho = criarPilhaCarrinho();
	historico = criarPilhaHistorico();
	pedidos = criarFilaPedidios();
	inicializarLoja(loja);
	acessoPrincipal();
	
	free(loja);
	free(celulares);
	free(televisores);
	free(cliente);
	free(historico);
	free(pedidos);
	return 0;
}