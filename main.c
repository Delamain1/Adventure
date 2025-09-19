#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "container.h"
#include "room.h"
#include "container.h"
#include "item.h"
#include "backpack.h"
#include "game.h"
#include "world.h"

int main(){
    struct command* cmd1 = malloc(sizeof(struct command));

    cmd1->name = "look";

    struct container* list = NULL;

    struct container* c1 = create_container(list, COMMAND, cmd1);
    if (c1) {}

    struct item* item1 = malloc(sizeof(struct item));
    item1->name = "key";
    struct container* c2 = create_container(list, ITEM, item1);

    struct command* found = get_from_container_by_name(list, "Go");
    if (found) {}

    list = remove_container(list, cmd1);
    list = destroy_containers(list);

    struct room* home = create_room("start", "You are in a small, cozy home.");
    struct room* garden = create_room("garden", "You are in a lush garden with flowers.");

    set_exits_from_room(home, NULL, NULL, garden, NULL);
    set_exits_from_room(garden, NULL, NULL, NULL, home);

    struct item* key = create_item("ZLATY KLUC", "Zlaty kluc pravdepodobne od zlatej zamky. Su na nom viditelne vyryte pismena AB", MOVABLE | USABLE);
    add_item_to_room(home, key);

    struct item* found_item = get_item_from_room(home, "ZLATY KLUC");
    if (found_item != NULL) {}

    delete_item_from_room(home, key);
    key = destroy_item(key);
    show_room(home);

    home = destroy_room(home);
    garden = destroy_room(garden);

    struct command* help = create_command("POMOC", "Zobrazi zoznam vsetkych prikazov", "(POMOC)", 1);

    help = destroy_command(help);

    struct item* key2 = create_item("ZLATY KLUC", "Zlaty kluc pravdepodobne od zlatej zamky. Su na nom viditelne vyryte pismena AB", MOVABLE | USABLE);

    if (key2 != NULL) {
        key2 = destroy_item(key2);
    }

    struct backpack* backpack = create_backpack(5);

    struct item* key3 = create_item("Golden Key", "A shiny golden key", MOVABLE | USABLE);

    get_item_from_backpack(backpack, key3->name);
    delete_item_from_backpack(backpack, key);

    if (add_item_to_backpack(backpack, key3)) {}

    key = destroy_item(key3);
    backpack = destroy_backpack(backpack);
    
    struct game* game = create_game();

    play_game(game);

    game = destroy_game(game);

    free(cmd1);
    free(c1);
    free(c2);
    free(item1);

    struct container* world = create_world();
    
    struct room* homes = create_room("start", "start uuuuuuuuuuh!");
    world = add_room_to_world(NULL, homes);

    struct room* station = get_room(world, "station");
    if(station){}
    
    world = destroy_world(world);

 struct parser* parser = create_parser();
    char* input = "     VERZIA   ";
    struct command* cmd = parse_input(parser, input);
    if(cmd){}
    parser = destroy_parser(parser);

    return 0;
}