"""
Backend simulado — Semáforo Sensorial
======================================
Servidor Flask criado para simular o back-end real do projeto durante a
fase de mock (antes da chegada dos componentes físicos). Recebe os dados
enviados pelo firmware em firmware/mock-simulacao, guarda um histórico em
memória por sala e expõe um dashboard web simples para acompanhar os
valores em tempo real.

Não é o back-end de produção do projeto (esse foi desenvolvido pela
equipe de Back-end em Node.js, conforme o plano de trabalho) — serve como
registro de como a integração ESP32 <-> servidor foi validada pela
equipe de Hardware.

Como rodar:
    pip install -r requirements.txt
    python app.py

O servidor sobe em http://0.0.0.0:5000 e o dashboard fica em "/".
"""

from flask import Flask, request, jsonify, render_template_string
from collections import defaultdict

app = Flask(__name__)

# Histórico em memória: { "Sala 01": [ {timestamp, time, level_db, color, state}, ... ] }
room_history = defaultdict(list)
history_max_length = 50  # limite de registros por sala

# === Endpoints API ===

@app.route("/api/dados", methods=["POST"])
def receber_dados():
    data = request.get_json()
    if not data:
        return jsonify({"error": "JSON inválido"}), 400

    device = data.get("device_id", "desconhecido")
    room = data.get("room", "desconhecida")
    level = data.get("level_db")
    timestamp = data.get("timestamp", 0)
    time_str = data.get("time", "")

    try:
        level_float = float(level)
    except (TypeError, ValueError):
        level_float = 0.0

    # Define cor e estado
    if level_float <= 50:
        color = [0, 255, 0]       # Verde
        state = "calmo"
    elif level_float <= 65:
        color = [0, 0, 255]       # Azul
        state = "moderado"
    else:
        color = [255, 105, 180]   # Rosa
        state = "muito barulho"

    # Registro histórico
    record = {
        "device_id": device,
        "timestamp": timestamp,
        "time": time_str,
        "level_db": round(level_float, 2),
        "color": color,
        "state": state
    }

    room_history[room].append(record)
    if len(room_history[room]) > history_max_length:
        room_history[room].pop(0)

    print(f"[{time_str}] {device} ({room}) -> {level_float} dB | LED: {color} | State: {state}")

    return jsonify({"color": color, "state": state})


@app.route("/api/historico/<room>")
def ver_historico(room):
    history = room_history.get(room, [])
    return jsonify(history)


# === Dashboard Web ===

DASHBOARD_HTML = """
<!DOCTYPE html>
<html>
<head>
    <title>Dashboard Semáforo de Ruído</title>
    <style>
        body { font-family: Arial; background: #f0f0f0; padding: 20px; }
        h1 { text-align: center; }
        .room { margin-bottom: 20px; padding: 10px; background: white; border-radius: 8px; }
        .room h2 { margin: 0; }
        .level { font-size: 24px; font-weight: bold; }
        .led { display: inline-block; width: 24px; height: 24px; border-radius: 50%; margin-left: 10px; vertical-align: middle; }
        table { width: 100%; border-collapse: collapse; margin-top: 10px; }
        th, td { border: 1px solid #ccc; padding: 5px; text-align: center; }
    </style>
</head>
<body>
    <h1>Dashboard Semáforo de Ruído</h1>
    <div id="rooms"></div>

<script>
function fetchData() {
    fetch('/api/lista_salas')
        .then(resp => resp.json())
        .then(data => {
            const container = document.getElementById('rooms');
            container.innerHTML = '';
            data.salas.forEach(room => {
                fetch(`/api/historico/${encodeURIComponent(room)}`)
                    .then(resp => resp.json())
                    .then(hist => {
                        if (hist.length === 0) return;
                        const last = hist[hist.length - 1];
                        const color = `rgb(${last.color[0]},${last.color[1]},${last.color[2]})`;
                        const div = document.createElement('div');
                        div.className = 'room';
                        div.innerHTML = `
                            <h2>${room} <span class="led" style="background:${color}"></span></h2>
                            <div class="level">${last.level_db} dB (${last.state}) - ${last.time}</div>
                            <table>
                                <tr><th>Hora</th><th>dB</th><th>Estado</th></tr>
                                ${hist.slice(-10).reverse().map(r => `<tr><td>${r.time}</td><td>${r.level_db}</td><td>${r.state}</td></tr>`).join('')}
                            </table>
                        `;
                        container.appendChild(div);
                    });
            });
        });
}

// Atualiza a cada 3 segundos
setInterval(fetchData, 3000);
fetchData();
</script>
</body>
</html>
"""


@app.route("/")
def dashboard():
    return render_template_string(DASHBOARD_HTML)


@app.route("/api/lista_salas")
def lista_salas():
    return jsonify({"salas": list(room_history.keys())})


# === Main ===
if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=True)
