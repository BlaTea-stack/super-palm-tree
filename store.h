#ifndef STORE_H
#define STORE_H

#define ID_LEN 16
#define NAME_LEN 32
#define LINE_LEN 132
#define PRICE_NONE (-1)
#define GIFT_STEP 1000
#define ACTIVE 1
#define INACTIVE 0

typedef struct Batch
{
    int id;
    int qty;
    int cost;
    struct Batch* next; 
} Batch;
typedef struct Product
{
    char id[ID_LEN];
    char name[NAME_LEN];
    int price;
    Batch *head;
    Batch *tail;
    struct Product* next;
} Product;
typedef struct CartItem
{
    char id[ID_LEN];
    int qty;
    struct CartItem* next;
} CartItem;
typedef struct Cart
{
    char id[ID_LEN];
    CartItem* items;
    struct Cart* next;
} Cart;
typedef struct Promo
{
    int status;
    char aid[ID_LEN];
    int n;
    char bid[ID_LEN];
    int p;
} Promo;
typedef struct Store
{
    Product* products;
    Cart* carts;
    int revenue;
    int cogs;
    int gift_cost;
    int next_batch_id;
    Promo promo;
} Store;

void store_init(Store* store);
void store_free(Store* store);
Product* get_or_create_product(Store* store, const char* id, const char* name);
void add_batch(Store* store, Product* product, int qty, int cost);
void cmd_import(Store* store, const char* filename);
Product* find_product(const Store* store, const char* id);
void cmd_price(const Store* store, const char* id, int price);
void cmd_query(const Store* store, const char* id);
int product_stock(const Product* product);
int product_value(const Product* product);
void cmd_report(const Store* store);
Cart* find_cart(const Store* store, const char* id);
void cmd_cart(Store* store, const char* id);
void cmd_add(Store* store, const char* cid, const char* pid, int qty);
void cmd_promo(Store* store, const char* a, int n, const char* b, int p);
void cmd_checkout(Store* store, const char* cid);
void cart_close(Store* store, const char* id);
int take_fifo(Product* product, int qty);
void cmd_save(const Store* store, const char* filename);
void cmd_load(Store* store, const char* filename);
void append_batch(Product* product, int id, int qty, int cost);
#endif