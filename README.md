# C++ System Monitor (Client-Server Architecture)
A lightweight, low-overhead system monitoring tool. 

## Architecture
- **Server (C++ / Docker):** A daemon running in an isolated Linux container, listening on a TCP socket (port 8080). It reads raw metrics from `/proc/meminfo` and `/proc/uptime`.
- **Client (Python):** Connects via TCP socket to fetch data, calculates utilization, and provides a real-time terminal UI.

## How to Run

1. **Build the server image:**
   `docker build -t sys-agent .`

2. **Start the C++ Server (Terminal 1):**
   `docker run -p 8080:8080 --rm sys-agent`

3. **Start the Python Client (Terminal 2):**
   `python monitor.py`