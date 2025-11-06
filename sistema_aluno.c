#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sistema_aluno.h"

// Função para cadastrar um novo aluno
void cadastrar(const char *filename, Aluno novo) {
    FILE *file = fopen(filename, "ab");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    fwrite(&novo, sizeof(Aluno), 1, file);
    fclose(file);
    printf("Aluno cadastrado.\n");
}

// Função para consultar todos os alunos ativos em blocos
void consultar(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    Aluno alunos[BLOCO];
    size_t numLidos;

    // Lê o arquivo em blocos
    while ((numLidos = fread(alunos, sizeof(Aluno), BLOCO, file)) > 0) {
        for (size_t i = 0; i < numLidos; i++) {
            if (alunos[i].ativo) {
                printf("ID: %d, Nome: %s\n", alunos[i].id, alunos[i].nome);
            }
        }
    }
    fclose(file);
}

// Função para excluir um aluno (exclusão lógica) pelo nome
void excluir(const char *filename, const char *nome) {
    FILE *file = fopen(filename, "rb+");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    Aluno alunos[BLOCO];
    size_t numLidos;

    // Lê o arquivo em blocos e busca o aluno para exclusão
    while ((numLidos = fread(alunos, sizeof(Aluno), BLOCO, file)) > 0) {
        for (size_t i = 0; i < numLidos; i++) {
            if (strcmp(alunos[i].nome, nome) == 0 && alunos[i].ativo) {
                alunos[i].ativo = 0;  // Marca como inativo

                // Volta o ponteiro para o início do bloco e escreve o bloco atualizado
                fseek(file, -((long)numLidos * sizeof(Aluno)), SEEK_CUR);
                fwrite(alunos, sizeof(Aluno), numLidos, file);
                printf("Aluno '%s' excluído.\n", nome);
                fclose(file);
                return;
            }
        }
    }
    printf("Aluno com nome '%s' não encontrado.\n", nome);
    fclose(file);
}

// Função para atualizar um aluno pelo nome
void atualizar(const char *filename, const char *nome, Aluno atualizado) {
    FILE *file = fopen(filename, "rb+");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    Aluno alunos[BLOCO];
    size_t numLidos;

    // Lê o arquivo em blocos e busca o aluno para atualização
    while ((numLidos = fread(alunos, sizeof(Aluno), BLOCO, file)) > 0) {
        for (size_t i = 0; i < numLidos; i++) {
            if (strcmp(alunos[i].nome, nome) == 0 && alunos[i].ativo) {
                alunos[i] = atualizado;  // Atualiza o registro

                // Volta o ponteiro para o início do bloco e escreve o bloco atualizado
                fseek(file, -((long)numLidos * sizeof(Aluno)), SEEK_CUR);
                fwrite(alunos, sizeof(Aluno), numLidos, file);
                printf("Aluno '%s' atualizado.\n", nome);
                fclose(file);
                return;
            }
        }
    }
    printf("Aluno com nome '%s' não encontrado.\n", nome);
    fclose(file);
}
