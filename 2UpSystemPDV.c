#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <direct.h>
#include <time.h>

// Definição da struct para o produto
typedef struct {
    int id;
    char codigoBarras[20];
    char nome[50];
    char validade[15];
    float precoCusto;
    float precoVenda;
    int saldoAtual;
    int vendePorFardo;
    int qtdPorFardo;
    float precoFardo;
} Produto;

// Definição da struct para o fechamento do caixa
typedef struct {
    float totalDinheiro;
    float totalCartao;
    float totalPix;
    float saldoInicial;
} Caixa;

//struct para os usuarios do sistema
typedef struct {
    char usuario[30];
    char senha [30];
    char nivel[20];
} Usuario;

typedef struct {
    char data_referencia[11];
    char hora_abertura[9];
    char data_fechamento[11];
    char hora_fechamento[9];
    float saldo_inicial;
    float suprimentos_totais;
    float sangrias_totais;
    float saldo_atual;
    int status; // 0 = fechado, 1 = aberto
}  SessaoCaixa;

typedef struct {
    int id_venda;
    char data_hora[11];
    char hora_venda[9];
    char operador[50];
    float valor_total;
    char forma_pagamento[20];
} venda;

// Protótipos das funções (evita erros de "undefined reference")
void exibirMenu();
void cadastrarProduto();
void consultarEstoque();
void salvarHistoricoVenda(float valorTotal, const char *formaPagamento, const char *operador);
void realizarVenda(Caixa *caixa, SessaoCaixa *sessao, const char *operadorLogado);
void editarProduto();
void relatorioFechamentoCaixa(const Caixa *caixa, const SessaoCaixa *sessao);
void exibirResumoFechamento(const Caixa *caixa, const SessaoCaixa *sessao);
void inicializarAdminPadrao();
int realizarLogin(char *nivelLogado);
void gerenciarUsuarios();
void exibirMenuGerente();
void gerenciarCaixaGerente(SessaoCaixa *c, Caixa *caixa);
void gerenciarProdutosGerente();

int realizarLoginComTentativas(char *nivelLogado) {
    int tentativas = 8;
    
    while (tentativas > 0) {
        //chama a função de login original
        if (realizarLogin(nivelLogado)) {
            return 1; //acerto retorna 1 para o sistema liberar
        }

        tentativas--;
        if (tentativas > 0) {
            printf("Tentativas restantes: %d\n\n", tentativas);
        }
    }

    printf("\nNumero maximo de tentativas excedido. Encerrando o sistema por segurança.\n");
    return 0;
}

void obterDataAtual(char *buffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

void obterHoraAtual(char *buffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%02d:%02d:%02d", tm.tm_hour, tm.tm_min, tm.tm_sec);
}

void salvarEstadoCaixa(const Caixa *caixa, const SessaoCaixa *sessao) {
    FILE *arquivo = fopen("caixa.txt", "w");
    if (arquivo == NULL) {
        printf("AVISO: nao foi possivel salvar o estado do caixa em disco.\n");
        return;
    }

    fprintf(arquivo,
            "%.2f;%.2f;%.2f;%.2f;%s;%s;%s;%.2f;%.2f;%.2f;%.2f;%d\n",
            caixa->totalDinheiro,
            caixa->totalCartao,
            caixa->totalPix,
            caixa->saldoInicial,
            sessao->data_referencia,
            sessao->hora_abertura,
            sessao->data_fechamento,
            sessao->hora_fechamento,
            sessao->saldo_inicial,
            sessao->suprimentos_totais,
            sessao->sangrias_totais,
            sessao->saldo_atual,
            sessao->status);

    fclose(arquivo);
}

void carregarEstadoCaixa(Caixa *caixa, SessaoCaixa *sessao) {
    FILE *arquivo = fopen("caixa.txt", "r");
    if (arquivo == NULL) {
        memset(caixa, 0, sizeof(*caixa));
        memset(sessao, 0, sizeof(*sessao));
        return;
    }

    int qtd = fscanf(arquivo,
                     "%f;%f;%f;%f;%10[^;];%8[^;];%8[^;];%f;%f;%f;%f;%d",
                     &caixa->totalDinheiro,
                     &caixa->totalCartao,
                     &caixa->totalPix,
                     &caixa->saldoInicial,
                     sessao->data_referencia,
                     sessao->hora_abertura,
                     sessao->data_fechamento,
                     sessao->hora_fechamento,
                     &sessao->saldo_inicial,
                     &sessao->suprimentos_totais,
                     &sessao->sangrias_totais,
                     &sessao->saldo_atual,
                     &sessao->status);

    fclose(arquivo);

    if (qtd != 13) {
        memset(caixa, 0, sizeof(*caixa));
        memset(sessao, 0, sizeof(*sessao));
    }
}

int main() {
    inicializarAdminPadrao();

    int opcao;
    Caixa meuCaixa = {0.0, 0.0, 0.0, 0.0};
    SessaoCaixa sessaoAtual = {"", "", "", 0.0, 0.0, 0.0, 0.0, 0};
    char nivelLogado[20];

    carregarEstadoCaixa(&meuCaixa, &sessaoAtual);

    //chama a funcao que gerencia as tentativas de login
    if (!realizarLoginComTentativas(nivelLogado)) {
        return 0;
    }


    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida!\n");
            while(getchar() != '\n');
            continue;
        }

        switch(opcao) {
            case 1:
                realizarVenda(&meuCaixa, &sessaoAtual, nivelLogado);
                break;
            case 2:
                consultarEstoque();
                break;
            case 3:
                relatorioFechamentoCaixa(&meuCaixa, &sessaoAtual);
                break;
            case 4:
            if (strcmp(nivelLogado, "Gerente") == 0) {
                int opGerente;
                int caractere;
                do {
                    exibirMenuGerente();
                    if (scanf("%d", &opGerente) != 1) {
                        printf("\nEntrada invalida!\n");
                        while ((caractere = getchar()) != '\n' && caractere != EOF) {}
                        continue;
                    }
                    while ((caractere = getchar()) != '\n' && caractere != EOF) {}

                    if (opGerente == 1) {
                        gerenciarUsuarios(); //aqui ficam as opçoes de funcionarios/usuarios
                    } else if (opGerente == 2) {
                        gerenciarCaixaGerente(&sessaoAtual, &meuCaixa);
                    } else if (opGerente == 3) {
                        gerenciarProdutosGerente();
                    } else if (opGerente == 4) {
                        printf("\nVoltando ao menu principal.\n");
                    } else if (opGerente == 5) {
                        printf("\nEncerreando o sistema.\n");
                    } else {
                        printf("\nOpcao invalida!\n");

                    }
                } while (opGerente != 5);
            } else {
                printf("\nACESSO NEGADO: Apenas gerentes podem acessar este menu.\n");    
            }
            break;
            case 5:
                printf("\nEncerreando o sistema.\n");
                break;
            default:
                printf("\nOpção invalida! Tente novamente\n");
        }
    } while (opcao != 7);

    return 0;
}

int realizarLogin(char *nivelLogado) {
    char usuarioInput[30];
    char senhaInput[30];
    char linha[100];
    Usuario u;
    int logado = 0;

    inicializarAdminPadrao();

    printf("\n===========================================\n");
    printf(" - - - - - LOGIN NO SISTEMA PDV - - - - - \n");
    printf("\n===========================================\n");
    printf("Usuario: ");
    if (fgets(usuarioInput, sizeof(usuarioInput), stdin) != NULL) {
        usuarioInput[strcspn(usuarioInput, "\r\n")] = '\0';
    }

    printf("Senha: ");
    if (fgets(senhaInput, sizeof(senhaInput), stdin) != NULL) {
        senhaInput[strcspn(senhaInput, "\r\n")] = '\0';
    }

    FILE *arquivo = fopen("usuarios.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo usuarios!\n");
        return 0;
    }

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        linha[strcspn(linha, "\r\n")] = '\0';
        if (strlen(linha) == 0) continue;

        if (sscanf(linha, "%29[^;];%29[^;];%19s", u.usuario, u.senha, u.nivel) == 3) {
            if (strcmp(u.usuario, usuarioInput) == 0 && strcmp(u.senha, senhaInput) == 0) {
                logado = 1;
                strcpy(nivelLogado, u.nivel);
                break;
            }
        }
    }
    fclose(arquivo);

    if (logado) {
        printf("\nLogin efetuado com sucesso! Bem-vindo, %s (%s). \n", u.usuario, u.nivel);
        return 1;
    } else {
        printf("\nUsuario ou senha incorretos!\n");
        return 0;
    }
}

void exibirMenu() {
    printf("\n=========================================\n");
    printf("        SISTEMA PDV - CAIXA LIVRE        \n");
    printf("=========================================\n");
    printf("1. Realizar Venda (PDV)\n");
    printf("2. Consultar Estoque\n");
    printf("3. Relatorio de Fechamento de Caixa\n");
    printf("4. Menu do gerente (Acesso Restrito)\n");
    printf("5. Sair do Sistema\n");
    printf("Escolha uma opcao: ");
}

void exibirMenuGerente() {
    printf("\n====================================\n");
    printf("\n        PAINEL DO GERENTE        \n");
    printf("======================================\n");
    printf("1. Gerenciar funcionarios (cadastros)\n");
    printf("2. Gestao de caixa\n");
    printf("3. Editar produtos\n");
    printf("4. Consultar historico de vendas\n");
    printf("5. Voltar ao menu principal\n");
    printf("Escolha uma opcao: "); 
}

void gerenciarCaixaGerente(SessaoCaixa *c, Caixa *caixa) {
    int opcao;
    do {
        printf("\n=== GESTAO DE CAIXA AVANCADA ===\n");
        printf("Status atual: %s\n", c->status == 1 ? "ABERTO" : "FECHADO");
        if (c->status == 1) {
            printf("Saldo em caixa: R$ %.2f | Abertura: %s as %s\n", c->saldo_atual, c->data_referencia, c->hora_abertura);
        }
        printf("1. Abrir caixa\n");
        printf("2. Realizar suprimento\n");
        printf("3. Realizar sangria\n");
        printf("4. Fechar caixa do dia\n");
        printf("5. Voltar ao menu principal\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (opcao == 1) {
            if (c->status == 1) {
                printf("\nERRO: O caixa ja esta aberto\n");
                continue;
            }
            obterDataAtual(c->data_referencia);
            obterHoraAtual(c->hora_abertura);
            strcpy(c->data_fechamento, "--/--/----");
            strcpy(c->hora_fechamento, "--:--");

            printf("Informe o saldo inicial em caixa R$: ");
            scanf("%f", &c->saldo_inicial);
            while(getchar() != '\n');

            c->saldo_atual = c->saldo_inicial;
            c->suprimentos_totais = 0.0;
            c->sangrias_totais = 0.0;
            caixa->totalDinheiro = 0.0;
            caixa->totalCartao = 0.0;
            caixa->totalPix = 0.0;
            caixa->saldoInicial = c->saldo_inicial;
            c->status = 1;
            printf("SUCESSO: Caixa aberto as %s com saldo inical de R$ %.2f\n", c->hora_abertura, c->saldo_inicial);
            salvarEstadoCaixa(caixa, c);
            
            printf("\nPressione enter para continuar...");
            while(getchar() != '\n');
        } else if (opcao == 2) {
            if (c->status == 0) {
                printf("\nERRO: O caixa esta fechado. Abra o caixa primeiro!\n");
                continue;
            }
            float valor;
            char hora[9];
            obterHoraAtual(hora);

            printf("Informe o valor do suprimento R$: ");
            scanf("%f", &valor);
            while(getchar() != '\n');

            if (valor > 0) {
                c->suprimentos_totais += valor;
                c->saldo_atual += valor;
                printf("SUCESSO: Suprimento de R$ %.2f\n registrado as %s. Novo saldo em caixa: R$%.2f\n", valor, hora, c->saldo_atual);
                salvarEstadoCaixa(caixa, c);

                printf("\nPressione enter para continuar...");
                getchar(); // Aguarda o usuário pressionar enter
            } else {
                printf("Valor invalido!\n");
            }

        } else if (opcao == 3)
 {
    if (c->status == 0){
        printf("\nERRO: O caixa esta fechado. Abra o caixa primeiro!\n");
        continue;
    }
    float valor;
    char hora[9];
    obterHoraAtual(hora);

    printf("Saldo disponivel: R$ %.2f\n", c->saldo_atual);
    printf("Valor da sangria R$: ");
    scanf("%f", &valor);
    while(getchar() != '\n');

    if (valor > 0 && valor <= c->saldo_atual) {
        c->sangrias_totais += valor;
        c->saldo_atual -= valor;
        printf("SUCESSO: Sangria de R$ %.2f realizada as %s. Novo saldo em caixa: R$ %.2f\n", valor, hora, c->saldo_atual);
        salvarEstadoCaixa(caixa, c);
    } else {
        printf("Valor invalido ou maior que o saldo disponivel!\n");
    }

    printf("\nPressione ENTER para continuar...");
    getchar();
  } else if (opcao == 4) {
    if (c->status == 0) {
        printf("\nERRO: O caixa já esta fechado!\n");
        continue;
    }

    obterDataAtual(c->data_fechamento);
    obterHoraAtual(c->hora_fechamento);
    c->status = 0; //trava o caixa para nao permitir mais movimentações (como fechado)
    salvarEstadoCaixa(caixa, c);

    printf("\n=========================================\n");
    printf("          CAIXA FECHADO COM SUCESSO       \n");
    printf("=========================================\n");
    printf("Data de abertura  : %s\n", c->data_referencia);
    printf("Data de fechamento: %s\n", c->data_fechamento);
    printf("Hora de Abertura    : %s\n", c->hora_abertura);
    printf("Hora de Fechamento  : %s\n", c->hora_fechamento);
    exibirResumoFechamento(caixa, c);
    printf("=========================================\n");

            printf("\nPressione ENTER para continuar...");
            while(getchar() != '\n');
        }
    }while (opcao != 5);      
}

void gerenciarProdutosGerente() {
    int opcao;
    int caractere;
    do {
        printf("\n============================\n");
        printf("     GESTAO DE PRODUTOS     \n");
        printf("==============================\n");
        printf("1. Cadastrar produto\n");
        printf("2. Editar produto\n");
        printf("3. Voltar ao painel do gerente\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("\nEntrada invalida!\n");
            while ((caractere = getchar()) != '\n' && caractere != EOF) {}
        }
        while ((caractere = getchar()) != '\n' && caractere != EOF) {}

        if (opcao == 1) {
            cadastrarProduto();
        } else if (opcao == 2) {
            editarProduto();
        } else if (opcao == 3) {
            printf("\nVoltando ao painel do gerente.\n");
        } else {
            printf("\nOpcao invalida!\n");
        }
    } while (opcao != 3);
}

void inicializarAdminPadrao() {
    FILE *arquivo = fopen("usuarios.txt", "r");

    if (arquivo == NULL) {
        arquivo = fopen("usuarios.txt", "w");
        if (arquivo != NULL) {
            fprintf(arquivo, "admin;admin;Gerente\n");
            fclose(arquivo);
        }
    }else {
        fseek(arquivo, 0, SEEK_END);
        long tamanho = ftell(arquivo); 
        fclose(arquivo);

        if (tamanho == 0) {
            arquivo = fopen("usuarios.txt", "w");
            if (arquivo != NULL) {
                fprintf(arquivo, "admin;admin;Gerente\n");
                fclose(arquivo);
            }
        }
    }
}

void gerenciarUsuarios() {
    int opcao;

    while(getchar() != '\n'); // Limpa o buffer do teclado

    do {
        printf("\n=== GERENCIAMENTO DE FUNCIONARIOS ===\n");
        printf("1. Cadastrar novo usuario\n");
        printf("2. Listar usuarios\n");
        printf("3. Editar usuario\n");
        printf("4. Excluir usuario\n");
        printf("5. Voltar ao painel do gerente\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (opcao == 1) {
            Usuario novo;
            char linha[100];
            Usuario u;
            int duplicado = 0;

            while(getchar() != '\n'); // Limpa o buffer do teclado

            printf ("Digite o nome do novo usuario: ");
            fgets(novo.usuario, sizeof(novo.usuario), stdin);
            novo.usuario[strcspn(novo.usuario, "\r\n")] = '\0';

            if (strlen(novo.usuario) == 0) {
                printf("Erro: O nome de usuario nao pode ser vazio!\n");

                printf("\nPressione ENTER para continuar...");
                while(getchar() != '\n');

                continue;
            }

            //Validaçao de duplicidade
            FILE *arqVerifica = fopen("usuarios.txt", "r");
            if (arqVerifica != NULL) {
                while (fgets(linha, sizeof(linha), arqVerifica) != NULL) {
                    linha[strcspn(linha, "\r\n")] = '\0';
                    if (sscanf(linha, "%29[^;];%29[^;];%19s", u.usuario, u.senha, u.nivel) == 3) {
                        if (strcasecmp(u.usuario, novo.usuario) == 0) {
                            duplicado = 1;
                            break;
                        }
                    }
                }
                fclose(arqVerifica);
            }

            if (duplicado) {
                printf("Erro: Ja existe um usuario cadastrado com o nome '%s'!\n", novo.usuario);

                printf("\nPressione ENTER para continuar...");
                while(getchar() != '\n');

                continue;
            }

            printf("Digite a senha: ");
            fgets(novo.senha, sizeof(novo.senha), stdin);
            novo.senha[strcspn(novo.senha, "\r\n")] = '\0';

            int tipo;
            printf("Selecione o nivel de acesso:\n1. Gerente\n2. Caixa\nOpcao: ");
            if (scanf("%d", &tipo) != 1) {
                tipo = 2;
            }
            while(getchar() != '\n');

            if (tipo == 1) {
                strcpy(novo.nivel, "Gerente");
            } else {
                strcpy(novo.nivel, "Caixa");
            }

            FILE *arquivo = fopen("usuarios.txt", "a");
            if (arquivo != NULL) {
                fprintf(arquivo, "%s;%s;%s\n", novo.usuario, novo.senha, novo.nivel);
                fclose(arquivo);
                printf("Usuario cadastrado com sucesso!\n");

                printf("\nPressione ENTER para continuar...");
            while(getchar() != '\n');

            } else {
                printf("Erro ao salvar usuario.\n");
            }

        } else if (opcao == 2) {
            FILE *arquivo = fopen("usuarios.txt", "r");
            char linha[100];
            Usuario u;
            printf("\n=== LISTA DE USUARIOS CADASTRADOS ===\n");
            if (arquivo != NULL) {
                while (fgets(linha, sizeof(linha), arquivo) != NULL) {
                    linha[strcspn(linha, "\r\n")] = '\0';
                    if (sscanf(linha, "%29[^;];%29[^;];%19s", u.usuario, u.senha, u.nivel) == 3) {     
                            printf("Usuario: %-15s | Nivel: %s\n", u.usuario, u.nivel);
                    }
                }
                fclose(arquivo);
            }
            
            printf("\nPressione ENTER para continuar...");
            while(getchar() != '\n');

        } else if (opcao == 3) {
            char alvo[30];
            printf("Digite o nome de usuario que deseja editar: ");
            fgets(alvo, sizeof(alvo), stdin);
            alvo[strcspn(alvo, "\r\n")] = '\0';

            // apaga espaços acidentais no final do nome digitado
            int len = strlen(alvo);
            while (len > 0 && (alvo[len - 1] == ' ' || alvo[len - 1] == '\t')) {
                alvo[--len] = '\0';
            }

            FILE *arquivo = fopen("usuarios.txt", "r");
            FILE *temp = fopen("temp_usu.txt", "w");
            char linha[100];
            Usuario u;
            int encontrado = 0;

            if (arquivo != NULL && temp != NULL) {
                while (fgets(linha, sizeof(linha),  arquivo) != NULL) {
                    linha[strcspn(linha, "\r\n")] = '\0';
                    if (strlen(linha) == 0) continue;
                             
                    if (sscanf(linha, "%29[^;];%29[^;];%19s", u.usuario, u.senha, u.nivel) == 3) {
                        
                        //limpeza rigoroza da string lida no arquivo
                        u.usuario[strcspn(u.usuario, "\r\n")] = '\0';
                        u.senha[strcspn(u.senha, "\r\n")] = '\0';
                        u.nivel[strcspn(u.nivel, "\r\n")] = '\0';

                        if (strcmp(u.usuario, alvo) == 0) {
                            encontrado = 1;
                            printf("\nUsuario encontrado\n");
                        }

                        if (strcmp(u.usuario, alvo) == 0) {
                            encontrado = 1;
                            printf("\nUsuario encontrado\n");

                            char novoUsuario[30];
                            char novaSenha[30];
                            int novoTipo;

                            printf("Novo nome de usuario (ou aperte enter para manter '%s')\n", u.usuario);
                            fgets(novoUsuario, sizeof(novoUsuario), stdin);
                            novoUsuario[strcspn(novoUsuario, "\r\n")] = '\0';
                            if (strlen(novoUsuario) > 0) {
                                strcpy(u.usuario, novoUsuario);
                            }

                            printf("Nova senha (ou aperte Enter para manter a atual): ");
                            fgets(novaSenha, sizeof(novoUsuario), stdin);
                            novoUsuario[strcspn(novoUsuario, "\r\n")] = '\0';
                            if (strlen(novoUsuario) > 0) {
                                strcpy(u.usuario, novoUsuario);
                            }

                            printf("Nova senha (ou aperte Enter para manter a atual): ");
                            fgets(novaSenha, sizeof(novaSenha), stdin);
                            novaSenha[strcspn(novaSenha, "\r\n")] = '\0';
                            if (strlen(novaSenha) > 0) {
                                strcpy(u.senha, novaSenha);
                            }

                            printf("Selecione o novo nivel de acesso:\n1. Gerente\n2. Caixa\nOpcao (ou digite 0 para manter nivel atual): ");
                            if (scanf("%d", &novoTipo) == 1) {
                                while(getchar() != '\n');
                                if (novoTipo == 1) {
                                    strcpy(u.nivel, "Gerente");
                                } else if (novoTipo == 2) {
                                    strcpy(u.nivel, "Caixa");
                                }
                            } else {
                                while (getchar() != '\n');
                            }

                            printf("\nDados atualizados com sucesso!\n");
                        }
                        fprintf(temp, "%s;%s;%s\n", u.usuario, u.senha, u.nivel);
                    }
                }
                fclose(arquivo);
                fclose(temp);
                remove("usuarios.txt");
                rename("temp_usu.txt", "usuarios.txt");

                if (!encontrado) {
                    printf("Usuario '%s' nao encontrado.\n", alvo);
                }
            }
            
            printf("\nPressione ENTER para continuar...");
            while(getchar() != '\n');

        } else if (opcao == 4) {
            char alvo[30];
            printf("Digite o nome do usuario que deseja excluir: ");
            fgets(alvo, sizeof(alvo), stdin);
            alvo[strcspn(alvo, "\r\n")] ='\0';

            if (strcmp(alvo, "admin") == 0) {
                printf("Erro: O usuario administrador nao pode ser excluido!\n");
                continue;
            }

            FILE *arquivo = fopen("usuarios.txt", "r");
            FILE *temp = fopen("temp_usu.txt", "w");
            char linha[100];
            Usuario u;
            int encontrado = 0;

            if (arquivo != NULL && temp != NULL) {
                while (fgets(linha, sizeof(linha), arquivo) != NULL) {
                    linha[strcspn(linha, "\r\n")] = '\0';
                    if (sscanf(linha, "%29[^;];%29[^;];%19s", u.usuario, u.senha, u.nivel) == 3) {
                        if (strcmp(u.usuario, alvo) != 0) {
                            fprintf(temp, "%s;%s;%s\n", u.usuario, u.senha, u.nivel);
                        } else {
                            encontrado =1;
                        }
                    }
                }
                fclose(arquivo);
                fclose(temp);
                remove("usuarios.txt");
                rename("temp_usu.txt", "usuarios.txt");

                if (encontrado) printf("Usuario excluido com sucesso!\n");
                else printf("Usuario nao encontrado.\n");
            }

            printf("\nPressione ENTER para continuar...");
            while(getchar() != '\n');

        }
    } while (opcao != 5);
}

void cadastrarProduto() {
    Produto novo = {0}; // zera todos os campos da struct para evitar lixo de memoria ({0})
    FILE *arquivo;
    Produto p;
    char linha[256];

    printf("\n=== CADASTRO DE PRODUTO===\n");

    while (getchar () != '\n'); // Limpa o buffer do teclado

    char entradaId[20];
    printf("Digite o codigo interno (ID): ");
    if (fgets(entradaId, sizeof(entradaId), stdin) != NULL) { 
        entradaId[strcspn(entradaId, "\n")] ='\0';
    }

    if (strlen(entradaId) == 0) {

        // Caso usuario deixe em branco o ID sera gerado/calculado o proximo ID automatico
        int maiorId = 0;

        arquivo = fopen("estoque.txt", "r");
        if (arquivo != NULL) {
            while (fscanf(arquivo, "%d;%19[^;];%49[^;];%14[^;];%f;%f;%d;%d;%d;%f",
                       &p.id, p.codigoBarras, p.nome, p.validade, 
                       &p.precoCusto, &p.precoVenda, &p.saldoAtual,
                       &p.vendePorFardo, &p.qtdPorFardo, &p.precoFardo) == 10) {

                if (p.id > maiorId) {
                    maiorId = p.id;
            }
            }
            fclose(arquivo);
        }
        novo.id = maiorId + 1;
        printf("-> ID gerado automaticamente: %d\n", novo.id);
    }else {
        // usuario digitou ID converte para int e valida se já existe
        novo.id = atoi(entradaId);

        arquivo = fopen("estoque.txt", "r");
        if (arquivo != NULL) {
            while (fscanf(arquivo, "%d;%19[^;];%49[^;];%14[^;];%f;%f;%d;%d;%d;%f\n",
                          &p.id, p.codigoBarras, p.nome, p.validade, 
                          &p.precoCusto, &p.precoVenda, &p.saldoAtual,
                          &p.vendePorFardo, &p.qtdPorFardo, &p.precoFardo) == 10) {
                if (p.id == novo.id) {
                    printf("Erro: Ja existe um produto cadastrado com o numero de ID informado %d!\n", novo.id);
                    fclose(arquivo);
                    return; //cancela o cadastro de o ID for duplicado
                }
            }
            fclose(arquivo);
        }
    }

    // Validação imediata do codigo de barras (para que nao haja cadastro com informações duplicadas)
    printf("Digite o codigo de barras: ");

    char entradaCodigo[20];
    if (fgets(entradaCodigo, sizeof(entradaCodigo), stdin) != NULL) {
        entradaCodigo[strcspn(entradaCodigo, "\n")] = '\0';
    }
    strcpy(novo.codigoBarras, entradaCodigo);

    
    if (strlen(novo.codigoBarras) > 0) {
        arquivo = fopen("estoque.txt", "r");
        if (arquivo != NULL) {
           while (fgets(linha, sizeof(linha), arquivo) != NULL) {
            linha[strcspn(linha, "\r\n")] = '\0';
            if (strlen(linha) == 0) continue;

            if(sscanf(linha, "%d;%19[^;];%49[^;];%14[^;];%f;%f;%d;%d;%d;%f",
                           &p.id, p.codigoBarras, p.nome, p.validade, 
                           &p.precoCusto, &p.precoVenda, &p.saldoAtual,
                           &p.vendePorFardo, &p.qtdPorFardo, &p.precoFardo) == 10) {
                    if (strcmp(p.codigoBarras, novo.codigoBarras) == 0) {
                        printf("Erro: Codigo de barras ja cadastrado!\n");
                        fclose(arquivo);
                        return;
                    }
                }
            }
        }   fclose(arquivo);
        
    }

    // Validação do nome para que nao haja cadastro com a mesma info
    printf("Digite o nome do produto: ");
    if (fgets(novo.nome, sizeof(novo.nome), stdin) != NULL) {
        novo.nome[strcspn(novo.nome, "\r\n")] = '\0';
    }

    arquivo = fopen("estoque.txt", "r");
    if (arquivo != NULL) {
        while (fgets(linha, sizeof(linha), arquivo) != NULL) {
            linha[strcspn(linha, "\r\n")] = '\0';
            if (strlen(linha) == 0) continue;

            if (sscanf(linha, "%d;%19[^;];%49[^;];%14[^;];%f;%f;%d;%d;%d;%f",
                       &p.id, p.codigoBarras, p.nome, p.validade, 
                       &p.precoCusto, &p.precoVenda, &p.saldoAtual,
                       &p.vendePorFardo, &p.qtdPorFardo, &p.precoFardo) == 10) {
                if (strcasecmp(p.nome, novo.nome) == 0) {
                    printf("Erro: Nome de produto ja cadatrado!\n");
                    fclose(arquivo);
                    return;
                }
            }
        }
        fclose(arquivo);
    }
    
    // Se passou pelas tres infos essencias, continua com o cadastro
    int dia, mes, ano;
    char bufferVal[50];

    while (1) {
        printf("Validade do produto (DD/MM/AAAA ou DDMMAAAA): ");
        if (fgets(bufferVal, sizeof(bufferVal), stdin) == NULL) continue;
        bufferVal[strcspn(bufferVal, "\n")] = '\0';

        // bloco de validação da data 
        if (sscanf(bufferVal, "%d/%d/%d", &dia, &mes, &ano) == 3 || sscanf(bufferVal, "%2d%2d%d", &dia, &mes, &ano) == 3) {
            if (dia >= 1 && dia <= 31 && mes >= 1 && mes <= 12 && ano >= 2000) {
                sprintf(novo.validade, "%02d/%02d/%d", dia, mes, ano);
                break; // informaçoes corretas avança no cadastro
            }
        }
        printf("ERRO: Data invalida! Use dias de 01 a 31 e messes de 01 a 12. \n");
    }

    printf("Digite o preco de custo: ");
    scanf("%f", &novo.precoCusto);
    while (getchar () != '\n');

    printf("Digite o preco de venda unitario: ");
    scanf("%f", &novo.precoVenda);
    while (getchar () != '\n');

    printf("Digite o saldo atual em unidades: ");
    scanf("%d", &novo.saldoAtual);
    while (getchar() != '\n');

    printf("O produto pode ser vendido em pacote fechado? (1-Sim / 0-Nao): ");
    scanf("%d", &novo.vendePorFardo);
    while (getchar() != '\n');

    if (novo.vendePorFardo == 1) {
        printf("Digite a quantidade de unidades que formam 1 pacote fechado: ");
        scanf("%d", &novo.qtdPorFardo);
        while (getchar() != '\n');

        printf("Digite o preco de venda do pacote fechado (R$): ");
        scanf("%f", &novo.precoFardo);
        while (getchar() != '\n');
    } else {
        novo.qtdPorFardo = 1;
        novo.precoFardo = 0.0;
    }
    while (getchar() != '\n'); // limpa buffer residual

    // Grava o novo produto no arquivo
    arquivo = fopen("estoque.txt", "a");
    if (arquivo == NULL) {
        printf ("Erro ao abrir o arquivo para salvamento\n");
        return;
    }

        fprintf(arquivo, "%d;%s;%s;%s;%.2f;%.2f;%d;%d;%d;%.2f\n",
            novo.id, novo.codigoBarras, novo.nome, novo.validade, novo.precoCusto, novo.precoVenda,
            novo.saldoAtual, novo.vendePorFardo, novo.qtdPorFardo, novo.precoFardo);
    fclose(arquivo);
    printf("Produto cadastrado com sucesso!\n");
}

void consultarEstoque() {
    FILE *arquivo = fopen("estoque.txt", "r");
    if (arquivo == NULL) {
        printf("\nNenhum produto cadastrado ou erro ao abrir o arquivo!\n");
        return;
    }

    Produto p;
    char linha[256];
    int contador = 0;

    printf("\n============================================================\n");
    printf("                      CONSULTA DE ESTOQUE                     \n");
    printf("==============================================================\n");
    printf("ID | Cod. Barras | Nome       | Validade   | Preco(R$) | Qtd | Pacote\n");
    printf("--------------------------------------------------------------\n");

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        // remove quebras de linha indesejadas no final da string lida
        linha[strcspn(linha, "\r\n")] = '\0';

        // ignora linhas totalmente em branco
        if (strlen(linha) == 0) continue;

        // extrai os 7 campos usando sscanf diretamente
       if (sscanf(linha, "%d;%19[^;];%49[^;];%14[^;];%f;%f;%d;%d;%d;%f",
                   &p.id, p.codigoBarras, p.nome, p.validade, 
                   &p.precoCusto, &p.precoVenda, &p.saldoAtual,
                   &p.vendePorFardo, &p.qtdPorFardo, &p.precoFardo) == 10) {
            
            contador++; // conta quantos produtos validos leu

        // Garante a formatação visual correta
        char valFormatada[15];
        int d, m, a;
        if (sscanf(p.validade, "%2d%2d%2d", &d, &m, &a) == 3 && strchr(p.validade, '/') == NULL) {
            sprintf(valFormatada, "%02d/%02d/%d", d, m, a);
        } else {
            strcpy(valFormatada, p.validade);
        }

        // Define o texto descritivo do fardo para a tabela
        char infoFardo[20];
        if (p.vendePorFardo == 1) {
            sprintf(infoFardo, "Sim (%dx)", p.qtdPorFardo);
        } else {
            strcpy(infoFardo, "Não");
        }

        printf("%-2d | %-11s | %-10s | %-10s | R$ %-6.2f | %d | %s\n", 
               p.id, p.codigoBarras, p.nome, p.validade, p.precoVenda, p.saldoAtual, infoFardo);
        }
    }

    fclose(arquivo);
    printf("-----------------------------------------------------------------\n");

    if (contador == 0) {
        printf("AVISO: O arquivo foi aberto, mas nenhum produto foi aceito pelo leitor.\n");
    }    
}

void salvarHistoricoVenda(float valorTotal, const char *formaPagamento, const char *operador) {
    FILE *arquivo = fopen("vendas.txt", "a");
    if (arquivo == NULL) {
        printf("AVISO: Nao foi possivel abrir o arquivo de historico de vendas.\n");
        return;
    }

    venda v;
    v.id_venda = (int)time(NULL) % 100000; // Gera um ID de venda simples baseado no timestamp
    obterDataAtual(v.data_hora);
    obterHoraAtual(v.hora_venda);

    //copia o operador e forma de pagamento para a struct
    strncpy(v.operador, operador, sizeof(v.operador) - 1);
    v.operador[sizeof(v.operador) - 1] = '\n';

    strncpy(v.forma_pagamento, formaPagamento, sizeof(v.forma_pagamento) - 1);
    v.forma_pagamento[sizeof(v.forma_pagamento) - 1] = '\n';

    v.valor_total = valorTotal;

    fprintf(arquivo, "%d, %s, %s, %s, %.2f;%s\n",
    v.id_venda,
    v.data_hora,
    v.hora_venda,
    v.operador,
    v.valor_total,
    v.forma_pagamento);

    fclose(arquivo);
}

void realizarVenda(Caixa *caixa, SessaoCaixa *sessao, const char *operadorLogado) {
    char continuar = 's';
    float totalVenda = 0.0;

    printf("\n--- MODULO DE PDV ---\n");
    
    while (continuar == 's' || continuar == 'S') {
        char termoBusca[50];
        int qtdItem;

        // Limpa o buffer antes de ler a string de busca
        while (getchar() != '\n');

        printf("Digite o ID, Codigo de Barras ou Nome do produto: ");
        if (fgets(termoBusca, sizeof(termoBusca), stdin) != NULL) {
            termoBusca[strcspn(termoBusca, "\r\n")] = '\0';
        }

        if (strlen(termoBusca) == 0) {
            printf("Termo de busca vazio!\n");
            continue;
        }

        printf("Digite a quantidade desejada: ");
        scanf("%d", &qtdItem);

        FILE *arquivo = fopen("estoque.txt", "r");
        FILE *temp = fopen("temp.txt", "w");
        
        if (arquivo == NULL || temp == NULL) {
            printf("Erro ao acessar os dados do estoque!\n");
            if (arquivo) fclose(arquivo);
            if (temp) fclose(temp);
            return;
        }

        Produto p;
        int encontrado = 0;
        char linha[256];

        // Usando a leitura blindada por linha por garantia
        while (fgets(linha, sizeof(linha), arquivo) != NULL) {
            linha[strcspn(linha, "\r\n")] = '\0';
            if (strlen(linha) == 0) continue;

            if (sscanf(linha, "%d;%19[^;];%49[^;];%14[^;];%f;%f;%d;%d;%d;%f", 
                            &p.id, p.codigoBarras, p.nome, p.validade, 
                            &p.precoCusto, &p.precoVenda, &p.saldoAtual,
                            &p.vendePorFardo, &p.qtdPorFardo, &p.precoFardo) == 10) {
                
                int idBusca = atoi(termoBusca);

                // Verifica se bate com ID, Código de Barras ou se o nome contém o termo digitado
                if ((idBusca > 0 && p.id == idBusca) || 
                    (strcmp(p.codigoBarras, termoBusca) == 0) || 
                    (strstr(p.nome, termoBusca) != NULL)) {
                    
                    encontrado = 1;
                    if (p.saldoAtual >= qtdItem) {
                        p.saldoAtual -= qtdItem;

                        float subtotal = 0.0;
                        
                        int usaFardo = (p.id % 2 == 0);
                        int qtdPorFardo = 12;

                        if (p.vendePorFardo == 1 && p.qtdPorFardo > 0 && qtdItem >= p.qtdPorFardo) {
                            int fardos = qtdItem / p.qtdPorFardo;
                            int avulsas = qtdItem % p.qtdPorFardo;

                            subtotal = (fardos * p.precoFardo) + (avulsas * p.precoVenda);

                            printf("Item: %s | %d Fardo(s) + %d Unidade(s) | Subtotal: R$ %.2f\n",
                                  p.nome, fardos, avulsas, subtotal);
                        } else {
                            subtotal = p.precoVenda * qtdItem;
                            printf("Item: %s | %d Unidade(s) | Subtotal: R$ %.2f\n",
                                   p.nome, qtdItem, subtotal);
                        }

                        totalVenda += subtotal;
                    } else {
                        printf("Erro: Saldo insuficiente em estoque! Saldo atual: %d\n", p.saldoAtual);
                    }
                }
            }
           fprintf(temp, "%d;%s;%s;%s;%.2f;%.2f;%d;%d;%d;%.2f\n", 
                  p.id, p.codigoBarras, p.nome, p.validade, 
                  p.precoCusto, p.precoVenda, p.saldoAtual,
                  p.vendePorFardo, p.qtdPorFardo, p.precoFardo);
        }

        fclose(arquivo);
        fclose(temp);

        remove("estoque.txt");
        rename("temp.txt", "estoque.txt");

        if (!encontrado) {
            printf("Produto nao encontrado!\n");
        }

        printf("Deseja adicionar mais um item? (s/n): ");
        scanf(" %c", &continuar);
    }

    if(totalVenda <= 0) return;

    printf("\nTOTAL GERAL DA COMPRA: R$ %.2f\n", totalVenda);

    if (sessao->status == 0) {
        printf("\nERRO: O caixa esta fechado. Nao e possivel realizar vendas.\n");
        return; //sai da função de venda se o caixa estiver fechado
    }

    int formaPagamento;
    printf("\nSelecione a forma de pagamento:\n");
    printf("1. Dinheiro\n");
    printf("2. Cartao\n");
    printf("3. Pix\n");
    printf("Opcao: ");
    scanf("%d", &formaPagamento);

    if (formaPagamento == 1) {
        float valorRecebido;
        printf("Digite o valor recebido em dinheiro: ");
        scanf("%f", &valorRecebido);
        if (valorRecebido >= totalVenda) {
            float troco = valorRecebido - totalVenda;
            printf("Troco a devolver: R$ %.2f\n", troco);

            caixa->totalDinheiro += totalVenda;
            if (sessao != NULL) {
                sessao->saldo_atual += totalVenda;
            }
            salvarEstadoCaixa(caixa, sessao);
            salvarHistoricoVenda(totalVenda, "Dinheiro", operadorLogado);
        } else {
            printf("Valor insuficiente! Venda não realizada.\n");
            return;
        }

    } else if (formaPagamento == 2) {
        int tipoCartao;
        printf("\nSelecione o tipo de cartao: \n");
        printf("1. Debito\n");
        printf("2. Credito\n");
        printf("Opcao: ");
        scanf("%d", &tipoCartao);

        if (tipoCartao == 1) {
            printf("Pagamento em cartao de debito processado com sucesso.\n");
        } else if (tipoCartao == 2) {
            printf("Pagamento em cartao de credito processado com sucesso.\n");
        } else {
            printf("Tipo de cartao invalido!\n");
            return;
        }

        caixa->totalCartao += totalVenda;
        salvarEstadoCaixa(caixa, sessao);
        salvarHistoricoVenda(totalVenda, "Cartao", operadorLogado);
    } else if (formaPagamento == 3) {
        printf("Pagamento via Pix processado com sucesso.\n");
        caixa->totalPix += totalVenda;
        salvarEstadoCaixa(caixa, sessao);
        salvarHistoricoVenda(totalVenda, "Pix", operadorLogado);
    } else {
        printf("Forma de pagamento invalida!\n");
    }
}

void exibirResumoFechamento(const Caixa *caixa, const SessaoCaixa *sessao) {
    float totalVendasDia = caixa->totalDinheiro + caixa->totalCartao + caixa->totalPix;
    float saldoEsperadoDinheiro = sessao->saldo_inicial +
                                  sessao->suprimentos_totais +
                                  caixa->totalDinheiro -
                                  sessao->sangrias_totais;

    printf("Data de Abertura        : %s as %s\n", sessao->data_referencia, sessao->hora_abertura);
    printf("Data de Fechamento      : %s as %s\n", sessao->data_fechamento, sessao->hora_fechamento);
    printf("Saldo Inicial em Dinheiro: R$ %.2f\n", sessao->saldo_inicial);
    printf("Suprimentos             : R$ %.2f\n", sessao->suprimentos_totais);
    printf("Sangrias                : R$ %.2f\n", sessao->sangrias_totais);
    printf("Vendas em Dinheiro      : R$ %.2f\n", caixa->totalDinheiro);
    printf("Vendas em Cartao        : R$ %.2f\n", caixa->totalCartao);
    printf("Vendas em Pix           : R$ %.2f\n", caixa->totalPix);
    printf("TOTAL DE VENDAS DO DIA  : R$ %.2f\n", totalVendasDia);
    printf("Saldo esperado em caixa : R$ %.2f\n", saldoEsperadoDinheiro);
    printf("Saldo final em dinheiro : R$ %.2f\n", sessao->saldo_atual);
}

void relatorioFechamentoCaixa(const Caixa *caixa, const SessaoCaixa *sessao) {
    printf("\n=========================================\n");
    printf("   RELATORIO DE FECHAMENTO DE CAIXA      \n");
    printf("=========================================\n");
    exibirResumoFechamento(caixa, sessao);
    printf("=========================================\n");
}

void editarProduto() {
    FILE *arquivo;
    FILE *temp;
    Produto p;
    int idBusca, encontrado = 0;

    printf("\n=== EDITAR PRODUTO ===\n");
    printf("Digite o codigo interno (ID) do produto a ser editado: ");
    if (scanf("%d", &idBusca) != 1) {
        printf("Entrada invalida!\n");
        while(getchar() != '\n');
        return;
    }
    while(getchar() != '\n'); // Limpa o enter residual do ID de uma vez por todas

    arquivo = fopen("estoque.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de estoque ou estoque vazio.\n");
        return;
    }

    temp = fopen("temp.txt", "w");
    if (temp == NULL) {
        printf("Erro ao criar arquivo temporario.\n");
        fclose(arquivo);
        return;
    }

   while (fscanf(arquivo, "%d;%19[^;];%49[^;];%14[^;];%f;%f;%d;%d;%d;%f\n", 
              &p.id, p.codigoBarras, p.nome, p.validade, 
              &p.precoCusto, &p.precoVenda, &p.saldoAtual,
              &p.vendePorFardo, &p.qtdPorFardo, &p.precoFardo) == 10) {
        
        if (p.id == idBusca) {
            encontrado = 1;
            printf("\nProduto encontrado: ID %d - %s\n", p.id, p.nome);
            printf("Pressione ENTER sem digitar nada para manter o valor atual.\n");

            char buffer[100];

            // Novo Nome
            printf("Novo nome (atual: %s): ", p.nome);
            if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
                buffer[strcspn(buffer, "\n")] = '\0';
                if (strlen(buffer) > 0) {
                    strcpy(p.nome, buffer);
                }
            }

            // Nova Validade
            int dia, mes, ano;
            char bufferVal[50];

            while (1) {
                printf("Nova validade (atual: %s): ", p.validade);
                if (fgets(bufferVal, sizeof(bufferVal), stdin) == NULL) break;
                bufferVal[strcspn(bufferVal, "\n")] = '\0';
                 
                // se o usuario apertar enter sem alterar informaçoes  mantem a data atual e sai do loop
                if (strlen(bufferVal) == 0) {
                    break;
                }

                if (sscanf(bufferVal, "%d/%d/%d", &dia, &mes, &ano) == 3 || sscanf(bufferVal, "%2d%2d%2d", &dia, &mes, &ano) == 3) {
                    if (dia >= 1 && dia <= 31 && mes >= 1 && mes <= 12 && ano >= 2000) {
                        sprintf(p.validade, "%02d/%02d/%d", dia, mes, ano);
                        break;
                    }
                }
                printf("ERRO: Data invalida! Use dias de 01 a 31 e meses de 01 a 12. \n");
            }
            

            // Novo Preço de Custo
            printf("Novo preco de custo (atual: %.2f): ", p.precoCusto);
            if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
                buffer[strcspn(buffer, "\n")] = '\0';
                if (strlen(buffer) > 0) {
                    p.precoCusto = atof(buffer);
                }
            }

            // Novo Preço de Venda
            printf("Novo preco de venda (atual: %.2f): ", p.precoVenda);
            if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
                buffer[strcspn(buffer, "\n")] = '\0';
                if (strlen(buffer) > 0) {
                    p.precoVenda = atof(buffer);
                }
            }

            // Novo Saldo Atual
            printf("Novo saldo em estoque (atual: %d): ", p.saldoAtual);
            if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
                buffer[strcspn(buffer, "\n")] = '\0';
                if (strlen(buffer) > 0) {
                    p.saldoAtual = atoi(buffer);
                }
            }

            printf("\nProduto atualizado com sucesso!\n");
        }

        fprintf(temp, "%d;%s;%s;%s;%.2f;%.2f;%d;%d;%d;%.2f\n", 
               p.id, p.codigoBarras, p.nome, p.validade, 
               p.precoCusto, p.precoVenda, p.saldoAtual,
               p.vendePorFardo, p.qtdPorFardo, p.precoFardo);
    }

    fclose(arquivo);
    fclose(temp);

    if (encontrado) {
        remove("estoque.txt");
        rename("temp.txt", "estoque.txt");
    } else {
        remove("temp.txt");
        printf("\nErro: Nenhum produto foi encontrado com o ID %d.\n", idBusca);
    }
}

void ConsultarHistoricoVendas() {
    FILE *arquivo = fopen("vendas.txt", "r");
    if (arquivo == NULL) {
        printf("\nNenhum historico de venda encontrado ou arquivo vazio!\n");
        return;
    }

    venda v;
    char linha[256];
    int contador = 0;
    float faturamentoTotalHistorico = 0.0;

    printf("\n============================================================\n");
    printf("                 HISTORICO DE VENDAS                        \n");
    printf("============================================================\n");
    printf("ID Venda | Data       | Hora     | Operador   | Valor(R$) | Forma Pagamento\n");
    printf("--------------------------------------------------------------------------\n");

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        linha[strcspn(linha, "\r\n")] = '\0';
        if (strlen(linha) == 0) continue;

        if (sscanf(linha, "%d;%10[^;];%8[^;];%49[^;];%f;%19s",
        &v.id_venda, v.data_hora, v.hora_venda,
    v.operador, &v.valor_total, v.forma_pagamento) == 6) {

        contador++;
        faturamentoTotalHistorico += v.valor_total;

        printf("%-8d | %-10s | %-8s | %-10s | R$ %-7.2f | %s\n",
               v.id_venda, v.data_hora, v.hora_venda, 
               v.operador, v.valor_total, v.forma_pagamento);
        }
    }
    
    fclose(arquivo);
    printf("------------------------------------------------------------------\n");
    printf("Total de vendas registradas: %d | Faturamento Acumulado: R$ %.2f\n", contador, faturamentoTotalHistorico);
    printf("==================================================================\n");
}
