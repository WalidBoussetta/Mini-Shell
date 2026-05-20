# Mini Shell in C

Un mini-shell Unix développé en langage C dans le cadre du module **Systèmes d’exploitation** à la Faculté des Sciences de Tunis.

---

##  Description

Ce projet consiste à implémenter un interpréteur de commandes simplifié capable de :

- Lire une commande saisie par l’utilisateur
- Analyser les arguments
- Exécuter des commandes internes
- Lancer des commandes externes avec gestion des processus

Le shell reproduit les mécanismes de base d’un shell Unix en utilisant les appels système fondamentaux comme `fork()`, `execvp()`, `waitpid()` et `chdir()`.

---

##  Réalisé par

- Walid Boussetta
- Mouafek Errachi
- Amine Kharrat

**Année universitaire : 2025/2026**

---

##  Fonctionnalités

### Commandes internes

- `help` → affiche l’aide
- `cd <chemin>` → change le répertoire courant
- `exit` → ferme le mini-shell

### Commandes externes

Le shell peut exécuter des commandes système classiques comme :

```bash
ls
pwd
date
echo Hello
ping 8.8.8.8
```

---

##  Concepts systèmes utilisés

- Création de processus avec `fork()`
- Exécution de programmes avec `execvp()`
- Synchronisation avec `waitpid()`
- Gestion du répertoire avec `chdir()`
- Gestion des erreurs via `perror()` et `errno`
- Parsing de commandes avec `strtok()`

---

##  Architecture générale

Le programme fonctionne avec une boucle interactive :

1. Affichage du prompt `minishell>`
2. Lecture de la commande avec `fgets()`
3. Parsing des arguments avec `strtok()`
4. Vérification des commandes internes
5. Création d’un processus fils pour les commandes externes
6. Exécution avec `execvp()`
7. Attente de la fin du processus avec `waitpid()`

---

##  Structure du projet

```bash
mini-shell/
│
├── main.c
├── shell.c
├── shell.h
├── README.md
└── rapport.pdf
```

---

##  Compilation

Utiliser `gcc` pour compiler le projet :

```bash
gcc main.c shell.c -o minishell
```

---

##  Exécution

```bash
./minishell
```

### Exemple

```bash
minishell> pwd
/home/walid

minishell> ls
Documents  Downloads

minishell> cd Documents

minishell> exit
```

---

##  Tests réalisés

- Exécution de commandes externes
- Changement de répertoire valide/invalide
- Gestion des commandes inconnues
- Vérification du retour du prompt
- Fermeture propre avec `exit`

---

##  Limitations

Ce mini-shell ne supporte pas encore :

- Les redirections (`>`, `<`)
- Les pipes (`|`)
- L’exécution en arrière-plan (`&`)
- Les guillemets et commandes complexes

---

##  Améliorations futures

- Ajouter les pipes et redirections
- Support des signaux (`Ctrl+C`)
- Historique des commandes
- Auto-complétion
- Gestion des jobs en arrière-plan

---

##  Objectif pédagogique

Ce projet permet de comprendre concrètement :

- Le cycle de vie des processus Unix
- La communication entre processus
- L’héritage des ressources système
- Le fonctionnement interne d’un interpréteur de commandes

---

##  Rapport

Le rapport complet du projet est disponible dans le fichier :

```bash
rapport.pdf
```

---

##  Technologies utilisées

- Langage C
- GCC
- Linux / Unix
- Appels système POSIX
