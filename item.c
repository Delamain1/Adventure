#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "item.h"

struct item* destroy_item(struct item* item){
    free(item->name);
    free(item->description);
    free(item);
    
    return NULL;
}

struct item* create_item(char* name, char* description, unsigned int properties){
    
    if (name == NULL || description == NULL || name[0] == '\0' || description[0] == '\0') {
        return NULL;
    }

    struct item* new_item = malloc(sizeof(struct item));

    new_item->description = malloc(strlen(description) + 1);
    strcpy(new_item->description, description);

    new_item->name = malloc(strlen(name) + 1);
    strcpy(new_item->name, name);

    new_item->properties = properties;

    return new_item;
}