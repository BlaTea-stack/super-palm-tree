#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void store_init(Store* store)
{
    store->products = NULL;
    store->carts = NULL;
    store->revenue = 0;
    store->cogs = 0;
    store->gift_cost = 0;
    store->next_batch_id = 1;
    store->promo.status = INACTIVE;
    store->promo.aid[0] = '\0';
    store->promo.bid[0] = '\0';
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
    store->promo.aid[0] = '\0';
    store->promo.bid[0] = '\0';
}
Product* get_or_create_product(Store* store, const char* id, const char* name)
{
    Product* prev = NULL;
    Product* cur = store->products;
    while (cur != NULL && strcmp(cur->id, id) < 0)
    {
        prev = cur;
        cur = cur->next;
    }
    if (cur != NULL && strcmp(cur->id, id) == 0) // error occurs if cur == NULL and we take cur->id
        return cur;
    else
    {
        Product* product = (Product*)malloc(sizeof(Product));
        if (product == NULL)
            exit(1);
        strcpy(product->id, id);
        strcpy(product->name, name);
        product->price = PRICE_NONE;
        product->head = NULL;
        product->tail = NULL;
        product->next = cur;
        if (prev == NULL)
            store->products = product;
        else
            prev->next = product;
        return product;
    }
}
void append_batch(Product* product, int id, int qty, int cost)
{
    Batch* batch = (Batch*)malloc(sizeof(Batch));
    if (batch == NULL)
        exit(1);
    batch->id = id;
    batch->qty = qty;
    batch->cost = cost;
    batch->next = NULL;
    if (product->tail == NULL)
        product->head = batch;
    else
        product->tail->next = batch;
    product->tail = batch;
}
void add_batch(Store* store, Product* product, int qty, int cost)
{
    append_batch(product, store->next_batch_id, qty, cost);
    store->next_batch_id++;
}
Product* find_product(const Store* store, const char* id)
{
    Product* cur = store->products;
    while (cur != NULL && strcmp(cur->id, id) < 0)
        cur = cur->next;
    if (cur != NULL && strcmp(cur->id, id) == 0)
        return cur;
    return NULL;
}
void cmd_price(const Store* store, const char* id, int price)
{
    Product* product = find_product(store, id);
    if (product != NULL)
    {
        product->price = price;
        printf("OK PRICE %s %d\n", product->id, price);
    }
    else
        printf("ERR NO_PRODUCT\n");
}
int product_stock(const Product* product)
{
    int total = 0;
    Batch* cur = product->head;
    while (cur != NULL)
    {
        total += cur->qty;
        cur = cur->next;
    }
    return total;
}
int product_value(const Product* product)
{
    int value = 0;
    Batch* cur = product->head;
    while (cur != NULL)
    {
        value += cur->cost * cur->qty;
        cur = cur->next;
    }
    return value;
}
void cmd_promo(Store* store, const char* a, int n, const char* b, int p)
{
    store->promo.status = ACTIVE;
    strcpy(store->promo.aid, a);
    store->promo.n = n;
    strcpy(store->promo.bid, b);
    store->promo.p = p;
    printf("OK PROMO\n");
}
int take_fifo(Product* product, int qty)
{
    int cost = 0;
    while (qty > 0 && product->head != NULL)
    {
        Batch* batch = product->head;
        int taken = (qty < batch->qty) ? qty : batch->qty;
        cost += taken * batch->cost;
        batch->qty -= taken;
        qty -= taken;
        if (batch->qty == 0)
        {
            product->head = batch->next;
            if (product->head == NULL)
                product->tail = NULL;
            free(batch);
        }
    }
    return cost;
}