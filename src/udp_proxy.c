#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define BUF_SIZE 65536

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Uso: %s <porta_proxy> <ip_destino> <porta_destino> <tamanho_descarte>\n", argv[0]);
        return 1;
    }

    int porta_proxy = atoi(argv[1]);
    const char *ip_destino = argv[2];
    int porta_destino = atoi(argv[3]);
    /* argv[4] (tamanho_descarte) ainda não é usado: o filtro entra na próxima etapa */

    /* Socket que escuta na porta do proxy */
    int sock_in = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_in < 0) { perror("socket"); return 1; }

    struct sockaddr_in addr_local;
    memset(&addr_local, 0, sizeof(addr_local));
    addr_local.sin_family = AF_INET;
    addr_local.sin_addr.s_addr = htonl(INADDR_ANY);
    addr_local.sin_port = htons(porta_proxy);
    if (bind(sock_in, (struct sockaddr *)&addr_local, sizeof(addr_local)) < 0) {
        perror("bind");
        return 1;
    }

    /* Socket para encaminhar ao destino */
    int sock_out = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_out < 0) { perror("socket"); return 1; }

    struct sockaddr_in addr_dest;
    memset(&addr_dest, 0, sizeof(addr_dest));
    addr_dest.sin_family = AF_INET;
    addr_dest.sin_port = htons(porta_destino);
    if (inet_pton(AF_INET, ip_destino, &addr_dest.sin_addr) != 1) {
        fprintf(stderr, "IP de destino inválido: %s\n", ip_destino);
        return 1;
    }

    printf("Proxy ouvindo na porta %d, encaminhando para %s:%d\n",
           porta_proxy, ip_destino, porta_destino);

    static char buf[BUF_SIZE];
    for (;;) {
        struct sockaddr_in remetente;
        socklen_t tam_rem = sizeof(remetente);

        ssize_t n = recvfrom(sock_in, buf, sizeof(buf), 0,
                             (struct sockaddr *)&remetente, &tam_rem);
        if (n < 0) { perror("recvfrom"); continue; }

        /* Encaminha o payload sem alterações */
        if (sendto(sock_out, buf, n, 0,
                   (struct sockaddr *)&addr_dest, sizeof(addr_dest)) < 0) {
            perror("sendto");
            continue;
        }

        printf("Encaminhado %zd bytes de %s:%d\n", n,
               inet_ntoa(remetente.sin_addr), ntohs(remetente.sin_port));
    }
}
