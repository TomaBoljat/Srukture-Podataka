#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct Cvor {
    int vrijednost;
    struct Cvor* lijevo;
    struct Cvor* desno;
} Cvor;

typedef struct RedCvor {
    Cvor* cvorStabla;
    struct RedCvor* next;
} RedCvor;

typedef struct Red {
    RedCvor* front;
    RedCvor* rear;
} Red;

void ocistiBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void inicijalizirajRed(Red* red) {
    red->front = NULL;
    red->rear = NULL;
}

int dodajURed(Red* red, Cvor* cvorStabla) {
    RedCvor* novi = (RedCvor*)malloc(sizeof(RedCvor));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije za red.\n");
        return -1;
    }

    novi->cvorStabla = cvorStabla;
    novi->next = NULL;

    if (red->rear == NULL) {
        red->front = novi;
        red->rear = novi;
    }
    else {
        red->rear->next = novi;
        red->rear = novi;
    }

    return 0;
}

Cvor* izbaciIzReda(Red* red) {
    if (red->front == NULL) {
        return NULL;
    }

    RedCvor* temp = red->front;
    Cvor* cvor = temp->cvorStabla;
    red->front = red->front->next;

    if (red->front == NULL) {
        red->rear = NULL;
    }

    free(temp);
    return cvor;
}

void oslobodiRed(Red* red) {
    while (red->front != NULL) {
        izbaciIzReda(red);
    }
}

Cvor* stvoriCvor(int vrijednost) {
    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije za cvor.\n");
        return NULL;
    }

    novi->vrijednost = vrijednost;
    novi->lijevo = NULL;
    novi->desno = NULL;
    return novi;
}

Cvor* umetniElement(Cvor* root, int vrijednost) {
    if (root == NULL) {
        return stvoriCvor(vrijednost);
    }

    if (vrijednost < root->vrijednost) {
        root->lijevo = umetniElement(root->lijevo, vrijednost);
    }
    else if (vrijednost > root->vrijednost) {
        root->desno = umetniElement(root->desno, vrijednost);
    }
    else {
        printf("Element %d vec postoji u stablu.\n", vrijednost);
    }

    return root;
}

Cvor* pronadiElement(Cvor* root, int vrijednost) {
    if (root == NULL || root->vrijednost == vrijednost) {
        return root;
    }

    if (vrijednost < root->vrijednost) {
        return pronadiElement(root->lijevo, vrijednost);
    }

    return pronadiElement(root->desno, vrijednost);
}

Cvor* pronadiNajmanji(Cvor* root) {
    Cvor* curr = root;
    while (curr != NULL && curr->lijevo != NULL) {
        curr = curr->lijevo;
    }
    return curr;
}

Cvor* obrisiElement(Cvor* root, int vrijednost) {
    if (root == NULL) {
        return NULL;
    }

    if (vrijednost < root->vrijednost) {
        root->lijevo = obrisiElement(root->lijevo, vrijednost);
    }
    else if (vrijednost > root->vrijednost) {
        root->desno = obrisiElement(root->desno, vrijednost);
    }
    else {
        if (root->lijevo == NULL) {
            Cvor* temp = root->desno;
            free(root);
            return temp;
        }
        else if (root->desno == NULL) {
            Cvor* temp = root->lijevo;
            free(root);
            return temp;
        }

        Cvor* temp = pronadiNajmanji(root->desno);
        root->vrijednost = temp->vrijednost;
        root->desno = obrisiElement(root->desno, temp->vrijednost);
    }

    return root;
}

void ispisiInorder(Cvor* root) {
    if (root == NULL) {
        return;
    }
    ispisiInorder(root->lijevo);
    printf("%d ", root->vrijednost);
    ispisiInorder(root->desno);
}

void ispisiPreorder(Cvor* root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->vrijednost);
    ispisiPreorder(root->lijevo);
    ispisiPreorder(root->desno);
}

void ispisiPostorder(Cvor* root) {
    if (root == NULL) {
        return;
    }
    ispisiPostorder(root->lijevo);
    ispisiPostorder(root->desno);
    printf("%d ", root->vrijednost);
}

void ispisiLevelOrder(Cvor* root) {
    if (root == NULL) {
        return;
    }

    Red red;
    inicijalizirajRed(&red);

    if (dodajURed(&red, root) != 0) {
        return;
    }

    while (red.front != NULL) {
        Cvor* trenutni = izbaciIzReda(&red);
        printf("%d ", trenutni->vrijednost);

        if (trenutni->lijevo != NULL) {
            if (dodajURed(&red, trenutni->lijevo) != 0) {
                oslobodiRed(&red);
                return;
            }
        }
        if (trenutni->desno != NULL) {
            if (dodajURed(&red, trenutni->desno) != 0) {
                oslobodiRed(&red);
                return;
            }
        }
    }
}

void oslobodiStablo(Cvor* root) {
    if (root == NULL) {
        return;
    }
    oslobodiStablo(root->lijevo);
    oslobodiStablo(root->desno);
    free(root);
}

int main(void) {
    Cvor* root = NULL;
    int izbor = 0;
    int vrijednost = 0;

    do {
        printf("\n--- BINARNO STABLO PRETRAZIVANJA ---\n");
        printf("1 - Unos novog elementa\n");
        printf("2 - Ispis (Inorder)\n");
        printf("3 - Ispis (Preorder)\n");
        printf("4 - Ispis (Postorder)\n");
        printf("5 - Ispis (Level order)\n");
        printf("6 - Pronalazenje elementa\n");
        printf("7 - Brisanje elementa\n");
        printf("8 - Izlaz\n");
        printf("Izbor: ");

        if (scanf("%d", &izbor) != 1) {
            ocistiBuffer();
            printf("Neispravan unos.\n");
            continue;
        }

        switch (izbor) {
            case 1:
                printf("Unesite cijeli broj: ");
                if (scanf("%d", &vrijednost) == 1) {
                    root = umetniElement(root, vrijednost);
                }
                else {
                    ocistiBuffer();
                    printf("Neispravan unos broja.\n");
                }
                break;

            case 2:
                if (root == NULL) {
                    printf("Stablo je prazno.\n");
                }
                else {
                    printf("Inorder: ");
                    ispisiInorder(root);
                    printf("\n");
                }
                break;

            case 3:
                if (root == NULL) {
                    printf("Stablo je prazno.\n");
                }
                else {
                    printf("Preorder: ");
                    ispisiPreorder(root);
                    printf("\n");
                }
                break;

            case 4:
                if (root == NULL) {
                    printf("Stablo je prazno.\n");
                }
                else {
                    printf("Postorder: ");
                    ispisiPostorder(root);
                    printf("\n");
                }
                break;

            case 5:
                if (root == NULL) {
                    printf("Stablo je prazno.\n");
                }
                else {
                    printf("Level order: ");
                    ispisiLevelOrder(root);
                    printf("\n");
                }
                break;

            case 6:
                printf("Unesite element koji trazite: ");
                if (scanf("%d", &vrijednost) == 1) {
                    if (pronadiElement(root, vrijednost) != NULL) {
                        printf("Element %d je pronaden u stablu.\n", vrijednost);
                    }
                    else {
                        printf("Element %d nije pronaden u stablu.\n", vrijednost);
                    }
                }
                else {
                    ocistiBuffer();
                    printf("Neispravan unos broja.\n");
                }
                break;

            case 7:
                if (root == NULL) {
                    printf("Stablo je prazno.\n");
                    break;
                }
                printf("Unesite element za brisanje: ");
                if (scanf("%d", &vrijednost) == 1) {
                    if (pronadiElement(root, vrijednost) == NULL) {
                        printf("Element %d ne postoji u stablu.\n", vrijednost);
                    }
                    else {
                        root = obrisiElement(root, vrijednost);
                        printf("Element %d je uspjesno obrisan.\n", vrijednost);
                    }
                }
                else {
                    ocistiBuffer();
                    printf("Neispravan unos broja.\n");
                }
                break;

            case 8:
                break;

            default:
                printf("Nepoznata opcija.\n");
                break;
        }
    } while (izbor != 8);

    oslobodiStablo(root);
    return 0;
}