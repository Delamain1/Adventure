#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include "container.h"

struct container* destroy_containers(struct container* first){
    while (first != NULL){
        struct container* next = first->next;
            if(first->type == ROOM){
                destroy_room(first->room);
            }
            if(first->type == ITEM){
                destroy_item(first->item);
            }
            if(first->type == COMMAND){
                destroy_command(first->command);
            }
            if(first->type == TEXT){
                free(first->text);
            }
        free(first);
        first = next;
    }
    return NULL;
}

struct container* create_container(struct container* first, enum container_type type, void* entry) {
    if (entry == NULL) {
        return NULL;
    }

    struct container* new_container = (struct container*)malloc(sizeof(struct container));
    new_container->type = type;

    if (type == ROOM) {
        new_container->room = (struct room*)entry;
    } else if (type == ITEM) {
        new_container->item = (struct item*)entry;
    } else if (type == COMMAND) {
        new_container->command = (struct command*)entry;
    } else if (type == TEXT) {
        new_container->text = (char*)entry;
    } else {
        free(new_container);
        return NULL;
    }

    new_container->next = NULL;

    if (first == NULL) {
        return new_container;
    }

    if (first->type != type) {
        free(new_container);
        return NULL;
    }

    struct container* current = first;
    while (current->next != NULL) {
        current = current->next;
    }

    current->next = new_container;

    return new_container;
}

struct container* remove_container(struct container *first, void *entry) {
    if (first == NULL) {
        return NULL;
    }

    struct container* current = first;
    struct container* previous = NULL;

    while (current != NULL) {
        if (current->room == entry || current->item == entry || current->command == entry || current->text == entry) {
            if (previous == NULL) {
                first = current->next;
            } else {
                previous->next = current->next;
            }

            free(current);
            return first;
        }

        previous = current;
        current = current->next;
    }

    return first;
}

void* get_from_container_by_name(struct container *first, const char *name) {
    if (first == NULL || name == NULL) {
        return NULL;
    }

    struct container *current = first;
    while (current != NULL) {
        if (current->type == ROOM) {
            if (current->room && current->room->name && strcasecmp(current->room->name, name) == 0) {
                return current->room;
            }
        } else if (current->type == ITEM) {
            if (current->item && current->item->name && strcasecmp(current->item->name, name) == 0) {
                return current->item;
            }
        } else if (current->type == COMMAND) {
            if (current->command && current->command->name && strcasecmp(current->command->name, name) == 0) {
                return current->command;
            }
        } else if (current->type == TEXT) {
            if (current->text && strcasecmp(current->text, name) == 0) {
                return current->text;
            }
        }

        current = current->next;
    }

    return NULL;
}