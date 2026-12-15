#include <fcntl.h>
#include "get_next_line.h"
#include <stdio.h>

int main(){
    int fd = open("./test", O_RDONLY);
   
    char *l1 = get_next_line(fd);
    printf("1: %s\n", l1);
    free(l1);

    char *l2 = get_next_line(fd);
    printf("2: %s\n", l2);
    free(l2);

    char *l3 = get_next_line(fd);
    printf("3: %s\n", l3);
    free(l3);
    
}