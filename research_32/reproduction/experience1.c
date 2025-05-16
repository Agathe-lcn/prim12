#include "../../include/board.h"
#include "../../include/player.h"
#include "../../include/card.h"
#include "../../include/interface.h"
#include "mirroir.h"
// /!\ Le mirroir.h ne contient qu'une seule fonction int miroir 
//Je l'ai doncc compléter pour pouvoir faire mes expériences
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


#define NB_EQUIPES 2   
#define NB_JOUEUSES_EQUIPE 2
#define NB_TOURS 3

#define CARDS_PLAYED_PER_ROUND 2
#define N_SIMULATIONS 1000


int main(void) {
    srand((unsigned int) time(NULL));

    FILE* f1 = fopen("exp_miroir_exp1.csv", "w");
    FILE* f2 = fopen("exp_miroir_exp2.csv", "w");
    if (!f1 || !f2) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Entêtes CSV
    fprintf(f1, "n,winning_team,wins_team0,wins_team1,avg_time0_ms,avg_time1_ms\n");
    fprintf(f2, "n,winning_team,wins_team0,wins_team1,avg_time0_ms,avg_time1_ms\n");

    // Deux séries d'expériences : (1,2) puis (4,5)
    for (int exp = 1; exp <= 2; exp++) {
        int min_val, max_val;
        if (exp == 1) { min_val = 1; max_val = 2; }
        else          { min_val = 4; max_val = 5; }

        int max_card = max_val;
        // On déclare plus grand que nécessaire : indices 0..max_card-1
        int cards_param[5] = {0};

        FILE* fd = (exp == 1) ? f1 : f2;
        fprintf(fd, "# Expérience %d : Cartes %d et %d\n", exp, min_val, max_val);

        for (int n = 3; n <= 22; n++) {
            // Réinitialisation du jeu de cartes
            for (int i = 0; i < max_card; i++) cards_param[i] = 0;
            int count = 4 * n;  // 2 équipes × 2 joueuses × n = 4n cartes de chaque valeur

            if (exp == 1) {
                // Valeurs 1 et 2
                cards_param[0] = count;  // cartes de valeur 1
                cards_param[1] = count;  // cartes de valeur 2
            } else {
                // Valeurs 4 et 5
                cards_param[3] = count;  // cartes de valeur 4
                cards_param[4] = count;  // cartes de valeur 5
            }

            int wins[NB_EQUIPES] = {0};
            unsigned long total_ticks[NB_EQUIPES] = {0};

            // Simulations
            for (int s = 0; s < N_SIMULATIONS; s++) {
                int time_teams[NB_EQUIPES] = {0};
                int winner = mirroir(NB_EQUIPES, n, CARDS_PLAYED_PER_ROUND, cards_param, max_card, time_teams);
                if (winner >= 0 && winner < NB_EQUIPES) {
                    wins[winner]++;
                }
                total_ticks[0] += (unsigned long)time_teams[0];
                total_ticks[1] += (unsigned long)time_teams[1];
            }

            // Calcul des temps moyens en millisecondes
            double avg_time0 = (double)total_ticks[0] * 1000.0 / CLOCKS_PER_SEC / N_SIMULATIONS;
            double avg_time1 = (double)total_ticks[1] * 1000.0 / CLOCKS_PER_SEC / N_SIMULATIONS;
            int majority_winner = (wins[0] > wins[1]) ? 0 : 1;

            fprintf(fd, "%d,%d,%d,%d,%.3f,%.3f\n",
                    n,
                    majority_winner,
                    wins[0],
                    wins[1],
                    avg_time0,
                    avg_time1);
        }
        fprintf(fd, "\n");
    }

    fclose(f1);
    fclose(f2);
    return EXIT_SUCCESS;
}
