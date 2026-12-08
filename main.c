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
    }
    store_free(&store);
    return 0;
}