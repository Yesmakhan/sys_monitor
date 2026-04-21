import os
import socket
import subprocess
import time

def parse_kb_to_mb(string_value):
    kb_value = int(string_value)
    return kb_value / 1024

def parse_time(string_value):
    seconds = int(float(string_value))
    minutes = seconds // 60
    return (minutes, seconds % 60)

def get_sys_metrics():
    os.system('cls' if os.name == 'nt' else 'clear')

    try:
        # 1. Создаем TCP-сокет и подключаемся к нашему C++ серверу
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            s.connect(('127.0.0.1', 8080))
            
            # 2. Ждем данные от сервера (до 1024 байт) и декодируем их в строку
            raw_output = s.recv(1024).decode('utf-8').strip()
            
        # 3. Твоя старая добрая логика парсинга!
        SysInfo = raw_output.split(';')

        print(f"--- System Monitor Summary ---")
        if len(SysInfo) >= 3: # Убедимся, что пришло все 3 куска данных
            total = SysInfo[0].split()
            total_mb = parse_kb_to_mb(total[1])
            print(f"Total Memory: {total_mb:.2f} MB")
            
            free = SysInfo[1].split()
            free_mb = parse_kb_to_mb(free[1])
            print(f"Free Memory:  {free_mb:.2f} MB")
            
            used_mb = total_mb - free_mb
            used_mb_per = used_mb / total_mb * 100
            print(f"Used Memory:  {used_mb:.2f} MB  [{used_mb_per:.1f}%]")
            
            uptime = SysInfo[2].split()
            time_parsed = parse_time(uptime[1])
            print(f"Time: {time_parsed[0]} minutes {time_parsed[1]} seconds")
            
    except ConnectionRefusedError:
        print("--- System Monitor Summary ---")
        print("Ошибка: C++ сервер недоступен. Убедись, что Docker запущен на порту 8080.")
    except Exception as e:
        print(f"Неожиданная ошибка: {e}")

if __name__ == "__main__":
    while True:
        get_sys_metrics()
        time.sleep(5)