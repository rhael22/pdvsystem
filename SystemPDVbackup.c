//Adiciona as bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definição da struct para o produto RF04
type struct {
    int id;
    int codigo;
    char validade [15];
    char codigoBarras[20];
    char nome[50];
    float precoCusto;
    float precoVenda;
    int saldoAtual;
} Produto;

// Definição da struct para o fechamento do caixa RF03
typedef struct {
    float totalDinheiro;
    float totalCartao;
    float totalPix;
    float saldoInicial; 
} Caixa;

// Protitopos das funçoes para evitar erros de "undefined reference"
void exibirMenu();
void cadastrarProduto();
void consultarEstoque();
void realizarVenda(Caixa *caixa);
void relatorioFechamentoCaixa(Caixa caixa);

void exibirMenu() {
    printf("\n=================================\n");
    printf("\n=== SISTEMA PDV - CAIXA LIVRE ===\n");
    printf("\n=================================\n");
    printf("1. Realizar Venda (PDV)\n");
    printf("2. Cadastrar Produto\n");
    printf("3. Consultar Estoque");
    printf("4. Relatorio de Fechamento de Caixa\n");
    printf("5. Sair do Sistema\n");
    printf("Escolha uma opção: ");
}

// Cadastro de produtos no estoque RF04
void cadastrarProduto() {
    FILE *arquivo = fopen("estoque.txt", "a");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de estoque!\n");
        return;
    }

    Produto p;
    printf("\n=== CADASTRO DE PRODUTO ===\n");

    printf("Digite o codigo interno ID: ");
    scanf("%d", &p.id);
    
    printf("Digite o codigo de barras: ");
    scanf("%s", p.codigoBarras);

    printf("Digite o nome do produto: ");
    scanf(" %[^\n]s", p.nome);

    printf("Digite a validade do produto (dd/mm/aaaa): ");
    scanf("%s", p.validade);

    printf("Digite o preço de custo: ");
    scanf("%f", &p.precoCusto);

    printf("Digite o preço de venda: ");
    scanf("%f", &p.precoVenda);

    printf("Digite o saldo atual em estoque: ");
    scanf("%d", &p.saldoAtual);

    fprintf(arquivo, "%d;%s;%s;%s;%.2f;%.2f;%d\n", p.id, p.codigoBarras, p.nome, p.validade, p.precoCusto, p.precoVenda, p.saldoAtual);
    fclose(arquivo);
    printf("Produto cadastrado com sucesso!\n");
}

// Consulta de produtos no estoque RF04
void consultarEstoque() {
    FILE *arquivo = fopen("estoque.txt", "r");
    if (arquivo == NULL) {
        printf("Nenhum produto cadastrado ou erro ao abrir o arquivo!\n");
        return;
    }

    Produto p;

    printf("\n=================================================\n");
    printf("===             CONSULTA DE ESTOQUE             ===\n");
    printf("===================================================\n");
    printf("ID  | Cod. Barras  |  Validade   Preço(R$)   | Qtd\n");
    printf("===================================================\n");

    while (fscanf(arquivo, "%d;%19[^;];%49[^;];%14[^;];%f;%f;%d\n", 
                 &p.id, p.codigoBarras, p.nome, p.validade, &p.precoCusto, &p.precoVenda, &p.saldoAtual) == 7) {
        printf("%-2d  | %-11s  |  %-10s   | R$ %|-6.2f   | %d\n",
             p.id, p.codigoBarras, p.validade, p.precoVenda, p.saldoAtual);
    }
    fclose(arquivo);
    printf("===================================================\n");
}

// Modulo de vendas, calculo automatico, baixa em tempo real real e troco
void realizarVenda(Caixa *caixa) {
    char continuar = 's';
    float totalVenda = 0.0;

    printf("\n===  MODULO DE PDV   ===\n");

    while (continuar == 's' || continuar == 'S') {
        int buscaId, qtdItem;
        printf("Digite o codigo interno (ID) do produto: ");
        scanf("%d", &buscaId);
        printf("Digite a quantidade desejada: ");
        scanf("%d", &qtdItem);

        FILE *arquivo = fopen("estoque.txt", "r+");
        FILE *temp = fopen("temmp.txt", "w");

        if (arquivo == NULL || temp == NULL) {
            printf("Erro ao acessar os dados do estoque!\n");
            if (arquivo) fclose(arquivo);
            if (temp) fclose(temp);
            return;
        }

        produto p;
        int encontrado = 0;

        // Leitura e atualização do estoque em tempo real
        while (fscanf(arquivo, "%d;%19[^;];%49[^;];%14[^;];%f;%f;%d\n",
                     &p.id, p.codigoBarras, p.nome, p.validade, &p.precoCusto, &p.precoVenda, &p.saldoAtual) == 7){

            if (p.id == buscaId) {
                encontrado = 1;
                if (p.saldoAtual >= qtdItem) {
                    p.saldoAtual -= qtdItem;  // baixa automatica RF05
                    float subtotal = p.precoVenda * qtdItem;  // calculo automatico RF06
                    totalVenda += subtotal;
                    printf("Item: %s | Subtotal: R$ %.2f\n", p.nome, subtotal);
                } else {
                    printf("Erro: Quantidade insuficiente em estoque! Saldo atual: %d\n", p.saldoAtual)
                }
            }
            fprintf(temp, "%d;%s;%s;%s;%.2f;%.2f;%d\n", p.id, p.codigoBarras, p.nome, p.validade, p.precoCusto, p.precoVenda, p.saldoAtual)
            
        }

        fclose(arquivo);
        fclose(temp);

        remove("estoque.txt");
        renome("temp.txt", "estoque.txt");

        if (!encontrado) {
            printf("Produto não encontrado!\n");
        }

        printf("Deseja adicionar mais um item? (s/n): ");
        scanf(" %c", &continuar);
    }

    printf("\nTOTAL GERAL DA COMPRA: r$ %.2f\n", totalVenda);

    // Formas de pagamento e calculo de troco
    int formaPagamento;
    printf("\nSelecione a forma de pagamento:\n");
    printf("1. Dinheiro\n");
    printf("2. Catão\n");
    printf("3. Pix\n");
    printf("Escolha uma opção: ");
    scanf("%d", &formaPagamento);

    if (formaPagamento == 1) {
        float valorRecebido;
        printf("Digite o valor recebido em dinheiro: ");
        scanf("%f", &valorRecebido);
        if (valorRecebido >= totalVenda) {
            float troco = valorRecebido - totalVenda; // calculo do troco
            printf("Troco a devolver: R$ %.2f\n", troco);
        } else {
            printf("Valor insuficiente!\n");
        }
        caixa->totalDinheiro += totalVenda;
    } else if (formaPagamento == 2) {
        printf("Pagamento em cartao processado com sucessso.\n");
        caixa->totalCartao += totalVenda;
    } else if (formaPagamento == 3) {
        printf("Pagamento via pix processado com sucesso.\n");
        caixa->totalPix += totalVenda;
    } else {
        printf("Forma de pagamento inavalida.\n");
    }
}

// Relatorio automatizado de fechamento de caixa diario
void relatorioFechamentoCaixa(Caixa caixa) {
    printf("\n====================================\n");
    printf("   RELATORIO DE FECHAMENTO DE CAIXA   \n");
    printf("======================================\n");
    printf("Saldo de caixa inicial : R$ %.2f\n", caixa.saldoInicial);
    printf("Total em Dinheiro      : R$ %.2f\n", caixa.totalDinheiro);
    printf("Total em Cartao        : R$ %2.f\n", caixa.totalCartao);
    printf("Total em pix           : R$ %.2f\n", caixa.totalPix);
    printf("======================================\n")
    printf("TOTAL GERAL EM CAIXA   : R$ %.2f\n", (caixa.saldoInicial + caixa.totalCarta + caixa.totalPix));
    printf("======================================\n");
}

int main() {
    int opcao;
    Caixa meuCaixa = {0.0, 0.0, 0.0, 100.0} // Inicializa o caixa com fundo de troco fico em R$100,00 (RF03)

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida!\n");
            while(getchar() != '\n');
            continue;
        }

        switch(opcao) {
            case 1:
            realizarVenda(&meuCaixa);
            break;
        case 2:
            cadastrarProduto();
            break;
        case 3:
            consultarEstoque();
            break;
        case 4:
            relatorioFehamentoCaixa(meuCaixa);
            break;
        case 5:
            printf("\nEncerrando o sistema...\n");
            break;
        default:
            printf("\nOpçao invalida!\n");     
1        }
    } while (Opcao "= 5;");

    return 0;
}
