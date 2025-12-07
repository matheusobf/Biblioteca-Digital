#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

struct Livro {
	int codigo;
	char titulo[50];
	char autor[30];
	char area[30];
	int ano;
	char editora[30];
};

#define TAMANHO_ACERVO 20
#define ANO_MINIMO 1400
#define ANO_MAXIMO 2026

void cadastrar(struct Livro acervo[], int tamanho) {
	int i, j;
	int slot = 0;
	int tempCodigo;
	int codigoValido = 0;
	int codigoExistente;
	int anoValido = 0;
	int tempAno;
	for (i = 0; i < tamanho; i++) {
		if (acervo[i].codigo == 0) {
			printf("\n---Cadastro de Livro na posição %d ---\n", i);
			while (codigoValido == 0) {
				printf("Digite o código do livro a ser cadastrado: ");
				if (scanf("%d", &tempCodigo) == 1) {
					if (tempCodigo == 0) {
						printf("Erro: O código não pode ser zero.\n");
					}
					else {
						codigoExistente = 0;
						for (j = 0; j < tamanho; j++) {
							if (acervo[j].codigo == tempCodigo) {
								codigoExistente = 1;
								break;
							}
						}
						if (codigoExistente == 1) {
							printf("Erro: O código %d já está sendo usado por outro livro!\n", tempCodigo);
						}
						else {
							codigoValido = 1;
						}
					}
				}
				else {
					printf("Erro: Você digitou letras ou caracteres especiais! Por favor, digite apenas números!\n");
					fflush(stdin);
				}
			}
			acervo[i].codigo = tempCodigo;
			
			printf("Digite o título do livro a ser cadastrado: ");
			(void)scanf(" %[^\n]s", acervo[i].titulo);

			printf("Digite o autor do livro que está sendo cadastrado: ");
			(void)scanf(" %[^\n]s", acervo[i].autor);

			printf("Digite a Area do livro que está sendo cadastrado: ");
			(void)scanf(" %[^\n]s", acervo[i].area);

			while (anoValido == 0) {
				printf("Digite o ano de publicação do livro que está sendo cadastrado: ");
				if (scanf("%d", &tempAno)) {
					if (tempAno < ANO_MINIMO || tempAno > ANO_MAXIMO) {
						printf("Erro: Ano Inválido! Digite um ano entre 1400 e 20026.\n");
					}
					else {
						anoValido = 1;
					}
				}
				else {
					printf("Erro: Você digitou letras ou caracteres especiais! Por favor, digite apenas números!\n");
					fflush(stdin);
				}
			}
			acervo[i].ano = tempAno;

			printf("Digite o nome da editora que publicou o livro que está sendo cadastrado: ");
			(void)scanf(" %[^\n]s", acervo[i].editora);

			printf("\nSucesso! Livro cadastrado.\n");
			slot = 1;
			break;
		}
	}
	if (slot == 0) {
		printf("\nERROR: Biblioteca cheia! Impossível cadastrar. \n");
	}
}

void imprimir(struct Livro acervo[], int tamanho) {
	int i;
	int temLivro = 0;
	printf("\n--- LISTA DE LIVROS ---\n");
	printf("%-6s | %-30s | %-20s | %-6s | %-15s | %-15s\n",
		"COD", "TITULO", "AUTOR", "ANO", "AREA", "EDITORA");
	printf("-------+---------------------------+----------------------+--------+-----------------+-----------------\n");

	for (i = 0; i < tamanho; i++) {
		if (acervo[i].codigo != 0) {
			printf("%-6d | %-30s | %-20s | %-6d | %-15s | %-15s\n",
				acervo[i].codigo,
				acervo[i].titulo,
				acervo[i].autor,
				acervo[i].ano,
				acervo[i].area,
				acervo[i].editora);

			temLivro = 1;
		}
	}
	printf("-------+---------------------------+----------------------+--------+-----------------+-----------------\n");

	if (temLivro == 0) {
		printf("\nNenhum livro cadastrado na biblioteca.\n");
	}
}

void pesquisarLivro(struct Livro acervo[], int tamanho, int codigoBusca) {
	int i = 0;
	int livroEncontrado = 0;
	while (i < tamanho) {
		if (acervo[i].codigo == codigoBusca) {
			printf("\n--- LIVRO ENCONTRADO ---\n");
			printf("Codigo:  %d\n", acervo[i].codigo);
			printf("Titulo:  %s\n", acervo[i].titulo);
			printf("Autor:   %s\n", acervo[i].autor);
			printf("Editora: %s\n", acervo[i].editora);
			printf("Ano:     %d\n", acervo[i].ano);
			livroEncontrado = 1;
			break;
		}
		i++;
	}
	if (livroEncontrado == 0) {
		printf("Livro não encontrado!\n");
	}
}

void ordernarLivros(struct Livro acervo[], int tamanho) {
	int i, j;
	struct Livro temp;

	for (i = 0; i < tamanho; i++) {
		for (j = 0; j < tamanho - i - 1; j++) {
			if (acervo[j].ano > acervo[j + 1].ano) {
				temp = acervo[j];
				acervo[j] = acervo[j + 1];
				acervo[j + 1] = temp;
			}
		}
	}

	printf("\n--- LIVROS ORDENADOS POR ANO DE PUBLICAÇÃO ---\n");
	printf("%-6s | %-30s | %-20s | %-6s | %-15s | %-15s\n",
		"COD", "TITULO", "AUTOR", "ANO", "AREA", "EDITORA");
	printf("-------+---------------------------+----------------------+--------+-----------------+-----------------\n");
	for (i = 0; i < tamanho; i++) {
		if (acervo[i].codigo != 0) {
			printf("%-6d | %-30s | %-20s | %-6d | %-15s | %-15s\n",
				acervo[i].codigo,
				acervo[i].titulo,
				acervo[i].autor,
				acervo[i].ano,
				acervo[i].area,
				acervo[i].editora);
		}
	}
	printf("-------+---------------------------+----------------------+--------+-----------------+-----------------\n");
}

int main(void) {
	setlocale(LC_ALL, "Portuguese");
	struct Livro acervo[TAMANHO_ACERVO] = {
		{1, "C Completo e Total", "Herbert Schildt", "Tecnologia", 1996, "Makron Books"},
		{2, "Dom Casmurro", "Machado de Assis", "Literatura BR", 1899, "Garnier"},
		{3, "Clean Code", "Robert C. Martin", "Tecnologia", 2008, "Alta Books"},
		{4, "O Senhor dos Aneis", "J.R.R. Tolkien", "Fantasia", 1954, "Martins Fontes"},
		{5, "1984", "George Orwell", "Ficcao", 1949, "Companhia"},
		{6, "Algoritmos e Estruturas", "Guimaraes e Lages", "Tecnologia", 1994, "LTC"},
		{7, "A Revolucao dos Bichos", "George Orwell", "Ficcao", 1945, "Companhia"},
		{8, "O Pequeno Principe", "A. Saint-Exupery", "Infantil", 1943, "Agir"},
		{9, "Entendendo Algoritmos", "Aditya Y. Bhargava", "Tecnologia", 2017, "Novatec"},
		{10, "Padroes de Projeto", "Erich Gamma", "Tecnologia", 1994, "Bookman"},
		{11, "Sapiens", "Yuval Noah Harari", "Historia", 2011, "L&PM"},
		{12, "O Codigo Da Vinci", "Dan Brown", "Romance", 2003, "Arqueiro"},
		{13, "A Menina que Roubava Livros", "Markus Zusak", "Drama", 2005, "Intrinseca"},
		{14, "O Alquimista", "Paulo Coelho", "Literatura BR", 1988, "Rocco"},
		{15, "Capitaes da Areia", "Jorge Amado", "Literatura BR", 1937, "Record"},
		{16, "Sherlock Holmes", "Arthur Conan Doyle", "Misterio", 1887, "Zahar"},
		{17, "Eu, Robo", "Isaac Asimov", "Ficcao Cientifica", 1950, "Aleph"},
		{18, "Duna", "Frank Herbert", "Ficcao Cientifica", 1965, "Aleph"},
		{19, "A Arte da Guerra", "Sun Tzu", "Filosofia", 2015, "Jardim dos Livros"},
		{20, "Estruturas de Dados em C", "Tenenbaum", "Tecnologia", 1995, "Pearson"}
	};
	int operacao;
	int tempCodigo = 0;
	do {
		system("cls");
		printf("Biblioteca Digital\n");
		printf("---------------------\n");
		printf("Selecione uma das operações abaixo\n");
		printf("---------------------\n");
		printf("1 - Cadastrar livros\n");
		printf("2 - Imprimir todos os livros\n");
		printf("3 - Pesquisar livro por código\n");
		printf("4 - Ordenar livros por ano de publicação\n");
		printf("5 - Sair\n");
		printf("---------------------\n");
		printf("Digite a opção desejada: ");
		(void)scanf("%d", &operacao);
		switch (operacao) {
		case 1:
			cadastrar(acervo, TAMANHO_ACERVO);
			system("pause");
			break;
		case 2:
			imprimir(acervo, TAMANHO_ACERVO);
			system("pause");
			break;
		case 3:
			printf("Digite o código do livro a ser encontrado: ");
			if (scanf("%d", &tempCodigo) == 1) {
				pesquisarLivro(acervo, TAMANHO_ACERVO, tempCodigo);
				fflush(stdin);
				system("pause");
				break;
			}
			else {
				printf("Erro: Você digitou letras ou caracteres especiais! Por favor, digite apenas números!\n");
				fflush(stdin);
			}
			break;
		case 4:
			ordernarLivros(acervo, TAMANHO_ACERVO);
			system("pause");
			break;
		case 5:
			printf("Você saiu!");
			return 0;
		default:
			printf("Operação invalida\n");
			system("pause");
		}
	} while (operacao != 5);
	return 0;
}