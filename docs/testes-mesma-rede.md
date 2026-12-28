# Testes na mesma rede

Ambiente: um único PC (WSL2 Ubuntu), tudo em 127.0.0.1 (interface loopback).

Comandos:
- ./receiver 6000
- ./udp_proxy 5000 127.0.0.1 6000 100
- ./sender 127.0.0.1 5000 100 3
- ./sender 127.0.0.1 5000 50 3

  | Verificação | Esperado | Obtido |
  |---|---|---|
  | Datagramas de 100 bytes | Descartados | 3 descartados |
  | Datagramas de 50 bytes | Encaminhados | 3 encaminhados e recebidos |
  | Totais do proxy | recebidos=6, encaminhados=3, descartados=3 | Igual |

Captura (tcpdump -i lo -n udp port 5000 or udp port 6000): 9 pacotes.
- 3 de 100 bytes só na porta 5000 (descartados, não chegam à 6000).
- 3 de 50 bytes na porta 5000 (entrada no proxy).
- 3 de 50 bytes na porta 6000 (saída do proxy, com outra porta de origem).

Observação: o receiver vê o proxy como remetente, porque o encaminhamento usa outro socket.
