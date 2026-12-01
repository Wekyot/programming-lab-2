#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;

    int32_t key;
    int32_t res;
    while (scanf("%31s", cmd) == 1) {
        if (!strcmp(cmd,"INSERT")){
            if (scanf("%" SCNd32, &key) == 1){
                avlset_insert(set, key);
            }
        }
        else if (!strcmp(cmd,"DELETE")){
            if (scanf("%" SCNd32, &key) == 1){
                avlset_delete(set, key);
            }
        }
        else if (!strcmp(cmd,"EXISTS")){
            if (scanf("%" SCNd32, &key) == 1){
                printf("%s\n", avlset_exists(set, key) ? "true" : "false");
            }
        }
        else if (!strcmp(cmd,"NEXT")){
            if (scanf("%" SCNd32, &key) == 1){
                if (avlset_next(set, key, &res)){
                    printf("%" SCNd32 "\n", res);
                }
                else printf("none\n");
            }
        }
        else if (!strcmp(cmd,"PREV")){
            if (scanf("%" SCNd32, &key) == 1){
                if (avlset_prev(set, key, &res)){
                    printf("%" SCNd32 "\n", res);
                }
                else printf("none\n");
            }
        }
        else if (!strcmp(cmd,"KTH")){
            uint32_t k;
            if (scanf("%" SCNu32, &k) == 1){
                if (avlset_kth(set, k, &res)){
                    printf("%" SCNd32 "\n", res);
                }
                else printf("none\n");
            }
        }
        else if (!strcmp(cmd,"RANK")){
            if (scanf("%" SCNd32, &key) == 1){
                printf("%" SCNu32 "\n", avlset_rank(set,key));
            }
        }
        else if (!strcmp(cmd,"RANGE_COUNT")){
            int32_t left, right;
            if (scanf("%" SCNd32 " %" SCNd32, &left, &right) == 2){
                printf("%" SCNu32 "\n", avlset_range_count(set, left, right));
            }
        }
    }
    avlset_destroy(set);
    return status;
}
