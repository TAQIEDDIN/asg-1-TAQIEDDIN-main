// Ad: TAQI EDDINE
// Soyad: EL MAMOUNI
// Okul No: 212503517
// Sınıf: 4 
// Öğrenim Türü (Örgün/İkinci Öğretim): 1 örgün

////////2 odev: 15 adimlik bir stack olusturalim
#include <stdio.h>
#include <stdlib.h>

#define CAPACITY 15


struct Stack {
    int data[CAPACITY];
    int top; 
};

// Prototipler
void initStack(struct Stack *s);
int isFull(const struct Stack *s);
int isEmpty(const struct Stack *s);
void push(struct Stack *s, int value);
int pop(struct Stack *s);
int peek(const struct Stack *s);
void displayStack(const struct Stack *s);
int menu();

void initStack(struct Stack *s) {
    s->top = -1;
}

int isFull(const struct Stack *s) {
    return s->top == CAPACITY - 1;
}

int isEmpty(const struct Stack *s) {
    return s->top == -1;
}

void push(struct Stack *s, int value) {
    if (isFull(s)) {
        printf("  stack dolu \n", CAPACITY);
        return;
    }
    s->top++;
    s->data[s->top] = value;
    printf(" %d push edildi.\n", value, s->top);
}

int pop(struct Stack *s) {
    if (isEmpty(s)) {
        printf(" stack bos.\n");
        return -1; 
    }
    int val = s->data[s->top];
    s->top--;
    return val;
}

int peek(const struct Stack *s) {
    if (isEmpty(s)) {
        printf(" Stack bos, peek yok.\n");
        return -1;
    }
    return s->data[s->top];
}

void displayStack(const struct Stack *s) {
    if (isEmpty(s)) {
        printf("Stack: (bos)\n");
        return;
    }
    printf("Stack (top -> bottom): ");
    for (int i = s->top; i >= 0; --i) {
        printf("%d", s->data[i]);
        if (i > 0) printf(" | ");
    }
    printf("\n");
}

int menu() {
    int choice;
    printf("\n|---- Stack Menu (Kapasite = %d) ----|\n", CAPACITY);
    printf("1. Push (ekle)\n");
    printf("2. Pop (cikar)\n");
    printf("3. Peek (tepe eleman)\n");
    printf("4. Goster (tum stack)\n");
    printf("5. Cikis\n");
    printf("Secim: ");
    scanf("%d", &choice);
    return choice;
}

int main() {
    struct Stack s;
    initStack(&s);

    for (;;) {
        int c = menu();
        switch (c) {
            case 1: {
                int x;
                printf("Eklenecek deger: ");
                scanf("%d", &x);
                push(&s, x);
                break;
            }
            case 2: {
                int val = pop(&s);
                if (val != -1) 
                    printf(" Pop yapildi: %d\n", val);
                break;
            }
            case 3: {
                int topVal = peek(&s);
                if (topVal != -1)
                    printf("Tepe eleman: %d\n", topVal);
                break;
            }
            case 4:
                displayStack(&s);
                break;
            case 5:
                printf("Cikis yapiliyor...\n");
                return 0;
            default:
                printf("Gecersiz secim.\n");
        }
    }

    return 0;
}

