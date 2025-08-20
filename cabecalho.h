typedef struct loja Loja;
typedef struct produto Produto;
typedef struct cliente Cliente;
typedef struct compra Compra;
typedef struct carrinhono CarrinhoNo;
typedef struct pilhacarrinho PilhaCarrinho;
typedef struct historicono HistoricoNo;
typedef struct pilhahistorico PilhaHistorico;
typedef struct pedidosno PedidosNo;
typedef struct filapedidos FilaPedidos;


struct loja{
	Produto *celulares;
	Produto *televisores;
};

struct produto {
    char nome[20];
    float preco;
    int quantidade;
};

struct cliente {
	char nome[20];
	char endereco[100];
	char email[40];
};

struct compra{
	Produto *produto;
	int unidades;
};

struct carrinhono{
	Compra *compra;
	CarrinhoNo *prox;
};

struct pilhacarrinho{
	CarrinhoNo *topo;
};

struct historicono{
	Compra *compra;
	Cliente *cliente;
	HistoricoNo *prox;
};

struct pilhahistorico{
	HistoricoNo *topo;
};

struct pedidosno{
	Cliente *cliente;
	PedidosNo *prox;
};

struct filapedidos{
	PedidosNo *inicio;
	PedidosNo *fim;
};

void inicializarLoja(Loja *loja);
void acessoPrincipal();
void acessoAdmin();
void verificaSenha();
void opcoesAdmin();
void verificarComprasRealizadas();
void verificarEstoqueTotal(Loja *loja);
void cadastrarNovoItem();
void cadastrarNovoCelular(Loja *loja);
void cadastrarNovoTelevisor(Loja *loja);
void envioPedidos(FilaPedidos* pedidos);
void confirmaEnvio(FilaPedidos* pedidos);

void acessoCliente();
void opcoesCliente();
void buscarProduto();
void abrirCelulares(Loja *loja);
void abrirTelevisores(Loja *loja);
void comprarCelular(Loja *loja, PilhaCarrinho *carrinho);
void comprarTelevisor(Loja *loja, PilhaCarrinho *carrinho);
void adicionarAoCarrinho(PilhaCarrinho* carrinho, Compra* novaCompra);
void lerOpcaoDeCompra(int indicadorProduto, Compra* compra, PilhaCarrinho* carrinho);
void finalizarCompra(PilhaCarrinho* carrinho);
void realizarNovaCompra();
int verificaEstoque(Produto *produto, int unidades);

PilhaCarrinho* criarPilhaCarrinho(void);
void pushCarrinho(PilhaCarrinho *p, Compra *c);
int carrinhoVazio(PilhaCarrinho* p);
Compra* popCarrinho(PilhaCarrinho* p);
void limpaCarrinho(PilhaCarrinho* carrinho);
void imprimeCarrinho(PilhaCarrinho* carrinho);
void verCarrinho(PilhaCarrinho* carrinho);

PilhaHistorico* criarPilhaHistorico(void);
void pushHistorico(PilhaHistorico *p, Compra *c, Cliente *cliente);
int historicoVazio(PilhaHistorico* p);
void imprimeHistorico(PilhaHistorico* historico);
Compra* popHistorico(PilhaHistorico* p);
void limpaHistorico(PilhaHistorico* historico);
void copiaPilhaHistorico(PilhaCarrinho* carrinho, PilhaHistorico* historico);

FilaPedidos* criarFilaPedidios(void);
void inserePedidos(FilaPedidos* pedidos, Cliente* cliente);
Cliente* retiraPedidos(FilaPedidos* pedidos);
int pedidosVazio(FilaPedidos* pedidos);
void limpaPedidos(FilaPedidos* pedidos);
void imprimePedidos(FilaPedidos* pedidos);

Loja *loja;
Produto *celulares;
Produto *televisores;
Cliente *cliente;
Compra *compra;
PilhaCarrinho* carrinho;
PilhaHistorico* historico;
FilaPedidos* pedidos;
int unidades;
int *pedido; //pedido como ponteiro para acessar os dados das estruturas;
float totalValor;
float totalValorRealizado;
float precoAtual;


