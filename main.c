#include <fcntl.h>
#include "get_next_line.h"
#include <stdio.h>

int main(){
    int fd = open("./file", O_RDONLY);
    char *res = get_next_line(fd);

    printf("%s\n", res);
    
}