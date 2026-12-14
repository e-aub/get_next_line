#include <fcntl.h>
#include "get_next_line.h"
#include <stdio.h>

int main(){
    int fd = open("./file", O_RDONLY);
   

    printf("1: %s\n", get_next_line(fd));
    printf("2: %s\n", get_next_line(fd));
    printf("3: %s\n", get_next_line(fd));

    
}