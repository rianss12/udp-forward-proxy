#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <signal.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define BUF_SIZE 65536

/* Flag alterada pelo handler de Ctrl+C. sig_atomic_t é seguro para sinais. */
static volatile sig_atomic_t rodando = 1;

static void ao_sinal(int sig) {
    (void)sig;
    rodando = 0;
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Uso: %s <porta_proxy> <ip_destino> <porta_destino> <tamanho_descarte>\n", argv[0]);
        return 1;
    }

    int porta_proxy = atoi(argv[1]);
    const char *ip_destino = argv[2];
    int porta_destino = atoi(argv[3]);
    long tamanho_descarte = atol(argv[4]);

    if (tamanho_descarte < 0) {
        fprintf(stderr, "tamanho_descarte não pode ser negativo\n");
        return 1;
    }

    /* Ctrl+C não mata o processo: marca rodando = 0 e interrompe o recvfrom */
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = ao_sinal;
    sigaction(SIGINT, &sa, NULL);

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

    /* Socket de saída e endereço do destino */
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

    printf("Proxy na porta %d -> %s:%d | descartar payloads de %ld bytes\n",
           porta_proxy, ip_destino, porta_destino, tamanho_descarte);

    unsigned long recebidos = 0, encaminhados = 0, descartados = 0;
    static char buf[BUF_SIZE];

    while (rodando) {
        struct sockaddr_in remetente;
        socklen_t tam_rem = sizeof(remetente);

        ssize_t n = recvfrom(sock_in, buf, sizeof(buf), 0,
                             (struct sockaddr *)&remetente, &tam_rem);
        if (n < 0) {
            if (errno == EINTR) break;   /* Ctrl+C chegou aqui */
            perror("recvfrom");
            continue;
        }
        recebidos++;

        if (n == tamanho_descarte) {
            descartados++;
            printf("[DESCARTADO] %s:%d | %zd bytes\n",
                   inet_ntoa(remetente.sin_addr), ntohs(remetente.sin_port), n);
            continue;
        }

        if (sendto(sock_out, buf, n, 0,
                   (struct sockaddr *)&addr_dest, sizeof(addr_dest)) < 0) {
            perror("sendto");
            continue;
        }
        encaminhados++;
        printf("[ENCAMINHADO] %s:%d -> %s:%d | %zd bytes\n",
               inet_ntoa(remetente.sin_addr), ntohs(remetente.sin_port),
               ip_destino, porta_destino, n);
    }

    printf("\nTotais: recebidos=%lu encaminhados=%lu descartados=%lu\n",
           recebidos, encaminhados, descartados);

    close(sock_in);
    close(sock_out);
    return 0;
}
