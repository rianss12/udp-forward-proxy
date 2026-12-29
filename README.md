# UDP Forward Proxy com filtro por tamanho de datagrama

Implementação, em C, de um proxy UDP forward que recebe datagramas, verifica o tamanho do payload e encaminha ao destino apenas os que não correspondem ao tamanho configurado para descarte.

Trabalho final da disciplina de Redes de Computadores (UNIFESP, Prof. Arlindo), de Rian Silva Santos.

## Programas

| Programa | Arquivo | Função |
|:--|:--|:--|
| Sender | `src/sender.c` | Envia datagramas UDP com payload de tamanho fixo para o proxy |
| Proxy | `src/udp_proxy.c` | Recebe os datagramas, descarta os de tamanho `N` e encaminha os demais sem alterações |
| Receiver | `src/receiver.c` | Recebe os datagramas encaminhados e mostra tamanho e origem de cada um |

## Requisitos

- Linux (ou WSL com Ubuntu, usado nos testes)
- `gcc`

## Compilação

```bash
gcc -Wall -o sender src/sender.c
gcc -Wall -o udp_proxy src/udp_proxy.c
gcc -Wall -o receiver src/receiver.c
```

## Uso

Ordem recomendada: receiver, proxy e depois sender.

**Receiver** (porta de escuta):

```bash
./receiver 6000
```

**Proxy** (porta de escuta, IP e porta do receiver, tamanho a descartar):

```bash
./udp_proxy 5000 192.168.1.100 6000 100
```

**Sender** (IP e porta do proxy, tamanho do payload em bytes, quantidade de envios):

```bash
./sender 192.168.1.50 5000 50 3
```

Neste exemplo, o sender envia 3 datagramas de 50 bytes ao proxy, e o proxy encaminha todos ao receiver. Datagramas de 100 bytes seriam descartados e exibidos como `[DESCARTADO]`.

Ao encerrar o proxy com `Ctrl+C`, ele mostra os totais de recebidos, encaminhados e descartados.

### Teste rápido na mesma máquina

Com três terminais abertos na mesma máquina:

```bash
./receiver 6000
./udp_proxy 5000 127.0.0.1 6000 100
./sender 127.0.0.1 5000 50 3
```

### Teste entre redes diferentes

- Libere a porta UDP do proxy (5000, no exemplo) no firewall da máquina que executa o proxy.
- As máquinas precisam estar na mesma VPN (o teste usou Tailscale).
- Use o IP da VPN no sender e no proxy, não o IP local da rede.

## Testes

- **Mesma rede:** os três programas rodaram em um notebook com Ubuntu via WSL.
- **Redes diferentes:** o sender rodou em um celular Android (Termux), e o proxy e o receiver em um notebook com Ubuntu via WSL, conectados pela VPN Tailscale.

Os detalhes dos testes estão em `docs/testes-mesma-rede.md` e `docs/redes-diferentes.md`.

## Estrutura

```
src/
  sender.c
  receiver.c
  udp_proxy.c
docs/
  diario.md
  redes-diferentes.md
  testes-mesma-rede.md
.gitignore
README.md
```

## Limitações

- O filtro usa apenas o tamanho do payload.
- O UDP não garante entrega. O receiver não tem números de sequência, então não identifica quais datagramas se perderam.
- Não há autenticação: qualquer origem que alcance a porta do proxy pode enviar datagramas.
- O proxy processa um datagrama por vez.
- Os testes usaram payloads de 50 e 100 bytes, então a fragmentação IP não foi medida.
