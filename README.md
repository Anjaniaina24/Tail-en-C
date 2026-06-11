# liat - Version simplifiée de la commande `tail`

Une implémentation éducative de la commande `tail` en langage C.

---

## 📋 Description

**liat** est une version maison de l'utilitaire `tail` sous Unix/Linux. Il permet d'afficher les dernières lignes ou les derniers caractères d'un fichier, avec support du suivi en temps réel (`-f`).

Développé dans le cadre d'un exercice de programmation système en C (gestion de fichiers, arguments en ligne de commande, mémoire dynamique...).

## ✨ Fonctionnalités

- Affichage des **N dernières lignes** (`-n`)
- Affichage des **N derniers caractères** (`-c`)
- Mode suivi en continu (`-f`) avec rafraîchissement
- Affichage avec en-tête de nom de fichier (`-v`)
- Options `--help` et `--version`
- Comportement par défaut : affiche les 10 dernières lignes

---

## 🛠️ Compilation

```bash
gcc main.c liat.c -o liat

