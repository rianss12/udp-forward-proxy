# UDP Forward Proxy com filtro por tamanho de datagrama
Implementação, em C, de um proxy UDP forward. O proxy recebe datagramas, verifica o tamanho do payload e encaminha ao destino apenas os que não têm o tamanho configurado para descarte. Trabalho final da disciplina de Redes de Computadores (Prof. Arlindo, UNIFESP).
## Componentes
| Programa | Arquivo | Função |
|:--|:--|:--|
| Sender | `src/sender.c` | Envia N datagramas UDP de tamanho fixo para o proxy |
| Proxy | `src/udp_proxy.c` | Recebe os datagramas, descarta os de tamanho `N` e encaminha os demais sem alterações |
| Receiver | `src/receiver.c` | Recebe os datagramas encaminhados e mostra tamanho e origem de cada um |
## Requisitos
- Linux (ou WSL com Ubuntu, usado nos testes)
- `gcc`
- Para o teste entre redes diferentes: Tailscale instalado em todos os dispositivos, na mesma conta
## Compilação
```bash
gcc -Wall -o sender src/sender.c
gcc -Wall -o udp_proxy src/udp_proxy.c
gcc -Wall -o receiver src/receiver.c
```
No Android (Termux), instale `clang` e compile com `clang -Wall -o sender src/sender.c` (o mesmo vale para o receiver, se rodar no tablet).
## Uso
Ordem recomendada: receiver, proxy e depois sender.
**Receiver** (porta de escuta):
```bash
./receiver 6000
```
**Proxy** (porta de escuta, IP e porta do receiver, tamanho a descartar):
```bash
./udp_proxy 5000 <IP_DO_RECEIVER> 6000 100
```
**Sender** (IP e porta do proxy, tamanho do payload em bytes, quantidade de envios):
```bash
./sender <IP_DO_PROXY> 5000 100 3   # 3 datagramas de 100 bytes (descartados)
./sender <IP_DO_PROXY> 5000 50 6    # 6 datagramas de 50 bytes (encaminhados)
```
O proxy mostra `[DESCARTADO]` para os datagramas de tamanho `N` e `[ENCAMINHADO]` para os demais. Ao encerrar com `Ctrl+C`, mostra os totais de recebidos, encaminhados e descartados.
## Topologia dos testes
| Papel | Dispositivo | IP Tailscale |
|:--|:--|:--|
| Sender | Celular Samsung Galaxy S24 Ultra (Termux), Wi-Fi | 100.111.14.127 |
| Proxy | Notebook ASUS X510URR (Ubuntu via WSL), Wi-Fi | 100.80.216.94 |
| Receiver | Tablet Galaxy Tab S9 FE (Termux), dados móveis | 100.108.49.110 |
O sender e o proxy estão na rede Wi-Fi doméstica. O receiver está na rede de dados móveis. Os três se comunicam pela VPN Tailscale, então os componentes ficam em redes diferentes, como exigido.
Comandos usados no teste entre redes:
```bash
# Receiver (tablet, Termux)
./receiver 6000
# Proxy (notebook, WSL): destino é o receiver pelo IP Tailscale
./udp_proxy 5000 100.108.49.110 6000 100
# Sender (celular, Termux): envia ao proxy pelo IP Tailscale
./sender 100.80.216.94 5000 100 3
./sender 100.80.216.94 5000 50 6
```
## Resultado do teste entre redes diferentes
| Envio | Tamanho | Quantidade | Resultado no proxy |
|:--|:--|:--|:--|
| 1 | 100 bytes | 3 | Descartados |
| 2 | 50 bytes | 6 | Encaminhados a 100.108.49.110:6000 |
Totais no proxy: `recebidos=9 encaminhados=6 descartados=3`. O receiver recebeu os 6 datagramas de 50 bytes, com origem 100.80.216.94.
## Testes
- **Mesma rede:** os três programas rodaram em um notebook com Ubuntu via WSL.
- **Redes diferentes:** sender no celular (Termux), proxy e receiver no ambiente acima, conectados pela VPN Tailscale.
Relatório técnico completo: `relatorio_udp_proxy.pdf`. Logs de prova: `docs/logs/`.
## Estrutura
```
src/
  sender.c
  receiver.c
  udp_proxy.c
docs/
  logs/
  diario.md
  redes-diferentes.md
  testes-mesma-rede.md
relatorio_udp_proxy.pdf
README.md
```
## Limitações
- O filtro usa apenas o tamanho do payload.
- O UDP não garante entrega. O receiver não tem números de sequência, então não identifica quais datagramas se perderam.
- Não há autenticação: qualquer origem que alcance a porta do proxy pode enviar datagramas.
- O proxy processa um datagrama por vez.
Restricted © Siemens 2026
·
Corporate Information(opens in new tab)
·
Pri
