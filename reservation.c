#include <stdio.h>
#include <string.h>
#include <stdlib.h>
 
typedef struct {
    int id;
    char nom_client[60];
    char salle[50];
    char date[60];
    char heure_debut[60];
    char heure_fin[60];
    int nombre_personnes;
    float tarif;
    char statut[50];
} Reservation;
 
typedef struct {
    char nom[50];
    int capacite;
    float tarif_horaire;
    char equipements[100];
} Salle;

void afficher_reservation(Reservation reservation[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\n--- RESERVATION %d ---\n", i + 1);
 
        printf("ID: %d\n", reservation[i].id);
        printf("NOM CLIENT: %s\n", reservation[i].nom_client);
        printf("SALLE: %s\n", reservation[i].salle);
        printf("DATE: %s\n", reservation[i].date);
        printf("HEURE DEBUT: %s\n", reservation[i].heure_debut);
        printf("HEURE FIN: %s\n", reservation[i].heure_fin);
        printf("NBRE PERSONNES: %d\n", reservation[i].nombre_personnes);
        printf("TARIF: %.2f DT\n", reservation[i].tarif);
        printf("STATUT: %s\n", reservation[i].statut);
    }
}

void afficher_salle(Salle salle[], int m) {
    for (int i = 0; i < m; i++) {
        printf("\n--- SALLE %d ---\n", i + 1);
        printf("nom-salle: %s\n", salle[i].nom);
        printf("capacite: %d\n", salle[i].capacite);
        printf("Tarif: %.2f DT/heure\n", salle[i].tarif_horaire);
        printf("Equipement: %s\n", salle[i].equipements);
    }
}
 
int lire_nombre() {
    char texte[50];
    scanf("%49s", texte);
    return atoi(texte);
}
 
int date_valide(char date[]) {
    int j, m, a;
    if (sscanf(date, "%d/%d/%d", &j, &m, &a) != 3) {
        return 0;
    }
    if (j < 1 || j > 31 || m < 1 || m > 12 || a < 2000 || a > 2100) {
        return 0;
    }
    sprintf(date, "%02d/%02d/%04d", j, m, a);
    return 1;
}
 
int heure_valide(char heure[]) {
    int h, m;
    if (sscanf(heure, "%d:%d", &h, &m) != 2) {
        return 0;
    }
    if (h < 0 || h > 23 || m < 0 || m > 59) {
        return 0;
    }
    sprintf(heure, "%02d:%02d", h, m);
    return 1;
}
 
int convertir_minutes(char heure[]) {
    int h, m;
    sscanf(heure, "%d:%d", &h, &m);
    return h * 60 + m;
}
 
int verifier_disponibilite(Reservation reservation[], int n,
                           char salle[], char date[],
                           char debut[], char fin[]) {
 
    for (int i = 0; i < n; i++) {
 
        // une reservation annulee ne bloque pas la salle
        if (strcmp(reservation[i].statut, "Annulee") == 0) {
            continue;
        }
        if (strcmp(reservation[i].salle, salle) == 0 &&
            strcmp(reservation[i].date, date) == 0) {
            int debut_existant = convertir_minutes(reservation[i].heure_debut);
            int fin_existant = convertir_minutes(reservation[i].heure_fin);
 
            int debut_demande = convertir_minutes(debut);
            int fin_demande = convertir_minutes(fin);
 
            if (debut_demande < fin_existant &&
                fin_demande > debut_existant) {
 
                return 0;
            }
        }
    }
    return 1; 
}
 
int verifier_capacite(const Salle *s, int nb_personnes) {
    return nb_personnes <= s->capacite;
}
 
float calculer_tarif(const Salle *s, char debut[], char fin[]) {
 
    int debut_minutes = convertir_minutes(debut);
    int fin_minutes = convertir_minutes(fin);
    float duree = (fin_minutes - debut_minutes) / 60.0;
    return s->tarif_horaire * duree;
}
 
void generer_facture(Reservation r) {
 
    char nom_fichier[100];
    sprintf(nom_fichier, "facture_%d.txt", r.id);
    FILE *f = fopen(nom_fichier, "w");
    if (f == NULL) {
        printf("Erreur lors de la creation de la facture !\n");
        return;
    }
    int debut = convertir_minutes(r.heure_debut);
    int fin = convertir_minutes(r.heure_fin);
    float duree = (fin - debut) / 60.0;
    fprintf(f, "========== FACTURE ==========\n");
    fprintf(f, "Client : %s\n", r.nom_client);
    fprintf(f, "Salle : %s\n", r.salle);
    fprintf(f, "Date : %s\n", r.date);
    fprintf(f, "Duree : %.2f heures\n", duree);
    fprintf(f, "Montant : %.2f DT\n", r.tarif);
    fprintf(f, "=============================\n");
    fclose(f);
    printf("Facture generee avec succes : %s\n", nom_fichier);
}
 
void sauvegarder_reservations(Reservation reservations[], int n) {
 
    FILE *f = fopen("reservations.txt", "w");
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier !\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d|%s|%s|%s|%s|%s|%d|%.2f|%s\n",
                reservations[i].id,
                reservations[i].nom_client,
                reservations[i].salle,
                reservations[i].date,
                reservations[i].heure_debut,
                reservations[i].heure_fin,
                reservations[i].nombre_personnes,
                reservations[i].tarif,
                reservations[i].statut);
    }
    fclose(f);
}
 
int charger_reservations(Reservation reservations[], int capacite) {
 
    FILE *f = fopen("reservations.txt", "r");
    if (f == NULL) {
        printf("Aucune sauvegarde precedente.\n");
        return 0;
    }
    int n = 0;
    while (n < capacite &&
           fscanf(f, "%d|%59[^|]|%49[^|]|%59[^|]|%59[^|]|%59[^|]|%d|%f|%49[^\n]\n",
                  &reservations[n].id,
                  reservations[n].nom_client,
                  reservations[n].salle,
                  reservations[n].date,
                  reservations[n].heure_debut,
                  reservations[n].heure_fin,
                  &reservations[n].nombre_personnes,
                  &reservations[n].tarif,
                  reservations[n].statut) == 9) {
        n++;
    }
    fclose(f);
    printf("%d reservation(s) chargee(s).\n", n);
    return n;
}
 
void sauvegarder_tarifs(Salle salles[], int m) {
    FILE *f = fopen("tarifs.txt", "w");
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier !\n");
        return;
    }
    for (int i = 0; i < m; i++) {
        fprintf(f, "%s|%d|%.2f|%s\n",
                salles[i].nom,
                salles[i].capacite,
                salles[i].tarif_horaire,
                salles[i].equipements);
    }
    fclose(f);
}
 
int charger_tarifs(Salle salles[], int capacite) {
    FILE *f = fopen("tarifs.txt", "r");
    if (f == NULL) {
        return 0;
    }
    int m = 0;
    while (m < capacite &&
           fscanf(f, "%49[^|]|%d|%f|%99[^\n]\n",
                  salles[m].nom,
                  &salles[m].capacite,
                  &salles[m].tarif_horaire,
                  salles[m].equipements) == 4) {
        m++;
    }
    fclose(f);
    return m;
}

void ajouter_salle(Salle salle[], int *n, Salle nouvelle){
    if (*n >= 10) {
        printf("Salle refusee : tableau plein !\n");
        return;
    }
    for(int i=0;i<*n;i++){
        if(strcmp(salle[i].nom,nouvelle.nom)==0){
            printf("cette salle existe déja");
        return;
        }
    }
    salle[*n]=nouvelle;
    (*n)++;
    sauvegarder_tarifs(salle,*n);
    printf("salle ajoutee avec succes!\n");
}
Salle saisir_salle(){
    Salle s;
    char texte[50];
    printf(" donner le nom du salle");
    scanf(" %49[^\n]",s.nom);
    do{
        printf(" donner sa capacité");
        s.capacite=lire_nombre();
    }while(s.capacite<=0);
    do{
        printf(" donner le tarit/heurre");
        scanf("%49s",texte);
        s.tarif_horaire=atof(texte);
    }while(s.tarif_horaire<=0);
    printf(" donner l'equipement");
    scanf("%99s",s.equipements);
    return s;
}

void ajouter_reservation(Reservation reservation[], int *n,Reservation nouvelle,Salle salles[], int m) {
 
    if (*n >= 100) {
        printf("Reservation refusee : tableau plein !\n");
        return;
    }
    int indice_salle = -1;
    for (int i = 0; i < m; i++) {
        if (strcmp(salles[i].nom, nouvelle.salle) == 0) {
            indice_salle = i;
            if (verifier_capacite(&salles[i],nouvelle.nombre_personnes) == 0) {
                printf("Reservation refusee : capacite insuffisante !\n");
                return;
            }
            break;
        }
    }
    if (indice_salle == -1) {
        printf("Reservation refusee : salle introuvable !\n");
        return;
    }
    if (verifier_disponibilite(reservation, *n,
                               nouvelle.salle, nouvelle.date,
                               nouvelle.heure_debut,
                               nouvelle.heure_fin) == 0) {
        printf("Reservation refusee : salle deja occupee !\n");
        return;
    }
    nouvelle.tarif = calculer_tarif(
        &salles[indice_salle],
        nouvelle.heure_debut,
        nouvelle.heure_fin
    );
    reservation[*n] = nouvelle;
    (*n)++;
    generer_facture(nouvelle);
    sauvegarder_reservations(reservation, *n);
    printf("Reservation ajoutee avec succes !\n");
}
 
void annuler_reservation(Reservation reservation[], int n) {
    printf("ID de la reservation a annuler : ");
    int id = lire_nombre();
    for (int i = 0; i < n; i++) {
        if (reservation[i].id == id) {
            strcpy(reservation[i].statut, "Annulee");
            sauvegarder_reservations(reservation, n);
            printf("Reservation annulee.\n");
            return;
        }
    }
    printf("Reservation introuvable.\n");
}
 
void ajouter_equipement(Salle salles[], int m) {
    char equipement[50];
    afficher_salle(salles, m);
    printf("\nNumero de la salle : ");
    int choix = lire_nombre();
    if (choix < 1 || choix > m) {
        printf("Numero de salle invalide.\n");
        return;
    }
    printf("Equipement a ajouter : ");
    scanf("%49s", equipement);
    if (strlen(salles[choix - 1].equipements) + strlen(equipement) + 3 > 99) {
        printf("Plus de place pour les equipements.\n");
        return;
    }
    strcat(salles[choix - 1].equipements, ", ");
    strcat(salles[choix - 1].equipements, equipement);
    sauvegarder_tarifs(salles, m);
    printf("Equipement ajoute.\n");
}

float calculer_cout_total(Reservation reservation[], int n) {
    float total = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(reservation[i].statut, "Annulee") != 0) {
            total += reservation[i].tarif;
        }
    }
    return total;
}
 
void afficher_chiffre_affaires_par_salle(Reservation reservations[], int n,Salle salles[], int m) {
    for (int i = 0; i < m; i++) {
        float total = 0;
        for (int j = 0; j < n; j++) {
            if (strcmp(reservations[j].salle, salles[i].nom) == 0 &&
                strcmp(reservations[j].statut, "Annulee") != 0) {
                total += reservations[j].tarif;
            }
        }
        printf("\nSalle : %s", salles[i].nom);
        printf("\nChiffre d'affaires : %.2f DT\n", total);
    }
}
 
void compter_reservations_par_mois(Reservation reservations[], int n) {
    int compteur[12] = {0};
    for (int i = 0; i < n; i++) {
        int jour, mois, annee;
        if (strcmp(reservations[i].statut, "Annulee") == 0) {
            continue;
        }
        sscanf(reservations[i].date, "%d/%d/%d",&jour, &mois, &annee);
        if (mois >= 1 && mois <= 12) {
            compteur[mois - 1]++;
        }
    }
    char *noms_mois[12] = {
        "Janvier", "Fevrier", "Mars", "Avril",
        "Mai", "Juin", "Juillet", "Aout",
        "Septembre", "Octobre", "Novembre", "Decembre"
    };
    for (int i = 0; i < 12; i++) {
        printf("%s : %d reservation(s)\n",
               noms_mois[i], compteur[i]);
    }
}
 
typedef struct Noeud {
    char nom_salle[50];
    int occurrences;
    struct Noeud *gauche;
    struct Noeud *droite;
} Noeud;
 
Noeud* inserer(Noeud *racine, char nom[]) {
    if (racine == NULL) {
        Noeud *nouveau = malloc(sizeof(Noeud));
        strcpy(nouveau->nom_salle, nom);
        nouveau->occurrences = 1;
        nouveau->gauche = NULL;
        nouveau->droite = NULL;
        return nouveau;
    }
    int comparaison = strcmp(nom, racine->nom_salle);
    if (comparaison == 0) {
        racine->occurrences++;
    }
    else if (comparaison < 0) {
        racine->gauche = inserer(racine->gauche, nom);
    }
    else {
        racine->droite = inserer(racine->droite, nom);
    }
    return racine;
}
 
int trouver_max(Noeud *racine) {
 
    if (racine == NULL) {
        return 0;
    }
    int max = racine->occurrences;
    int max_gauche = trouver_max(racine->gauche);
    int max_droite = trouver_max(racine->droite);
    if (max_gauche > max) {
        max = max_gauche;
    }
    if (max_droite > max) {
        max = max_droite;
    }
    return max;
}
 
void afficher_plus_populaires(Noeud *racine, int max) {
    if (racine == NULL) {
        return;
    }
    if (racine->occurrences == max) {
        printf("%s : %d reservation(s)\n",
               racine->nom_salle, racine->occurrences);
    }
    afficher_plus_populaires(racine->gauche, max);
    afficher_plus_populaires(racine->droite, max);
}
 
void liberer_arbre(Noeud *racine) {
    if (racine == NULL) {
        return;
    }
    liberer_arbre(racine->gauche);
    liberer_arbre(racine->droite);
    free(racine);
}
 
void afficher_salle_plus_populaire(Reservation reservations[], int n) {
    Noeud *racine = NULL;
    for (int i = 0; i < n; i++) {
        if (strcmp(reservations[i].statut, "Annulee") != 0) {
            racine = inserer(racine, reservations[i].salle);
        }
    }
    if (racine == NULL) {
        printf("Aucune reservation enregistree.\n");
        return;
    }
    int max = trouver_max(racine);
    printf("\n===== SALLES LES PLUS POPULAIRES =====\n");
    afficher_plus_populaires(racine, max);
    liberer_arbre(racine);
}
 
Reservation saisir_reservation(Salle salles[], int m, int id) {
    Reservation r;
    int choix;
    r.id = id;
    strcpy(r.statut, "Confirmee");
    printf("Nom du client (sans espace) : ");
    scanf("%59s", r.nom_client);
    afficher_salle(salles, m);
    do {
        printf("\nNumero de la salle : ");
        choix = lire_nombre();
    } while (choix < 1 || choix > m);
    strcpy(r.salle, salles[choix - 1].nom);
    do {
        printf("Date (JJ/MM/AAAA) : ");
        scanf("%59s", r.date);
    } while (date_valide(r.date) == 0);
    do {
        printf("Heure de debut (HH:MM) : ");
        scanf("%59s", r.heure_debut);
    } while (heure_valide(r.heure_debut) == 0);
    do {
        printf("Heure de fin (HH:MM) : ");
        scanf("%59s", r.heure_fin);
    } while (heure_valide(r.heure_fin) == 0 || convertir_minutes(r.heure_fin) <= convertir_minutes(r.heure_debut));
    do {
        printf("Nombre de personnes : ");
        r.nombre_personnes = lire_nombre();
    } while (r.nombre_personnes <= 0);
    r.tarif = 0;
    return r;
}
int main() {
    printf("Bienvenue dans notre projet !\n");
    printf("Gestion des reservations de salles.\n");
    Salle salles[10];
    int m = charger_tarifs(salles, 10);
    if (m == 0) {
        salles[0] = (Salle) {"Salle A", 20, 40, "Projecteur, Tableau"};
        salles[1] = (Salle) {"Salle B", 8, 25, "Ecran"};
        m = 2;
        sauvegarder_tarifs(salles, m);
    }
    Reservation reservations[100];
    int n = charger_reservations(reservations, 100);
    int choix;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Nouvelle reservation\n");
        printf("2. Afficher les reservations\n");
        printf("3. Annuler une reservation\n");
        printf("4. Ajouter une salle\n");
        printf("5. Afficher les salles\n");
        printf("6. Ajouter un equipement a une salle\n");
        printf("7. Statistiques\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        choix = lire_nombre();
        if (choix == 1) {
            Reservation r = saisir_reservation(salles, m, n + 1);
            ajouter_reservation(reservations, &n, r, salles, m);
        }
        else if (choix == 2) {
            afficher_reservation(reservations, n);
        }
         else if (choix == 3) {
            annuler_reservation(reservations, n);
        }
        else if (choix == 4) {
            Salle s=saisir_salle();
            ajouter_salle(salles,&m,s);
        }
        else if (choix == 5) {
            afficher_salle(salles, m);
        }
        else if (choix == 6) {
            ajouter_equipement(salles, m);
        }
        else if (choix == 7) {
            printf("\n===== STATISTIQUES =====\n");
            afficher_chiffre_affaires_par_salle(reservations, n, salles, m);
            printf("\nCout total des reservations : %.2f DT\n",calculer_cout_total(reservations, n));
            printf("\n");
            compter_reservations_par_mois(reservations, n);
            afficher_salle_plus_populaire(reservations, n);
        }
        else if (choix != 0) {
            printf("Choix invalide.\n");
        }
    } while (choix != 0);
    printf("Au revoir !\n");
    return 0;
}