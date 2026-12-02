
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLIENTES 100 // DEFINO UMA CONSTANTE DE 100 PARA O MAXIMO DE CLIENTES

typedef struct { // ESTRUTURA QUE GUARDA TODAS AS VARIAVEIS DO CADASTRO DOS CLIENTES
    char nome[100];
    char telefone[20];
    char empresa[100];
    char email[100];
    int dia, mes, ano;
    char endereco[150];
    char cep[15];
} Cliente;

Cliente clientes[MAX_CLIENTES]; // VETOR QUE ARMAZENA 100 ESTRUTURAS DO TIPO CLIENTE
int totalClientes = 0; // INICIALIZA A VARIAVEL QUE GUARDARA QUANTOS CLIENTES ESTAO CADASTRADOS

/*
    FUNCAO: LER TEXTO
    DESCRICAO: LER O TEXTO QUE O CLIENTE DIGITAR
    PARAMETROS: CHAR MENSAGEM. CHAR DESTINO, INT TAMANHO
    RETORNA: 1 SE A LEITURA FOR BEM SUCEDIDA
*/ 
void lerTexto(char mensagem[], char destino[], int tamanho) { //FUNCAO RECEBE UM TEXTO DIGITADO PELO USER E ARMAZENA NUMA VARIAVEL
    int i = 0; // PARAMETROS: MENSAGEM TEXTO QUE SERA APRESENTADO NA TELA, DESTINO ARRAY ONDE O TEXTO SERA ARMAZENADO, TAMANHO QUANT MAX DE CARACT PERMIT

    printf("%s", mensagem);
    // USAMOS FGETS POR CONTA DE ELE RECEBER TEXTO COM ESPAÇO
    if (fgets(destino, tamanho, stdin) != NULL) { // fgets = recebe texto digitados pelo user
        while (destino[i] != '\n' && destino[i] != '\0') { // ELE PERCORRE O TEXTO ATE ENCONTRAR UMA QUEBRA DE LINHA '\N' OU FINAL DA STRING '\0'
            i++;
        }

        destino[i] = '\0'; // SUBSTITUI A QUEBRA DE LINHA ENCONTRADA PELO FINAL DA STRING
    }
}

/*
    FUNCAO:  compararTexto
    DESCRICAO: COMPARA 2 TEXTOS CARACTERER POR CARACTER PARA VER SE SAO DIFERENTES OU IGUAIS.
    PARAMETROS: CHAR TEXTO1[], CHAR TEXTO1[]
    RETORNA: 0 SE OS TEXTOS FOREM IGUAIS, VALOR NEGATIVO OU POSITIVO SE FOREM DIFERENTES.
*/
int compararTexto(char texto1[], char texto2[]) { // VERIFICA SE UM EMAIL JA ESTA CADASTRADO E ORGANIZA OS CLIENTES ALFABETICAMENTE
    int i = 0;

    while (texto1[i] != '\0' && texto2[i] != '\0') { // PERCORRE OS 2 NOMES E SE FOREM DIFERENTES RETORNA A DIFERENÇA DELES
        if (texto1[i] != texto2[i])
            return texto1[i] - texto2[i];

        i++;
    }

    return texto1[i] - texto2[i];
}

/*
    FUNCAO: copiarTexto
    DESCRICAO: Copia os caracteres de um texto de origem para um vetor de destino,
 *            respeitando o limite informado.
    PARAMETROS: CHAR DESTINO[]: TEXTO QUE RECEBERA A COPIA,CHAR ORIGEM[]: TEXTO COPIADO, INT TAMANHO: CAPACIDADE MAX DI VETOR DESTINO
    RETORNA: NÃO RETORNA VALOR
*/
void copiarTexto(char destino[], char origem[], int tamanho) {
    int i = 0;

    while (origem[i] != '\0' && i < tamanho - 1) { // PARAMETRO ORIGEM É ONDE RETIRAMOS O TEXTO
        destino[i] = origem[i];
        i++;
    }

    destino[i] = '\0';
}

/*
    FUNCAO: procurarTexto
    DESCRICAO: VERIFICA SE UM TEXTO ESTA CONTIDO DENTRO DE OUTRO, PERMITINDO REALIZAR PESQUISAS COM NOME PARCIAL.
    PARAMETROS: CHAR TEXTO[]: TEXTO NO QUAL SERA FEITA A PROCURA, CHAR BUSCA[]: TRECHO QUE SERA PROCURADO
    RETORNA: 1 SE O TRECHO FOR ENCONTRADO; 0 CASO CONTRARIO.
*/
int procurarTexto(char texto[], char busca[]) { //Procurar um texto dentro de outro, usado na pesquisa por nome parcial
    int i, j;

    for (i = 0; texto[i] != '\0'; i++) {
        for (j = 0; busca[j] != '\0' &&
                    texto[i + j] != '\0'; j++) {

            if (texto[i + j] != busca[j]) // se houver diferença entre os nomes o programa encerra
                break;
        }

        if (busca[j] == '\0') //encontrou o texto
            return 1;
    }

    return 0;
}

/*
    FUNCAO: lerInteiro
    DESCRICAO: LE UMA ENTRADA DO USUARIO, VALIDA SE ELA 
    REPRESENTA UM NUMERO INTEIRO DENTRO DO LIMITE DE INT E RETORNA O VALOR CONVERTIDO
    PARAMETROS: CHAR MENSAGEM[]: TEXTO APRESENTADO ANTES DA LEITURA
    RETORNA: O NUMERO INTEIRO DIGITADO E VALIDADO

*/
int lerInteiro(char mensagem[]) {
    char entrada[50]; //armazena oque o user digitou
    char *fim; //ponteiro utilizado pelo strtol para indicar onde terminou a conversao
    long numero;

    while (1) {
        printf("%s", mensagem);

        if (fgets(entrada, sizeof(entrada), stdin) == NULL)
            continue;

        numero = strtol(entrada, &fim, 10); // converte texto em numero inteiro longo

        while (*fim == ' ' || *fim == '\t')
            fim++;

        if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
            printf("Digite um numero valido!\n");
            continue;
        }

        if (numero < -2147483648L || numero > 2147483647L) {
            printf("Numero fora do limite!\n");
            continue;
        }

        return (int) numero;
    }
}

/*
    FUNCAO: emailExiste
    DESCRICAO: PERCORRE OS CLIENTES CADASTRADOS PARA VERIFICAR SE UM EMAIL
    JA ESTA SENDO UTILIZADO
    PARAMETROS: CHAR EMAIL[]: ENDERECO DE EMAIL QUE SERA PROCURADO
    RETORNA: 1 SE O EMAIL JA ESTIVER CADASTRADO. 0 CASO CONTRARIO
*/
int emailExiste(char email[]) {
    for (int i = 0; i < totalClientes; i++) {
        if (compararTexto(clientes[i].email, email) == 0) //compara o email armazenado com o email informado
            return 1; // se encontrar um email igual retorna 1
    }

    return 0;
}

/*
    FUNCAO: exibirCliente
    DESCRICAO: EXIBE NA TELA TODOS OS DADOS DE UM CLIENTE
    PARAMETROS: c: estrutura de clientes que contem os dados do cliente
    RETORNA: NÃO RETORNAR VALOR
*/
void exibirCliente(Cliente c) {
    printf("\nNome: %s\n", c.nome);
    printf("Telefone: %s\n", c.telefone);
    printf("Empresa: %s\n", c.empresa);
    printf("Email: %s\n", c.email);
    printf("Aniversario: %02d/%02d/%04d\n", c.dia, c.mes, c.ano);
    printf("Endereco: %s\n", c.endereco);
    printf("CEP: %s\n", c.cep);
}
/*
    FUNCAO: validarTelefone
    DESCRICAO: VERIFICA SE O TELEFONE NAO ESTA VAZIO E SE CONTEM APENAS NUMEROS
    PARAMETROS: CHAR TELEFONE[]:TEXTO QUE CONTEM O TELEFONE A SER VALIDADO
    RETORNA: 1 SE O TELEFONE FOR VALIDO; 0 CASO CONTRARIO
*/
int validarTelefone(char telefone[]) {
    int i;

    if (telefone[0] == '\0')
        return 0;

    for (i = 0; telefone[i] != '\0'; i++) {

        if (telefone[i] < '0' || telefone[i] > '9') {
            return 0;
        }
    }

    return 1;
}
/*  
    FUNCAO: validarNome
    DESCRICAO: VERIFICA SE O NOME CONTEM SOMENTE LETRAS E ESPACOS
    PARAMETROS: CHAR NOME[]: TEXTO QUE SERA VALIDADO
    RETORNA: 1 SE O NOME FOR VALIDO; 0 CASO CONTRARIO
*/
int validarNome(char nome[]){
    int i;
    int letra = 0;

    for (i = 0;nome[i] != '\0'; i++){

        if ((nome[i] >= 'A' && nome[i] <= 'Z' ) || 
            (nome[i] >= 'a' && nome[i] <= 'z')) {

                letra = 1;
        }
        else if (nome[i] != ' ') {
            return 0;
        }
    }

    return letra;
}
/*
    FUNCAO: validarData
    DESCRICAO: VERIFICA SE O DIA,O MES E O ANO INFORMADOS SAO VALIDOS
    PARAMETROS: INT DIA: DIA, INT MES: MES,INT ANO: ANO
    RETORNA: 1 SE A DATA FOR VALIDA, 0 CASO CONTRARIO
*/
int validarData(int dia, int mes, int ano) {
    int diasMes; //armazena a quantidade de dias do mes
    time_t agora = time(NULL); // time_t armazena uma representacao de data e horario e time(NULL) obtem o horario atual do pc
    struct tm *dataAtual = localtime(&agora); // tranforma o horario armazenado em agora em uma struct e separa as info dentro dela
    int anoAtual = dataAtual->tm_year + 1900; // aqui descobrimos o ano atual 

    if (ano < 1900 || ano > anoAtual || mes < 1 || mes > 12 || dia < 1) {
        return 0;
    }

    if (mes == 2) {
        if ((ano % 400 == 0) || (ano % 4 == 0 && ano % 100 != 0)) //calculo de ano bissexto
            diasMes = 29;
        else
            diasMes = 28;
    }
    else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        diasMes = 30;
    }
    else {
        diasMes = 31;
    }

    if (dia > diasMes)
        return 0;

    return 1;
}
/*
    FUNCAO: inserirCliente
    DESCRICAO: SOLICITA E VALIDA OS DADOS DE UM NOVO CLIENTE E ARMAZENA NA ESTRUTURA CLIENTE
    PARAMETROS: NAO TEM
    RETORNA: NAO RETORNA VALOR
*/
void inserirCliente() { //cadastrar novos clientes
Cliente novo;
printf("\n--- CADASTRO DE CLIENTE ---\n");

do {
    lerTexto("Nome: ", novo.nome, sizeof(novo.nome));

    if (validarNome(novo.nome) == 0) {
        printf("Digite apenas letras!\n");
    }

} while (validarNome(novo.nome) == 0);


do {
    lerTexto("Telefone: ", novo.telefone, sizeof(novo.telefone));

    if (validarTelefone(novo.telefone) == 0 || novo.telefone[0] == '\0') {
        printf("Digite somente numeros!\n");
    }

} while (validarTelefone(novo.telefone) == 0 || novo.telefone[0] == '\0');


do {
    lerTexto("Empresa: ", novo.empresa, sizeof(novo.empresa));

    if (novo.empresa[0] == '\0')
        printf("Empresa nao pode ficar vazia!\n");

} while (novo.empresa[0] == '\0');

do {    
    lerTexto("Email: ", novo.email, sizeof(novo.email));

    if (novo.email[0] == '\0') {
        printf("Email nao pode ficar vazio! ");
    }

    else if (emailExiste(novo.email)) {
        printf("Email ja cadastrado!\n");
    }

} while (novo.email[0] == '\0' || emailExiste(novo.email));

do {
    novo.dia = lerInteiro("Dia do aniversario: ");
    novo.mes = lerInteiro("Mes do aniversario: ");
    novo.ano = lerInteiro("Ano do aniversario: ");

    if (!validarData(novo.dia, novo.mes, novo.ano)) {
        printf("Data invalida! Digite novamente a data\n");
    }

} while (!validarData(novo.dia, novo.mes, novo.ano));

do {
    lerTexto("Endereco: ", novo.endereco, sizeof(novo.endereco));

    if (novo.endereco[0] == '\0')
        printf("Endereco nao pode ficar vazio!\n");

} while (novo.endereco[0] == '\0');

do {
    lerTexto("CEP: ", novo.cep, sizeof(novo.cep));

    if (novo.cep[0] == '\0')
        printf("CEP nao pode ficar vazio!\n");

} while (novo.cep[0] == '\0');

clientes[totalClientes++] = novo;

printf("Cliente cadastrado com sucesso!\n");
}
/*
    FUNCAO: ordenarClientes
    DESCRICAO: ORGANIZA OS CLIENTES CADASTRADOS EM ORDEM ALFABETICA PELO NOME.
    PARAMETROS: NAO RECEBE PARAMETROS
    RETORNA; NAO RETORNA VALOR
*/
void ordenarClientes() {
    Cliente temp;

    for (int i = 0; i < totalClientes - 1; i++) {
        for (int j = 0; j < totalClientes - 1 - i; j++) {
            if (compararTexto(clientes[j].nome, clientes[j + 1].nome) > 0) {
                temp = clientes[j];
                clientes[j] = clientes[j + 1];
                clientes[j + 1] = temp;
            }
        }
    }
}

/*
    FUNCAO: listarClientes
    DESCRICAO: EXIBE TODOS OS CLIENTES CADASTRADOS EM ORDEM ALFABETICA
    PARAMETROS: NAO RECEBE PARAMETROS
    RETORNA: NAO RETORNA VALOR
*/
void listarClientes() {
    if (totalClientes == 0) {
        printf("Nenhum cliente cadastrado!\n");
        return;
    }

    ordenarClientes();

    printf("\n--- LISTA DE CLIENTES ---\n");

    for (int i = 0; i < totalClientes; i++) {
        printf("\nCliente %d\n", i + 1);
        exibirCliente(clientes[i]);
    }
}

/*
    FUNCAO: selecionarCliente
    DESCRICAO: LISTA OS CLIENTES E SOLICITA AO USUARIO A POSICAO DO CLIENTE QUE QUER SELECIONAR
    PARAMETROS:NAO RECEBE 
    RETORNA: O INDICE DO CLIENTE SELECIONADO NO VETOR, -1 SE NAO HOUVER CLIENTES
*/
int selecionarCliente() { //seleciona um cliente para alteracao ou exclusao
    if (totalClientes == 0) {
        printf("Nenhum cliente cadastrado!\n");
        return -1;
    }

    listarClientes();

    int opcao = lerInteiro("\nDigite o numero do cliente: ");

    if (opcao < 1 || opcao > totalClientes) {
        printf("Cliente inexistente!\n");
        return -1;
    }

    return opcao - 1; // usamos o -1 por conta que na hora de escolher o cliente, por ser um vetor o indice comeca em 0 mas ao escolher digitamos 1 por isso o menos 1.
}

/*
    FUNCAO: alterarCliente
    DESCRICAO: PERMITE SELECIONAR UM CLIENTE E MODIFICAR UM DE SEUS DADOS
    PARAMETROS: NAO RECEBE
    RETORNA: NAO RETORNA VALOR
*/
void alterarCliente() { //modifica os dados de um cliente ja cadastrado
    int i = selecionarCliente(); //A FUNCAO MOSTRA OS CLIENTES CADASTRADOS E GUARDA NA VARIAVEL I 

    if (i == -1) // SIGNIFICA QUE NAO FOI POSSIVEL SELECIONAR UM CLIENTE
        return; //ENCERRA O PROGRAMA

    printf("\n--- ALTERAR DADOS ---\n");
    printf("1 - Nome\n");
    printf("2 - Telefone\n");
    printf("3 - Empresa\n");
    printf("4 - Email\n");
    printf("5 - Dia do aniversario\n");
    printf("6 - Mes do aniversario\n");
    printf("7 - Ano do aniversario\n");
    printf("8 - Endereco\n");
    printf("9 - CEP\n");


    int opcao = lerInteiro("Escolha o campo: ");

    switch (opcao) {
        case 1:
        do {
            lerTexto("Novo nome: ", clientes[i].nome,
                 sizeof(clientes[i].nome));

        if (validarNome(clientes[i].nome) == 0) {
            printf("Digite apenas letras!\n");
        }

        } while (validarNome(clientes[i].nome) == 0);

        break;
        case 2:
            do {
            lerTexto("Telefone:", clientes[i].telefone, sizeof(clientes[i].telefone));

            if (validarTelefone(clientes[i].telefone) == 0) {
                printf("Digite somente numeros!");
                }
            } while (validarTelefone(clientes[i].telefone) == 0);
            break;

        case 3:
    do {
        lerTexto("Nova empresa: ", clientes[i].empresa,
                 sizeof(clientes[i].empresa));

        if (clientes[i].empresa[0] == '\0')
            printf("Empresa nao pode ficar vazia!\n");

    } while (clientes[i].empresa[0] == '\0');

    break;

        case 4: {
            char email[100];

            lerTexto("Novo email: ", email, sizeof(email));

            int duplicado = 0;

            for (int j = 0; j < totalClientes; j++) {
                if (j != i && compararTexto(clientes[j].email, email) == 0)
                    duplicado = 1;
            }

            if (duplicado)
                printf("Email ja cadastrado!\n");
            else
                copiarTexto(clientes[i].email, email, sizeof(clientes[i].email));

            break;
        }

    case 5: {
    int dia;

    do {
        dia = lerInteiro("Novo dia: ");

        if (!validarData(dia, clientes[i].mes, clientes[i].ano))
            printf("Data invalida!\n");

    } while (!validarData(dia, clientes[i].mes, clientes[i].ano));

    clientes[i].dia = dia;
    break;
}

case 6: {
    int mes;

    do {
        mes = lerInteiro("Novo mes: ");

        if (!validarData(clientes[i].dia, mes, clientes[i].ano))
            printf("Data invalida!\n");

    } while (!validarData(clientes[i].dia, mes, clientes[i].ano));

    clientes[i].mes = mes;
    break;
}

case 7: {
    int ano;

    do {
        ano = lerInteiro("Novo ano: ");

        if (!validarData(clientes[i].dia, clientes[i].mes, ano))
            printf("Data invalida!\n");

    } while (!validarData(clientes[i].dia, clientes[i].mes, ano));

    clientes[i].ano = ano;
    break;
}

        case 8:
            do {
            lerTexto("Novo endereco: ", clientes[i].endereco, sizeof(clientes[i].endereco));

            if (clientes[i].endereco[0] == '\0')
                printf("Endereco nao pode ficar vazio");

            } while (clientes[i].endereco[0] == '\0');
            break;

        case 9:
            do {
            lerTexto("Novo CEP: ", clientes[i].cep, sizeof(clientes[i].cep));

                if (clientes[i].cep[0] == '\0')
                    printf("CEP nao pode ficar vazio");
            
            } while (clientes[i].cep[0] == '\0');
            
            break;

        default:
            printf("Opcao invalida!\n");
            return;
    }

    printf("Dados alterados com sucesso!\n");
}

/*
    FUNCAO: excluirCliente
    DESCRICAO: SELECIONA UM CLIENTE E EXCLUI SEUS DADOS DO VETOR
    PARAMETROS: NAO RECEBE
    RETORNA: NAO RETORNA VALOR  
*/
void excluirCliente() { // exclui o cliente
    int i = selecionarCliente();

    if (i == -1)
        return;

    for (int j = i; j < totalClientes - 1; j++)
        clientes[j] = clientes[j + 1];

    totalClientes--;

    printf("Cliente excluido com sucesso!\n");
}

/*
    FUNCAO: pesquisar
    DESCRICAO: PESQUISA CLIENTES POR NOME COMPLETO, EMPRESA OU NOME PARCIAL;
    PARAMETROS: INT TIPO: TEM 3 TIPOS NOME,EMPRESA E NOME PARCIAL
    RETORNA: NAO RETORNA VALOR
*/
void pesquisar(int tipo) {
    char busca[100];
    int encontrou = 0;

    lerTexto("Digite sua pesquisa: ", busca, sizeof(busca));

    for (int i = 0; i < totalClientes; i++) {
        int resultado = 0;

        if (tipo == 1)
            resultado = compararTexto(clientes[i].nome, busca) == 0;

        else if (tipo == 2)
            resultado = compararTexto(clientes[i].empresa, busca) == 0;

        else if (tipo == 3)
            resultado = procurarTexto(clientes[i].nome, busca);

        if (resultado) {
            exibirCliente(clientes[i]);
            encontrou = 1;
        }
    }

    if (!encontrou)
        printf("Nenhum cliente encontrado!\n");
}

/*
    FUNCAO: pesquisarAniversario
    DESCRICAO: PESQUISA CLIENTES POR UMA DATA COMPLETA DE ANIVERSARIO OU MES DE ANIVERSARIO
    PARAMETROS: INT TIPO: TIPO 1 PARA DATA COMPLETA E 2 PARA MES
    RETORNA:NAO RETORNA VALOR
*/
void pesquisarAniversario(int tipo) {
    int dia = 0, mes, ano = 0;
    int encontrou = 0;

    if (tipo == 1) {
        dia = lerInteiro("Dia: ");
        mes = lerInteiro("Mes: ");
        ano = lerInteiro("Ano: ");
    } else {
        mes = lerInteiro("Digite o mes: "); // pesquisa apenas por mes

        if (mes < 1 || mes > 12) {
            printf("Mes invalido!\n");
            return;
        }
    }

    for (int i = 0; i < totalClientes; i++) {
        if (clientes[i].mes == mes &&
            (tipo == 2 ||
            (clientes[i].dia == dia && clientes[i].ano == ano))) {

            exibirCliente(clientes[i]);
            encontrou = 1;
        }
    }

    if (!encontrou)
        printf("Nenhum aniversariante encontrado!\n");
}

// Menu principal
int main() { /* Funcao: main
                Descricao: APRESENTA O MENU PRINCIPAL E EXECUTA AS INSTRUCOES DE ACORDO COM A OPCAO DO USUARIO
                Parametros: NAO RECEBE 
                Retorna 0 AO ENCERRAR O PROGRAMA
                */
    int escolha;

    do {
        printf("\n=================================\n");
        printf("       MERCADO MARAVILHA\n");
        printf("=================================\n");

        printf("1 - Inserir cliente\n");
        printf("2 - Alterar dados\n");
        printf("3 - Excluir cliente\n");
        printf("4 - Listar clientes por ordem alfabetica\n");
        printf("5 - Pesquisar por empresa\n");
        printf("6 - Pesquisar por nome\n");
        printf("7 - Pesquisar aniversario por data\n");
        printf("8 - Exibir aniversariantes do mes\n");
        printf("9 - Pesquisar por nome parcial\n");
        printf("0 - Encerrar programa\n");

        escolha = lerInteiro("Escolha uma opcao: ");

        switch (escolha) {
            case 1:
                inserirCliente();
                break;

            case 2:
                alterarCliente();
                break;

            case 3:
                excluirCliente();
                break;

            case 4:
                listarClientes();
                break;

            case 5:
                pesquisar(2);
                break;

            case 6:
                pesquisar(1);
                break;

            case 7:
                pesquisarAniversario(1);
                break;

            case 8:
                pesquisarAniversario(2);
                break;

            case 9:
                pesquisar(3);
                break;

            case 0:
                printf("Encerrando o programa...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (escolha != 0);

    return 0;
}
