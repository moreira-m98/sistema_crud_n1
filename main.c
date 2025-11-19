#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define ARQ "cadastro.bin"

typedef struct {
    char nome[100];
    char cpf[12];
    int idade;
    char email[100];
} Pessoa;

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void lerString(char *str, int tamanho) {
    fgets(str, tamanho, stdin);
    str[strcspn(str, "\n")] = '\0';
}

int existeCPF(char *cpf) {
    Pessoa p;
    FILE *f = fopen(ARQ, "rb");
    if (!f) return 0;
    while (fread(&p, sizeof(Pessoa), 1, f) == 1) {
        if (strcmp(cpf, p.cpf) == 0) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void cadastrar() {
    Pessoa p;
    printf("nome: ");
    lerString(p.nome, sizeof(p.nome));
    printf("cpf: ");
    lerString(p.cpf, sizeof(p.cpf));
    while (existeCPF(p.cpf)) {
        printf("CPF ja cadastrado. Digite outro cpf: ");
        lerString(p.cpf, sizeof(p.cpf));
    }

    do {
        printf("idade: ");
        if (scanf("%d", &p.idade) == 1 && p.idade > 0) {
            limparBuffer();
            break;
        } else {
            printf("Idade invalida. Digite um numero inteiro positivo.\n");
            limparBuffer();
        }
    } while (1);

    printf("email: ");
    lerString(p.email, sizeof(p.email));

    FILE *f = fopen(ARQ, "ab");
    if (!f) {
        printf("Erro ao abrir arquivo.\n");
        return;
    }
    fwrite(&p, sizeof(Pessoa), 1, f);
    fclose(f);
    printf("Cadastro realizado com sucesso!\n");
}

void listar() {
    Pessoa p;
    FILE *f = fopen(ARQ, "rb");
    if (!f) {
        printf("Nenhum cadastro encontrado.\n");
        return;
    }
    int maiorEmail = 5, total = 0;
    while (fread(&p, sizeof(Pessoa), 1, f) == 1) {
        int len = strlen(p.email);
        if (len > maiorEmail) maiorEmail = len;
        total++;
    }
    rewind(f);

    int tamLinha = 1 + 20 + 3 + 11 + 3 + 5 + 3 + maiorEmail + 3 + 1;
    for (int i = 0; i < tamLinha; i++) printf("-");
    printf("\n| %-20s | %-11s | %-5s | %-*s |\n", "Nome", "CPF", "Idade", maiorEmail, "Email");
    for (int i = 0; i < tamLinha; i++) printf("-");
    printf("\n");

    while (fread(&p, sizeof(Pessoa), 1, f) == 1) {
        printf("| %-20s | %-11s | %-5d | %-*s |\n", p.nome, p.cpf, p.idade, maiorEmail, p.email);
    }

    for (int i = 0; i < tamLinha; i++) printf("-");
    printf("\n");

    fclose(f);
}

void buscar() {
    char cpf[12];
    Pessoa p;
    int achou = 0;
    printf("Digite o cpf para buscar: ");
    lerString(cpf, sizeof(cpf));
    FILE *f = fopen(ARQ, "rb");
    if (!f) {
        printf("Nenhum cadastro encontrado.\n");
        return;
    }
    while (fread(&p, sizeof(Pessoa), 1, f) == 1) {
        if (strcmp(cpf, p.cpf) == 0) {
            printf("Nome: %s\nIdade: %d\nEmail: %s\n", p.nome, p.idade, p.email);
            achou = 1;
            break;
        }
    }
    fclose(f);
    if (!achou) {
        printf("CPF nao encontrado.\n");
    }
}

void atualizar() {
    char cpf[12];
    int achou = 0;
    printf("Digite o cpf para atualizar: ");
    lerString(cpf, sizeof(cpf));
    FILE *f = fopen(ARQ, "rb+");
    if (!f) {
        printf("Nenhum cadastro encontrado.\n");
        return;
    }
    Pessoa p;
    long pos;
    while (fread(&p, sizeof(Pessoa), 1, f) == 1) {
        if (strcmp(cpf, p.cpf) == 0) {
            achou = 1;
            pos = ftell(f) - sizeof(Pessoa);

            int escolha;
            do {
                printf("\nQual campo deseja alterar?\n");
                printf("1 - Nome\n");
                printf("2 - Idade\n");
                printf("3 - Email\n");
                printf("4 - Sair\n");
                printf("Escolha: ");
                scanf("%d", &escolha);
                limparBuffer();
                switch (escolha) {
                    case 1:
                        printf("Novo nome: ");
                        lerString(p.nome, sizeof(p.nome));
                        break;
                    case 2:
                        do {
                            printf("Nova idade: ");
                            if (scanf("%d", &p.idade) == 1 && p.idade > 0) {
                                limparBuffer();
                                break;
                            } else {
                                printf("Idade invalida. Digite um numero inteiro positivo.\n");
                                limparBuffer();
                            }
                        } while (1);
                        break;
                    case 3:
                        printf("Novo email: ");
                        lerString(p.email, sizeof(p.email));
                        break;
                    case 4:
                        break;
                    default:
                        printf("Opcao invalida.\n");
                }
            } while (escolha != 4);

            fseek(f, pos, SEEK_SET);
            fwrite(&p, sizeof(Pessoa), 1, f);
            printf("Atualizacao realizada!\n");
            break;
        }
    }
    fclose(f);
    if (!achou) {
        printf("CPF nao encontrado.\n");
    }
}

void remover() {
    char cpf[12];
    int achou = 0;
    printf("Digite o cpf para remover: ");
    lerString(cpf, sizeof(cpf));
    FILE *f = fopen(ARQ, "rb");
    FILE *temp = fopen("temp.bin", "wb");
    Pessoa p;
    if (!f || !temp) {
        printf("Erro ao abrir os arquivos.\n");
        return;
    }
    while (fread(&p, sizeof(Pessoa), 1, f) == 1) {
        if (strcmp(cpf, p.cpf) != 0) {
            fwrite(&p, sizeof(Pessoa), 1, temp);
        } else {
            achou = 1;
        }
    }
    fclose(f);
    fclose(temp);
    remove(ARQ);
    rename("temp.bin", ARQ);

    if (achou)
        printf("Cadastro removido!\n");
    else
        printf("CPF nao encontrado.\n");
}

int main() {
    int op;
    do {
        printf("\nMenu:\n");
        printf("1 - Cadastrar nova pessoa\n");
        printf("2 - Listar todas as pessoas\n");
        printf("3 - Buscar pessoa por CPF\n");
        printf("4 - Atualizar dados por CPF\n");
        printf("5 - Remover pessoa por CPF\n");
        printf("6 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &op);
        limparBuffer();

        switch (op) {
            case 1: cadastrar(); break;
            case 2: listar(); break;
            case 3: buscar(); break;
            case 4: atualizar(); break;
            case 5: remover(); break;
            case 6: printf("Saindo...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (op != 6);
    return 0;
}
