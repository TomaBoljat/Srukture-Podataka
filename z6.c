#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256
#define MAX_NAME 64
#define DATE_LEN 11

typedef struct Artikl {
    char naziv[MAX_NAME];
    int kolicina;
    double cijena;
    struct Artikl* next;
} Artikl;

typedef struct Racun {
    char datum[DATE_LEN];
    Artikl artikliHead;
    struct Racun* next;
} Racun;

Artikl* stvoriArtikl(const char* naziv, int kolicina, double cijena) {
    Artikl* novi = (Artikl*)malloc(sizeof(Artikl));
    if (novi == NULL) {
        perror("Greska pri alokaciji memorije za artikl");
        return NULL;
    }

    strncpy(novi->naziv, naziv, MAX_NAME - 1);
    novi->naziv[MAX_NAME - 1] = '\0';
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->next = NULL;

    return novi;
}

void umetniArtiklSortirano(Artikl* head, Artikl* novi) {
    Artikl* curr = head;
    while (curr->next != NULL && strcmp(curr->next->naziv, novi->naziv) < 0) {
        curr = curr->next;
    }
    novi->next = curr->next;
    curr->next = novi;
}

Racun* stvoriRacun(const char* datum) {
    Racun* novi = (Racun*)malloc(sizeof(Racun));
    if (novi == NULL) {
        perror("Greska pri alokaciji memorije za racun");
        return NULL;
    }

    strncpy(novi->datum, datum, DATE_LEN - 1);
    novi->datum[DATE_LEN - 1] = '\0';
    novi->artikliHead.next = NULL;
    novi->next = NULL;

    return novi;
}

void umetniRacunSortirano(Racun* head, Racun* novi) {
    Racun* curr = head;
    while (curr->next != NULL && strcmp(curr->next->datum, novi->datum) < 0) {
        curr = curr->next;
    }
    novi->next = curr->next;
    curr->next = novi;
}

int ucitajPojediniRacun(const char* nazivDatoteke, Racun* racuniHead) {
    FILE* fp = fopen(nazivDatoteke, "r");
    if (fp == NULL) {
        perror("Greska pri otvaranju datoteke pojedinog racuna");
        return -1;
    }

    char datum[DATE_LEN];
    if (fscanf(fp, " %10s", datum) != 1) {
        fclose(fp);
        return -1;
    }

    Racun* noviRacun = stvoriRacun(datum);
    if (noviRacun == NULL) {
        fclose(fp);
        return -1;
    }
    umetniRacunSortirano(racuniHead, noviRacun);

    char naziv[MAX_NAME];
    int kolicina = 0;
    double cijena = 0.0;

    while (fscanf(fp, " %63[^,], %d, %lf", naziv, &kolicina, &cijena) == 3) {
        Artikl* noviArtikl = stvoriArtikl(naziv, kolicina, cijena);
        if (noviArtikl == NULL) {
            fclose(fp);
            return -1;
        }
        umetniArtiklSortirano(&noviRacun->artikliHead, noviArtikl);
    }

    fclose(fp);
    return 0;
}

int ucitajSveRacune(const char* glavnaDatoteka, Racun* racuniHead) {
    FILE* fp = fopen(glavnaDatoteka, "r");
    if (fp == NULL) {
        perror("Greska pri otvaranju racuni.txt");
        return -1;
    }

    char nazivDatoteke[MAX_LINE];
    while (fscanf(fp, " %255s", nazivDatoteke) == 1) {
        if (ucitajPojediniRacun(nazivDatoteke, racuniHead) != 0) {
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    return 0;
}

void ispisiRacune(const Racun* racuniHead) {
    const Racun* r = racuniHead->next;
    while (r != NULL) {
        printf("Racun (%s):\n", r->datum);
        const Artikl* a = r->artikliHead.next;
        while (a != NULL) {
            printf("  - %-25s | kol: %3d | cijena: %6.2f EUR\n",
                   a->naziv, a->kolicina, a->cijena);
            a = a->next;
        }
        printf("\n");
        r = r->next;
    }
}

void pretraziArtiklURazdoblju(const Racun* racuniHead, const char* trazeniArtikl,
                              const char* datumOd, const char* datumDo,
                              int* ukupnaKolicina, double* ukupnoPotroseno) {
    *ukupnaKolicina = 0;
    *ukupnoPotroseno = 0.0;

    const Racun* r = racuniHead->next;

    /* Preskoci racune izdane prije pocetnog datuma */
    while (r != NULL && strcmp(r->datum, datumOd) < 0) {
        r = r->next;
    }

    /* Pretrazuj dok datum racuna ne prede zavrsni datum */
    while (r != NULL && strcmp(r->datum, datumDo) <= 0) {
        const Artikl* a = r->artikliHead.next;
        while (a != NULL) {
            int cmp = strcmp(a->naziv, trazeniArtikl);
            if (cmp == 0) {
                *ukupnaKolicina += a->kolicina;
                *ukupnoPotroseno += a->kolicina * a->cijena;
            } else if (cmp > 0) {
                /* Lista artikala je sortirana abecedno, daljnja pretraga na ovom racunu nije potrebna */
                break;
            }
            a = a->next;
        }
        r = r->next;
    }
}

void oslobodiMemoriju(Racun* racuniHead) {
    Racun* currRacun = racuniHead->next;
    while (currRacun != NULL) {
        Artikl* currArtikl = currRacun->artikliHead.next;
        while (currArtikl != NULL) {
            Artikl* tempArtikl = currArtikl;
            currArtikl = currArtikl->next;
            free(tempArtikl);
        }
        Racun* tempRacun = currRacun;
        currRacun = currRacun->next;
        free(tempRacun);
    }
    racuniHead->next = NULL;
}

int main(void) {
    Racun racuniHead = { .datum = "", .artikliHead = { .next = NULL }, .next = NULL };

    if (ucitajSveRacune("racuni.txt", &racuniHead) != 0) {
        oslobodiMemoriju(&racuniHead);
        return 1;
    }

    ispisiRacune(&racuniHead);

    char trazeniArtikl[MAX_NAME];
    char datumOd[DATE_LEN];
    char datumDo[DATE_LEN];

    printf("Unesite naziv artikla: ");
    if (scanf(" %63[^\n]", trazeniArtikl) != 1) {
        oslobodiMemoriju(&racuniHead);
        return 1;
    }

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    if (scanf(" %10s", datumOd) != 1) {
        oslobodiMemoriju(&racuniHead);
        return 1;
    }

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    if (scanf(" %10s", datumDo) != 1) {
        oslobodiMemoriju(&racuniHead);
        return 1;
    }

    if (strcmp(datumOd, datumDo) > 0) {
        printf("Pocetni datum ne moze biti nakon zavrsnog datuma.\n");
        oslobodiMemoriju(&racuniHead);
        return 1;
    }

    int ukupnaKolicina = 0;
    double ukupnoPotroseno = 0.0;
    pretraziArtiklURazdoblju(&racuniHead, trazeniArtikl, datumOd, datumDo,
                             &ukupnaKolicina, &ukupnoPotroseno);

    printf("\nRezultat za artikl \"%s\" (%s do %s):\n", trazeniArtikl, datumOd, datumDo);
    printf("  - Ukupno kupljena kolicina: %d\n", ukupnaKolicina);
    printf("  - Ukupno potroseni iznos:   %.2f EUR\n", ukupnoPotroseno);

    oslobodiMemoriju(&racuniHead);
    return 0;
}