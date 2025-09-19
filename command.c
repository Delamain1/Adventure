#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "command.h"

struct command *destroy_command(struct command *command){
    free(command->name);
    free(command->description);
    free(command->groups);
    regfree(&command->preg);
    free(command);

    return NULL;
}

struct command *create_command(char *name, char *description, char *pattern, size_t nmatch){
    if (name == NULL || description == NULL || name[0] == '\0' || description[0] == '\0'){
        return NULL;
    }
    struct command *new_command = malloc(sizeof(struct command));

    new_command->description = malloc(strlen(description) + 1);
    strcpy(new_command->description, description);

    new_command->nmatch = nmatch;
    new_command->groups = (char **)malloc(nmatch * sizeof(char *));

    new_command->name = malloc(strlen(name) + 1);
    strcpy(new_command->name, name);

    if (pattern != NULL){
        regcomp(&new_command->preg, pattern, REG_EXTENDED);
    }
    else{
        memset(&new_command->preg, 0, sizeof(regex_t));
    }

    return new_command;
}