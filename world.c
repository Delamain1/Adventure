#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "world.h"

struct container* add_room_to_world(struct container* world, struct room* room) {
    if (room == NULL) {
        return NULL;
    }

    if (world == NULL) {
        struct container *new_world = malloc(sizeof(struct container));
        new_world->room = room;
        new_world->next = NULL;
        new_world->type = ROOM;

        return new_world;
    }

   struct container* current = world;
   while (current != NULL) {
       if (current->room != NULL && current->room->name != NULL &&
           strcmp(current->room->name, room->name) == 0) {
           return NULL;
       }
       current = current->next;
   }

   struct container* new_container = malloc(sizeof(struct container));
   if (new_container == NULL) {
       return NULL;
   }

   new_container->room = room;
   new_container->next = NULL;
   new_container->type = ROOM;

   current = world;
   while (current->next != NULL) {
       current = current->next;
   }
   current->next = new_container;

   return world;
}

struct container* create_world() {
    struct container* new_world = malloc(sizeof(struct container));
    new_world->type = ROOM;
    new_world->next = NULL;

    struct room* starting_room_1 = create_room("Starting Room 1", "This is the starting room 1");
    new_world->room = starting_room_1;
    struct container* current = new_world;

    struct room* starting_room_2 = create_room("Starting Room 2", "This is the starting room 2");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_2;
    current->next = NULL;

    struct room* starting_room_3 = create_room("Starting Room 3", "This is the starting room 3");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_3;
    current->next = NULL;

    struct room* starting_room_4 = create_room("Starting Room 4", "This is the starting room 4");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_4;
    current->next = NULL;

    struct room* starting_room_5 = create_room("Starting Room 5", "This is the starting room 5");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_5;
    current->next = NULL;

    struct room* starting_room_6 = create_room("Starting Room 6", "This is the starting room 6");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_6;
    current->next = NULL;

    struct room* starting_room_7 = create_room("Starting Room 7", "This is the starting room 7");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_7;
    current->next = NULL;

    struct room* starting_room_8 = create_room("Starting Room 8", "This is the starting room 8");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_8;
    current->next = NULL;

    struct room* starting_room_9 = create_room("Starting Room 9", "This is the starting room 9");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_9;
    current->next = NULL;

    struct room* starting_room_10 = create_room("Starting Room 10", "This is the starting room 10");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_10;
    current->next = NULL;

    struct item* item_1 = create_item("Item 1", "This is item 1", USABLE);
    add_item_to_room(starting_room_1, item_1);
    struct item* item_2 = create_item("Item 2", "This is item 2", USABLE);
    add_item_to_room(starting_room_2, item_2);
    struct item* item_3 = create_item("Item 3", "This is item 3", USABLE);
    add_item_to_room(starting_room_3, item_3);

    struct room* starting_room_11 = create_room("Starting Room 11", "This is the starting room 11");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_11;
    current->next = NULL;

    struct room* starting_room_12 = create_room("Starting Room 12", "This is the starting room 12");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_12;
    current->next = NULL;

    struct room* starting_room_13 = create_room("Starting Room 13", "This is the starting room 13");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_13;
    current->next = NULL;

    struct room* starting_room_14 = create_room("Starting Room 14", "This is the starting room 14");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_14;
    current->next = NULL;

    struct room* starting_room_15 = create_room("Starting Room 15", "This is the starting room 15");
    current->next = malloc(sizeof(struct container));
    current = current->next;
    current->type = ROOM;
    current->room = starting_room_15;
    current->next = NULL;

    struct item* item_4 = create_item("Item 4", "This is item 4", USABLE);
    add_item_to_room(starting_room_4, item_4);
    struct item* item_5 = create_item("Item 5", "This is item 5", USABLE);
    add_item_to_room(starting_room_5, item_5);

    return new_world;
}

struct room* get_room(struct container* world, char* name) {
    if(world == NULL || name == NULL || name[0] == '\0'){
        return NULL;
    }
    struct container* current = world;

    while (current != NULL) {
        if (strncmp(current->room->name, name, strlen(name)) == 0) {
            return current->room;
        }
        current = current->next;
    }

    return NULL;
}

struct container* destroy_world(struct container* world) {
    struct container *current = world;
    struct container *next;

    while (current != NULL) {
        next = current->next;
        destroy_room(current->room);
        free(current);
        current = next;
    }

    return NULL;
}