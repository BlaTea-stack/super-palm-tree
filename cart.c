#include "store.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
Cart* find_cart(const Store* store, const char* id)
{
    Cart* cur = store->carts;
    while (cur != NULL && strcmp(cur->id, id) < 0)
        cur = cur->next;
    if (cur != NULL && strcmp(cur->id, id) == 0)
        return cur;
    else
        return NULL;
}
void cmd_cart(Store* store, const char* id)
{
    Cart* prev = NULL;
    Cart* cur = store->carts;
    while (cur != NULL && strcmp(cur->id, id) < 0)
    {
        prev = cur;
        cur = cur->next;
    }
    Cart* cart = (Cart*)malloc(sizeof(Cart));
    if (cart == NULL)
        exit(1);
    strcpy(cart->id, id);
    cart->items = NULL;
    cart->next = cur;
    if (prev == NULL)
        store->carts = cart;
    else
        prev->next = cart;
    printf("OK CART %s\n", id);
}
void cmd_add(Store* store, const char* cid, const char* pid, int qty)
{
    Cart* cart = find_cart(store, cid);
    if (cart == NULL)
    {
        printf("ERR NO_CART\n");
        return;
    }
    Product* product = find_product(store, pid);
    if (product == NULL)
    {
        printf("ERR NO_PRODUCT\n");
        return;
    }
    CartItem* prev = NULL;
    CartItem* ci_cur = cart->items;
    while (ci_cur != NULL && strcmp(ci_cur->id, pid) < 0)
    {
        prev = ci_cur;
        ci_cur = ci_cur->next;
    }
    if (ci_cur != NULL && strcmp(ci_cur->id, pid) == 0)
    {
        ci_cur->qty += qty;
        printf("OK ADD %s %s %d\n", cid, pid, ci_cur->qty);
        return;
    }
    CartItem* item = (CartItem*)malloc(sizeof(CartItem));
    if (item == NULL)
        exit(1);
    strcpy(item->id, pid);
    item->qty = qty;
    item->next = ci_cur;
    if (prev == NULL)
        cart->items = item;
    else
        prev->next = item;
    printf("OK ADD %s %s %d\n", cid, pid, qty);
    return;
}
void cart_close(Store* store, const char* id)
{
    Cart* c_prev = NULL;
    Cart* c_cur = store->carts;
    while (c_cur != NULL && strcmp(c_cur->id, id) != 0)
    {
        c_prev = c_cur;
        c_cur = c_cur->next;
    }
    if (c_cur == NULL)
        return;
    CartItem* prev = NULL;
    CartItem* cur = c_cur->items;
    while (cur != NULL)
    {
        prev = cur;
        cur = cur->next;
        free(prev);
    }
    if (c_prev == NULL)
        store->carts = c_cur->next;
    else
        c_prev->next = c_cur->next;
    free(c_cur);
}