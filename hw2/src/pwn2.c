#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(){
    int8_t size;
    char flag[16];
    char buf[128];
    memset(flag,7,16);
    memset(buf, 0, 128);
    fread(&size, 1, 1, stdin);
    if (size >= 128) {
        return 0;
    }
    fread(buf, size, 1, stdin);
    printf("%s", buf);
return 0;