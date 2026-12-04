import time

from system_monitor import SystemMonitor


def main() -> None:
    print("Initializing, please wait...")
    system = SystemMonitor()

    try:
        while True:
            # Start measuring execution time
            start_time = time.perf_counter()
            cpu, ram, temp = system.get_all_readings()

            print(f"CPU: {cpu:.1f}% | RAM: {ram:.2f} GB | Temperature: {temp:.1f} °C")

            # Rather than using fixed time.sleep(1), get the execution time of retrieving
            # data and subtract from 1 to ensure the values are outputted at 1Hz
            elapsed = time.perf_counter() - start_time
            time.sleep(max(0, 1.0 - elapsed))
    except KeyboardInterrupt:
        print("Stopping...")


if __name__ == "__main__":
    main()
