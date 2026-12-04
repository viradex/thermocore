import psutil
from PyLibreHardwareMonitor import Computer

# Use -1.0 over None for easier communication with Arduino
TEMP_UNAVAILABLE = -1.0


class SystemMonitor:
    """
    Gets certain data values from the device the program is running on. Some values may require administrative privileges to retrieve.
    """

    def __init__(self) -> None:
        # Only get CPU information to reduce startup time
        self.computer = Computer(IsCpuEnabled=True)

    def get_cpu_usage(self) -> float:
        """
        Gets the current total CPU utilization as a percentage (%), between 0-100 inclusive (not of any individual cores).
        """
        cpu_usage = psutil.cpu_percent(interval=None)
        return cpu_usage

    def get_ram_usage(self) -> float:
        """
        Gets the current total memory (RAM) utilization in gibibytes (GiB), between 0 to the total amount of memory installed in the system.
        """
        ram = psutil.virtual_memory()

        # Convert from bytes to gibibytes (not gigabytes)
        ram_usage = ram.used / (1024**3)
        return ram_usage

    def get_cpu_temperature(self) -> float:
        """
        Gets the current average temperature of all the CPU cores in the device, in degrees Celcius (°C).
        If the temperature is unable to be retrieved due to the device not having the appropriate sensors, or the program not
        having administrative privileges, `-1.0` is returned as a sentinel value.
        """
        # Get the first CPU
        cpu_data = next(iter(self.computer.cpu.values()), {})
        cpu_temp = cpu_data.get("Temperature", {}).get("Core Average")

        return cpu_temp if cpu_temp is not None else TEMP_UNAVAILABLE

    def get_all_readings(self) -> tuple[float, float, float]:
        """
        Gets the current CPU usage, RAM usage, and average temperature of the device in a single tuple, stored respectively,
        using the methods available individually in `SystemMonitor`.
        """
        return (self.get_cpu_usage(), self.get_ram_usage(), self.get_cpu_temperature())
