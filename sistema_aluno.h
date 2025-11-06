#ifndef SISTEMA_ALUNO_H
#define SISTEMA_ALUNO_H

#include <stdio.h>

#define BLOCO 10  // Tamanho do bloco para leitura/escrita em blocos

// Estrutura para o sistema de gerenciamento de registros de alunos
typedef struct {
    int id;
    char nome[30];  // Nome do aluno
    int ativo;      // 1 para ativo, 0 para inativo
} Aluno;

// Funções para manipulação dos registros de alunos
void cadastrar(const char *filename, Aluno novo);
void consultar(const char *filename);
void excluir(const char *filename, const char *nome);
void atualizar(const char *filename, const char *nome, Aluno atualizado);

#endif // SISTEMA_ALUNO_H
