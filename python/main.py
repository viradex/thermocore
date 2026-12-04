import psutil
from PyLibreHardwareMonitor import Computer

computer = Computer(IsCpuEnabled=True)


cpu_usage = psutil.cpu_percent(interval=1)
memory = psutil.virtual_memory()
ram_used_gb = memory.used / (1024**3)

print(computer.cpu)

print(f"CPU: {cpu_usage:.1f}% | RAM: {ram_used_gb:.2f} GB")
