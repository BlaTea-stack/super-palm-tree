#include "store.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    Store store;
    store_init(&store);
    char line[LINE_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        if (strcmp(line, "QUIT") == 0)
        {
            printf("BYE\n");
            store_free(&store);
            return 0;
        }
    }
    store_free(&store);
    return 0;
}