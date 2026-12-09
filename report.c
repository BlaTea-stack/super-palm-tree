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
void cmd_report(const Store* store)
{
    printf("REPORT\n");
    Product* p_cur = store->products;
    int stocks = 0;
    while (p_cur != NULL)
    {
        stocks = product_stock(p_cur);
        if (stocks > 0)
            printf("  %s stock=%d value=%d\n", p_cur->id, stocks, product_value(p_cur));
        p_cur = p_cur->next;
    }
    printf("REVENUE %d\n", store->revenue);
    printf("COGS %d\n", store->cogs);
    printf("GIFTCOST %d\n", store->gift_cost);
    printf("PROFIT %d\n", store->revenue - store->cogs - store->gift_cost);
}