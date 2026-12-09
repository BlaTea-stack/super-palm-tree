#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int cart_qty(const Cart* cart, const char* pid)
{
    CartItem* cur = cart->items;
    while (cur != NULL && strcmp(cur->id, pid) != 0)
        cur = cur->next;
    if (cur == NULL)
        return 0;
    else
        return cur->qty;
}
static Product* gift_pick(const Store* store)
{
    Product* winner = NULL;
    Product* p;
    for (p = store->products; p != NULL; p = p->next)
    {
        if (p->price == PRICE_NONE || product_stock(p) == 0)
            continue;
        if (winner == NULL || p->price - p->head->cost < winner->price - winner->head->cost)
            winner = p;
    }
    return winner;
}
void cmd_checkout(Store* store, const char* cid)
{
    Cart* cart = find_cart(store, cid);
    if (cart == NULL)
    {
        printf("ERR NO_CART\n");
        return;
    }
    CartItem* item;
    for (item = cart->items; item != NULL; item = item->next)
    {
        Product* product = find_product(store, item->id);
        if (product->price == PRICE_NONE)
        {
            printf("ERR NO_PRICE\n");
            cart_close(store, cid);
            return;
        }
        if (item->qty > product_stock(product))
        {
            printf("ERR INSUFFICIENT %s\n", product->id);
            cart_close(store, cid);
            return;
        }
    }
    int discount = 0;
    int P = 0;
    long long total = 0;
    long long subtotal = 0;
    int cost = 0;
    int gift_cost = 0;
    int gift_given = 0;
    printf("RECEIPT %s\n", cid);
    if (store->promo.status == ACTIVE && cart_qty(cart, store->promo.aid) >= store->promo.n)
        discount = 1;
    CartItem* cur = cart->items;
    while (cur != NULL)
    {
        P = (discount && strcmp(cur->id, store->promo.bid) == 0) ? store->promo.p : 100;
        Product* product = find_product(store, cur->id);
        int price = product->price;
        subtotal = (price * cur->qty * P + 50) / 100;
        total += subtotal;
        cost += take_fifo(product, cur->qty);
        if (P == 100)
            printf("  %s x%d @%d = %lld\n", cur->id, cur->qty, price, subtotal);
        else
            printf("  %s x%d @%d *%d%% = %lld\n", cur->id, cur->qty, price, P, subtotal);
        cur = cur->next;
    }
    printf("TOTAL %lld\n", total);
    printf("COST %d\n", cost);
    int gifts = total / GIFT_STEP;
    for (int i = 0; i < gifts; i++)
    {
        Product* g = gift_pick(store);
        if (g == NULL)
            break;
        printf("GIFT %s @%d\n", g->id, g->head->cost);
        gift_cost += take_fifo(g, 1);
        gift_given++;
    }
    store->revenue += total;
    store->cogs += cost;
    store->gift_cost += gift_cost;
    if (gift_given == 0)
        printf("GIFT none\n");
    if (gifts - gift_given != 0)
        printf("GIFT_SHORT %d\n", gifts - gift_given);
    printf("PROFIT %lld\n", total - cost - gift_cost);
    cart_close(store, cid);
}