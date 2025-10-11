#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>

int main(){
        int vaultf = -1;
        while (vaultf <= 0){
                vaultf = open("/challenge/vault", O_RDONLY);
        }

        printf("got vaultf = %d", vaultf);

        int readint = 0;
        char* buf[1028];

        while (readint <= 0){
                readint = read(vaultf, buf, 1028);
                sleep(1);
                printf("%s", buf);
                readint = 0;
        }


        return 0;
}