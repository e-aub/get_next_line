#ifndef GNL
    #define GNL

    #ifndef MAX_FD
        #define MAX_FD 1024
    #endif

    #ifndef BUFFER_SIZE
        #define BUFFER_SIZE 1024
    #endif
    
    #include <unistd.h>
    #include <stdlib.h>
    #include <stdint.h>

    char *get_next_line(int fd);

    
    typedef struct s_meta{
        int fd;
        size_t cap;
        size_t len;
        char   *buff;
    }t_meta;

#endif


