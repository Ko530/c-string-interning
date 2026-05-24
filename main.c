#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 4
#define INPUT_SIZE 256
#define MAX_INPUTS 4

unsigned long hash(char *s) {
    unsigned long num = 5381;

    while (*s != '\0') {
        num = num * 33 + *s;
        s = s + 1;
    }

    return num;
}

struct list_node {
    char *str;
    struct list_node *next;
};

char *intern_string(char *inp, struct list_node *table[], int *pool_size) {
    int k = (int)(hash(inp) % TABLE_SIZE);

    struct list_node *current = table[k];

    while (current != NULL) {
        if (strcmp(current->str, inp) == 0) {
            printf("We already have that.\n");
            return current->str;
        }

        current = current->next;
    }

    struct list_node *new_node = malloc(sizeof(struct list_node));

    if (new_node == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }

    new_node->str = malloc(strlen(inp) + 1);

    if (new_node->str == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        free(new_node);
        exit(1);
    }

    strcpy(new_node->str, inp);

    new_node->next = table[k];
    table[k] = new_node;

    (*pool_size)++;

    return new_node->str;
}

void free_table(struct list_node *table[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        struct list_node *current = table[i];

        while (current != NULL) {
            struct list_node *next = current->next;
            free(current->str);
            free(current);
            current = next;
        }
    }
}

int main(void) {
    char inp[INPUT_SIZE];

    struct list_node *table[TABLE_SIZE] = { NULL };

    int pool_size = 0;
    int count = 0;

    while (count < MAX_INPUTS) {
        printf("Enter the string you want to add: ");

        if (!fgets(inp, sizeof(inp), stdin)) {
            break;
        }

        inp[strcspn(inp, "\n")] = '\0';

        char *p = intern_string(inp, table, &pool_size);

        printf("pointer is: %p\n", (void *)p);
        printf("string  is: %s\n", p);

        count = count + 1;
    }

    printf("Total %d strings are stored here.\n", pool_size);

    free_table(table);

    return 0;
}