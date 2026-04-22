# 🖥️ PC Remote — ESP32-C3

Control remoto vía web para encender, apagar y reiniciar tu PC de escritorio, usando un **ESP32-C3** como servidor HTTP embebido con detección del estado real de la PC.

---

## ✨ Características

- **Encendido / Apagado remoto** mediante pulso corto al botón de power (600 ms)
- **Reset forzado** mediante pulso largo al botón de reset (5000 ms)
- **Detección de estado** de la PC leyendo el LED de encendido del gabinete (con debounce de 200 ms)
- **Uptime en tiempo real** mostrado en la interfaz web
- **Log de eventos** con timestamp (últimos 15 eventos)
- **Server-Sent Events (SSE)** para actualización automática de la UI sin polling
- **Portal de configuración Wi-Fi** integrado: se conecta a tu red o levanta un AP propio
- **Botón físico de reset** (BOOT) para borrar la configuración Wi-Fi y reiniciar

---

## 🔩 Hardware

| Componente | Descripción |
|---|---|
| ESP32-C3 | Microcontrolador principal con Wi-Fi |
| Optoacoplador (x2) | Aislamiento galvánico para el botón Power y Reset |
| Resistencia de pull-down | Para el pin del LED de estado (PIN_PLED) |

### Pines utilizados

| Pin GPIO | Función |
|---|---|
| `GPIO 10` | Salida → Optoacoplador botón Power (`PIN_PWR`) |
| `GPIO 3` | Entrada → LED de encendido del gabinete (`PIN_PLED`) |
| `GPIO 9` | Entrada → Botón físico BOOT/Reset (`RESET_BT`) |

> **Nota:** El LED de Power del gabinete se lee como `LOW` cuando la PC está encendida (lógica invertida según el hardware).

---

## 📡 Endpoints HTTP

| Ruta | Método | Acción |
|---|---|---|
| `/` | GET | Página de control web |
| `/power` | GET | Envía pulso corto de 600 ms (encender/apagar) |
| `/reset` | GET | Envía pulso largo de 5000 ms (reset forzado) |
| `/events` | SSE | Stream de estado y log en tiempo real |

---

## 🚀 Instalación y uso

### Dependencias (Arduino IDE / PlatformIO)

- [`ESPAsyncWebServer`](https://github.com/me-no-dev/ESPAsyncWebServer)
- [`AsyncTCP`](https://github.com/me-no-dev/AsyncTCP)
- [`AsyncFsWebServer`](https://github.com/cotestatnt/async-esp-fs-webserver)
- `LittleFS` (incluido en el core ESP32)

### Pasos

1. Clona este repositorio.
2. Abre el proyecto en Arduino IDE o PlatformIO.
3. Instala las dependencias listadas arriba.
4. Sube el sketch al ESP32-C3.
5. Al primer arranque, el dispositivo creará un Access Point llamado **`PC-Remote-C3`** (contraseña: `12345678`).
6. Conéctate al AP y accede a `192.168.4.1` para configurar tu red Wi-Fi.
7. Una vez conectado, accede a la IP asignada desde cualquier dispositivo en tu red.

---

## 🔐 Reset de configuración Wi-Fi

Mantén presionado el botón **BOOT** (GPIO 9) durante **más de 3 segundos** para borrar la configuración Wi-Fi almacenada y reiniciar el dispositivo.

---

## 📁 Estructura del proyecto

```
PC_Remote/
├── PC_Remote.ino     # Código principal
├── html_page.h       # Página HTML embebida
└── README.md
```

---

## 📜 Licencia

MIT — libre para uso personal y modificación.
