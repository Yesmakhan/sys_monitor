import os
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
    result = subprocess.run(
        ["docker", "run", "--rm", "sys-agent"],
        capture_output=True,
        text=True
    )

    if result.returncode == 0:
        raw_output = result.stdout.strip()

        SysInfo = raw_output.split(';')
        print(f"--- System Monitor Summary ---")
        if len(SysInfo) >= 2:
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
            time = parse_time(uptime[1])
            minutes = time[0]
            seconds = time[1]
            print(f"Time: {minutes} minutes {seconds} seconds")

    else:
        os.system('cls' if os.name == 'nt' else 'clear')
        print("Ошибка при запуске C++ агента")

if __name__ == "__main__":
    while True:
        os.system('cls' if os.name == 'nt' else 'clear')
        get_sys_metrics()
        time.sleep(5)