/*
  Backend de teste (Node.js + Express) — Semáforo Sensorial
  ---------------------------------------------------------
  Servidor mínimo para validar o firmware do ESP32 sem depender do
  backend completo da equipe. Guarda as leituras em memória.

  Rotas:
    POST /leituras/esp      contrato final (id_sala, decibeis, header x-api-key)
    POST /api/dados-sensor  contrato antigo, usado nos primeiros testes (salaId, decibeis)
    GET  /leituras          lista as últimas leituras guardadas
    GET  /                  health check

  Uso:
    npm install
    API_KEY=sua-chave node server.js
*/

const express = require('express');

const app = express();
const PORT = process.env.PORT || 3000;
const API_KEY = process.env.API_KEY || 'troque-esta-chave';
const MAX_LEITURAS = 200;

const leituras = [];

app.use(express.json());

function guardar(idSala, decibeis) {
  const registro = {
    id_sala: idSala,
    decibeis,
    recebido_em: new Date().toISOString(),
  };
  leituras.push(registro);
  if (leituras.length > MAX_LEITURAS) leituras.shift();
  console.log(`[${registro.recebido_em}] sala ${idSala} -> ${decibeis}`);
  return registro;
}

// Contrato final: POST /leituras/esp
// Body: { "id_sala": 1, "decibeis": 123.00 }  |  Header: x-api-key  |  Resposta: 201
app.post('/leituras/esp', (req, res) => {
  if (req.get('x-api-key') !== API_KEY) {
    return res.status(401).json({ message: 'x-api-key inválida ou ausente.' });
  }

  const { id_sala, decibeis } = req.body || {};
  if (!Number.isInteger(id_sala) || typeof decibeis !== 'number') {
    return res
      .status(400)
      .json({ message: 'Campos obrigatórios: id_sala (inteiro) e decibeis (número).' });
  }

  return res.status(201).json(guardar(id_sala, decibeis));
});

// Contrato antigo (primeiros testes): POST /api/dados-sensor
// Body: { "salaId": 1, "decibeis": 123 }
app.post('/api/dados-sensor', (req, res) => {
  const { salaId, decibeis } = req.body || {};
  if (salaId === undefined || decibeis === undefined) {
    return res.status(400).json({ message: 'Requer salaId e decibeis.' });
  }
  return res.status(200).json(guardar(Number(salaId), Number(decibeis)));
});

app.get('/leituras', (req, res) => {
  res.json(leituras.slice(-50).reverse());
});

app.get('/', (req, res) => {
  res.send('Backend de teste do Semáforo Sensorial online.');
});

app.listen(PORT, '0.0.0.0', () => {
  console.log(`Servidor em http://0.0.0.0:${PORT}`);
  console.log('Aguardando POST em /leituras/esp e /api/dados-sensor');
});
