#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sistema_aluno.h"

int main() {
    const char *filename = "alunos.bin";  // Nome do arquivo binário
    int opcao;
    Aluno aluno;
    char nome[30];

    do {
        printf("\nSistema de Gerenciamento de Alunos\n");
        printf("1. Cadastrar novo aluno\n");
        printf("2. Consultar alunos ativos\n");
        printf("3. Excluir aluno por nome\n");
        printf("4. Atualizar aluno por nome\n");
        printf("5. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        getchar();  // Limpa o buffer de entrada

        switch (opcao) {
            case 1:
                printf("Digite o ID do aluno: ");
                scanf("%d", &aluno.id);
                getchar();  // Limpa o buffer de entrada
                printf("Digite o nome do aluno: ");
                fgets(aluno.nome, sizeof(aluno.nome), stdin);
                aluno.nome[strcspn(aluno.nome, "\n")] = '\0';  // Remove o '\n' do final
                aluno.ativo = 1;  // Marca como ativo
                cadastrar(filename, aluno);
                break;
            case 2:
                printf("Alunos ativos:\n");
                consultar(filename);
                break;
            case 3:
                printf("Digite o nome do aluno a ser excluído: ");
                fgets(nome, sizeof(nome), stdin);
                nome[strcspn(nome, "\n")] = '\0';  // Remove o '\n' do final
                excluir(filename, nome);
                break;
            case 4:
                printf("Digite o nome do aluno a ser atualizado: ");
                fgets(nome, sizeof(nome), stdin);
                nome[strcspn(nome, "\n")] = '\0';  // Remove o '\n' do final
                printf("Digite o novo ID do aluno: ");
                scanf("%d", &aluno.id);
                getchar();  // Limpa o buffer de entrada
                printf("Digite o novo nome do aluno: ");
                fgets(aluno.nome, sizeof(aluno.nome), stdin);
                aluno.nome[strcspn(aluno.nome, "\n")] = '\0';  // Remove o '\n' do final
                aluno.ativo = 1;  // Mantém o aluno ativo
                atualizar(filename, nome, aluno);
                break;
            case 5:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida! Tente novamente.\n");
        }
    } while (opcao != 5);

    return 0;
}
