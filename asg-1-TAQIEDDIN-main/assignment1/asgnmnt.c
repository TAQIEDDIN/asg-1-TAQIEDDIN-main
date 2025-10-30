// Ad: TAQI EDDINE
// Soyad: EL MAMOUNI
// Okul No: 212503517
// Sınıf: 4 
// Öğrenim Türü (Örgün/İkinci Öğretim): 1 örgün

///linkid lest Araya Ekleme odevi
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next; 
};


struct Node* newNode(int newData);
void inputHead(struct Node **head, int newData);
void inputTail(struct Node **head, int newData);
void inputMiddle(struct Node **head, int afterValue, int newData);
void deleteNode(struct Node **head, int key);
void displayList(const struct Node *head);
int menu();

// Yeni düğüm oluşturma
struct Node* newNode(int newData) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = newData;
    node->next = NULL;
    return node;
}

//  Başa ekleme 
void inputHead(struct Node** head, int newData) {
    struct Node* n = newNode(newData);
    n->next = *head;
    *head = n;
}

// Sona ekleme
void inputTail(struct Node** head, int newData) {
    struct Node* n = newNode(newData);

    if (*head == NULL) { 
        *head = n;
        return;
    }

    struct Node* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = n;
}

// Araya ekleme
void inputMiddle(struct Node **head, int afterValue, int newData) {
    if (*head == NULL) {
        printf(" Liste bos, once eleman ekleyin.\n");
        return;
    }

    struct Node* n = newNode(newData);
    struct Node* temp = *head;

   
    while (temp != NULL && temp->data != afterValue)
        temp = temp->next;

    if (temp == NULL) {
        printf(" Deger bulunamadi: %d\n", afterValue);
        free(n);
        return;
    }

    n->next = temp->next;
    temp->next = n;

    printf(" %d degerinden sonra %d eklendi.\n", afterValue, newData);
}

//  Düğüm silme 
void deleteNode(struct Node** head, int key) {
    if (*head == NULL) return;

    // head silme
    if ((*head)->data == key) {
        struct Node* del = *head;
        *head = (*head)->next;
        free(del);
        return;
    }

    // ortadan-sondan silme
    struct Node* prev = *head;
    struct Node* curr = (*head)->next;

    while (curr != NULL && curr->data != key) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        printf(" Silinecek deger bulunamadi: %d\n", key);
        return;
    }

    prev->next = curr->next;
    free(curr);
}

// Listeyi gösterme 
void displayList(const struct Node* head) {
    printf("\nLinked list: ");
    const struct Node* temp = head;
    while (temp) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n\n");
}

// --- Menü ---
int menu() {
    int choice;
    printf("|~~~~~|~ Menu ~|~~~~~|\n");
    printf("1. Basa Ekle\n");
    printf("2. Sona Ekle\n");
    printf("3. Araya Ekle\n");
    printf("4. Dügüm Sil\n");
    printf("5. Listeyi Goster\n");
    printf("6. Cikis\n");
    printf("Secim yapin: ");
    scanf("%d", &choice);
    return choice;
}

// Ana program 
int main() {
    struct Node* head = NULL;

    for (;;) {
        int m = menu();
        switch (m) {
        case 1: {
            int x;
            printf("Eklenecek veri: ");
            scanf("%d", &x);
            inputHead(&head, x);
            break;
        }
        case 2: {
            int x;
            printf("Eklenecek veri: ");
            scanf("%d", &x);
            inputTail(&head, x);
            break;
        }
        case 3: {
            int after, x;
            printf("Hangi degerden sonra eklensin? ");
            scanf("%d", &after);
            printf("Eklenecek veri: ");
            scanf("%d", &x);
            inputMiddle(&head, after, x);
            break;
        }
        case 4: {
            int k;
            printf("Silinecek veri: ");
            scanf("%d", &k);
            deleteNode(&head, k);
            break;
        }
        case 5:
            displayList(head);
            break;
        case 6:
            printf("Cikis yapildi...\n");
            return 0;
        default:
            printf("Gecersiz secim.\n");
        }
    }
}



