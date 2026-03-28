#include<stdio.h>
#include <stdlib.h>
#include<string.h>
#include <time.h>

#define MAX_OUVRAGES 100

typedef struct {
    char studentNumber[10];
    char lastName[30];
    char firstName[30];
    char field[50];
    int enrollmentYear;
} Student;

typedef struct {
    char numero[100];
    char titre[100];
    char auteur[100];
    int anneeEdition;
    char specialite[100];
} Ouvrage;

typedef struct {
    char numeroPret[10];
    char studentNumber[10];
    char DATE[10];
    char RETURN_DATE[10];
}Pret;

Student students[100];
int studentCount = 0;
Pret prets[100];
int nbPrets = 0;
Ouvrage ouvrages[MAX_OUVRAGES];
int nbOuvrages = 0;



void ajouter() {
        if (studentCount >= 100) {
            printf("Nombre maximum d'etudiants atteint.\n");
            return;
        }

        Student newStudent;
        printf("Entrez le numero de l'etudiant : ");
        fgets(newStudent.studentNumber,10, stdin);
        newStudent.studentNumber[strcspn(newStudent.studentNumber, "\n")] = 0;

        for (int j = 0; j < studentCount; j++) {
            if (strcmp(students[j].studentNumber, newStudent.studentNumber) == 0) {
                printf("Un etudiant avec ce numero existe déjà.\n");
                return;
            }
        }

        printf("Entrez le nom de l'etudiant : ");
        fgets(newStudent.lastName, 30, stdin);
        newStudent.lastName[strcspn(newStudent.lastName, "\n")] = 0;

        printf("Entrez le prenom de l'etudiant : ");
        fgets(newStudent.firstName, 30, stdin);
        newStudent.firstName[strcspn(newStudent.firstName, "\n")] = 0;

        printf("Entrez la filiere de l'etudiant : ");
        fgets(newStudent.field, 50, stdin);
        newStudent.field[strcspn(newStudent.field, "\n")] = 0;

        printf("Entrez l'annee d'inscription de l'etudiant : ");
        scanf("%d", &newStudent.enrollmentYear);
        getchar();

        students[studentCount++] = newStudent;
        printf("L'etudiant a ete ajoute avec succes !\n");
    }

void modifier() {
    char studentNumber[10];
    printf("Entrez le numero de l'etudiant à modifier : ");
    fgets(studentNumber,10, stdin);
    studentNumber[strcspn(studentNumber, "\n")] = 0;

    int index = -1;
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].studentNumber, studentNumber) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Aucun etudiant trouve avec ce numero.\n");
        return;
    }

    printf("Entrez le nouveau nom de l'etudiant : ");
    fgets(students[index].lastName,30, stdin);
    students[index].lastName[strcspn(students[index].lastName, "\n")] = 0;

    printf("Entrez le nouveau prenom de l'etudiant : ");
    fgets(students[index].firstName, 30, stdin);
    students[index].firstName[strcspn(students[index].firstName, "\n")] = 0;

    printf("Entrez la nouvelle filiere de l'etudiant : ");
    fgets(students[index].field, 50, stdin);
    students[index].field[strcspn(students[index].field, "\n")] = 0;

    printf("Entrez la nouvelle annee d'inscription de l'etudiant : ");
    scanf("%d", &students[index].enrollmentYear);
    getchar();
    printf("L'etudiant a ete modifie avec succes !\n");
}

void supprimer() {
    char studentNumber[10];
    printf("Entrez le numero de l'etudiant a supprimer : ");
    fgets(studentNumber, 10, stdin);
    studentNumber[strcspn(studentNumber, "\n")] = 0;

    int index = -1;
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].studentNumber, studentNumber) == 0) {
            index = i;
            break;
        }
    }
    if (index != -1) {
        for (int i = index; i < studentCount - 1; i++) {
            students[i] = students[i + 1];
        }
        studentCount--;
        printf("L'etudiant a été supprime avec succes !\n");
    } else {
        printf("Aucun etudiant trouvé avec ce numero.\n");
    }
}

void consulter() {
    printf("\n--- Liste des etudiants ---\n");
    for (int i = 0; i < studentCount; i++) {
        printf("Numero: %s, Nom: %s, Prenom: %s, Filiere: %s, Annee: %d\n",
                students[i].studentNumber,
                students[i].lastName,
                students[i].firstName,
                students[i].field,
                students[i].enrollmentYear);
    }
}


int RechercherOuvrage(char numero[]) {
    for (int i = 0; i < nbOuvrages; i++) {
        if (strcmp(ouvrages[i].numero, numero) == 0) {
            return i;
        }
    }
    return -1;
}

void AjouterOuvrage() {
    if (nbOuvrages >= MAX_OUVRAGES) {
        printf("Erreur : La bibliotheque est pleine.\n");
        return;
    }

    Ouvrage nouveau;
    printf("Numero de l ouvrage : ");
    scanf("%s", nouveau.numero);

    if (RechercherOuvrage(nouveau.numero) != -1) {
        printf("Erreur : Un ouvrage avec ce numero existe deja !\n");
        return;
    }

    printf("Titre : ");
    scanf(" %[^\n]", nouveau.titre);
    printf("Auteur : ");
    scanf(" %[^\n]", nouveau.auteur);
    printf("Annee d edition : ");
    scanf("%d", &nouveau.anneeEdition);
    printf("Specialite : ");
    scanf(" %[^\n]", nouveau.specialite);

    ouvrages[nbOuvrages] = nouveau;
    nbOuvrages++;
    printf(">> Ouvrage ajoute avec succes !\n");
}

void ModifierOuvrage() {
    char numero[20];
    printf("Numero de l ouvrage a modifier : ");
    scanf("%s", numero);

    int index = RechercherOuvrage(numero);
    if (index == -1) {
        printf("Erreur : Aucun ouvrage trouve avec ce numero.\n");
        return;
    }

    printf("Nouveau titre (laisser vide pour conserver) : ");
    scanf(" %[^\n]", ouvrages[index].titre);
    printf("Nouvel auteur : ");
    scanf(" %[^\n]", ouvrages[index].auteur);
    printf("Nouvelle annee d edition : ");
    scanf("%d", &ouvrages[index].anneeEdition);
    printf("Nouvelle specialite : ");
    scanf(" %[^\n]", ouvrages[index].specialite);

    printf(">> Ouvrage modifie avec succes !\n");
}

void SupprimerOuvrage() {
    char numero[100];
    printf("Numero de l ouvrage a supprimer : ");
    scanf("%s", numero);

    int index = RechercherOuvrage(numero);
    if (index == -1) {
        printf("Erreur : Aucun ouvrage trouve avec ce numero.\n");
        return;
    }

    for (int i = index; i < nbOuvrages - 1; i++) {
        ouvrages[i] = ouvrages[i + 1];
    }
    nbOuvrages--;
    printf(">> Ouvrage supprime avec succes !\n");
}

void ConsulterOuvrages() {
    if (nbOuvrages == 0) {
        printf("Aucun ouvrage disponible.\n");
        return;
    }

    printf("\n--- Liste des Ouvrages ---\n");
    for (int i = 0; i < nbOuvrages; i++) {
        printf("Numero : %s\n", ouvrages[i].numero);
        printf("Titre : %s\n", ouvrages[i].titre);
        printf("Auteur : %s\n", ouvrages[i].auteur);
        printf("Annee d edition : %d\n", ouvrages[i].anneeEdition);
        printf("Specialite : %s\n", ouvrages[i].specialite);
        printf("--------------------------\n");
    }
}

int Gestion_etudiants() {
    int choice;
    do {
        printf("\n---bienvenue a Gestion des etudiants ---\n");
        printf("1. Ajouter un etudiant\n");
        printf("2. Modifier un etudiant\n");
        printf("3. Supprimer un etudiant\n");
        printf("4. Consulter les etudiants\n");
        printf("5. Quitter\n");
        printf("Choisissez une option : ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: ajouter(); break;
            case 2: modifier(); break;
            case 3: supprimer(); break;
            case 4: consulter(); break;
        }
    } while (choice != 5);

    return 0;
}

int Gestion_Ouvrages(){
    Ouvrage ouvrages[100];
    int nbOuvrages = 0;
    int choix;

    do {
        printf("\n--- MENU GESTION DES OUVRAGES ---\n");
        printf("1. Ajouter un ouvrage\n");
        printf("2. Modifier un ouvrage\n");
        printf("3. Supprimer un ouvrage\n");
        printf("4. Consulter les ouvrages\n");
        printf("5. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                AjouterOuvrage(ouvrages, &nbOuvrages);
                break;
            case 2:
                ModifierOuvrage(ouvrages, nbOuvrages);
                break;
            case 3:
                SupprimerOuvrage(ouvrages, &nbOuvrages);
                break;
            case 4:
                ConsulterOuvrages(ouvrages, nbOuvrages);
                break;
            case 5:
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide. Veuillez reessayer.\n");
        }
    } while (choix != 5);

    return 0;
}

void EnregistrerPret(){
    if (nbPrets >= 100) {
            printf("Nombre maximum de pret est atteint.\n");
            return;
        }

        Pret nouveauPret;
        getchar();
        printf("Entrez le numero de l'ouvrage pour confirmer : ");
        fgets(nouveauPret.numeroPret,100, stdin);
        nouveauPret.numeroPret[strcspn(nouveauPret.numeroPret, "\n")] = 0;

        for (int j = 0; j < nbPrets; j++) {
            if (strcmp(prets[j].numeroPret, nouveauPret.numeroPret) == 0) {
                printf("Cet ouvrage est deja prete.\n");
                return;
            }
        }
        time_t t = time(NULL);
        struct tm tm = *localtime(&t);
        sprintf(nouveauPret.DATE, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);

        tm.tm_mday += 14;
        mktime(&tm);
        sprintf(nouveauPret.RETURN_DATE, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);


        prets[nbPrets++] = nouveauPret;
        printf("L ouvrage a ete empreinte avec succes !\n");
}

void VerifierPret(){
    Pret nouveauPret;
    char nbrOuvrage[10];
    printf("Verification de disponibilite!\n");
    getchar();
    printf("Taper votre numero d etudiant : ");
    fgets(nouveauPret.studentNumber, 10, stdin);
    nouveauPret.studentNumber[strcspn(nouveauPret.studentNumber, "\n")] = 0;
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].studentNumber, nouveauPret.studentNumber) == 0) {
            printf("Cet etudiant exist!");
            printf("\nTaper votre numero d ouvrage : ");
            scanf("%s", &nbrOuvrage);
            int ouvrage = 0;
            for (int k = 0; k < nbOuvrages; k++) {
                if (strcmp(ouvrages[k].numero, nbrOuvrage) == 0) {
                    ouvrage = 1;
                    printf("Cet ouvrage exist!\n");
                    EnregistrerPret();
                    return;
                }
            }
            if (!ouvrage) {
                printf("Cet ouvrage n'existe pas\n");
            }
        }
        else {
            printf("Cet etudiant n existe pas\n");
            break;
        }
    }


}

void RetournerPret() {
    char nbrOuvrage[10];
    getchar();
    printf("Entrez le numero de l'ouvrage a retourner : ");
    fgets(nbrOuvrage, 100, stdin);
    nbrOuvrage[strcspn(nbrOuvrage, "\n")] = 0;

    int index = -1;
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    char currentDate[11];
    sprintf(currentDate, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);

    for (int i = 0; i < nbPrets; i++) {
        if (strcmp(prets[i].numeroPret, nbrOuvrage) == 0) {
            index = i;
            if (strcmp(currentDate, prets[i].RETURN_DATE) > 0) {
                printf("L'ouvrage est en retard ! Date limite : %s\n", prets[i].RETURN_DATE);
            }
            break;
        }
    }
    if (index != -1) {
        for (int i = index; i < nbPrets - 1; i++) {
            prets[i] = prets[i + 1];
        }
        nbPrets--;
        printf("L ouvrage a ete rendu avec succes !\n");
    }
    else {
        printf("Aucun Ouvrage prete trouve avec ce numero.\n");
    }
}

void Gestion_Prets() {
    int choix;
    do{
        printf("\n--- MENU GESTION DES PRETS ---\n");
        printf("1. Enregistrer un pret\n");
        printf("2. Retourner un ouvrage\n");
        printf("3. Quitter\n");
        printf("Votre choix est : ");
        scanf("%d", &choix);
        switch (choix){
            case 1: VerifierPret(); break;
            case 2: RetournerPret(); break;
            case 3: break;
            default: printf("Choix invalide!\n");

        }
    }while (choix!=3);
}

void numero(){
    char num[10];
    if(studentCount!=0){
        printf("donnez le numero d'etudiant: ");
        fgets(num,10,stdin);
        for(int i=0;i<studentCount;i++){
            if(strcmp(students[i].studentNumber,num)==0){
                printf("le nom:%s\n",students[i].lastName);
                printf("le prenom:%s\n",students[i].firstName);
                printf("la filiere:%s\n",students[i].field);
                printf("l'annee d'inscription:%d\n",students[i].enrollmentYear);
           }
       }
    }else{
        printf("il n'y pas un etudiant\n");
    }
}

void titre(){
    char title[100];
    if(nbOuvrages !=0){
        printf("donnez le titre d'ouvrage:");
        fgets(title,100,stdin);
        for(int i=0;i<nbOuvrages;i++){
            if(strcmp(ouvrages[i].titre,title)==0){
                printf("Numero d'ouvrage:%s\n",ouvrages[i].numero);
                printf("Titre :%s\n",ouvrages[i].titre);
                printf("Auteur :%s\n",ouvrages[i].auteur);
                printf("Annee d'edition :%d\n",ouvrages[i].anneeEdition);
                printf("Spécialite :%s\n",ouvrages[i].specialite);
            }
        }
    }
    else{
        printf("il n'y pas d'ouvrage\n");
    }
}

void specialite(){
    char sp[100];
    if(nbOuvrages !=0){
        printf("donnez le titre d'ouvrage:");
        fgets(sp,100,stdin);
        for(int i=0;i<nbOuvrages;i++){
            if(strcmp(ouvrages[i].specialite,sp)==0){
                printf("Numero d'ouvrage:%s\n",ouvrages[i].numero);
                printf("Titre :%s\n",ouvrages[i].titre);
                printf("Auteur :%s\n",ouvrages[i].auteur);
                printf("Annee d'edition :%d\n",ouvrages[i].anneeEdition);
                printf("Specialite :%s\n",ouvrages[i].specialite);
            }
        }
    }
    else{
        printf("il n'y pas d'ouvrage\n");
    }


}

void Recherche(){
    int choix;
    printf("--- bienvenue au recherche ---\n");
    printf("vous voulez Rechercher :\nI. 1. Un etudiant par numero\nII. Un ouvrage par:\n   2. titre\n   3. specialite\nEntrez votre choix :");
    scanf("%d",&choix);
    switch(choix){
    case 1:
        numero();
        break;
    case 2:
        titre();
        break;
    case 3:
        specialite();
        break;
    default:
        printf("donnez un nombre entre 1 et3 \n");
    }
}

void PretEnCours(){
    if (nbPrets == 0){
        printf("Aucun livre n est prete\n");
    }
    for (int i=0; i<nbPrets; i++){
        int k = atoi(prets[i].studentNumber);
        printf("--- Prets en cours ---");
        printf("\nPret numero : %d", (i+1));
        printf("\nEtudiant : %s %s", students[k].lastName, students[k].firstName);
        printf("\nOuvrage : %s", ouvrages[i].titre);
        printf("\nDate de pret : %.10s", prets[i].DATE);
        printf("\nDate de retour : %.10s", prets[i].RETURN_DATE);
        printf("\n-------------------------\n");
    }
}

int compareDates(char *DATE, char *RETURN_DATE) {
    int month1, day1, year1, month2, day2, year2;
    sscanf(DATE, "%d/%d/%d", &month1, &day1, &year1);
    sscanf(RETURN_DATE, "%d/%d/%d", &month2, &day2, &year2);

    if (year1 > year2) return 1;
    if (year1 < year2) return -1;
    if (month1 > month2) return 1;
    if (month1 < month2) return -1;
    if (day1 > day2) return 1;
    if (day1 < day2) return -1;

    return 0;
}

void Retards(Pret prets[]){
    for (int i = 0; i < nbPrets; i++) {
        int result = compareDates(prets[i].DATE, prets[i].RETURN_DATE);
        int k = atoi(prets[i].studentNumber);
        if (result < 0) {
            printf("--- Prets en cours ---\n");
            printf("Pret numero : %d\n", i++);
            printf("Etudiant : %s %s\n", students[k].lastName, students[k].firstName);
            printf("Ouvrage : %s\n", ouvrages[i].titre);
            printf("Date de pret : %.10s\n", prets[i].DATE[i]);
            printf("Date de retour : %.10s\n", prets[i].RETURN_DATE[i]);
            printf("CE LIVRE EST EN RETARDS!\n");
            printf("-------------------------\n");
        }
        else {
            printf("Ouvrage numero %d est pas en retards!\n", i++);
        }
    }
}

void Generation_Etat(){
    int choix;
    printf("--- Generation des Etats ---\n1. Liste des livres empruntes\n2. Liste des retards\n3. Quitter");
    printf("\nVotre choix est : ");
    scanf("%d", &choix);
    switch (choix){
        case 1 : PretEnCours(); break;
        case 2 : Retards(prets); break;
        case 3 : return;
        default : printf("Ce nombre est incorrect!");
    }
}


void main(){
int choix;
    while (1){
    printf("--- MENU PRINCIPAL ---\n1. Gestion des etudiants\n2. Gestion des ouvrages\n3. Gestion des prets\n4. Recherches\n5. Generation d etats\n6. Quitter");
    printf("\nVotre choix est : ");
    scanf("%d", &choix);
    switch (choix){
        case 1: Gestion_etudiants(); break;
        case 2: Gestion_Ouvrages(); break;
        case 3: Gestion_Prets(); break;
        case 4: Recherche(); break;
        case 5: Generation_Etat(); break;
        case 6: return;
    }
    }
quitter : ;

}

