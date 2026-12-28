#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define MAX_PAYLOAD 65507

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Uso: %s <ip_proxy> <porta_proxy> <tamanho> <quantidade>\n", argv[0]);
        return 1;
    }

    const char *ip = argv[1];
    int porta = atoi(argv[2]);
    long tamanho = atol(argv[3]);
    int quantidade = atoi(argv[4]);

    if (tamanho < 0 || tamanho > MAX_PAYLOAD || quantidade <= 0) {
        fprintf(stderr, "tamanho deve estar entre 0 e %d, e quantidade deve ser > 0\n", MAX_PAYLOAD);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) { perror("socket"); return 1; }

    struct sockaddr_in dest;
    memset(&dest, 0, sizeof(dest));
    dest.sin_family = AF_INET;
    dest.sin_port = htons(porta);
    if (inet_pton(AF_INET, ip, &dest.sin_addr) != 1) {
        fprintf(stderr, "IP inválido: %s\n", ip);
        return 1;
    }

    char *payload = malloc(tamanho > 0 ? tamanho : 1);
    if (!payload) { perror("malloc"); return 1; }
    memset(payload, 'A', tamanho);

    for (int i = 1; i <= quantidade; i++) {
        if (sendto(sock, payload, tamanho, 0, (struct sockaddr *)&dest, sizeof(dest)) < 0) {
            perror("sendto");
            break;
        }
        printf("Enviado %d/%d: %ld bytes para %s:%d\n", i, quantidade, tamanho, ip, porta);
        usleep(100000);
    }

    free(payload);
    close(sock);
    return 0;
}
