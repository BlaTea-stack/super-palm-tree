#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int parse_stock_line(const char* line, char* id, char* name, int* qty, int* cost)
{
    const char* p1 = strstr(line, "###");
    const char* p2 = strstr(line, "@@@");
    const char* p3 = strstr(line, "&&&");
    strncpy(id, line, p1 - line);
    id[p1 - line] = '\0';
    strncpy(name, p1 + 3, p2 - (p1 + 3));
    name[p2 - (p1 + 3)] = '\0';
    *qty = atoi(p2 + 3);
    *cost = atoi(p3 + 3);
    return 0;
}
void cmd_import(Store* store, const char* filename)
{
    char line[LINE_LEN];
    char id[ID_LEN];
    char name[NAME_LEN];
    int qty;
    int cost;
    int count = 0;
    FILE* fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("ERR FILE_OPEN\n");
        return;
    }
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\n\r")] = '\0';
        parse_stock_line(line, id, name, &qty, &cost);
        Product* product = get_or_create_product(store, (const char*)id, (const char*)name);
        add_batch(store, product, qty, cost);
        count++;
    }
    fclose(fp);
    printf("OK IMPORT %d\n", count);
}
