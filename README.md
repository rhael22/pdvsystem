**Sistema PDV**

Sistema de Ponto de Venda (PDV) e controle de estoque desenvolvido em linguagem C para gerenciamento de operações comercias,
com persistência de dados em arquivos de texto (até a implementação do SGBD).

**Funcionalidades**
**Realizar venda (PDV):** Permite buscar produtos por ID, calcular subtotais e totais, selecionar quantidade desejada, realizar baixa automática no estoque e processar pagamentos em dinheiro (com cálculo de troco), cartão e pix.

**Cadastrar produto:** Implementação de um módulo robusto de gestão de estoque que permite cadastrar produtos com ID automático ou manual, validação de duplicidade por código de barras e nome, além de suporte a vendas por fardo/pacote fechado com preços e quantidades diferenciadas.

**Consultar estoque:** Exibe uma listagem formatada em formato tabular com todos os produtos cadastrados e suas respectivas quantidadades e preços.

**Relatório de fechamento de caixa:** Apresenta o balanço financeiro da sessão, detalhando o saldo inicial, os valores acumulados por forma de pagamento (dinheiro, cartão, pix) e o total geral em caixa.

**Geração automática de ID:** O campo de ID agora aceita deixar a entrada em branco (pressionando o Enter), gerando o proximo número sequencial de forma automática com base no maior ID já registrado no estoque.

**Flexibilidade no Código de Barras:** O campo de código de barras passou a aceitar registros em branco sem disparar falsos positivos de duplicidade, permitindo o cadastro de múltiplos produtos sem essa informação.

**Validação imediata (Fail-Fast):** O sistema agora realiza checagens de unicidade campo a campo (ID, código de barras e nome) logo após a digitação de cada dado, abortando o fluxo imediatamente caso encontre duplicados no arquivo.

**Módulo de edição de produtos:** O sistema agora aceita a alteração de informações de produtos já cadastrados, salvando os novos dados que forem alterados e mantendo os que ficaram em branco.

**Gerenciamento de funcionários (Exclusivo para gerente):** Com um login de nivel admin é possivel realizar o cadastro de funcionarios, verificar a listagem de cadastros, fazer a edição de dados já cadastrados e realizar a exclusão de cadastros (exceto o login principal por questão de segurança). 

**Gestão de Sessão de Caixa:** Foi desenvolvido e implementado um modulo completo de controle diario do caixa, permitindo a abertura com saldo inicial, registro de suprimentos e sangrias, além do fechamento com a geração de um relatorio de totais em tempo real utilizando a biblioteca <time.h>.

**Painel do Gerente e Niveis de acesso:** Foi implementado um menu restrito exclusivo para usuarios com o nivel "Gerente", gerenciando permissoes e funcionalidades administrativas avançadas.

**Gestão de usuarios:** Implementação de um modulo que permite cadastrar, listar, editar e excluir funcionarios diretamente no arquivo usuarios.txt, com validações de duplicidade e proteção do usuario administrador padrão.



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


