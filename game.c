#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "game.h"
#include "parser.h"
#include "backpack.h"
#include "container.h"
#include "room.h"

struct game* create_game() {
    struct game* new_game = malloc(sizeof(struct game));

    new_game->state = PLAYING;
    new_game->parser = create_parser();

    struct room* starting_room = create_room("Room", "This is room.");
    new_game->world = create_container(NULL, ROOM, starting_room);

    new_game->current_room = starting_room;

    new_game->backpack = create_backpack(2);

    return new_game;
}

void play_game(struct game* game) {
    struct parser* parser = create_parser();
    char* input = "     VERZIA   ";
    struct command* cmd1 = parse_input(parser, input);
    if(cmd1){}
    parser = destroy_parser(parser);

    if (game->state == RESTART) {
        game = create_game();
        play_game(game);
    }

    struct game* games = create_game();
    struct room* north = create_room("north", "first");
    struct room* south = create_room("south", "second");

    set_exits_from_room(north, NULL, south, NULL, NULL);
    set_exits_from_room(south, north, NULL, NULL, NULL);

    games->current_room = north;

    struct command* command = parse_input(games->parser, "KONIEC");
    execute_command(games, command);

    if (games->state == RESTART) {
        destroy_room(north);
        destroy_room(south);
        destroy_game(games);
        games = create_game();
    
        north = create_room("north", "first");
        south = create_room("south", "second");

        set_exits_from_room(north, NULL, south, NULL, NULL);
        set_exits_from_room(south, north, NULL, NULL, NULL);
         
        games->current_room = north;
        games->state = PLAYING;
        show_room(games->current_room);
    }
    if (games->state == GAMEOVER) {

    }
    destroy_room(north);
    destroy_room(south);
    destroy_game(games);
}

struct game* destroy_game(struct game* game) {
        destroy_parser(game->parser);
        destroy_containers(game->world);
        destroy_backpack(game->backpack);

        free(game);
    return NULL;
}


void execute_command(struct game *game, struct command *command){
    if (game == NULL || command == NULL || command->name == NULL){
        return;
    }

    char name[256];
    strncpy(name, command->name, sizeof(name) - 1);
    name[sizeof(name) - 1] = '\0';
    for (int i = 0; name[i]; i++){
        name[i] = (char)toupper(name[i]);
    }

    if (strcmp(name, "KONIEC") == 0){
        game->state = GAMEOVER;
    }
    if (strcmp(name, "RESTART") == 0){
        game->state = RESTART;
    }
    else if (strcmp(name, "SEVER") == 0){
        if (game->current_room->north){
            game->current_room = game->current_room->north;
        }
    }
    else if (strcmp(name, "JUH") == 0){
        if (game->current_room->south){
            game->current_room = game->current_room->south;
        }
    }
    else if (strcmp(name, "VYCHOD") == 0){
        if (game->current_room->east){
            game->current_room = game->current_room->east;
        }
    }
    else if (strcmp(name, "ZAPAD") == 0){
        if (game->current_room->west){
            game->current_room = game->current_room->west;
        }
    }
    else if (strcmp(name, "O HRE") == 0){
    }
}