#include "store.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    Store store;
    store_init(&store);
    char line[LINE_LEN];
    char cmd[LINE_LEN];
    char file[LINE_LEN];
    char pid[ID_LEN];
    int price;
    char cid[ID_LEN];
    int qty;
    char a[ID_LEN];
    char b[ID_LEN];
    int n, p;
    while (fgets(line, sizeof(line), stdin) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        sscanf(line, "%15s", cmd);
        if (strcmp(cmd, "QUIT") == 0)
        {
            printf("BYE\n");
            store_free(&store);
            return 0;
        }
        else if (strcmp(cmd, "IMPORT") == 0)
        {
            sscanf(line, "%*s %127s", file);
            cmd_import(&store, file);
        }
        else if (strcmp(cmd, "PRICE") == 0)
        {
            sscanf(line, "%*s %15s %d", pid, &price);
            cmd_price(&store, pid, price);
        }
        else if (strcmp(cmd, "QUERY") == 0)
        {
            sscanf(line, "%*s %15s", pid);
            cmd_query(&store, pid);
        }
        else if (strcmp(cmd, "REPORT") == 0)
            cmd_report(&store);
        else if (strcmp(cmd, "CART") == 0)
        {
            sscanf(line, "%*s %15s", cid);
            cmd_cart(&store, cid);
        }
        else if (strcmp(cmd, "ADD") == 0)
        {
            sscanf(line, "%*s %15s %15s %d", cid, pid, &qty);
            cmd_add(&store, cid, pid, qty);
        }
        else if (strcmp(cmd, "PROMO") == 0)
        {
            sscanf(line, "%*s %15s %d %15s %d", a, &n, b, &p);
            cmd_promo(&store, a, n, b, p);
        }
        else if (strcmp(cmd, "CHECKOUT") == 0)
        {
            sscanf(line, "%*s %15s", cid);
            cmd_checkout(&store, cid);
        }
        else if (strcmp(cmd, "SAVE") == 0)
        {
            sscanf(line, "%*s %127s", file);
            cmd_save(&store, file);
        }
        else if (strcmp(cmd, "LOAD") == 0)
        {
            sscanf(line, "%*s %127s", file);
            cmd_load(&store, file);
        }
    }
    store_free(&store);
    return 0;
}