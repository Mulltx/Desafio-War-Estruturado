/*
 * Programa: Sistema de Territórios com Simulação de Batalha e Missões
 * Descrição: Sistema para cadastrar territórios com alocação dinâmica de memória,
 *            simular ataques e atribuir/verificar missões estratégicas.
 * Autor: Sistema de Missões e Batalha
 * Data: 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ==================== ESTRUTURAS E CONSTANTES ====================

// Definição da estrutura Territorio
typedef struct {
    char nome[30];    // Nome do território
    char cor[10];     // Cor do exército
    int tropas;       // Quantidade de tropas
} Territorio;

// Vetor de strings contendo as missões estratégicas
char* MISSOES[] = {
    "Conquistar 3 territorios no total.", // Simplificado de "seguidos"
    "Eliminar todas as tropas da cor Vermelho.",
    "Ter pelo menos 5 territorios sob seu controle.",
    "Conquistar o territorio de nome 'Fortaleza'.",
    "Ter um total de 300 tropas em todos os seus territorios."
};
const int TOTAL_MISSOES = sizeof(MISSOES) / sizeof(MISSOES[0]);

// Variável global para rastrear o número de conquistas (para a missão 1)
int conquistasTotais = 0;

// ==================== PROTÓTIPOS DAS FUNÇÕES ====================

void cadastrarTerritorios(Territorio* mapa, int quantidade);
void exibirTerritorios(Territorio* mapa, int quantidade);
void atacar(Territorio* atacante, Territorio* defensor, char* corJogador);
void liberarMemoria(Territorio* mapa, char* missaoJogador);
void menuBatalha(Territorio* mapa, int quantidade, char* corJogador, char* missaoJogador);
int validarAtaque(Territorio* atacante, Territorio* defensor);

// Funções de Missão
void atribuirMissao(char** missaoDestino, char* missoes[], int totalMissoes);
void exibirMissao(char* missao);
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador);

// ==================== FUNÇÃO PRINCIPAL ====================

int main() {
    Territorio* mapa = NULL;
    int numTerritorios;
    int opcao;
    char corJogador[10] = ""; // Cor do jogador (será a cor do primeiro território cadastrado)
    char* missaoJogador = NULL; // Ponteiro para a missão alocada dinamicamente
    
    srand(time(NULL));
    
    printf("========================================\n");
    printf("  SISTEMA DE TERRITORIOS E MISSOES\n");
    printf("========================================\n\n");
    
    printf("Quantos territorios deseja cadastrar? ");
    scanf("%d", &numTerritorios);
    getchar();
    
    if (numTerritorios <= 0) {
        printf("Quantidade invalida! Encerrando programa.\n");
        return 1;
    }
    
    // ALOCAÇÃO DINÂMICA DE MEMÓRIA para o mapa
    mapa = (Territorio*) calloc(numTerritorios, sizeof(Territorio));
    
    if (mapa == NULL) {
        printf("Erro ao alocar memoria para o mapa! Encerrando programa.\n");
        return 1;
    }
    
    printf("\nMemoria alocada com sucesso para %d territorios!\n\n", numTerritorios);
    
    // Cadastra os territórios
    cadastrarTerritorios(mapa, numTerritorios);
    
    // Define a cor do jogador como a cor do primeiro território
    if (numTerritorios > 0) {
        strcpy(corJogador, mapa[0].cor);
        printf("Sua cor de exercito e: %s\n", corJogador);
    }
    
    // ATRIBUIÇÃO E EXIBIÇÃO DA MISSÃO (apenas uma vez)
    atribuirMissao(&missaoJogador, MISSOES, TOTAL_MISSOES);
    exibirMissao(missaoJogador);
    
    // Loop principal do menu
    do {
        printf("\n========================================\n");
        printf("  MENU PRINCIPAL\n");
        printf("========================================\n");
        printf("1 - Exibir territorios\n");
        printf("2 - Simular batalha\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();
        
        switch (opcao) {
            case 1:
                exibirTerritorios(mapa, numTerritorios);
                break;
            case 2:
                menuBatalha(mapa, numTerritorios, corJogador, missaoJogador);
                
                // VERIFICAÇÃO CONDICIONAL DA MISSÃO
                if (verificarMissao(missaoJogador, mapa, numTerritorios, corJogador)) {
                    printf("\n\n****************************************\n");
                    printf("  PARABENS! MISSAO CUMPRIDA!\n");
                    printf("  O jogador %s venceu o jogo!\n", corJogador);
                    printf("  Missao: %s\n", missaoJogador);
                    printf("****************************************\n\n");
                    opcao = 0; // Encerra o jogo
                }
                break;
            case 0:
                printf("\nEncerrando programa...\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    } while (opcao != 0);
    
    // LIBERAÇÃO DE MEMÓRIA
    liberarMemoria(mapa, missaoJogador);
    printf("Memoria liberada com sucesso!\n");
    printf("Ate logo!\n");
    
    return 0;
}

// ==================== IMPLEMENTAÇÃO DAS FUNÇÕES DE MISSÃO ====================

/**
 * Função: atribuirMissao
 * Descrição: Sorteia uma missão e aloca dinamicamente memória para armazená-la.
 * Parâmetros:
 *   - missaoDestino: ponteiro para o ponteiro char* onde a missão será armazenada.
 *   - missoes: vetor de strings contendo as missões disponíveis.
 *   - totalMissoes: número total de missões no vetor.
 */
void atribuirMissao(char** missaoDestino, char* missoes[], int totalMissoes) {
    int indiceSorteado = rand() % totalMissoes;
    char* missaoSorteada = missoes[indiceSorteado];
    size_t tamanhoMissao = strlen(missaoSorteada) + 1;
    
    // ALOCAÇÃO DINÂMICA DE MEMÓRIA para a missão
    *missaoDestino = (char*) malloc(tamanhoMissao);
    
    if (*missaoDestino == NULL) {
        fprintf(stderr, "Erro ao alocar memoria para a missao!\n");
        exit(EXIT_FAILURE);
    }
    
    // Copia a missão sorteada para a memória alocada
    strcpy(*missaoDestino, missaoSorteada);
}

/**
 * Função: exibirMissao
 * Descrição: Exibe a missão atual do jogador.
 * Parâmetros:
 *   - missao: a string da missão (passada por valor, mas o conteúdo é acessado por ponteiro).
 */
void exibirMissao(char* missao) {
    printf("\n****************************************\n");
    printf("  SUA MISSAO ESTRATEGICA\n");
    printf("****************************************\n");
    printf(">> %s\n", missao);
    printf("****************************************\n");
}

/**
 * Função: verificarMissao
 * Descrição: Avalia se a missão do jogador foi cumprida.
 * Parâmetros:
 *   - missao: a missão a ser verificada.
 *   - mapa: ponteiro para o vetor de territórios.
 *   - tamanho: número de territórios no mapa.
 *   - corJogador: a cor do exército do jogador.
 * Retorno: 1 se a missão foi cumprida, 0 caso contrário.
 */
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador) {
    int i;
    int territoriosJogador = 0;
    int tropasJogador = 0;
    int corInimigaPresente = 0;
    
    // 1. Conquistar 3 territorios no total.
    if (strcmp(missao, MISSOES[0]) == 0) {
        return conquistasTotais >= 3;
    }
    
    // 2. Eliminar todas as tropas da cor Vermelho.
    if (strcmp(missao, MISSOES[1]) == 0) {
        for (i = 0; i < tamanho; i++) {
            if (strcmp((mapa + i)->cor, "Vermelho") == 0) {
                corInimigaPresente = 1;
                break;
            }
        }
        // Missão cumprida se a cor Vermelho não estiver presente
        return !corInimigaPresente;
    }
    
    // 3. Ter pelo menos 5 territorios sob seu controle.
    if (strcmp(missao, MISSOES[2]) == 0) {
        for (i = 0; i < tamanho; i++) {
            if (strcmp((mapa + i)->cor, corJogador) == 0) {
                territoriosJogador++;
            }
        }
        return territoriosJogador >= 5;
    }
    
    // 4. Conquistar o territorio de nome 'Fortaleza'.
    if (strcmp(missao, MISSOES[3]) == 0) {
        for (i = 0; i < tamanho; i++) {
            if (strcmp((mapa + i)->nome, "Fortaleza") == 0 && strcmp((mapa + i)->cor, corJogador) == 0) {
                return 1;
            }
        }
        return 0;
    }
    
    // 5. Ter um total de 300 tropas em todos os seus territorios.
    if (strcmp(missao, MISSOES[4]) == 0) {
        for (i = 0; i < tamanho; i++) {
            if (strcmp((mapa + i)->cor, corJogador) == 0) {
                tropasJogador += (mapa + i)->tropas;
            }
        }
        return tropasJogador >= 300;
    }
    
    return 0; // Missão desconhecida
}

// ==================== IMPLEMENTAÇÃO DAS FUNÇÕES DE JOGO (ADAPTADAS) ====================

/**
 * Função: cadastrarTerritorios
 * Descrição: Cadastra os dados de todos os territórios no mapa
 */
void cadastrarTerritorios(Territorio* mapa, int quantidade) {
    int i;
    
    printf("========================================\n");
    printf("  CADASTRO DE TERRITORIOS\n");
    printf("========================================\n\n");
    
    for (i = 0; i < quantidade; i++) {
        printf("--- Territorio %d ---\n", i + 1);
        
        printf("Nome do territorio: ");
        fgets((mapa + i)->nome, sizeof((mapa + i)->nome), stdin);
        (mapa + i)->nome[strcspn((mapa + i)->nome, "\n")] = '\0';
        
        printf("Cor do exercito: ");
        fgets((mapa + i)->cor, sizeof((mapa + i)->cor), stdin);
        (mapa + i)->cor[strcspn((mapa + i)->cor, "\n")] = '\0';
        
        printf("Quantidade de tropas: ");
        scanf("%d", &(mapa + i)->tropas);
        getchar();
        
        printf("\n");
    }
    
    printf("Cadastro concluido com sucesso!\n");
}

/**
 * Função: exibirTerritorios
 * Descrição: Exibe todos os territórios cadastrados com seus dados
 */
void exibirTerritorios(Territorio* mapa, int quantidade) {
    int i;
    
    printf("\n========================================\n");
    printf("  TERRITORIOS CADASTRADOS\n");
    printf("========================================\n\n");
    
    for (i = 0; i < quantidade; i++) {
        printf("Territorio %d:\n", i + 1);
        printf("  Nome......: %s\n", (mapa + i)->nome);
        printf("  Cor.......: %s\n", (mapa + i)->cor);
        printf("  Tropas....: %d\n", (mapa + i)->tropas);
        printf("----------------------------------------\n");
    }
}

/**
 * Função: atacar
 * Descrição: Simula uma batalha entre dois territórios e atualiza o contador de conquistas.
 */
void atacar(Territorio* atacante, Territorio* defensor, char* corJogador) {
    int dadoAtacante, dadoDefensor;
    int conquistado = 0; // Flag para verificar se houve conquista
    
    printf("\n========================================\n");
    printf("  SIMULACAO DE BATALHA\n");
    printf("========================================\n\n");
    
    printf("Atacante: %s (%s) com %d tropas\n", 
           atacante->nome, atacante->cor, atacante->tropas);
    printf("Defensor: %s (%s) com %d tropas\n", 
           defensor->nome, defensor->cor, defensor->tropas);
    
    printf("\nRolando os dados...\n");
    
    dadoAtacante = (rand() % 6) + 1;
    dadoDefensor = (rand() % 6) + 1;
    
    printf("Dado do atacante: %d\n", dadoAtacante);
    printf("Dado do defensor: %d\n", dadoDefensor);
    
    printf("\n");
    
    if (dadoAtacante > dadoDefensor) {
        // ATACANTE VENCEU
        printf("*** VITORIA DO ATACANTE! ***\n\n");
        
        // Verifica se o atacante é o jogador e se a cor do defensor é diferente
        if (strcmp(atacante->cor, corJogador) == 0 && strcmp(defensor->cor, corJogador) != 0) {
            conquistado = 1;
        }
        
        int tropasTranferidas = atacante->tropas / 2;
        
        printf("O territorio %s foi conquistado!\n", defensor->nome);
        printf("Tropas transferidas: %d\n", tropasTranferidas);
        
        // Atualiza o território defensor
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = tropasTranferidas;
        
        // Atacante mantém a outra metade das tropas
        atacante->tropas = atacante->tropas - tropasTranferidas;
        
        // Atualiza o contador de conquistas se o jogador conquistou
        if (conquistado) {
            conquistasTotais++;
            printf("Conquistas totais do jogador: %d\n", conquistasTotais);
        }
        
    } else {
        // DEFENSOR VENCEU (ou empate)
        printf("*** DEFESA BEM-SUCEDIDA! ***\n\n");
        
        printf("O territorio %s resistiu ao ataque!\n", defensor->nome);
        
        // Atacante perde 1 tropa
        if (atacante->tropas > 0) {
            atacante->tropas--;
            printf("O atacante perdeu 1 tropa.\n");
        }
    }
}

/**
 * Função: validarAtaque
 * Descrição: Valida se o ataque é permitido
 */
int validarAtaque(Territorio* atacante, Territorio* defensor) {
    if (atacante->tropas < 2) {
        printf("\nErro: O atacante precisa ter pelo menos 2 tropas!\n");
        return 0;
    }
    
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("\nErro: Nao e possivel atacar um territorio da mesma cor!\n");
        return 0;
    }
    
    return 1;
}

/**
 * Função: menuBatalha
 * Descrição: Gerencia o menu de seleção de territórios para batalha
 */
void menuBatalha(Territorio* mapa, int quantidade, char* corJogador, char* missaoJogador) {
    int indiceAtacante, indiceDefensor;
    
    printf("\n========================================\n");
    printf("  SELECAO DE TERRITORIOS\n");
    printf("========================================\n\n");
    
    printf("Territorios disponiveis:\n\n");
    for (int i = 0; i < quantidade; i++) {
        printf("%d - %s (%s) - %d tropas\n", 
               i + 1, (mapa + i)->nome, (mapa + i)->cor, (mapa + i)->tropas);
    }
    
    printf("\nEscolha o territorio ATACANTE (1-%d): ", quantidade);
    scanf("%d", &indiceAtacante);
    getchar();
    
    if (indiceAtacante < 1 || indiceAtacante > quantidade) {
        printf("Indice invalido!\n");
        return;
    }
    
    printf("Escolha o territorio DEFENSOR (1-%d): ", quantidade);
    scanf("%d", &indiceDefensor);
    getchar();
    
    if (indiceDefensor < 1 || indiceDefensor > quantidade) {
        printf("Indice invalido!\n");
        return;
    }
    
    if (indiceAtacante == indiceDefensor) {
        printf("\nErro: Um territorio nao pode atacar a si mesmo!\n");
        return;
    }
    
    indiceAtacante--;
    indiceDefensor--;
    
    if (!validarAtaque(mapa + indiceAtacante, mapa + indiceDefensor)) {
        return;
    }
    
    // Executa o ataque
    atacar(mapa + indiceAtacante, mapa + indiceDefensor, corJogador);
    
    // Exibe o estado atualizado dos territórios envolvidos
    printf("\n========================================\n");
    printf("  ESTADO APOS A BATALHA\n");
    printf("========================================\n\n");
    
    printf("Atacante:\n");
    printf("  Nome......: %s\n", (mapa + indiceAtacante)->nome);
    printf("  Cor.......: %s\n", (mapa + indiceAtacante)->cor);
    printf("  Tropas....: %d\n", (mapa + indiceAtacante)->tropas);
    printf("----------------------------------------\n");
    
    printf("Defensor:\n");
    printf("  Nome......: %s\n", (mapa + indiceDefensor)->nome);
    printf("  Cor.......: %s\n", (mapa + indiceDefensor)->cor);
    printf("  Tropas....: %d\n", (mapa + indiceDefensor)->tropas);
    printf("----------------------------------------\n");
}

/**
 * Função: liberarMemoria
 * Descrição: Libera a memória alocada dinamicamente para o mapa e a missão.
 * Parâmetros:
 *   - mapa: ponteiro para o vetor de territórios.
 *   - missaoJogador: ponteiro para a string da missão.
 */
void liberarMemoria(Territorio* mapa, char* missaoJogador) {
    // Libera a memória do mapa
    if (mapa != NULL) {
        free(mapa);
    }
    
    // Libera a memória da missão
    if (missaoJogador != NULL) {
        free(missaoJogador);
    }
}
