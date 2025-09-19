#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "backpack.h"
#include "container.h"

struct backpack* create_backpack(const int capacity) {
    struct backpack* new_backpack = malloc(sizeof(struct backpack));

    new_backpack->size = 0;
    new_backpack->items = NULL;
    new_backpack->capacity = capacity;

    return new_backpack;
}

struct backpack* destroy_backpack(struct backpack* backpack){
    free(backpack->items);
    free(backpack);

    return NULL;
}

bool add_item_to_backpack(struct backpack* backpack, struct item* item) {
    if (backpack == NULL || item == NULL || backpack->size >= backpack->capacity || !(item->properties & MOVABLE)) {
        return false;
    }

    struct container* new_container = calloc(1, sizeof(struct container));

    new_container->type = ITEM;
    new_container->item = item;
    new_container->next = NULL;

    if (backpack->items == NULL) {
        backpack->items = new_container;
    } else {
        struct container* current = backpack->items;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_container;
    }

    backpack->size++;

    return true;
}

struct item* get_item_from_backpack(const struct backpack* backpack, char* name){
    if(backpack == NULL || name == NULL || name[0] == '\0'){
        return NULL;
    } 
    for (int i = 0; i < backpack->size; i++) {
        if (strcmp(backpack->items[i].item->name, name) == 0) {
            return backpack->items[i].item;
        }
    }

    return NULL;
}

void delete_item_from_backpack(struct backpack *backpack, struct item *item){
    if (backpack == NULL || item == NULL || backpack->items == NULL){
        return;
    }

    struct container *current = backpack->items;
    struct container *prev = NULL;

    while (current != NULL){
        if (current->item == item){
            if (prev == NULL){
                backpack->items = current->next;
            }
            else{
                prev->next = current->next;
            }

            free(current);
            backpack->size -= 1;

            return;
        }

        prev = current;
        current = current->next;
    }
}