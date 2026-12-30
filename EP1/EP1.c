#include <stdio.h>

int main() {
    int horas, minutos, segundos, tempo1 = 0, tempototal = 0, desclassificado = 0;
    int tempoprimeiro = 400000, temposegundo = 400000, tempoterceiro = 400000;
    int numeroEquipe, numeroCheckpoint, i, j;
    int equipe1 = -1, equipe2 = -1, equipe3 = -1;
    int d, ehPrimo;

    printf("digite a quantidade de equipes: ");
    scanf("%d", &numeroEquipe);
    printf("digite a quantidade de checkpoints: ");
    scanf("%d", &numeroCheckpoint);

    for (i = 0; i < numeroEquipe; i++) {
        printf("digite os tempos de passagem nos checkpoints da equipe %d:\n", i);
        tempototal = 0;
        tempo1 = 0;
        desclassificado = 0;

        for (j = 1; j <= numeroCheckpoint; j++) {
            scanf("%d:%d:%d", &horas, &minutos, &segundos);

            if (horas == -1 || minutos == -1 || segundos == -1) {
                desclassificado = 1;
            }

            tempo1 = 3600 * j - (horas * 3600 + minutos * 60 + segundos);
            if (tempo1 < 0) {
                tempo1 = -1 * tempo1;
            }
            tempototal = tempototal + tempo1;
        }

        if (tempototal <= tempoprimeiro && desclassificado == 0) {
            tempoterceiro = temposegundo;
            equipe3 = equipe2;

            temposegundo = tempoprimeiro;
            equipe2 = equipe1;

            tempoprimeiro = tempototal;
            equipe1 = i;
        } else if (tempototal <= temposegundo && desclassificado == 0) {
            tempoterceiro = temposegundo;
            equipe3 = equipe2;

            temposegundo = tempototal;
            equipe2 = i;
        } else if (tempototal <= tempoterceiro && desclassificado == 0) {
            tempoterceiro = tempototal;
            equipe3 = i;
        }
    }

    printf("[RESULTADO]\n");

    if (equipe1 != -1) {
        if (tempoprimeiro < 2) {
            ehPrimo = 0;
        } else {
            ehPrimo = 1;
            for (d = 2; d * d <= tempoprimeiro; d++) {
                if (tempoprimeiro % d == 0) {
                    ehPrimo = 0;
                }
            }
        }

        if (ehPrimo == 1) {
            printf("Equipe em primeiro lugar: %d  >>> Ganhou 1000000 Reais\n", equipe1);
        } else {
            printf("Equipe em primeiro lugar: %d  >>> Ganhou 500000 Reais\n", equipe1);
        }
    } else {
        printf("Equipe em primeiro lugar: nenhuma\n");
    }

    if (equipe2 != -1) {
        printf("Equipe em segundo lugar: %d  >>> Ganhou 200000 Reais\n", equipe2);
    } else {
        printf("Equipe em segundo lugar: nenhuma\n");
    }

    if (equipe3 != -1) {
        printf("Equipe em terceiro lugar: %d  >>> Ganhou 50000 Reais\n", equipe3);
    } else {
        printf("Equipe em terceiro lugar: nenhuma\n");
    }

    return 0;
}