/*Trabalho: Jogo War (Simples)*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definicoes globais
#define TAM_NOME 50
#define TAM_COR 20
#define MAX_MISSOES 4 // Definindo um numero menor e mais direto de missoes

typedef struct {
    char nome[TAM_NOME];
    char cor[TAM_COR];
    int tropas;
} Territorio;

/* Prototypes */
Territorio* criar_mapa(int qtd);
void limpar_buffer();
void ler_texto(char *buffer, int tamanho);
void cadastrar(Territorio *mapa, int qtd);
void listar_mapa(Territorio *mapa, int qtd);
void realizar_ataque(Territorio *atacante, Territorio *defensor);
void imprimir_texto_missao(int id);
int checar_missao(int id_missao, Territorio *mapa, int qtd, char *minha_cor);

/* ---------- Implementacoes de Auxiliares ---------- */

// Funcao auxiliar para limpar o buffer do teclado (evita loop infinito de scanf)
void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Funcao para ler texto sem deixar o \n no final
void ler_texto(char *buffer, int tamanho) {
    // Apenas le a linha inteira, tratamento simples.
    fgets(buffer, tamanho, stdin);
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

// Alocacao dinamica do vetor de structs 
Territorio* criar_mapa(int qtd) {
    Territorio *t = (Territorio*) calloc(qtd, sizeof(Territorio));
    if (t == NULL) {
        printf("Erro grave: Sem memoria RAM disponivel para alocar o mapa.\n");
        exit(1);
    }
    return t;
}

/* ---------- Implementacoes de Logica de Jogo ---------- */

void cadastrar(Territorio *mapa, int qtd) {
    printf("\n--- Cadastro dos Territorios ---\n");
    for (int i = 0; i < qtd; i++) {
        printf("\nTerritorio #%d:\n", i + 1);
        
        printf("Nome do territorio: ");
        ler_texto(mapa[i].nome, TAM_NOME);

        printf("Cor do exercito (ex: Azul, Vermelho): ");
        ler_texto(mapa[i].cor, TAM_COR);

        // Validacao simples para garantir tropas >= 0
        do {
            printf("Quantidade de tropas (inteiro >= 0): ");
            if (scanf("%d", &mapa[i].tropas) == 0) {
                printf("Entrada invalida. Digite um numero.\n");
                limpar_buffer();
                mapa[i].tropas = -1; // Forca repetir
            } else {
                limpar_buffer(); // Consome o enter que sobrou
            }
        } while (mapa[i].tropas < 0);
    }
    printf("Cadastro finalizado!\n");
}

void listar_mapa(Territorio *mapa, int qtd) {
    printf("\n--- Status Atual do Mapa ---\n");
    for (int i = 0; i < qtd; i++) {
        // Uso de ponteiro para acessar a struct, conforme solicitado [cite: 2]
        printf("[%d] %s (Cor: %s) - %d tropas\n", i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("----------------------------\n");
}

// Funcao de ataque: simulacao de dados [cite: 2]
void realizar_ataque(Territorio *atacante, Territorio *defensor) {
    // Validacoes rapidas
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Erro: Não pode atacar territorio da mesma cor!\n");
        return;
    }
    if (atacante->tropas <= 1) {
        printf("Erro: Atacante precisa de pelo menos 2 tropas para batalhar.\n");
        return;
    }

    // Rola os dados (1 a 6)
    int dado_atk = (rand() % 6) + 1;
    int dado_def = (rand() % 6) + 1;

    printf("\nRolando dados...\n");
    printf("Atacante (%s - %s) tirou: %d\n", atacante->nome, atacante->cor, dado_atk);
    printf("Defensor (%s - %s) tirou: %d\n", defensor->nome, defensor->cor, dado_def);

    if (dado_atk > dado_def) {
        printf("VITORIA do atacante! Conquista efetuada.\n");
        // Regra de transferencia de tropas
        int conquista = atacante->tropas / 2;
        if (conquista < 1) conquista = 1;

        atacante->tropas -= conquista;
        
        // Atualiza a posse e tropas do perdedor
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = conquista;
        printf("O territorio %s agora pertence a cor %s com %d tropas.\n", defensor->nome, defensor->cor, conquista);
    } else {
        // Derrota ou empate, o atacante perde 1 tropa
        printf("DERROTA ou Empate do atacante. Perde 1 tropa.\n");
        if (atacante->tropas > 0) atacante->tropas--;
    }
}

void imprimir_texto_missao(int id) {
    printf("SUA MISSAO: ");
    if (id == 0) printf("Ter um territorio com pelo menos 10 tropas.\n");
    else if (id == 1) printf("Controlar pelo menos 3 territorios.\n");
    else if (id == 2) printf("Dominar 50%% ou mais dos territorios do mapa.\n");
    else if (id == 3) printf("Ter o maior numero TOTAL de tropas do jogo.\n");
    else printf("Missao secreta desconhecida.\n");
}

// Funcao que verifica se a missao foi cumprida (logica centralizada) [cite: 2]
int checar_missao(int id_missao, Territorio *mapa, int qtd, char *minha_cor) {
    int contador = 0;
    int soma_minha = 0;
    int soma_outros = 0;
    
    // Logica direta das missoes
    switch (id_missao) {
        case 0: // Ter um territorio com 10+ tropas
            for (int i = 0; i < qtd; i++) {
                if (strcmp(mapa[i].cor, minha_cor) == 0 && mapa[i].tropas >= 10) {
                    return 1;
                }
            }
            break;

        case 1: // Conquistar 3 territorios
            for (int i = 0; i < qtd; i++) {
                if (strcmp(mapa[i].cor, minha_cor) == 0) contador++;
            }
            if (contador >= 3) return 1;
            break;

        case 2: // Dominar 50% do mapa
            for (int i = 0; i < qtd; i++) {
                if (strcmp(mapa[i].cor, minha_cor) == 0) contador++;
            }
            // Uso de 2.0 para garantir que a divisao seja feita em ponto flutuante
            if (contador >= (qtd / 2.0)) return 1;
            break;

        case 3: // Ter o maior exercito (soma de tropas)
            for (int i = 0; i < qtd; i++) {
                if (strcmp(mapa[i].cor, minha_cor) == 0)
                    soma_minha += mapa[i].tropas;
                else
                    soma_outros += mapa[i].tropas;
            }
            if (soma_minha > soma_outros) return 1;
            break;
            
        default:
            return 0;
    }
    return 0;
}

/* ---------- Funcao Principal (main) ---------- */

int main() {
    srand(time(NULL)); // Inicializa a semente para o rand()

    printf("=== JOGO WAR SIMPLIFICADO ===\n");
    
    int qtd_territorios = 0;
    printf("Quantos territorios terao no mapa? ");
    scanf("%d", &qtd_territorios);
    limpar_buffer();

    if (qtd_territorios <= 1) {
        qtd_territorios = 5;
        printf("Valor invalido. Definindo padrao para 5 territorios.\n");
    }

    Territorio *mapa = criar_mapa(qtd_territorios);

    cadastrar(mapa, qtd_territorios);

    // Cor do jogador é definida pela cor do primeiro territorio (simplificacao)
    char cor_jogador[TAM_COR];
    strcpy(cor_jogador, mapa[0].cor);

    // Sorteia a missao (0 a MAX_MISSOES-1)
    int missao = rand() % MAX_MISSOES;
    printf("\n--- Turno Inicial ---\n");
    printf("Comandante, sua cor e: %s.\n", cor_jogador);
    imprimir_texto_missao(missao);

    int opcao = 1;
    while (opcao != 0) {
        printf("\n--- Menu de Acoes ---\n");
        printf("1. Ver Mapa\n2. Atacar\n3. Verificar Missao\n0. Sair\n");
        printf("Escolha: ");
        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida.\n");
            limpar_buffer();
            continue;
        }
        limpar_buffer();

        if (opcao == 1) {
            listar_mapa(mapa, qtd_territorios);
        } 
        else if (opcao == 2) {
            listar_mapa(mapa, qtd_territorios);
            int id_atk = -1, id_def = -1;
            
            // Leitura simples de indices
            printf("Indice do territorio ATACANTE: ");
            scanf("%d", &id_atk);
            limpar_buffer();

            printf("Indice do territorio DEFENSOR: ");
            scanf("%d", &id_def);
            limpar_buffer();

            // Verificacao de validade basica
            if (id_atk >= 0 && id_atk < qtd_territorios && id_def >= 0 && id_def < qtd_territorios && id_atk != id_def) {
                realizar_ataque(&mapa[id_atk], &mapa[id_def]);
            } else {
                printf("Erro: Indices fora do limite ou iguais.\n");
            }
        }
        else if (opcao == 3) {
            if (checar_missao(missao, mapa, qtd_territorios, cor_jogador)) {
                printf("\nPARABENS! MISSAO CUMPRIDA! Voce venceu o jogo!\n");
                opcao = 0; // encerra o jogo
            } else {
                printf("\nMissao ainda nao cumprida. Continue batalhando!\n");
                imprimir_texto_missao(missao);
            }
        }
    }

    free(mapa); // Liberacao da memoria dinamica
    printf("\nPrograma encerrado. Boa sorte no seu trabalho!\n");
    return 0;
}