**Sistema PDV**

Sistema de Ponto de Venda (PDV) e controle de estoque desenvolvido em linguagem C para gerenciamento de operações comercias,
com persistência de dados em arquivos de texto (até a implementação do SGBD).

**Funcionalidades**
**Realizar venda (PDV):** Permite buscar produtos por ID, calcular subtotais e totais, selecionar quantidade desejada, realizar baixa automática no estoque e processar pagamentos em dinheiro (com cálculo de troco), cartão e pix.

**Cadastrar produto:** Adiciona itens informando ID, código de barras, nome, validade, preço de custo, preço de venda e saldo inicial, salvando as informações diretamente no arquivo de estoque.

**Consultar estoque:** Exibe uma listagem formatada em formato tabular com todos os produtos cadastrados e suas respectivas quantidadades e preços.

**Relatório de fechamento de caixa:** Apresenta o balanço financeiro da sessão, detalhando o saldo inicial, os valores acumulados por forma de pagamento (dinheiro, cartão, pix) e o total geral em caixa.

**Geração automática de ID:** O campo de ID agora aceita deixar a entrada em branco (pressionando o Enter), gerando o proximo número sequencial de forma automática com base no maior ID já registrado no estoque.

**Flexibilidade no Código de Barras:** O campo de código de barras passou a aceitar registros em branco sem disparar falsos positivos de duplicidade, permitindo o cadastro de múltiplos produtos sem essa informação.

**Validação imediata (Fail-Fast):** O sistema agora realiza checagens de unicidade campo a campo (ID, código de barras e nome) logo após a digitação de cada dado, abortando o fluxo imediatamente caso encontre duplicados no arquivo.

**Módulo de edição de produtos:** O sistema agora aceita a alteração de informações de produtos já cadastrados, salvando os novos dados que forem alterados e mantendo os que ficaram em branco.

**Gerenciamento de funcionários (Exclusivo para gerente):** Com um login de nivel admin é possivel realizar o cadastro de funcionarios, verificar a listagem de cadastros, fazer a edição de dados já cadastrados e realizar a exclusão de cadastros (exceto o login principal por questão de segurança). 

**Tecnologias Utilizadas**
*Linguagem C (Padrão C99)
*Persistência de dados
*Manipulção de aquivos
*Estruturas de dados

**Pré-requisitos**
*Compilador de C compativel com C99 (GCC, Clang ou MSVC)

**Credencias padrão (Primeiro acesso):** Assim que o sistema é inicado pela primeira vez, uma conta master é gerada automaticamente:
*Usuário: Admin
*Senha: Admin
*Nível: Gerente


