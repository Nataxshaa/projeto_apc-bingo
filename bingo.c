#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h> // Para a função sleep

struct jogador {
    char name [50];
    int cartela[5][5]; // Matriz para a cartela de bingo
    int bingo;
};

struct bingo
{
    /* data */
};

void gerarCartela(int cartela[5][5]){
    for (int i = 0; i < 5; i++) { // i de linha 
        for (int j = 0; j < 5; j++) { // j de coluna 
            if (i == 2 && j == 2) {
                cartela[i][j] = 0; // Define o espaço livre como 0
                continue;
            }
                
            int inicio = j * 15 + 1; // Início do intervalo para cada coluna
            int num, repetido;

            do {
                num = rand() % 15 + inicio; // Gera um número aleatório dentro do intervalo
                repetido = 0; // Reseta a variável repetido para cada novo número gerado

                for (int k = 0; k < i; k++){
                    if (cartela[k][j] == num) {
                        repetido = 1;
                        break; // Sai do loop se o número já foi gerado
                    }
                }     
            } while (repetido); // vai verificar se onúmero ja foi gerado
            cartela[i][j] = num; // Atribui o número gerado à posição da cartela
        }
    }
}
void imprimirCartela(int cartela[5][5]) {
    printf("\033[1;32m%3s %3s %3s %3s %3s\033[0m\n", "B", "I", "N", "G", "O");

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            int num = cartela[i][j];
            if (i == 2 && j == 2) {
                printf("    "); // Espaço livre no meio da cartela
            } else {
                printf("%3d ", num); // Imprime o número da cartela
            }
        }
        printf("\n"); // Fim da linha
    }
    printf("\n"); // Linha em branco após a cartela
}
int main() {
    setlocale(LC_ALL, "pt_BR.UTF-8");
    int opcao = 0;
    struct jogador jogadores[4]; // Array para armazenar até 4 jogadores
    int totalJogadores = 0; // variável para contar o total de jogadores
    char escolha = 'S'; // variável para controle de loop
    int seguir = 0; // variável para controle de loop após cadastrar jogadores
    
    do {
        printf("\033[1;34m==== Bem vindo ao bingo ====\033[0m\n");
         printf("\n");
         printf("\033[1;33mMENU PRINCIPAL\033[0m\n");
         printf("Ecolha uma das opções\n");
         printf("1- Novo Jogador\n");
         printf("2- Sair\n");
         scanf("%d", &opcao);
         printf("\033[1;33mLoading...\033[0m\n");
         sleep(1);
         system("clear"); // Limpa a tela do terminal (Linux/Unix)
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
                    }
                } while ((escolha == 'S' || escolha == 's') && totalJogadores < 4);

                if (escolha == 'N' || escolha == 'n'){
                        printf("Digite 1 para seguir e gerar as cartelas ou 2 para voltar ao menu principal: ");
                        scanf("%d", &seguir);
                        getchar(); // Limpa o buffer do teclado para evitar problemas com fgets
                    }

                if (seguir == 1){
                     printf("\033[1;33mGerando cartelas...\033[0m\n");
                    sleep(3);

                    for (int jogador = 0; jogador < totalJogadores; jogador++){
                         printf("\033[1;33mCartela do %dº Jogador: %s\033[0m\n", jogador + 1, jogadores[jogador].name);

                        gerarCartela(jogadores[jogador].cartela);
                        imprimirCartela(jogadores[jogador].cartela);
                        
                }
                } else if (seguir == 2) {
                    printf("Voltando ao menu principal...\n");
                    sleep(1);
                }  
                printf("Saindo do jogo\n");
            } else {
                printf("Opção inválida. Tente novamente.\n");
                break;
            }
        } while (opcao != 2);
} //sortear o número e marcar ele na caretla 
//passo finais 
// verificar quem ganhou 
//jogar na tela BINGO.