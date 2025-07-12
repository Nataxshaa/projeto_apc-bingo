#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h> // Para a função sleep

struct jogador {
    char name [50];
    int cartela[5][5]; // Matriz para a cartela de bingo
};

void gerarCartela(int cartela[5][5]){
    // imprime bingo
    char titulo[] = "BINGO"; 

    for (int i = 0; i < 5; i++) {
        printf(" %c", titulo[i]);
    }
    // bingo tradicional é uma cartela 5x5, onde o meio é um espaço livre
    // B = números de 1 a 15
    // I = números de 16 a 30
    // N = números de 31 a 45 (com o meio livre)
    // G = números de 46 a 60
    // O = números de 61 a 75
    // trabalhar nisso.
    // imprime a cartela dos números 
    for (int i = 0; i < 5; i++) { // i de linha 
        for (int j = 0; j < 5; j++) { // j de coluna 
            int inicio = j * 15 + 1; // Início do intervalo para cada coluna
            int fim = inicio + 14; // Fim do intervalo para cada coluna
            int num; 
            //cartela[i][j]= rand()%15 + inicio; // Gera um número aleatório dentro do intervalo
            if (i == 2 && j == 2) {
                cartela[i][j] = 0; // Espaço livre no meio da cartela
                continue; // Pula para a próxima iteração
            }

            int repetido; // Variável para verificar se o número já foi gerado
            do {
                num = rand() % 15 + inicio; // Gera um número aleatório dentro do intervalo
                repetido = 0; // Reseta a variável repetido para cada novo número gerado
                for (int k = 0; k < 1; k++){
                    if (cartela[k][j] == num) {
                        repetido = 1;
                        break; // Sai do loop se o número já foi gerado
                    }
                   
                } 
            } while (repetido == 1); // vai verificar se onúmero ja foi gerado
        }
    }
}

int main() {
    setlocale(LC_ALL, "pt_BR.UTF-8");
    int opcao = 0;
    struct jogador jogadores[4]; // Array para armazenar até 4 jogadores
    int totalJogadores = 0; // variável para contar o total de jogadores
    char escolha = 'S'; // variável para controle de loop
    int seguir = 0; // variável para controle de loop após cadastrar jogadores
    
    do {
         printf("MENU PRINCIPAL \n");
         printf("Ecolha uma das opções\n");
         printf("1- Novo Jogador\n");
         printf("2- Sair\n");
         scanf("%d", &opcao);
         getchar(); // Limpa o buffer do teclado para evitar problemas com fgets
         if (opcao == 1) {
                do{
                    printf("Digite o nome do %dº jogador: ", totalJogadores + 1);
                    fgets(jogadores[totalJogadores].name, sizeof(jogadores[totalJogadores].name), stdin);
                    jogadores[totalJogadores].name[strcspn(jogadores[totalJogadores].name, "\n")] = 0; // Remove o newline do final da string
                    totalJogadores++;

                    if (totalJogadores < 4) {
                        printf("Deseja adicionar mais um jogador ? (s/n): ");
                        scanf(" %c", &escolha);
                        getchar(); // Limpa o buffer do teclado para evitar problemas com fgets
                    } else if (totalJogadores == 4) {
                         printf("Máximo de jogadores atingido.\n");
                         printf("Digite 1 para seguir e gerar as cartelas ou 2 para voltar ao menu principal: ");
                         scanf("%d", &seguir);
                         getchar(); // Limpa o buffer do teclado para evitar problemas com fgets
                        break;
                    } else (escolha == 'N' || escolha == 'n'); {
                        printf("Digite 1 para seguir e gerar as cartelas ou 2 para voltar ao menu principal: ");
                        scanf("%d", &seguir);
                        getchar(); // Limpa o buffer do teclado para evitar problemas com fgets
                    }
                } while ((escolha == 'S' || escolha == 's') && totalJogadores < 4);
                if (seguir == 1){
                     printf("Gerando caretlas...\n");
                    sleep(3);
                    for (int jogador = 0; jogador < totalJogadores; jogador++){
                        gerarCartela(jogadores[jogador].cartela);
                        printf("Cartela do JOgador %d: %s\n", jogador + 1, jogadores[jogador].name);
                        for (int i = 0; i < 5; i++) {
                            for (int j = 0; j < 5; j++) {
                                if (jogadores[jogador].cartela[i][j] == 0);
                            }
                        }
                    }
                }
                if (seguir == 1 ){
                      if (totalJogadores >= 1 && totalJogadores <= 4) {
                    printf("Gerando cartelas para %d jogadores...\n", totalJogadores);
                } else {
                    printf("Número de jogadores insuficientes. Deve ser entre 1 e 4.\n");
                }

                } else if (seguir == 2) {
                    printf("Voltando ao menu principal.\n");
                    sleep(3); // Pausa de 3 segundo para o usuário ler a mensagem
                }
            } else if (opcao == 2) {
                printf("Saindo do jogo\n");
            } else {
                printf("Opção inválida. Tente novamente.\n");
                break;
            }
        } while (opcao != 2);
}//continuar com a lógica de geração de cartelas e jogo e como sair do loop de jogadores cadastradosgit 