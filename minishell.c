#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_CMD 1024
#define MAX_ARGS 64

void parse_command(char *command, char *args[]) {
    int i = 0;
    char *token = strtok(command, " \t\n");

    while (token != NULL && i < MAX_ARGS - 1) {
        args[i] = token;
        i++;
        token = strtok(NULL, " \t\n");
    }

    args[i] = NULL;
}

void show_help() {
    printf("\n");
    printf("╔═════════════════════════════════════════════════════╗\n");
    printf("║              Aide - minishell                       ║\n");
    printf("╠═════════════════════════════════════════════════════╣\n");
    printf("║  Commandes internes :                               ║\n");
    printf("║    exit              Quitter le mini-shell          ║\n");
    printf("║    cd <repertoire>   Changer de repertoire courant  ║\n");
    printf("║    help              Afficher cette aide            ║\n");
    printf("╠═════════════════════════════════════════════════════╣\n");
    printf("║  Commandes externes :                               ║\n");
    printf("║    ls                Lister les fichiers            ║\n");
    printf("║    pwd               Afficher le repertoire courant ║\n");
    printf("║    date              Afficher la date               ║\n");
    printf("║    mkdir <nom>       Creer un repertoire            ║\n");
    printf("║    cat <fichier>     Afficher un fichier            ║\n");
    printf("║    echo <texte>      Afficher du texte              ║\n");
    printf("║    ...               Toute commande Linux           ║\n");
    printf("╚═════════════════════════════════════════════════════╝\n");
    printf("\n");
}

void execute_external_command(char *args[]) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid < 0) {
        perror("Erreur fork");
    }
    else if (pid == 0) {
        execvp(args[0], args);
        perror("Erreur execvp");
        exit(EXIT_FAILURE);
    }
    else {
        if (waitpid(pid, &status, 0) == -1) {
            perror("Erreur waitpid");
        }
    }
}

int main() {
    char command[MAX_CMD];
    char *args[MAX_ARGS];

    while (1) {
        printf("minishell> ");
        fflush(stdout);

        if (fgets(command, sizeof(command), stdin) == NULL) {
            printf("\n");
            break;
        }

        parse_command(command, args);

        if (args[0] == NULL) {
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            printf("Fermeture du mini-shell...\n");
            exit(EXIT_SUCCESS);
        }
        else if (strcmp(args[0], "help") == 0) {
            show_help();
        }
        else if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL) {
                printf("Erreur : utilisez cd <repertoire>\n");
            } else {
                if (chdir(args[1]) != 0) {
                    perror("Erreur cd");
                }
            }
        }
        else {
            execute_external_command(args);
        }
    }

    return 0;
}