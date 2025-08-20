# 🛒 E-Commerce de Produtos Eletrônicos (CLI em C)

Este projeto implementa um sistema de **e-commerce em linha de comando** usando a linguagem **C**.  
O programa simula uma loja de eletrônicos onde há dois tipos de acesso: **Administrador** e **Cliente**, permitindo desde o gerenciamento de estoque até a realização de compras e envio de pedidos.

---

## 🚀 Funcionalidades Principais

### 🔑 Acesso e Controle
- `acessoPrincipal()` → Exibe o menu inicial, permitindo entrar como **admin** ou **cliente**.
- `verificaSenha()` → Valida o acesso do administrador (`adm123`).

### 🛠️ Área do Administrador
- `opcoesAdmin()` → Lista opções de gerenciamento.
- `cadastrarNovoItem()` → Permite cadastrar novos produtos.
- `verificarEstoqueTotal(Loja *loja)` → Consulta o estoque da loja.
- `envioPedidos(FilaPedidos* pedidos)` → Visualiza pedidos pendentes.
- `confirmaEnvio(FilaPedidos* pedidos)` → Confirma o envio dos pedidos.

### 🛍️ Área do Cliente
- `acessoCliente()` → Solicita nome do cliente para cadastro temporário.
- `buscarProduto()` → Exibe os tipos de produtos disponíveis.
- `abrirCelulares()` e `abrirTelevisores()` → Mostram os modelos disponíveis.
- `comprarCelular()` e `comprarTelevisor()` → Permitem escolher quantidade, verificando disponibilidade no estoque.

### 🛒 Carrinho de Compras
- `adicionarAoCarrinho()` → Adiciona produtos escolhidos ao carrinho.
- `verCarrinho()` → Mostra itens adicionados, com opções para remover, limpar ou finalizar.
- `finalizarCompra()` → Confirma a compra e solicita dados do cliente.

### 📦 Histórico de Compras
- `pushHistorico()` → Armazena compras realizadas na pilha de histórico.
- `imprimeHistorico()` → Exibe todas as compras feitas.
- `limpaHistorico()` → Reseta o histórico.

### 🚚 Pedidos
- `inserePedidos()` → Adiciona o pedido do cliente na fila de envio.
- `retiraPedidos()` → Remove da fila após confirmação de envio.
- `imprimePedidos()` → Lista os pedidos pendentes.



