/* 2� Trabalho da disciplina Algoritmos e Fundamentos da Programacaoo II - 2� Sem 2026
Grupo: Raony Germano De Jesus Tenorio e Diego Martins Cavalcante
Este programa faz o cadastro de clientes, permitindo inserir, alterar, excluir, listar e pesquisar clientes 
por nome ou empresa. Alem disso, e possivel listar aniversariantes de um determinado mes e tem protecao 
contra duplicidade, pois tem validacao.
*/

#include <stdio.h>
#include <string.h>

#define SENHA "1234"
#define MAX 100

typedef struct {
    char nome[50];
    char telefone[15];
    char empresa[50];
    char email[50];
    int dia, mes;
    char endereco[100];
    char cep[9];
} Cliente;

Cliente clientes[MAX];
int total = 0;
int encontrado = 0;
int posicao = 0;

/*
* Funcao: ler
* Descricao: Le uma linha digitada e remove a quebra de linha.
* Parametros:
* texto: vetor que recebe o texto.
* tamanho: quantidade de posicoes do vetor.
* Retorna: Nada.
*/
void ler(char texto[], int tamanho) {
    int caractere, i = 0;

    while ((caractere = getchar()) != '\n' && caractere != EOF) {
        if (caractere != '\r' && i < tamanho - 1) {
            texto[i] = caractere;
            i++;
        }
    }
    texto[i] = '\0';
}

/*
* Funcao: ler_numero
* Descricao: Le um numero inteiro de ate dois digitos.
* Parametros:
* numero: endereco da variavel que recebe o numero.
* Retorna: 1 se a entrada for numerica ou 0 caso contrario.
*/
int ler_numero(int *numero) {
    int caractere, valido;

    valido = scanf("%2d", numero) == 1;
    while ((caractere = getchar()) != '\n' && caractere != EOF)
        if (caractere != '\r' && caractere != ' ' && caractere != '\t')
            valido = 0;

    if (!valido) *numero = 0;
    return valido;
}

/*
* Funcao: autenticar
* Descricao: Confere a senha e permite ate tres tentativas.
* Parametros: Nenhum.
* Retorna: 1 se a senha estiver correta ou 0 se as tentativas acabarem.
*/
int autenticar() {
    char senha[20];
    int tentativas = 0;

    while (tentativas < 3) {
        printf("\n=== ACESSO AO SISTEMA ===\nDigite a senha: ");
        ler(senha, 20);

        if (strcmp(senha, SENHA) == 0) {
            printf("Senha correta.\n");
            return 1;
        }

        tentativas++;
        printf("Senha incorreta. Tentativas restantes: %d\n", 3 - tentativas);
    }

    printf("Numero maximo de tentativas atingido. Programa encerrado.\n");
    return 0;
}

/*
* Funcao: letras
* Descricao: Verifica se o texto contem somente letras e espacos.
* Parametros:
* texto: string que sera verificada.
* Retorna: 1 se o texto for valido ou 0 caso contrario.
*/
int letras(char texto[]) {
    int i;
    if (texto[0] == '\0') return 0;
    for (i = 0; texto[i] != '\0'; i++)
        if (!((texto[i] >= 'A' && texto[i] <= 'Z') ||
              (texto[i] >= 'a' && texto[i] <= 'z') || texto[i] == ' '))
            return 0;
    return 1;
}

/*
* Funcao: numeros
* Descricao: Verifica se o texto contem somente numeros.
* Parametros:
* texto: string que sera verificada.
* Retorna: 1 se o texto for valido ou 0 caso contrario.
*/
int numeros(char texto[]) {
    int i;
    if (texto[0] == '\0') return 0;
    for (i = 0; texto[i] != '\0'; i++)
        if (texto[i] < '0' || texto[i] > '9') return 0;
    return 1;
}

/*
* Funcao: alfanumerico
* Descricao: Verifica se o texto contem letras, numeros ou espacos.
* Parametros:
* texto: string que sera verificada.
* Retorna: 1 se o texto for valido ou 0 caso contrario.
*/
int alfanumerico(char texto[]) {
    int i;
    if (texto[0] == '\0') return 0;
    for (i = 0; texto[i] != '\0'; i++)
        if (!((texto[i] >= 'A' && texto[i] <= 'Z') ||
              (texto[i] >= 'a' && texto[i] <= 'z') ||
              (texto[i] >= '0' && texto[i] <= '9') ||
              texto[i] == ' ')) return 0;
    return 1;
}
/*
* Função: email_valido
* Descrição: Valida o formato de um email.
* Parâmetros:
* texto: string contendo o email para verificação.
* Retorna:
* 1 se o email for valido, 0 caso contrario. Tambem verifica se o email contem apenas caracteres permitidos como '@',letras e numeros e se possui pelo menos um '@'.
*/
int email_valido(char texto[]) {
    int i, arroba = 0;
    if (texto[0] == '\0') return 0;
    for (i = 0; texto[i] != '\0'; i++) {
        if (!((texto[i] >= 'A' && texto[i] <= 'Z') ||
              (texto[i] >= 'a' && texto[i] <= 'z') ||
              (texto[i] >= '0' && texto[i] <= '9') ||
              texto[i] == '@' || texto[i] == '.' ||
              texto[i] == '_' || texto[i] == '-'))
            return 0;
        if (texto[i] == '@') arroba = 1;
    }
    return arroba;
}

/*
* Funcao: cep_valido
* Descricao: Verifica se o CEP contem exatamente oito numeros.
* Parametros:
* texto: string contendo o CEP.
* Retorna: 1 se o CEP for valido ou 0 caso contrario.
*/
int cep_valido(char texto[]) {
    return strlen(texto) == 8 && numeros(texto);
}

/*
* Funcao: data_valida
* Descricao: Confere se o dia existe no mes informado, sem considerar o ano.
* Parametros:
* dia: dia do aniversario.
* mes: mes do aniversario.
* Retorna: 1 se a data for valida ou 0 caso contrario.
*/
int data_valida(int dia, int mes) {
    int dias = 31;
    if (mes < 1 || mes > 12) return 0;
    if (mes == 2) dias = 29;
    if (mes == 4 || mes == 6 || mes == 9 || mes == 11) dias = 30;
    return dia >= 1 && dia <= dias;
}

/*
* Funcao: maiuscula
* Descricao: Converte as letras minusculas do texto para maiusculas.
* Parametros:
* texto: string que sera convertida.
* Retorna: Nada.
*/
void maiuscula(char texto[]) {
    int i;
    for (i = 0; texto[i] != '\0'; i++)
        if (texto[i] >= 'a' && texto[i] <= 'z')
            texto[i] -= 'a' - 'A';
}

/*
* Funcao: igual
* Descricao: Compara dois textos sem diferenciar letras maiusculas e minusculas.
* Parametros:
* texto1: primeiro texto.
* texto2: segundo texto.
* Retorna: 1 se forem iguais ou 0 caso contrario.
*/
int igual(char texto1[], char texto2[]) {
    char a[100], b[100];
    strcpy(a, texto1);
    strcpy(b, texto2);
    maiuscula(a);
    maiuscula(b);
    return strcmp(a, b) == 0;
}

/*
* Funcao: buscar_nome
* Descricao: Procura um cliente pelo nome e guarda o resultado nas variaveis globais.
* Parametros:
* nome: nome que sera procurado.
* Retorna: Nada. Atualiza encontrado e posicao.
*/
void buscar_nome(char nome[]) {
    int i;
    encontrado = 0;
    for (i = 0; i < total; i++)
        if (igual(clientes[i].nome, nome)) {
            encontrado = 1;
            posicao = i;
        }
}

/*
* Funcao: email_existe
* Descricao: Verifica se o email ja esta cadastrado.
* Parametros:
* email: endereco de email a ser verificado.
* Retorna: 1 se o email ja existir ou 0 caso contrario.
*/
int email_existe(char email[]) {
    int i;
    for (i = 0; i < total; i++)
        if (igual(clientes[i].email, email))
            return 1;
    return 0;
}

/*
* Funcao: mostrar
* Descricao: Exibe todos os dados de um cliente.
* Parametros:
* c: cliente que sera exibido.
* Retorna: Nada.
*/
void mostrar(Cliente c) {
    printf("\n------------------------------\n");
    printf("Nome: %s\nTelefone: %s\nEmpresa: %s\n", c.nome, c.telefone, c.empresa);
    printf("Email: %s\nAniversario: %02d/%02d\n", c.email, c.dia, c.mes);
    printf("Endereco: %s\nCEP: %s\n", c.endereco, c.cep);
}

/*
* Funcao: inserir
* Descricao: Le os dados de um cliente, valida e adiciona ao cadastro.
* Parametros: Nenhum.
* Retorna: Nada.
*/
void inserir() {
    Cliente novo;
    int valido;

    if (total == MAX) {
        printf("Limite de clientes atingido.\n");
        return;
    }

    do {
        printf("Email (0-voltar): ");
        ler(novo.email, 50);
        if (strcmp(novo.email, "0") == 0) {
            printf("Cadastro cancelado.\n");
            return;
        }
        if (!email_valido(novo.email)) {
            printf("Email invalido.\n");
            valido = 0;
        } else if (email_existe(novo.email)) {
            printf("Email ja cadastrado. Informe outro.\n");
            valido = 0;
        } else {
            valido = 1;
        }
    } while (!valido);

    do {
        printf("Nome (0-voltar): ");
        ler(novo.nome, 50);
        if (strcmp(novo.nome, "0") == 0) {
            printf("Cadastro cancelado.\n");
            return;
        }
    } while (!letras(novo.nome));

    do {
        printf("Telefone (0-voltar): ");
        ler(novo.telefone, 15);
        if (strcmp(novo.telefone, "0") == 0) {
            printf("Cadastro cancelado.\n");
            return;
        }
    } while (!numeros(novo.telefone));

    do {
        printf("Empresa (0-voltar): ");
        ler(novo.empresa, 50);
        if (strcmp(novo.empresa, "0") == 0) {
            printf("Cadastro cancelado.\n");
            return;
        }
    } while (!alfanumerico(novo.empresa));

    do {
        printf("Dia (0-voltar): ");
        if (ler_numero(&novo.dia) && novo.dia == 0) {
            printf("Cadastro cancelado.\n");
            return;
        }
        printf("Mes (0-voltar): ");
        if (ler_numero(&novo.mes) && novo.mes == 0) {
            printf("Cadastro cancelado.\n");
            return;
        }
    } while (!data_valida(novo.dia, novo.mes));

    do {
        printf("Endereco (0-voltar): ");
        ler(novo.endereco, 100);
        if (strcmp(novo.endereco, "0") == 0) {
            printf("Cadastro cancelado.\n");
            return;
        }
    } while (novo.endereco[0] == '\0');

    do {
        printf("CEP (0-voltar): ");
        ler(novo.cep, 9);
        if (strcmp(novo.cep, "0") == 0) {
            printf("Cadastro cancelado.\n");
            return;
        }
    } while (!cep_valido(novo.cep));

    clientes[total] = novo;
    total++;
    printf("Cliente cadastrado.\n");
}

/*
* Funcao: alterar
* Descricao: Procura um cliente e permite alterar um dos seus dados.
* Parametros: Nenhum.
* Retorna: Nada.
*/
void alterar() {
    char nome[50], opcao[10], resposta[10], novo_email[50];
    Cliente original;
    int valido;

    printf("Nome do cliente (0-voltar): ");
    ler(nome, 50);

    if (strcmp(nome, "0") != 0) {
        buscar_nome(nome);

        if (!encontrado) printf("Cliente nao encontrado.\n");
        else {
            mostrar(clientes[posicao]);
            original = clientes[posicao];
            printf("1-Nome  	2-Telefone  	3-Empresa  	4-Email\n");
            printf("5-Aniversario  	6-Endereco  	7-CEP		\n==============================================================================\n0-Sair\nEscolha: ");
            ler(opcao, 10);

            switch (opcao[0]) {
                case '1':
                    do {
                        printf("Novo nome: ");
                        ler(clientes[posicao].nome, 50);
                    } while (!letras(clientes[posicao].nome));
                    break;
                case '2':
                    do {
                        printf("Novo telefone: ");
                        ler(clientes[posicao].telefone, 15);
                    } while (!numeros(clientes[posicao].telefone));
                    break;
                case '3':
                    do {
                        printf("Nova empresa: ");
                        ler(clientes[posicao].empresa, 50);
                    } while (!alfanumerico(clientes[posicao].empresa));
                    break;
                case '4':
                    do {
                        printf("Novo email: ");
                        ler(novo_email, 50);
                        if (!email_valido(novo_email)) {
                            printf("Email invalido.\n");
                            valido = 0;
                        } else if (email_existe(novo_email) &&
                                   !igual(original.email, novo_email)) {
                            printf("Email ja cadastrado. Informe outro.\n");
                            valido = 0;
                        } else {
                            strcpy(clientes[posicao].email, novo_email);
                            valido = 1;
                        }
                    } while (!valido);
                    break;
                case '5':
                    do {
                        printf("Novo dia: ");
                        ler_numero(&clientes[posicao].dia);
                        printf("Novo mes: ");
                        ler_numero(&clientes[posicao].mes);
                    } while (!data_valida(clientes[posicao].dia, clientes[posicao].mes));
                    break;
                case '6':
                    do {
                        printf("Novo endereco: ");
                        ler(clientes[posicao].endereco, 100);
                    } while (clientes[posicao].endereco[0] == '\0');
                    break;
                case '7':
                    do {
                        printf("Novo CEP: ");
                        ler(clientes[posicao].cep, 9);
                    } while (!cep_valido(clientes[posicao].cep));
                    break;
                case '0': break;
                default: printf("Opcao invalida.\n");
            }
            if (opcao[0] >= '1' && opcao[0] <= '7') {
                printf("Manter a alteracao? (S/N): ");
                ler(resposta, 10);
                if (resposta[0] == 'S' || resposta[0] == 's')
                    printf("Dados alterados.\n");
                else {
                    clientes[posicao] = original;
                    printf("Alteracao cancelada.\n");
                }
            }
        }
    }
}

/*
* Funcao: excluir
* Descricao: Procura um cliente e o remove do cadastro apos confirmacao.
* Parametros: Nenhum.
* Retorna: Nada.
*/
void excluir() {
    char nome[50], resposta[10];
    int i;

    printf("Nome do cliente (0-voltar): ");
    ler(nome, 50);

    if (strcmp(nome, "0") != 0) {
        buscar_nome(nome);
        if (!encontrado) printf("Cliente nao encontrado.\n");
        else {
            mostrar(clientes[posicao]);
            printf("Excluir (S/N)? ");
            ler(resposta, 10);
            if (resposta[0] == 'S' || resposta[0] == 's') {
                for (i = posicao; i < total - 1; i++)
                    clientes[i] = clientes[i + 1];
                total--;
                printf("Cliente excluido.\n");
            }
        }
    }
}

/*
* Funcao: listar
* Descricao: Exibe todos os clientes em ordem alfabetica pelo nome.
* Parametros: Nenhum.
* Retorna: Nada.
*/
void listar() {
    Cliente vetor[MAX], aux;
    int i, j;
    char a[50], b[50];

    for (i = 0; i < total; i++) vetor[i] = clientes[i];

    for (i = 0; i < total - 1; i++)
        for (j = i + 1; j < total; j++) {
            strcpy(a, vetor[i].nome);
            strcpy(b, vetor[j].nome);
            maiuscula(a);
            maiuscula(b);
            if (strcmp(a, b) > 0) {
                aux = vetor[i];
                vetor[i] = vetor[j];
                vetor[j] = aux;
            }
        }

    if (total == 0) printf("Nenhum cliente cadastrado.\n");
    for (i = 0; i < total; i++) mostrar(vetor[i]);
}

/*
* Funcao: pesquisar_empresa
* Descricao: Exibe os clientes que pertencem a empresa informada.
* Parametros: Nenhum.
* Retorna: Nada.
*/
void pesquisar_empresa() {
    char empresa[50];
    int i, encontrados = 0;

    printf("Empresa (0-voltar): ");
    ler(empresa, 50);

    if (strcmp(empresa, "0") != 0) {
        for (i = 0; i < total; i++)
            if (igual(clientes[i].empresa, empresa)) {
                mostrar(clientes[i]);
                encontrados++;
            }
        if (encontrados == 0) printf("Nenhum cliente encontrado.\n");
    }
}

/*
* Funcao: pesquisar_nome
* Descricao: Procura e exibe um cliente pelo nome.
* Parametros: Nenhum.
* Retorna: Nada.
*/
void pesquisar_nome() {
    char nome[50];

    printf("Nome (0-voltar): ");
    ler(nome, 50);

    if (strcmp(nome, "0") != 0) {
        buscar_nome(nome);
        if (!encontrado) printf("Cliente nao encontrado.\n");
        else mostrar(clientes[posicao]);
    }
}

/*
* Funcao: aniversariantes
* Descricao: Exibe os clientes que fazem aniversario no mes informado.
* Parametros: Nenhum.
* Retorna: Nada.
*/
void aniversariantes() {
    int mes, i, encontrados = 0;

    printf("Mes (1 a 12, 0-voltar): ");
    if (!ler_numero(&mes)) printf("Mes invalido.\n");
    else if (mes == 0) return;

    else if (mes < 1 || mes > 12) printf("Mes invalido.\n");
    else {
        for (i = 0; i < total; i++)
            if (clientes[i].mes == mes) {
                mostrar(clientes[i]);
                encontrados++;
            }
        if (encontrados == 0) printf("Nenhum aniversariante.\n");
    }
}

/*
* Funcao: main
* Descricao: Autentica o usuario e executa as opcoes do menu principal.
* Parametros: Nenhum.
* Retorna: 0 ao encerrar o programa.
*/
int main() {
    char opcao[10];

    if (!autenticar()) return 0;

    do {
        printf("\n=============================MERCADO MARAVILHA================================\n");
        printf("1-Inserir  		2-Alterar  		3-Excluir  		4-Listar\n");
        printf("5-Pesquisar empresa	6-Pesquisar nome	7-Aniversariantes\n");
        printf("===============================================================================");
        printf("\n0-Menu  00-Sair\nOpcao: ");
        ler(opcao, 10);



        if (strcmp(opcao, "00") != 0) {
            switch (opcao[0]) {
                case '0': break;
                case '1': inserir(); break;
                case '2': alterar(); break;
                case '3': excluir(); break;
                case '4': listar(); break;
                case '5': pesquisar_empresa(); break;
                case '6': pesquisar_nome(); break;
                case '7': aniversariantes(); break;
                default: printf("Opcao invalida.\n");
            }
        }
    } while (strcmp(opcao, "00") != 0);

    printf("Encerrando o programa...\n");
}
