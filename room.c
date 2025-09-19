#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "room.h"
#include "container.h"

struct room *create_room(char *name, char *description){
    if (name == NULL || description == NULL || name[0] == '\0' || description[0] == '\0'){
        return NULL;
    }

    struct room *new_room = malloc(sizeof(struct room));

    new_room->name = malloc(strlen(name) + 1);
    strcpy(new_room->name, name);

    new_room->description = malloc(strlen(description) + 1);
    strcpy(new_room->description, description);

    for (int i = 0; i < 1; i++){
        new_room->east = NULL;
        new_room->west = NULL;
        new_room->north = NULL;
        new_room->south = NULL;
        new_room->items = NULL;
    }

    return new_room;
}

struct room *destroy_room(struct room *room){
    free(room->description);
    free(room->name);
    free(room);

    return NULL;
}

void set_exits_from_room(struct room *room, struct room *north, struct room *south, struct room *east, struct room *west){
    if (room == NULL){
        return;
    }
    room->north = north;
    room->south = south;
    room->east = east;
    room->west = west;
}

void show_room(const struct room *room){

}

void add_item_to_room(struct room *room, struct item *item){
    if (room == NULL || item == NULL){
        return;
    }
    struct container *new_container = create_container(room->items, ITEM, item);
    room->items = new_container;
}

struct item *get_item_from_room(const struct room *room, const char *name){
    if (room == NULL || name == NULL || name[0] == '\0'){
        return NULL;
    }
    struct container *find_item = room->items;

    while (find_item != NULL){
        if (strcmp(find_item->item->name, name) == 0){
            return find_item->item;
        }
        find_item = find_item->next;
    }
    return NULL;
}

void delete_item_from_room(struct room *room, struct item *item){
    if (room == NULL || item == NULL){
        return;
    }

    struct container *current = room->items;
    struct container *prev = NULL;

    while (current != NULL){
        if (current->item == item){
            if (prev == NULL){
                room->items = current->next;
            }
            else{
                prev->next = current->next;
            }

            free(current);

            return;
        }

        prev = current;
        current = current->next;
    }
}