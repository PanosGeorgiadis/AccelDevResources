import ctypes
import time

# Flags for SetThreadExecutionState
ES_CONTINUOUS = 0x80000000
ES_DISPLAY_REQUIRED = 0x00000002

def keep_monitor_on():
    # This will keep the display on until the script ends
    while True:
        # Tell Windows that the display is required
        ctypes.windll.kernel32.SetThreadExecutionState(ES_CONTINUOUS | ES_DISPLAY_REQUIRED)
        time.sleep(30)  # Repeat every 30 seconds

if __name__ == "__main__":
    print("Keeping monitor ON. Press Ctrl+C to stop.")
    try:
        keep_monitor_on()
    except KeyboardInterrupt:
        # Restore normal power management
        ctypes.windll.kernel32.SetThreadExecutionState(ES_CONTINUOUS)
        print("\nStopped. Power management restored.")