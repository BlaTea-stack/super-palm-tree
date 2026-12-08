#include "store.h"
#include <stdio.h>
#include <stdlib.h>
void store_init(Store* store)
{
    store->products = NULL;
    store->carts = NULL;
    store->revenue = 0;
    store->cogs = 0;
    store->gift_cost = 0;
    store->next_batch_id = 1;
    store->promo.status = INACTIVE;
}
void store_free(Store* store)
{
    Product* p_prev = NULL;
    Product* p_cur = store->products;
    while (p_cur != NULL)
    {
        Batch* b_prev = NULL;
        Batch* b_cur = p_cur->head;
        while (b_cur != NULL)
        {
            b_prev = b_cur;
            b_cur = b_cur->next;
            free(b_prev);
        }
        p_prev = p_cur;
        p_cur = p_cur->next;
        free(p_prev);
    }
    store->products = NULL; // products done
    Cart* c_prev = NULL;
    Cart* c_cur = store->carts;
    while (c_cur != NULL)
    {
        CartItem* ci_prev = NULL;
        CartItem* ci_cur = c_cur->items;
        while (ci_cur != NULL)
        {
            ci_prev = ci_cur;
            ci_cur = ci_cur->next;
            free(ci_prev);
        }
        c_prev = c_cur;
        c_cur = c_cur->next;
        free(c_prev);
    }
    store->carts = NULL; // carts done
    store->revenue = 0;
    store->cogs = 0;
    store->gift_cost = 0;
    store->next_batch_id = 1;
    store->promo.status = INACTIVE;
}