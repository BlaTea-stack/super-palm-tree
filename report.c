#include "store.h"
#include <stdio.h>
#include <stdlib.h>
void cmd_query(const Store* store, const char* id)
{
    Product* product = find_product(store, id);
    if (product == NULL)
    {
        printf("ERR NO_PRODUCT\n");
        return;
    }
    else
    {
        int total = product_stock(product);
        if (product->price == PRICE_NONE)
            printf("QUERY %s %s price=none stock=%d\n", product->id, product->name, total);
        else
            printf("QUERY %s %s price=%d stock=%d\n", product->id, product->name, product->price, total);
        Batch* cur = product->head;
        while (cur != NULL)
        {
            printf("  #%d qty=%d cost=%d\n", cur->id, cur->qty, cur->cost);
            cur = cur->next;
        }
    }
}