#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 64

typedef struct Direktorij {
    char naziv[MAX_NAME];
    struct Direktorij* poddirHead;
    struct Direktorij* next;
} Direktorij;

typedef struct Stog {
    Direktorij* dir;
    struct Stog* next;
} Stog;

Direktorij* stvoriDirektorij(char* naziv) {
    Direktorij* novi = (Direktorij*)malloc(sizeof(Direktorij));
    if (novi == NULL) {
        perror("Greska pri alokaciji memorije za direktorij");
        return NULL;
    }

    strncpy(novi->naziv, naziv, MAX_NAME - 1);
    novi->naziv[MAX_NAME - 1] = '\0';
    novi->poddirHead = NULL;
    novi->next = NULL;
    return novi;
}

Direktorij* pronadiPoddirektorij(Direktorij* trenutni, char* naziv) {
    Direktorij* curr = trenutni->poddirHead;
    while (curr != NULL) {
        if (strcmp(curr->naziv, naziv) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

int staviNaStog(Stog* stogHead, Direktorij* dir) {
    Stog* novi = (Stog*)malloc(sizeof(Stog));
    if (novi == NULL) {
        perror("Greska pri alokaciji memorije za stog");
        return -1;
    }

    novi->dir = dir;
    novi->next = stogHead->next;
    stogHead->next = novi;
    return 0;
}

Direktorij* skiniSaStoga(Stog* stogHead) {
    if (stogHead->next == NULL) {
        return NULL;
    }

    Stog* temp = stogHead->next;
    Direktorij* dir = temp->dir;
    stogHead->next = temp->next;
    free(temp);
    return dir;
}

void oslobodiDirektorij(Direktorij* dir) {
    if (dir == NULL) {
        return;
    }

    Direktorij* curr = dir->poddirHead;
    while (curr != NULL) {
        Direktorij* temp = curr;
        curr = curr->next;
        oslobodiDirektorij(temp);
    }

    free(dir);
}

int napraviDirektorij(Direktorij* trenutni, char* naziv) {
    if (pronadiPoddirektorij(trenutni, naziv) != NULL) {
        printf("Direktorij \"%s\" vec postoji.\n", naziv);
        return -1;
    }

    Direktorij* novi = stvoriDirektorij(naziv);
    if (novi == NULL) {
        return -1;
    }

    novi->next = trenutni->poddirHead;
    trenutni->poddirHead = novi;
    return 0;
}

int udiUDirektorij(Direktorij** trenutni, Stog* stogHead, char* naziv) {
    Direktorij* trazeni = pronadiPoddirektorij(*trenutni, naziv);
    if (trazeni == NULL) {
        printf("Direktorij \"%s\" ne postoji.\n", naziv);
        return -1;
    }

    if (staviNaStog(stogHead, *trenutni) != 0) {
        return -1;
    }

    *trenutni = trazeni;
    return 0;
}

int vratiSeNazad(Direktorij** trenutni, Stog* stogHead) {
    Direktorij* roditelj = skiniSaStoga(stogHead);
    if (roditelj == NULL) {
        printf("Vec ste u korijenskom direktoriju.\n");
        return -1;
    }

    *trenutni = roditelj;
    return 0;
}

void ispisiDirektorij(Direktorij* trenutni) {
    Direktorij* d = trenutni->poddirHead;
    printf("Sadrzaj direktorija (%s):\n", trenutni->naziv);

    if (d == NULL) {
        printf("  - (prazno)\n");
        return;
    }

    while (d != NULL) {
        printf("  - <DIR> %s\n", d->naziv);
        d = d->next;
    }
}

void oslobodiMemoriju(Direktorij* root, Stog* stogHead) {
    while (stogHead->next != NULL) {
        skiniSaStoga(stogHead);
    }
    oslobodiDirektorij(root);
}

int main(void) {
    Direktorij* root = stvoriDirektorij("C:");
    if (root == NULL) {
        return 1;
    }

    Direktorij* trenutni = root;
    Stog stogHead = { NULL, NULL };

    int izbor = 0;
    char naziv[MAX_NAME];

    do {
        printf("\n%s>\n", trenutni->naziv);
        printf("1 - md\n2 - cd dir\n3 - cd..\n4 - dir\n5 - izlaz\nIzbor: ");

        if (scanf("%d", &izbor) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            printf("Neispravan unos.\n");
            continue;
        }

        switch (izbor) {
            case 1:
                printf("Unesite naziv direktorija: ");
                if (scanf(" %63[^\n]", naziv) == 1) {
                    napraviDirektorij(trenutni, naziv);
                }
                break;
            case 2:
                printf("Unesite naziv poddirektorija: ");
                if (scanf(" %63[^\n]", naziv) == 1) {
                    udiUDirektorij(&trenutni, &stogHead, naziv);
                }
                break;
            case 3:
                vratiSeNazad(&trenutni, &stogHead);
                break;
            case 4:
                ispisiDirektorij(trenutni);
                break;
            case 5:
                break;
            default:
                printf("Nepoznata opcija.\n");
                break;
        }
    } while (izbor != 5);

    oslobodiMemoriju(root, &stogHead);
    return 0;
}