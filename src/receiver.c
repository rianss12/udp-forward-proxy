#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <porta>\n", argv[0]);
        return 1;
    }

    /* 1. Cria o socket UDP (SOCK_DGRAM) */
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0) { perror("socket"); return 1; }

    /* 2. Associa o socket a uma porta local (bind) */
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);  /* aceita de qualquer interface */
    addr.sin_port = htons(atoi(argv[1]));      /* porta em ordem de rede */

    if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }

    printf("Receiver ouvindo na porta %s\n", argv[1]);

    /* 3. Fica em loop recebendo datagramas */
    static char buf[65536];
    for (;;) {
        struct sockaddr_in origem;
        socklen_t tam_origem = sizeof(origem);

        ssize_t n = recvfrom(s, buf, sizeof(buf), 0,
                             (struct sockaddr *)&origem, &tam_origem);
        if (n < 0) { perror("recvfrom"); continue; }

        printf("Recebido %zd bytes de %s:%d\n", n,
               inet_ntoa(origem.sin_addr), ntohs(origem.sin_port));
    }
}
