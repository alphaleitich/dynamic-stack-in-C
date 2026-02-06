#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int *array;
    int top;
    int capacity;
} Stack;


void init(Stack *s, int startingSize) {
    s->capacity = startingSize;
    s->top = -1;
    s->array = (int *)malloc(s->capacity * sizeof(int));
    if (s->array == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
}

void push(Stack *s, int value) {
    if (s->top == s->capacity - 1) {
        int newSize = s->capacity * 2;
        printf("  [DEBUG] Resizing stack to %d slots...\n", newSize);
        int *temp = (int *)realloc(s->array, newSize * sizeof(int));
        if (temp == NULL) {
            printf("Error: Out of memory!\n");
            return;
        }
        s->array = temp;
        s->capacity = newSize;
    }
    s->array[++(s->top)] = value;
    printf("  -> Pushed %d\n", value);
}

int pop(Stack *s) {
    if (s->top == -1) {
        printf("Error: Stack is empty!\n");
        return -1;
    }
    int popped = s->array[s->top];
    s->top--;
    return popped;
}


int peek(Stack *s) {
    if (s->top == -1) {
        return -1; 
    }
    return s->array[s->top];
}


void reset(Stack *s) {
    s->top = -1;
    printf("  -> Stack has been reset.\n");
}

bool isEmpty(Stack *s) {
    return s->top == -1;
}

void freeStack(Stack *s) {
    free(s->array);
    s->array = NULL;
    s->top = -1;
    s->capacity = 0;
}



int main() {
    Stack stack;
    int choice, value;
    
    
    init(&stack, 2);

    printf("=== Dynamic Stack Interactive Mode ===\n");

    while (true) {
        printf("\nCurrent Stack Status: [Size: %d | Capacity: %d]\n", stack.top + 1, stack.capacity);
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Reset\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        
        scanf("%d", &choice);

        switch (choice) {
            case 1: // PUSH
                printf("Enter integer to push: ");
                scanf("%d", &value);
                push(&stack, value);
                break;

            case 2: // POP
                if (!isEmpty(&stack)) {
                    value = pop(&stack);
                    printf("  -> Popped value: %d\n", value);
                } else {
                    printf("  -> Cannot pop, stack is empty.\n");
                }
                break;

            case 3: // PEEK
                if (!isEmpty(&stack)) {
                    value = peek(&stack);
                    printf("  -> Top value is: %d\n", value);
                } else {
                    printf("  -> Stack is empty, nothing to peek.\n");
                }
                break;

            case 4: // RESET
                reset(&stack);
                break;

            case 5: // EXIT
                freeStack(&stack);
                printf("Exiting... Memory freed.\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}