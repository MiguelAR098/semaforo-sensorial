# Backend de teste (Node.js + Express)

Servidor mínimo para validar o firmware do ESP32 sem depender do backend
completo da equipe. Guarda as últimas 200 leituras em memória (nada é
persistido em banco).

## Rodar

```bash
npm install
API_KEY=sua-chave node server.js
```

Sem `API_KEY`, a chave padrão é `troque-esta-chave`. Use a mesma chave em
`API_KEY` no firmware.

## Rotas

| Método | Rota                | Uso                                                    |
|--------|---------------------|--------------------------------------------------------|
| POST   | `/leituras/esp`     | Contrato final: `{ "id_sala": 1, "decibeis": 123.00 }`, header `x-api-key`, resposta `201` |
| POST   | `/api/dados-sensor` | Contrato antigo dos primeiros testes: `{ "salaId": 1, "decibeis": 123 }` |
| GET    | `/leituras`         | Últimas 50 leituras                                    |
| GET    | `/`                 | Health check                                           |

## Testar sem o ESP32

```bash
curl -i -X POST http://localhost:3000/leituras/esp \
  -H "Content-Type: application/json" \
  -H "x-api-key: troque-esta-chave" \
  -d '{"id_sala": 1, "decibeis": 123.00}'
```

## Próximo passo possível

Trocar o array em memória por um banco SQL (PostgreSQL ou MySQL) com uma
tabela de medições, por exemplo `medicoes_ruido(id, sala_id, amplitude,
data_registro)`, usando `pg` ou `mysql2`.
