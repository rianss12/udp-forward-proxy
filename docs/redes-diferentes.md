# Testes em redes diferentes

## Ambiente

- Sender: celular Samsung Galaxy S24 Ultra (Android), Termux, dados móveis (Wi-Fi desligado), IP Tailscale 100.111.14.127.
- Proxy e receiver: notebook pessoal (Windows 11, WSL2 Ubuntu, modo mirrored), Wi-Fi de casa, IP Tailscale 100.80.216.94.
- Conexão entre as redes: Tailscale (VPN ponto a ponto), usada apenas nos equipamentos pessoais.

## Procedimento

1. Receiver: `./receiver 6000`
2. Proxy: `./udp_proxy 5000 127.0.0.1 6000 100`
3. Sender (celular), nesta ordem:
   - `./sender 100.80.216.94 5000 50 3`
   - `./sender 100.80.216.94 5000 100 3`
   - `./sender 100.80.216.94 5000 50 3`

## Resultados

| Item | Esperado | Obtido |
|---|---|---|
| Pacotes enviados | 9 (3 de 50, 3 de 100, 3 de 50) | 9 |
| Pacotes de 100 bytes | descartados | 3 descartados |
| Pacotes de 50 bytes | encaminhados | 6 encaminhados |
| Recebidos pelo receiver | 6 | 6 (de 127.0.0.1) |
| Totais do proxy | recebidos=9 encaminhados=6 descartados=3 | igual |

## Observações

- O proxy e o receiver rodam na mesma máquina, mas o sender está em outra rede. O pacote atravessa a internet até o notebook pessoal pelo Tailscale.
- Como o encaminhamento usa outro socket, o receiver vê o proxy como remetente (127.0.0.1), não o celular. O IP original aparece apenas nos logs do proxy.
- O UDP não confirma a entrega: os envios só mostram sucesso no proxy e no receiver.
- O Tailscale foi usado apenas nos equipamentos pessoais. O notebook da Siemens não participou dos testes de rede.
