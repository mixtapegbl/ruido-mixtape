# RUÍDO no navegador

`ruido.html` é o jogo inteiro em um arquivo só. Abre com dois cliques, sem internet e sem placa.

No celular Android, abra com o Chrome.

Não é uma cópia do jogo: é o mesmo `amp.ino` e o mesmo `pedal.ino`, compilados para o navegador.
As duas placas rodam na página, cada uma com a sua memória, e conversam pelo mesmo "rádio".

| Na placa | Na página |
|---|---|
| Telas 2.0", 0.96", OLED e LCD | desenhadas na página, ponto por ponto |
| ESP-NOW | a página leva a mensagem de uma para a outra |
| Cartão SD | mapas e sprites de `cartao_sd/`, dentro do arquivo |
| CAIXA | música e efeitos 8 bits com a mesma conta do teste 11 |
| LDR, DHT11 | interruptor, "Mão no sensor", temperatura e umidade |

## Refazer depois de mudar o jogo

```bash
pip install ziglang
bash faz.sh          # gera o ruido.html de novo
node testa.mjs       # joga 4 horas ao acaso
```

- `ajusta.py`: troca só o que é da placa. Se ele parar, é porque uma linha que ele procura mudou no `amp.ino`.
- `mundo.js`: liga as duas placas. `app.js`: controles, som e partida guardada. `pagina.html`: o desenho.
- `pecas/`: Wire, SD, ESP-NOW, DHT e as outras bibliotecas, em versão de mentira.
