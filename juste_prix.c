#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* --- CONSTANTES --- */
#define MAX_FACILE 100
#define MAX_MOYEN 1000
#define MAX_DIFFICILE 10000

/* --- FONCTIONS UTILITAIRES --- */

/**
 * Vide le buffer clavier pour éviter les boucles infinies en cas d'erreur de saisie
 */
void vide_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * Demande un entier à l'utilisateur de manière sécurisée
 */
int saisir_entier() {
    int nombre;
    while (scanf("%d", &nombre) != 1) {
        printf(">> Apprend à lire ce chiffre n'est pas valide, propose un autre ");
        vide_buffer();
    }
    vide_buffer(); // Nettoie le reste de la ligne (ex: touches entrée)
    return nombre;
}

/* --- LOGIQUE DU JEU --- */

/**
 * Lance une partie unique
 * max_val : La borne haute du nombre mystère (ex: 100, 1000...)
 */
void lancer_partie(int max_val) {
    int mystere = (rand() % max_val) + 1;
    int choix = -1;
    int tentatives = 0;

    printf("\n--- NOUVELLE PARTIE ---\n");
    printf("Oye oye citoyen j'ai choisi un nombre entre 1 et %d.\n", max_val);
    printf("Devine avec le moins de tentatives possibles, go fais moi rêver \n\n");

    /* Boucle principale du jeu */
    do {
        printf("Ton estimation : ");
        choix = saisir_entier();
        tentatives++;

        if (choix < 1 || choix > max_val) {
            printf(">> Attention : Le nombre est entre 1 et %d !\n", max_val);
        } else if (choix < mystere) {
            printf(">> C'est PLUS (+) !\n");
        } else if (choix > mystere) {
            printf(">> C'est MOINS (-) !\n");
        } else {
            printf("\n==================================\n");
            printf("EXCELLENT CHAMPION ! Le juste prix etait : %d\n", mystere);
            printf("Tu as trouve en %d tentatives.\n", tentatives);
            printf("==================================\n");
        }

    } while (choix != mystere);
}

/**
 * Affiche le menu et gère le choix de la difficulté
 */
int menu_difficulte() {
    int choix = 0;
    printf("\n=== LE JUSTE PRIX ===\n");
    printf("Choisis ton niveau de difficulte :\n");
    printf("1. Facile (1 - %d)\n", MAX_FACILE);
    printf("2. Moyen (1 - %d)\n", MAX_MOYEN);
    printf("3. Difficile (1 - %d)\n", MAX_DIFFICILE);
    printf("4. Quitter\n");
    printf("Votre choix : ");
    
    choix = saisir_entier();
    return choix;
}

int main() {
    int choix_menu;
    int continuer = 1;

    /* Initialisation de l'aléatoire (une seule fois) */
    srand(time(NULL));

    while (continuer) {
        choix_menu = menu_difficulte();

        switch (choix_menu) {
            case 1:
                lancer_partie(MAX_FACILE);
                break;
            case 2:
                lancer_partie(MAX_MOYEN);
                break;
            case 3:
                lancer_partie(MAX_DIFFICILE);
                break;
            case 4:
                printf("A la prochaine n'hésite pas à revenir !\n");
                continuer = 0;
                break;
            default:
                printf("Choix incorrect, reessaie.\n");
                break;
        }
    }

    return 0;
}
