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
        Product* product = get_or_create_product(store, id, name);
        add_batch(store, product, qty, cost);
        count++;
    }
    fclose(fp);
    printf("OK IMPORT %d\n", count);
}
void cmd_save(const Store* store, const char* filename)
{
    FILE* fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("ERR FILE_OPEN\n");
        return;
    }
    fprintf(fp, "NEXT_BATCH %d\n", store->next_batch_id);
    Product* product = store->products;
    Batch* batch = NULL;
    int product_count = 0;
    int batch_count = 0;
    while (product != NULL)
    {
        batch = product->head;
        product_count++;
        while (batch != NULL)
        {
            batch_count++;
            batch = batch->next;
        }
        product = product->next;
    }
    fprintf(fp, "PRODUCTS %d\n", product_count);
    product = store->products;
    while (product != NULL)
    {
        fprintf(fp, "%s %d\n%s\n", product->id, product->price, product->name);
        product = product->next;
    }
    if (store->promo.status == ACTIVE)
        fprintf(fp, "PROMO 1\n%s %d %s %d\n", store->promo.aid, store->promo.n, store->promo.bid, store->promo.p);
    else
        fprintf(fp, "PROMO 0\n");
    fprintf(fp, "TOTALS %d %d %d\n", store->revenue, store->cogs, store->gift_cost);
    fprintf(fp, "BATCHES %d\n", batch_count);
    product = store->products;
    while (product != NULL)
    {
        batch = product->head;
        while (batch != NULL)
        {
            fprintf(fp, "%s %d %d %d\n", product->id, batch->id, batch->qty, batch->cost);
            batch = batch->next;
        }
        product = product->next;
    }
    fclose(fp);
    printf("OK SAVE\n");
}
void cmd_load(Store* store, const char* filename)
{
    FILE* fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("ERR FILE_OPEN\n");
        return;
    }
    store_free(store);
    char line[LINE_LEN];
    int next;
    int n;
    int c;
    char id[ID_LEN];
    int price;
    char name[NAME_LEN];
    fgets(line, sizeof(line), fp);
    line[strcspn(line, "\r\n")] = '\0';
    sscanf(line, "NEXT_BATCH %d", &next);
    fgets(line, sizeof(line), fp);
    line[strcspn(line, "\r\n")] = '\0';
    sscanf(line, "PRODUCTS %d", &n);
    for (int i = 0; i < n; i++)
    {
        fgets(line, sizeof(line), fp);
        line[strcspn(line, "\r\n")] = '\0';
        sscanf(line, "%15s %d", id, &price);
        fgets(line, sizeof(line), fp);
        line[strcspn(line, "\r\n")] = '\0';
        strcpy(name, line);
        Product* p = get_or_create_product(store, id, name);
        p->price = price;
    }
    fgets(line, sizeof(line), fp);
    line[strcspn(line, "\r\n")] = '\0';
    sscanf(line, "PROMO %d", &c);
    if (c == 0)
        store->promo.status = INACTIVE;
    else if (c == 1)
    {
        fgets(line, sizeof(line), fp);
        line[strcspn(line, "\r\n")] = '\0';
        sscanf(line, "%15s %d %15s %d", store->promo.aid, &store->promo.n, store->promo.bid, &store->promo.p);
        store->promo.status = ACTIVE;
    }
    fgets(line, sizeof(line), fp);
    line[strcspn(line, "\r\n")] = '\0';
    sscanf(line, "TOTALS %d %d %d", &store->revenue, &store->cogs, &store->gift_cost);
    fgets(line, sizeof(line), fp);
    line[strcspn(line, "\r\n")] = '\0';
    sscanf(line, "BATCHES %d", &n);
    int bid, qty, cost;
    for (int i = 0; i < n; i++)
    {
        fgets(line, sizeof(line), fp);
        line[strcspn(line, "\r\n")] = '\0';
        sscanf(line, "%15s %d %d %d", id, &bid, &qty, &cost);
        Product* product = find_product(store, id);
        append_batch(product, bid, qty, cost);
    }
    store->next_batch_id = next;
    fclose(fp);
    printf("OK LOAD\n");
}