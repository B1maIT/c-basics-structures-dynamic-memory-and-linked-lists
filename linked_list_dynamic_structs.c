#include <stdio.h>
#include <stdlib.h>

// Struktura reprezentujaca pojedynczy element listy
struct Element {
    int data; // Dane przechowywane w elemencie
    struct Element* next; // Wskaźnik na następny element
};

// Funkcja dodajaca nowy element na poczatek listy
void dodaj_obiekt(struct Element** head, int value) {
    struct Element* new_element = (struct Element*)malloc(sizeof(struct Element));
    new_element->data = value;
    new_element->next = *head;
    *head = new_element;
}

// Funkcja usuwajaca element o podanej wartosci z listy
void usun_obiekt(struct Element** head, int value) {
    struct Element* current = *head;
    struct Element* prev = NULL;

    while (current != NULL && current->data != value) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Element o wartosci %d nie istnieje w liscie.\n", value);
        return;
    }

    if (prev == NULL) {
        *head = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
}

// Funkcja znajdujaca element o podanej wartosci w liscie
void znajdz_obiekt(struct Element* head, int value) {
    struct Element* current = head;

    while (current != NULL) {
        if (current->data == value) {
            printf("Element o wartosci %d znajduje sie w liscie.\n", value);
            return;
        }
        current = current->next;
    }

    printf("Element o wartosci %d nie istnieje w liscie.\n", value);
}

// Funkcja wylistowujaca zapisane obiekty (dane i adres nastepnika)
void wylistuj_obiekty(struct Element* head) {
    struct Element* current = head;

    while (current != NULL) {
        printf("Wartosc: %d, Adres nastepnika: %p\n", current->data, current->next);
        current = current->next;
    }
}

// Funkcja usuwajaca cala liste
void usun_liste(struct Element** head) {
    struct Element* current = *head;
    struct Element* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }

    *head = NULL;
}

int main() {
    struct Element* head = NULL;

    dodaj_obiekt(&head, 10);
    dodaj_obiekt(&head, 20);
    dodaj_obiekt(&head, 30);

    wylistuj_obiekty(head);

    znajdz_obiekt(head, 20);

    usun_obiekt(&head, 20);

    wylistuj_obiekty(head);

    usun_liste(&head);

    return 0;
}

