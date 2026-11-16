#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _Person* Position;

typedef struct _Person {
    char ime[50];
    char prezime[50];
    int godina;
    Position next;
} Person;

Position createPerson(const char* ime, const char* prezime, int godina) {
    Position newP = (Position)malloc(sizeof(Person));
    if (!newP) {
        printf("Greska pri alokaciji memorije.\n");
        return NULL;
    }
    strcpy(newP->ime, ime);
    strcpy(newP->prezime, prezime);
    newP->godina = godina;
    newP->next = NULL;
    return newP;
}

int insertAfterNode(Position p, Position q) {
    if (!p || !q) return -1;
    q->next = p->next;
    p->next = q;
    return 0;
}

int insertBegin(Position head, const char* ime, const char* prezime, int godina) {
    if (!head) return -1;
    Position newP = createPerson(ime, prezime, godina);
    if (!newP) return -1;
    return insertAfterNode(head, newP);
}

int insertEnd(Position head, const char* ime, const char* prezime, int godina) {
    if (!head) return -1;
    Position p = head;
    while (p->next != NULL) {
        p = p->next;
    }
    Position newP = createPerson(ime, prezime, godina);
    if (!newP) return -1;
    return insertAfterNode(p, newP);
}

void printList(Position head) {
    if (!head || !head->next) {
        printf("Lista je prazna.\n");
        return;
    }
    Position q = head->next;
    while (q) {
        printf("%s %s %d\n", q->ime, q->prezime, q->godina);
        q = q->next;
    }
}

Position findBySurname(Position head, const char* prezime) {
    if (!head) return NULL;
    Position q = head->next;
    while (q) {
        if (strcmp(q->prezime, prezime) == 0) {
            return q;
        }
        q = q->next;
    }
    return NULL;
}

Position findPrev(Position head, const char* prezime) {
    if (!head) return NULL;
    Position prev = head;
    Position curr = head->next;
    while (curr && strcmp(curr->prezime, prezime) != 0) {
        prev = curr;
        curr = curr->next;
    }
    if (!curr) return NULL;
    return prev;
}

int deleteBySurname(Position head, const char* prezime) {
    if (!head || !head->next) {
        printf("Lista je prazna.\n");
        return -1;
    }
    Position prev = findPrev(head, prezime);
    if (!prev) {
        printf("Osoba nije pronadena.\n");
        return 0;
    }
    Position curr = prev->next;
    prev->next = curr->next;
    free(curr);
    return 1;
}

int insertAfterSurname(Position head, const char* targetPrezime, const char* ime, const char* prezime, int godina) {
    Position target = findBySurname(head, targetPrezime);
    if (!target) {
        printf("Osoba s prezimenom %s nije pronadena.\n", targetPrezime);
        return -1;
    }
    Position newP = createPerson(ime, prezime, godina);
    if (!newP) return -1;
    return insertAfterNode(target, newP);
}

int insertBeforeSurname(Position head, const char* targetPrezime, const char* ime, const char* prezime, int godina) {
    Position prev = findPrev(head, targetPrezime);
    if (!prev) {
        printf("Osoba s prezimenom %s nije pronadena.\n", targetPrezime);
        return -1;
    }
    Position newP = createPerson(ime, prezime, godina);
    if (!newP) return -1;
    return insertAfterNode(prev, newP);
}

void freeList(Position head) {
    if (!head) return;
    Position curr = head->next;
    while (curr) {
        Position temp = curr;
        curr = curr->next;
        free(temp);
    }
    head->next = NULL;
}

int writeListToFile(Position head, const char* fileName) {
    if (!head || !head->next) {
        printf("Lista je prazna, nema se sto upisati.\n");
        return -1;
    }
    FILE* fp = fopen(fileName, "w");
    if (!fp) {
        printf("Greska pri otvaranju datoteke.\n");
        return -1;
    }
    Position q = head->next;
    while (q) {
        fprintf(fp, "%s %s %d\n", q->ime, q->prezime, q->godina);
        q = q->next;
    }
    fclose(fp);
    return 0;
}

int readListFromFile(Position head, const char* fileName) {
    if (!head) return -1;
    FILE* fp = fopen(fileName, "r");
    if (!fp) {
        printf("Greska pri otvaranju datoteke.\n");
        return -1;
    }

    freeList(head);

    char tempIme[50], tempPrez[50];
    int tempGod, brojac = 0;

    while (fscanf(fp, "%s %s %d", tempIme, tempPrez, &tempGod) == 3) {
        insertEnd(head, tempIme, tempPrez, tempGod);
        brojac++;
    }

    if (brojac == 0) {
        printf("Datoteka je prazna ili neispravno formatirana.\n");
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return 0;
}

int sortList(Position head) {
    if (!head || !head->next) {
        printf("Lista je prazna.\n");
        return -1;
    }

    Position end = NULL;
    while (head->next != end) {
        Position prev = head;
        Position curr = head->next;

        while (curr->next != end) {
            Position nextNode = curr->next;
            int cmpPrez = strcmp(curr->prezime, nextNode->prezime);
            int cmpIme = strcmp(curr->ime, nextNode->ime);

            if (cmpPrez > 0 || (cmpPrez == 0 && cmpIme > 0) || 
               (cmpPrez == 0 && cmpIme == 0 && curr->godina > nextNode->godina)) {
                
                prev->next = nextNode;
                curr->next = nextNode->next;
                nextNode->next = curr;

                prev = nextNode;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }
        end = curr;
    }
    return 0;
}

int main(void) {
    Person Head = { .ime = {0}, .prezime = {0}, .godina = 0, .next = NULL };
    Position head = &Head;

    int choice = -1;
    char ime[50], prezime[50], target[50], fileName[50];
    int godina;

    while (choice != 0) {
        printf("\n--- IZBORNIK ---\n");
        printf("1. Dodaj na pocetak\n");
        printf("2. Dodaj na kraj\n");
        printf("3. Ispisi listu\n");
        printf("4. Pronadji po prezimenu\n");
        printf("5. Obrisi po prezimenu\n");
        printf("6. Dodaj nakon osobe\n");
        printf("7. Dodaj ispred osobe\n");
        printf("8. Upis liste u datoteku\n");
        printf("9. Citanje liste iz datoteke\n");
        printf("10. Sortiraj listu\n");
        printf("0. Izlaz\n");
        printf("Odaberite opciju: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Neispravan unos.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Unesite ime prezime godinu: ");
                scanf("%s %s %d", ime, prezime, &godina);
                insertBegin(head, ime, prezime, godina);
                break;

            case 2:
                printf("Unesite ime prezime godinu: ");
                scanf("%s %s %d", ime, prezime, &godina);
                insertEnd(head, ime, prezime, godina);
                break;

            case 3:
                printf("\nTrenutna lista:\n");
                printList(head);
                break;

            case 4: {
                printf("Unesite prezime za trazenje: ");
                scanf("%s", target);
                Position found = findBySurname(head, target);
                if (found) printf("Pronaden: %s %s %d\n", found->ime, found->prezime, found->godina);
                else printf("Osoba s prezimenom %s nije pronadena.\n", target);
                break;
            }

            case 5: {
                printf("Unesite prezime osobe za brisanje: ");
                scanf("%s", target);
                int deleted = deleteBySurname(head, target);
                if (deleted == 1) printf("Osoba izbrisana.\n");
                break;
            }

            case 6:
                printf("Unesite prezime osobe nakon koje dodajete: ");
                scanf("%s", target);
                printf("Unesite ime prezime godinu nove osobe: ");
                scanf("%s %s %d", ime, prezime, &godina);
                insertAfterSurname(head, target, ime, prezime, godina);
                break;

            case 7:
                printf("Unesite prezime osobe ispred koje dodajete: ");
                scanf("%s", target);
                printf("Unesite ime prezime godinu nove osobe: ");
                scanf("%s %s %d", ime, prezime, &godina);
                insertBeforeSurname(head, target, ime, prezime, godina);
                break;

            case 8:
                printf("Unesite ime datoteke: ");
                scanf("%s", fileName);
                if (writeListToFile(head, fileName) == 0)
                    printf("Uspjesno upisano u datoteku.\n");
                break;

            case 9:
                printf("Unesite ime datoteke: ");
                scanf("%s", fileName);
                if (readListFromFile(head, fileName) == 0)
                    printf("Uspjesno ucitano iz datoteke.\n");
                break;

            case 10:
                if (sortList(head) == 0)
                    printf("Lista je uspjesno sortirana.\n");
                break;

            case 0:
                printf("Izlaz iz programa.\n");
                break;

            default:
                printf("Krivi izbor, pokusajte ponovno.\n");
                break;
        }
    }

    freeList(head);
    return 0;
}