# C++ System Monitor
A lightweight system monitoring tool that uses a C++ agent to fetch Linux kernel metrics and a Python script to visualize them.

## Features
- **C++ Agent**: Reads `/proc/meminfo` and `/proc/uptime`.
- **Python Manager**: Parses data, calculates used memory percentage, and formats uptime.
- **Dockerized**: Runs in an isolated Linux environment.

## How to Run
1. Build the Docker image: `docker build -t sys-agent .`
2. Run the monitor: `python monitor.py`