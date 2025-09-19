#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <regex.h>
#include "parser.h"

struct parser* destroy_parser(struct parser* parser) {
    if (parser == NULL) {
        return NULL;
    }
    destroy_containers(parser->history);
    destroy_containers(parser->commands);
    free(parser);

    return NULL;
}

char* vhod(const char* input) {
    int c = 0;
    char* vozrat = malloc(strlen(input) + 1);
    for (int i = 0, j = 0; input[i]; i++) {
        if (!isspace(input[i])) {
            vozrat[j++] = (char)toupper(input[i]);
        }
        c = j;
    }
    
    vozrat[c] = '\0';
    return vozrat;
}

struct parser *create_parser() {
    struct parser *new_parser = malloc(sizeof(struct parser));
    if (!new_parser) {
        return NULL;
    }

    new_parser->history = NULL;
    new_parser->commands = NULL;

    struct command *end_command = create_command(
        "KONIEC",
        "Príkaz ukončí rozohratú hru. Nastaví príslušný stav hry.",
        "^(KONIEC|QUIT|EXIT)$",
        1
    );

    struct container *end_command_container = malloc(sizeof(struct container));

    end_command_container->type = COMMAND;
    end_command_container->command = end_command;
    end_command_container->next = NULL;

    new_parser->commands = end_command_container;

    struct command *sever_command = create_command(
        "SEVER",
        "Presun do miestnosti nachádzajúcej sa na sever od aktuálnej. Zmení referenciu aktuálnej miestnosti.",
        "^(SEVER|S)$",
        1
    );

    struct container *help_command_container = malloc(sizeof(struct container));

    help_command_container->type = COMMAND;
    help_command_container->command = sever_command;
    help_command_container->next = NULL;

    end_command_container->next = help_command_container;


    struct command *juh_command = create_command(
        "JUH",
        "Presun do miestnosti nachádzajúcej sa na juh od aktuálnej. Zmení referenciu aktuálnej miestnosti.",
        "^(JUH|J)$",
        1
    );

    struct container *juh_command_container = malloc(sizeof(struct container));

    juh_command_container->type = COMMAND;
    juh_command_container->command = juh_command;
    juh_command_container->next = NULL;

    help_command_container->next = juh_command_container;



    struct command *vychod_command = create_command(
        "VYCHOD",
        "Presun do miestnosti nachádzajúcej sa na východ od aktuálnej. Zmení referenciu aktuálnej miestnosti.",
        "^(VYCHOD|V)$",
        1
    );

    struct container *vychod_command_container = malloc(sizeof(struct container));

    vychod_command_container->type = COMMAND;
    vychod_command_container->command = vychod_command;
    vychod_command_container->next = NULL;

    juh_command_container->next = vychod_command_container;


    struct command *zapad_command = create_command(
        "ZAPAD",
        "Presun do miestnosti nachádzajúcej sa na západ od aktuálnej. Zmení referenciu aktuálnej miestnosti.",
        "^(ZAPAD|Z)$",
        1
    );

    struct container *zapad_command_container = malloc(sizeof(struct container));

    zapad_command_container->type = COMMAND;
    zapad_command_container->command = zapad_command;
    zapad_command_container->next = NULL;

    vychod_command_container->next = zapad_command_container;


    struct command *rozhliadni_command = create_command(
        "ROZHLIADNI SA",
        "Príkaz vypíše aktuálne informácie o miestnosti, v ktorej sa hráč práve nachádza.",
        "^ROZHLIADNI(\\s+SA?)?$",
        1
    );

    struct container *rozhliadni_command_container = malloc(sizeof(struct container));

    rozhliadni_command_container->type = COMMAND;
    rozhliadni_command_container->command = rozhliadni_command;
    rozhliadni_command_container->next = NULL;

    zapad_command_container->next = rozhliadni_command_container;


    struct command *prikazy_command = create_command(
        "PRIKAZY",
        "Príkaz vypíše na obrazovku zoznam všetkých príkazov, ktoré hra poskytuje.",
        "^(PRIKAZY|HELP|POMOC)$",
        1
    );

    struct container *prikazy_command_container = malloc(sizeof(struct container));

    prikazy_command_container->type = COMMAND;
    prikazy_command_container->command = prikazy_command;
    prikazy_command_container->next = NULL;

    rozhliadni_command_container->next = prikazy_command_container;


    struct command *verzia_command = create_command(
        "VERZIA",
        "Príkaz zobrazí číslo verzie hry, ľubovoľný sprievodný text a meno a priezvisko autora s kontaktom (e-mailová adresa, webová stránka).",
        "^(VERZIA)$",
        1
    );

    struct container *verzia_command_container = malloc(sizeof(struct container));

    verzia_command_container->type = COMMAND;
    verzia_command_container->command = verzia_command;
    verzia_command_container->next = NULL;

    prikazy_command_container->next = verzia_command_container;

    struct command *restart_command = create_command(
        "RESTART",
        "Znovu spustí hru od začiatku. Zmení stav hry na požadovaný.",
        "^(RESTART)$",
        1
    );

    struct container *restart_command_container = malloc(sizeof(struct container));

    restart_command_container->type = COMMAND;
    restart_command_container->command = restart_command;
    restart_command_container->next = NULL;

    verzia_command_container->next = restart_command_container;


    struct command *hre_command = create_command(
        "O HRE",
        "Príkaz zobrazí krátky text, ktorý poslúži ako úvod do príbehu. Ako dobrý začiatok sa javí známy text: Kde bolo tam bolo, …",
        "^(O\\s+HRE|ABOUT)$",
        1
    );

    struct container *hre_command_container = malloc(sizeof(struct container));

    hre_command_container->type = COMMAND;
    hre_command_container->command = hre_command;
    hre_command_container->next = NULL;

    restart_command_container->next = hre_command_container;


    struct command *vezmi_command = create_command(
        "VEZMI",
        "Vloží predmet z miestnosti do batohu. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš vziať.).",
        "^(VEZMI)$",
        1
    );

    struct container *vezmi_command_container = malloc(sizeof(struct container));

    vezmi_command_container->type = COMMAND;
    vezmi_command_container->command = vezmi_command;
    vezmi_command_container->next = NULL;

    hre_command_container->next = vezmi_command_container;


    struct command *poloz_command = create_command(
        "POLOZ",
        "Položí predmet z batohu do miestnosti. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš položiť.)",
        "^(POLOZ)$",
        1
    );

    struct container *poloz_command_container = malloc(sizeof(struct container));

    poloz_command_container->type = COMMAND;
    poloz_command_container->command = poloz_command;
    poloz_command_container->next = NULL;

    vezmi_command_container->next = poloz_command_container;


    struct command *inventar_command = create_command(
        "INVENTAR",
        "Zobrazí obsah hráčovho batohu.",
        "^(INVENTAR|I)$",
        1
    );

    struct container *inventar_command_container = malloc(sizeof(struct container));

    inventar_command_container->type = COMMAND;
    inventar_command_container->command = inventar_command;
    inventar_command_container->next = NULL;

    poloz_command_container->next = inventar_command_container;

    struct command *pouzi_command = create_command(
        "POUZI",
        "Použije predmet z batohu alebo miestnosti. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš použiť.).",
        "^(POUZI)$",
        1
    );

    struct container *pouzi_command_container = malloc(sizeof(struct container));

    pouzi_command_container->type = COMMAND;
    pouzi_command_container->command = pouzi_command;
    pouzi_command_container->next = NULL;

    inventar_command_container->next = pouzi_command_container;

    struct command *preskumaj_command = create_command(
        "PRESKUMAJ",
        "Vypíše opis predmetu, ktorý sa musí nachádzať v miestnosti alebo batohu. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný alebo sa nenájde v batohu alebo v miestnosti, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš preskúmať.).",
        "^(PRESKUMAJ)$",
        1
    );

    struct container *preskumaj_command_container = malloc(sizeof(struct container));

    preskumaj_command_container->type = COMMAND;
    preskumaj_command_container->command = preskumaj_command;
    preskumaj_command_container->next = NULL;

    pouzi_command_container->next = preskumaj_command_container;

    struct command *nahraj_command = create_command(
        "NAHRAJ",
        "Príkaz zabezpečí nahratie uloženej pozície hry z disku. Voliteľným parametrom je cesta k súboru.",
        "^(NAHRAJ|LOAD)$",
        1
    );

    struct container *nahraj_command_container = malloc(sizeof(struct container));

    nahraj_command_container->type = COMMAND;
    nahraj_command_container->command = nahraj_command;
    nahraj_command_container->next = NULL;

    preskumaj_command_container->next = nahraj_command_container;

    struct command *uloz_command = create_command(
        "ULOZ",
        "Príkaz uloží stav rozohratej hry na disk. Voliteľným parametrom je cesta k súboru.",
        "^(ULOZ|SAVE)$",
        1
    );

    struct container *uloz_command_container = malloc(sizeof(struct container));

    uloz_command_container->type = COMMAND;
    uloz_command_container->command = uloz_command;
    uloz_command_container->next = NULL;

    nahraj_command_container->next = uloz_command_container;

    return new_parser;
}

struct command* parse_input(struct parser* parser, char* input){
    if (parser == NULL ||input == NULL){
        return NULL;
    }

    char* clean_input = vhod(input);

    struct container* current = parser->commands;
    while (current) {
        if (current->type == COMMAND && current->command && regexec(&current->command->preg, clean_input, 0, NULL, 0) == 0) {
            free(clean_input);
            return current->command;
        }
        current = current->next;
    }
    free(clean_input);
    return NULL;
}