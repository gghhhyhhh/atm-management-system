# ATM Management System

## Description

ATM Management System est un système de gestion bancaire développé en **C**.

Le programme permet à un utilisateur de :

- créer un compte utilisateur
- se connecter
- créer un compte bancaire
- modifier les informations d'un compte
- consulter un compte
- afficher ses comptes
- effectuer des dépôts
- effectuer des retraits
- effectuer des transferts
- supprimer un compte
- transférer la propriété d'un compte
- quitter le programme

Les données sont actuellement stockées dans des fichiers texte.

Une interface web en **HTML / CSS / JavaScript** est également présente dans le projet.

---

## Technologies utilisées

### Backend

- C
- GCC
- fichiers texte `.txt`

### Frontend

- HTML
- CSS
- JavaScript

### Environnement

- Linux
- VS Code
- Firefox

---

## Structure du projet

```text
atm-management-system/
│
├── data/
│   ├── users.txt
│   └── records.txt
│
├── src/
│   ├── auth.c
│   ├── header.h
│   ├── main.c
│   └── system.c
│
├── templates/
│   └── index.html
│
├── static/
│   ├── style.css
│   └── script.js
│
├── atm
│
└── README.md

Installation

Cloner le projet :

git clone <URL_DU_REPOSITORY>

Entrer dans le projet :

cd atm-management-system

Compilation

Compiler le programme :

gcc -Wall -Wextra -g src/main.c src/auth.c src/system.c -o atm

Pour une compilation stricte :

gcc -Wall -Wextra -Werror -g src/main.c src/auth.c src/system.c -o atm

Si aucune erreur n'est affichée, la compilation est réussie.
Lancer le programme

./atm

Le programme affiche le menu principal :

======= ATM =======

-->> Feel free to login / register :

[1]- login

[2]- register

[3]- exit

Authentification

L'utilisateur peut :
Login

Entrer son nom d'utilisateur et son mot de passe.

Les informations sont vérifiées avec :

data/users.txt

Register

Créer un nouvel utilisateur.

Les utilisateurs sont enregistrés dans :

data/users.txt

Gestion des comptes

Après connexion, l'utilisateur peut accéder aux différentes fonctionnalités :

[1] Create Account
[2] Update Account
[3] Check Account
[4] Owned Accounts
[5] Transaction
[6] Remove Account
[7] Transfer Ownership
[8] Exit

Comptes bancaires

Les informations des comptes sont enregistrées dans :

data/records.txt

Chaque compte contient notamment :

    ID

    ID utilisateur

    nom du propriétaire

    pays

    numéro de téléphone

    numéro de compte

    montant

    type de compte

    date de dépôt

Exemple :

5 1 Michel france 0612345678 6 1000.00 saving

Transactions

Le système permet d'effectuer plusieurs opérations.
Dépôt

Ajouter de l'argent sur un compte.

Current balance: 800.00 $

Enter amount to deposit: 200

Deposit successful!
New balance: 1000.00 $

Retrait

Retirer de l'argent d'un compte.

Le système vérifie que le solde est suffisant.

Current balance: 900.00 $

Enter amount to withdraw: 1000

Insufficient balance!

Transfert

Transférer de l'argent d'un compte vers un autre compte.
Téléphone

Les numéros de téléphone sont stockés sous forme de chaîne de caractères.

char phone[20];

Cela permet notamment de conserver les zéros au début d'un numéro :

0612345678

Interface Web

Le projet contient également une interface web :

templates/index.html
static/style.css
static/script.js

HTML

Le fichier :

templates/index.html

contient la structure de l'interface.
CSS

Le fichier :

static/style.css

gère l'apparence de l'interface.
JavaScript

Le fichier :

static/script.js

gère les interactions de l'interface.

Les fichiers sont reliés dans index.html avec :

<link rel="stylesheet" href="../static/style.css">

et :

<script src="../static/script.js"></script>

Ouvrir l'interface dans Firefox

Depuis la racine du projet :

firefox --new-window "$(realpath templates/index.html)"

L'interface peut alors être ouverte directement dans Firefox.

    L'interface HTML/CSS/JS actuelle fonctionne indépendamment du programme C. Elle ne communique pas encore directement avec users.txt et records.txt.

Compilation avec les fichiers objets

Il est également possible de compiler séparément les fichiers :

gcc -Wall -Wextra -c src/main.c -o src/main.o
gcc -Wall -Wextra -c src/auth.c -o src/auth.o
gcc -Wall -Wextra -c src/system.c -o src/system.o

Puis de les lier :

gcc src/main.o src/auth.o src/system.o -o atm

Vérification du code

Compilation stricte :

gcc -Wall -Wextra -Werror -g src/main.c src/auth.c src/system.c -o atm

Vérifier les utilisations de scanf :

grep -R -n 'scanf' src/*.c

Vérifier les fscanf :

grep -R -n 'fscanf' src/*.c

Données

Les données du programme sont stockées localement :

data/users.txt
data/records.txt

Une sauvegarde du fichier des comptes peut être créée avec :

cp data/records.txt data/records.txt.bak

Objectifs futurs

Les prochaines améliorations possibles sont :

    connecter l'interface HTML au programme C

    créer un serveur HTTP en C

    remplacer les fichiers .txt par une base de données SQLite

    améliorer la validation des dates

    améliorer la validation des entrées utilisateur

    sécuriser davantage les mots de passe

    ajouter un historique des transactions

    améliorer l'interface graphique

Auteur

Projet réalisé dans le cadre de l'apprentissage de la programmation système et du langage C.


Pour finaliser ton projet

- :contentReference[oaicite:0]{index=0}
- :contentReference[oaicite:1]{index=1}