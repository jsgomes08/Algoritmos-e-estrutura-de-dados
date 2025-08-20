#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include "cabecalho.h"

PilhaHistorico* criarPilhaHistorico(void){
	PilhaHistorico* p = (PilhaHistorico*)malloc(sizeof(PilhaHistorico));
	p->topo = NULL;
	return p;
}

void pushHistorico(PilhaHistorico *p, Compra *c, Cliente *cliente){
	HistoricoNo* novoNo = (HistoricoNo*)malloc(sizeof(HistoricoNo));
	novoNo->compra = c;
	novoNo->cliente = cliente;
	novoNo->prox = p->topo;
	p->topo = novoNo;
}

void imprimeHistorico(PilhaHistorico* historico){
	printf("\nUltimas compras realizadas: \n");
	HistoricoNo* atual = historico->topo;
	while(atual != NULL){
		printf("Nome: %s. Pedido: %d Unidade(s) de %s. R$%.2f. Total: R$%.2f.\n",atual->cliente->nome, atual->compra->unidades, atual->compra->produto->nome, atual->compra->produto->preco, (atual->compra->unidades * atual->compra->produto->preco));
		atual = atual->prox;
	}
}

Compra* popHistorico(PilhaHistorico* p){
	if(historicoVazio(p)){
		printf("histórico já está vazio.\n");
		exit(1);
	}
	HistoricoNo* temp = p->topo;
	Compra* c = temp->compra;
	p->topo = temp->prox;
	free(temp);
	return c;
}

int historicoVazio(PilhaHistorico* p){
	return (p->topo == NULL);
}

void limpaHistorico(PilhaHistorico* historico){
	while( !historicoVazio(historico) ){
		Compra* c = popHistorico(historico);
		free(c);
	}
}

void copiaPilhaHistorico(PilhaCarrinho* carrinho, PilhaHistorico* historico) {
    PilhaCarrinho* temp = criarPilhaCarrinho();

    while (!carrinhoVazio(carrinho)) {
        Compra* compra = popCarrinho(carrinho);
        pushCarrinho(temp, compra);
    }
	
    while (!carrinhoVazio(temp)) {
        compra = popCarrinho(temp);
        Compra* copiaCompra = (Compra*)malloc(sizeof(Compra));
        copiaCompra->produto = compra->produto;
        copiaCompra->unidades = compra->unidades;
        pushHistorico(historico, copiaCompra, cliente);
        free(compra);
    }
	
    free(temp);
}

PilhaCarrinho* criarPilhaCarrinho(void){
	PilhaCarrinho* p = (PilhaCarrinho*)malloc(sizeof(PilhaCarrinho));
	p->topo = NULL;
	return p;
}

void pushCarrinho(PilhaCarrinho *p, Compra *c){
	CarrinhoNo* novoNo = (CarrinhoNo*)malloc(sizeof(CarrinhoNo));
	novoNo->compra = c;
	novoNo->prox = p->topo;
	p->topo = novoNo;
}

int carrinhoVazio(PilhaCarrinho* p){
	return (p->topo == NULL);
}

Compra* popCarrinho(PilhaCarrinho* p){
	if(carrinhoVazio(p)){
		printf("carrinho ja esta vazio.\n");
		exit(1);
	}
	CarrinhoNo* temp = p->topo;
	Compra* c = temp->compra;
	p->topo = temp->prox;
	free(temp);
	return c;
}

void imprimeCarrinho(PilhaCarrinho* carrinho){
	printf("\nCarrinho de compras: \n");
	CarrinhoNo* atual = carrinho->topo;
	while(atual != NULL){
		printf("%d Unidade(s) de %s. R$%.2f. Total: R$%.2f.\n",atual->compra->unidades, atual->compra->produto->nome, atual->compra->produto->preco, (atual->compra->unidades * atual->compra->produto->preco));
		atual = atual->prox;
	}
	printf("Valor total do carrinho: R$%.2f\n", totalValor);
}

void verCarrinho(PilhaCarrinho* carrinho){
	int entrada;
	imprimeCarrinho(carrinho);
	printf("1. Remover ultimo item adicionado:  2. Limpar carrinho:  3. Finalizar compra:  4. Continuar comprando:\n");
	do{
		scanf("%d", &entrada);
		if(entrada == 1){
			Compra* c = popCarrinho(carrinho);
			totalValor -= (c->unidades * c->produto->preco);
			free(c);
			printf("Produto removido do carrinho de compras.");
			verCarrinho(carrinho);
		}
		else if(entrada == 2){
			limpaCarrinho(carrinho);
			totalValor = 0;
			printf("Carrinho vazio.");
			verCarrinho(carrinho);
		}
		else if(entrada == 3){
			finalizarCompra(carrinho);
		}
		else if(entrada == 4){
			buscarProduto();
		}
		else{
			printf("Entrada invalida! Por favor, declare novamente.\n");
		}
		
	}while(entrada != 1 && entrada != 2 && entrada != 3 && entrada != 4 && entrada != 0);
	
}

void limpaCarrinho(PilhaCarrinho* carrinho){
	while( !carrinhoVazio(carrinho) ){
		Compra* c = popCarrinho(carrinho);
		free(c);
	}
}

FilaPedidos* criarFilaPedidios(void){
	FilaPedidos* pedidos = (FilaPedidos*)malloc(sizeof(FilaPedidos));
	pedidos->inicio = NULL;
	pedidos->fim = NULL;
	return pedidos;
}

void inserePedidos(FilaPedidos* pedidos, Cliente* cliente){
	PedidosNo* novo = (PedidosNo*)malloc(sizeof(PedidosNo));
	novo->cliente = cliente;
	novo->prox = NULL;
	
	if(pedidos->inicio == NULL)
		pedidos->inicio = novo;
	else
		pedidos->fim->prox = novo;
	pedidos->fim  = novo;
}

Cliente* retiraPedidos(FilaPedidos* pedidos){
	PedidosNo* remove = pedidos->inicio;
	Cliente* cliente = remove->cliente;
	pedidos->inicio = remove->prox;
	
	if(pedidos->inicio == NULL)
		pedidos->fim = NULL;
	free(remove);
	return cliente;
}

int pedidosVazio(FilaPedidos* pedidos){
	return(pedidos->inicio == NULL);
}

void limpaPedidos(FilaPedidos* pedidos){
	while( !pedidosVazio(pedidos) ){
		Cliente* c = retiraPedidos(pedidos);
		free(c);
	}
}

void imprimePedidos(FilaPedidos* pedidos){
	printf("Envios pendentes:\n");
	PedidosNo* i;
	for(i = pedidos->inicio; i !=NULL; i = i->prox){
		printf("Nome: %s. Pendente confirmacao de envio.\n", i->cliente->nome);
	}
}

void inicializarLoja(Loja *loja){
    const char nomesCelulares[3][20] = {"Iphone 15", "Xiaomi 13", "Galaxy S23"};
    const char nomesTelevisores[3][20] = {"TV Samsung 80 pol", "TV Samsung 70 pol", "TV Samsung 60 pol"};
    const float precosCelulares[3] = {6000.00, 5000.00, 4000.00};
    const float precosTelevisores[3] = {8000.00, 7000.00, 6000.00};

    loja->celulares = (Produto *)malloc(3 * sizeof(Produto));
	loja->televisores = (Produto *)malloc(3 * sizeof(Produto));

    for (int i = 0; i < 3; i++) {
        strcpy(loja->celulares[i].nome, nomesCelulares[i]);
        loja->celulares[i].preco = precosCelulares[i];
        loja->celulares[i].quantidade = 10;
    }

     for (int i = 0; i < 3; i++) {
        strcpy(loja->televisores[i].nome, nomesTelevisores[i]);
        loja->televisores[i].preco = precosTelevisores[i];
        loja->televisores[i].quantidade = 10;
    }
}

void acessoPrincipal(){
	
	int entrada;
	do{
		printf("Escolha como quer acessar: \n");
		printf("1. Admin\n2. Cliente\n0. Sair\n");
		
		scanf("%d", &entrada);
			
		if(entrada == 1){
			acessoAdmin();
		}
		else if(entrada == 2){
			acessoCliente();
		}
		else if(entrada == 0){
			printf("Obrigado pela visita, volte sempre!");
		}
		else{
			printf("Entrada invalida! Por favor, declare novamente.\n");
		}
		
	}while(entrada != 1 && entrada != 2 && entrada != 0);
	
}

void acessoAdmin(){
	printf("\nAcesso como Admin.\n");
	sleep(2);
	verificaSenha();
	opcoesAdmin();
}

void verificaSenha(){
	char senhaDeAcesso[10];
	char senhaInformada[10];
	int entrada;
	
	strcpy(senhaDeAcesso, "adm123");
	
	do{
		printf("Informe sua senha: \n");
		scanf("%s", senhaInformada);
		
		printf((strcmp(senhaInformada, senhaDeAcesso) == 0) ? "\nAcesso concedido!\n" : "\nSenha incorreta, por favor tente novamente!\n");
	}while(strcmp(senhaInformada, senhaDeAcesso) != 0);
}

void opcoesAdmin(){
	int entrada;
	printf("Escolha o que deseja: \n");
	printf("1. Cadastrar novo item: \n2. Verificar estoque: \n3. Verificar compras:\n4. Envio de pedidos: \n0. Voltar\n");
	
	do{
		scanf("%d", &entrada);
		if(entrada == 1){
			cadastrarNovoItem();
		}
		else if(entrada == 2){
			verificarEstoqueTotal(loja);
		}
		else if(entrada == 3){
			verificarComprasRealizadas();
		}
		else if(entrada == 4){
			envioPedidos(pedidos);
		}
		else if(entrada == 0){
			acessoPrincipal();
		}
		else{
			printf("Entrada invalida! Por favor, declare novamente.\n");
		}
		
	}while(entrada != 1 && entrada != 2 && entrada != 3 && entrada != 0);
}

void cadastrarNovoItem(){
	
	int entrada;
	printf("Informe qual produto voce quer adicionar: \n1.Celulares:  2.Televisores\n");
	
	do{
		scanf("%d", &entrada);
		
		if(entrada == 1){
			cadastrarNovoCelular(loja);
		}
		else if(entrada == 2)
			cadastrarNovoTelevisor(loja);
		else
			printf("Opcao invalida! Por favor, selecione novamente.\n");
	}while(entrada != 1 && entrada != 2);
}

void cadastrarNovoCelular(Loja *loja){
	int entrada, opcao, opcaoRetorno, unidadesNovas;
	
	printf("Selecione o modelo: \n");
	
	for (int i = 0; i < 3; i++) {
		printf("%d. %s: \n", (i + 1), loja->celulares[i].nome);
	}
	
	do{
		scanf("%d", &entrada);
		if(entrada >= 1 && entrada <= 3){
			pedido = &loja->celulares[entrada - 1].quantidade;
			
			printf("Voce selecionou %s. \nQuantas unidades deseja adicionar: ", loja->celulares[entrada - 1].nome);
			scanf("%d", &unidadesNovas);
			
			printf("Deseja adicionar %d unidades ao produto %s? \n1.Sim:  2.Nao:  \n", unidadesNovas, loja->celulares[entrada - 1].nome);
			
			do{
				scanf("%d", &opcao);
				if(opcao == 1){
					*pedido += unidadesNovas;
					printf("Produto cadastrado com sucesso! Estoque atual: \n%s: %d unidades.\n", loja->celulares[entrada - 1].nome, *pedido);
					sleep(2);
					
					printf("Pressione 0 para voltar: ");
					do{
						scanf("%d", &opcaoRetorno);
						if(opcaoRetorno == 0)
							opcoesAdmin();
						else
							printf("Opcao invalida! Pressione 0 para voltar: ");
					}while(opcaoRetorno != 0);
					
				}
				else if(opcao == 2){
					printf("Produto nao cadastrado!\n");
					sleep(2);
					cadastrarNovoCelular(loja);
				}
				else
					printf("Opcao invalida! Por favor, selecione novamente.\n");
			}while(opcao != 1 && opcao != 2);
		}
		else
			printf("Opcao invalida! Por favor, selecione novamente.\n");
	}while(entrada < 1 || entrada > 3);	
}

void cadastrarNovoTelevisor(Loja *loja){
	int entrada, opcao, opcaoRetorno, unidadesNovas;
	printf("Selecione o modelo: \n");
	
	for (int i = 0; i < 3; i++) {
		printf("%d. %s: \n", (i + 1), loja->televisores[i].nome);
	}
	
	do{
		scanf("%d", &entrada);
		if(entrada >= 1 && entrada <= 3){
			pedido = &loja->televisores[entrada - 1].quantidade;
			
			printf("Voce selecionou %s. \nQuantas unidades deseja adicionar: ", loja->televisores[entrada - 1].nome);
			scanf("%d", &unidadesNovas);
			
			printf("Deseja adicionar %d unidades ao produto %s? \n1.Sim:  2.Nao:  \n", unidadesNovas, loja->televisores[entrada - 1].nome);
			
			do{
				scanf("%d", &opcao);
				if(opcao == 1){
					*pedido += unidadesNovas;
					printf("Produto cadastrado com sucesso! Estoque atual: \n%s: %d unidades.\n", loja->televisores[entrada - 1].nome, *pedido);
					sleep(2);
					
					printf("Pressione 0 para voltar: ");
					do{
						scanf("%d", &opcaoRetorno);
						if(opcaoRetorno == 0)
							opcoesAdmin();
						else
							printf("Opcao invalida! Pressione 0 para voltar: ");
					}while(opcaoRetorno != 0);
					
				}
				else if(opcao == 2){
					printf("Produto nao cadastrado!\n");
					sleep(2);
					cadastrarNovoTelevisor(loja);
				}
				else
					printf("Opcao invalida! Por favor, selecione novamente.\n");
			}while(opcao != 1 && opcao != 2);
		}
		else
			printf("Opcao invalida! Por favor, selecione novamente.\n");
	}while(entrada < 1 || entrada > 3);	
}

void verificarEstoqueTotal(Loja *loja) {
	int entrada;
    printf("Estoque total da loja: \n");

    for (int i = 0; i < 3; i++) {
        printf("%s: %d\n", loja->celulares[i].nome, loja->celulares[i].quantidade);
    }

    for (int i = 0; i < 3; i++) {
        printf("%s: %d\n", loja->televisores[i].nome, loja->televisores[i].quantidade);
    }

	sleep(2);
	printf("Pressione 0 para voltar: ");
	
	do{
		scanf("%d", &entrada);
		if(entrada == 0)
			opcoesAdmin();
		else
			printf("Opcao invalida! Pressione 0 para voltar: ");
	}while(entrada != 0);
}

void verificarComprasRealizadas(){
	int entrada;
	imprimeHistorico(historico);
	sleep(2);
	printf("Pressione 0 para voltar: ");
	
	do{
		scanf("%d", &entrada);
		if(entrada == 0)
			opcoesAdmin();
		else
			printf("Opcao invalida! Pressione 0 para voltar: ");
	}while(entrada != 0);
}

void envioPedidos(FilaPedidos* pedidos){
	int entrada;
	if(pedidosVazio(pedidos)){
		printf("Nao ha pedidos pendentes para mostrar.\n");
		sleep(2);
		opcoesAdmin();
	}
	else{
		imprimePedidos(pedidos);
		sleep(2);
		printf("Confirmar envio de proximo pedido? 1.Sim:  2.Não: \n");
		do{
		scanf("%d", &entrada);
		
		if(entrada == 1){
			confirmaEnvio(pedidos);
		}
		else if(entrada == 2)
			opcoesAdmin();
		else
			printf("Opcao invalida! Por favor, selecione novamente.\n");
	}while(entrada != 1 && entrada != 2);
	}
}

void confirmaEnvio(FilaPedidos* pedidos){
	Cliente* cliente = retiraPedidos(pedidos);
	printf("Confirmando envio...\n");
	sleep(2);
	printf("Pedido enviado para %s no endereço %sFoi enviado uma mensagem de confirmacao para o email %s.\n", cliente->nome, cliente->endereco, cliente->email);
	envioPedidos(pedidos);
	
}

void acessoCliente(){
	printf("\nAcesso como Cliente.\n");
	sleep(2);
	cliente = (Cliente *)malloc(sizeof(Cliente));
	printf("Por favor, insira seu nome: \n");
	
	char nome[20];
	scanf("%s", nome);
	strcpy(cliente->nome, nome);
	
	printf("Bem-vindo(a), %s.\n", cliente->nome);
	opcoesCliente();
}

void opcoesCliente(){
	int entrada;
	printf("Escolha o que deseja:\n1.Buscar produto:  0.Voltar: \n");
	do{
		scanf("%d", &entrada);
		if(entrada == 1){
			buscarProduto();
		}else if(entrada == 0){
			acessoPrincipal();
		}
		else{
			printf("Opcao invalida! Escolha o que deseja:\n1.Buscar produto:  0.Voltar: \n");
		}
		
	}while(entrada != 1 && entrada != 0);
}

void buscarProduto(){
	int entrada;
	printf("Escolha a opcao desejada:\n1. Celulares:  2.Televisores:  0.Voltar:\n");
	
	do{
		scanf("%d", &entrada);
		if(entrada == 1){
			abrirCelulares(loja);
		}else if(entrada == 2){
			abrirTelevisores(loja);
		}
		else if(entrada == 0){
			opcoesCliente();
		}
		else{
			printf("Opcao invalida! Escolha a opcao desejada:\n1. Celulares:  2.Televisores:  0.Voltar: \n");
		}
		
	}while(entrada != 1 && entrada != 2 && entrada != 0);
}

void abrirCelulares(Loja *loja){
	int entrada, opcao;
	printf("Selecione o produto desejado: \n");
	
	for (int i = 0; i < 3; i++) {
		printf("%d. %s: R$%.2f\n", (i + 1), loja->celulares[i].nome, loja->celulares[i].preco);
    }
	
	do{
		scanf("%d", &entrada);

        if(entrada >= 1 && entrada <= 3){
			printf("%s R$%.2f. Deseja compra-lo?\n1. Sim  2. Não\n", loja->celulares[entrada - 1].nome, loja->celulares[entrada - 1].preco);
			
            do{
				scanf("%d", &opcao);
				
				if(opcao == 1)
					comprarCelular(loja, carrinho);
				else if(opcao == 2)
					abrirCelulares(loja);
				else
					printf("Opcao invalida. Deseja compra-lo?\n1. Sim  2. Não\n");
				
			}while (opcao != 1 && opcao != 2);
			
        }else
			printf("Opcao invalida! Por favor, selecione novamente.\n");
		
	}while(entrada < 1 || entrada > 3);	
}

void comprarCelular(Loja *loja, PilhaCarrinho *carrinho){
	int entrada, opcao;
	printf("\nPor favor selecione novamente o produto para adicionar ao carrinho de compras: \n");
	
	for(int i = 0; i < 3; i++){
		printf("%d. %s: R$ %.2f\n", (i + 1), loja->celulares[i].nome, loja->celulares[i].preco);
	}
	
	scanf("%d", &entrada);
	printf("Quantas unidades: ");
	scanf("%d", &unidades);
	
	if( verificaEstoque(&loja->celulares[entrada - 1], unidades) ){
		precoAtual = loja->celulares[entrada - 1].preco * unidades;
		compra = (Compra *)malloc(sizeof(Compra));
		compra->produto = &loja->celulares[entrada - 1];
		compra->unidades = unidades;
		printf("%d Unidade(s) de %s R$%.2f Total: R$%.2f.\n", compra->unidades, compra->produto->nome, compra->produto->preco, precoAtual);
		printf("Adiciona ao carrinho de compras? 1.Sim  2.Nao\n");
		pedido = &loja->celulares[entrada - 1].quantidade;
		lerOpcaoDeCompra(0, compra, carrinho);
    }
	else{
		printf("Quantidade solicitada está acima do estoque. Quantidade disponível: %d\n", loja->celulares[entrada - 1].quantidade);
		printf("Por favor, realize o pedido novamente.\n");
		comprarCelular(loja, carrinho);
    }
}

void abrirTelevisores(Loja *loja){
	int entrada, opcao;
	printf("Selecione o produto desejado: \n");
	
	for (int i = 0; i < 3; i++) {
		printf("%d. %s: R$%.2f\n", (i + 1), loja->televisores[i].nome, loja->televisores[i].preco);
    }
	
	do{
		scanf("%d", &entrada);

        if(entrada >= 1 && entrada <= 3){
			printf("%s R$%.2f. Deseja compra-lo?\n1. Sim  2. Não\n", loja->televisores[entrada - 1].nome, loja->televisores[entrada - 1].preco);
			
            do{
				scanf("%d", &opcao);
				
				if(opcao == 1)
					comprarTelevisor(loja, carrinho);
				else if(opcao == 2)
					abrirTelevisores(loja);
				else
					printf("Opcao invalida. Deseja compra-lo?\n1. Sim  2. Não\n");
				
			}while (opcao != 1 && opcao != 2);
			
        }else
			printf("Opcao invalida! Por favor, selecione novamente.\n");
		
	}while(entrada < 1 || entrada > 3);	
	
}

void comprarTelevisor(Loja *loja, PilhaCarrinho *carrinho){
	int entrada, opcao;
	printf("\nPor favor selecione novamente o produto para adicionar ao carrinho de compras: \n");
	
	for(int i = 0; i < 3; i++){
		printf("%d. %s: R$ %.2f\n", i + 1, loja->televisores[i].nome, loja->televisores[i].preco);
	}
	
	scanf("%d", &entrada);
	printf("Quantas unidades: ");
	scanf("%d", &unidades);
	
	if( verificaEstoque(&loja->televisores[entrada - 1], unidades) ){
		precoAtual = loja->televisores[entrada - 1].preco * unidades;
		compra = (Compra *)malloc(sizeof(Compra));
		compra->produto = &loja->televisores[entrada - 1];
		compra->unidades = unidades;
		printf("%d Unidade(s) de %s.\n", compra->unidades, compra->produto->nome);
		printf("Adiciona ao carrinho de compras? 1.Sim  2.Nao\n");
		pedido = &loja->televisores[entrada - 1].quantidade;
		lerOpcaoDeCompra(1, compra, carrinho);
    }
	else{
		printf("Quantidade solicitada esta acima do estoque. Quantidade disponivel: %d\n", loja->televisores[entrada - 1].quantidade);
		printf("Por favor, realize o pedido novamente.\n");
		comprarTelevisor(loja, carrinho);
    }
}

int verificaEstoque(Produto *produto, int unidades){

	int estoque;
	if( produto->quantidade < unidades)
		estoque = 0;
	else
		estoque = 1;
	
	return estoque;
}

void lerOpcaoDeCompra(int indicadorProduto, Compra* compra, PilhaCarrinho* carrinho){
	int opcao;
	
	do{
		
		scanf("%d", &opcao);
		if(opcao == 1){
			adicionarAoCarrinho(carrinho, compra);
		}else if(opcao == 2){
			precoAtual = 0;
			free(compra);
			if(indicadorProduto == 0)
				comprarCelular(loja, carrinho);
			else if(indicadorProduto == 1)
				comprarTelevisor(loja, carrinho);
				
		}else
			printf("Opcao invalida. Adicionar produto(s) ao carrinho de compras? 1.Sim  2.Nao\n");
			
	}while(opcao != 1 && opcao != 2);
}

void adicionarAoCarrinho(PilhaCarrinho* carrinho, Compra* novaCompra){
	int entrada;
	pushCarrinho(carrinho, novaCompra);
	totalValor += precoAtual;
	*pedido -= unidades;
	printf("Item adicionado ao carrinho de compras! \n");
	printf("1. Continuar comprando:  2. Ver carrinho:  3.Finalizar Compra:\n");
	
	do{
		scanf("%d", &entrada);
		if(entrada == 1){
			buscarProduto();
		}
		else if(entrada == 2){
			verCarrinho(carrinho);
		}
		else if(entrada == 3){
			finalizarCompra(carrinho);
		}
		else{
			printf("Entrada invalida! Por favor, declare novamente.\n");
		}
		
	}while(entrada != 1 && entrada != 2 && entrada != 3 && entrada != 0);
	
}

void finalizarCompra(PilhaCarrinho* carrinho){
	char endereco[100];
	char email[40];
	int entrada, opcao;
	if(carrinhoVazio(carrinho)){
		printf("Carrinho está vazio, por favor selecione pelo menos 1 produto para prosseguir com a compra\n");
		buscarProduto();
	}
	else{
		imprimeCarrinho(carrinho);
		printf("Confirmar compra? \n1.Sim:  2. Nao:\n");
		
		do{
			scanf("%d", &entrada);
			getchar();
			
			if(entrada == 1){
				printf("Por favor insira seu endereco:\n");
				fgets(endereco, 100, stdin);
				strcpy(cliente->endereco, endereco);
				
				printf("Por favor insira seu email:\n");
				scanf("%s", email);
				strcpy(cliente->email, email);
				
				printf("Compra realizada com sucesso!\n");
				totalValorRealizado = totalValor;
				totalValor = 0;
				copiaPilhaHistorico(carrinho, historico);
				limpaCarrinho(carrinho);
				inserePedidos(pedidos, cliente);
				sleep(2);
				printf("Em breve você receberá status do envio no seu email!\n");
				realizarNovaCompra();
				
			}else if(entrada == 2){
				printf("Compra nao autorizada!\n");
				sleep(2);
				realizarNovaCompra();
			}else
				printf("Opcao invalida. Confirmar compra? \n1.Sim:  2. Nao:\n");
		}while(entrada != 1 && entrada != 2);
	}
}

void realizarNovaCompra(){
	int entrada;
	
	printf("Deseja realizar nova compra? \n1. Sim:  2.Nao:  \n");
	
	do{
		scanf("%d", &entrada);
		if(entrada == 1){
			buscarProduto();
		}else if(entrada == 2){
			printf("Obrigado, %s. Volte sempre!\n", cliente->nome);
			sleep(2);
			acessoPrincipal();
		}else
			printf("Opcao invalida. Deseja realizar nova compra? \n1. Sim:  2.Nao:  \n");
	}while(entrada != 1 && entrada != 2);

}