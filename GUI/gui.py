import tkinter as tk
import threading

FIFO_PATH = "/tmp/gui_display_fifo"


def bring_to_front():
    root.lift()
    root.attributes('-topmost', True)
    root.attributes('-topmost', False)
    root.focus_force()


def RTD_press():
    # Flip 0<->1 and write straight back into the IntVar, so .get() is always 0 or 1.
    rtd_state.set(1 - rtd_state.get())
    is_on = rtd_state.get()
    btn1.config(bg="grey" if is_on else "white", text="RTD: ON" if is_on else "RTD: OFF")
    send_state()


def THROTTLE_change(value):
    send_state()


def send_state():
    print(f"{rtd_state.get()},{throttle.get()}", flush=True)


# --- Values coming FROM C++ (AMK_ActualValues_t) ---
display_lock = threading.Lock()
display_values = {
    "AMK_Status": 0,
    "AMK_ActualVelocity": 0,
    "AMK_ErrorInfo": 0,
    "Reserve": 0,
}


def read_display_values():
    # Opening for read blocks until the C++ side opens its write end —
    # this is expected, matches the C++ open(fd, O_WRONLY) blocking too.
    with open(FIFO_PATH, "r") as fifo:
        for line in fifo:
            line = line.strip()
            if not line:
                continue
            try:
                parts = line.split(",")
                status, velocity, error_info, reserve = map(int, parts)
            except (ValueError, IndexError):
                continue  # skip malformed lines rather than crashing the thread

            with display_lock:
                display_values["AMK_Status"] = status
                display_values["AMK_ActualVelocity"] = velocity
                display_values["AMK_ErrorInfo"] = error_info
                display_values["Reserve"] = reserve


def update_display_labels():
    with display_lock:
        status = display_values["AMK_Status"]
        velocity = display_values["AMK_ActualVelocity"]
        error_info = display_values["AMK_ErrorInfo"]

    status_label.config(text=f"Status: {status}")
    velocity_label.config(text=f"Velocity: {velocity}")
    error_label.config(text=f"Error Info: {error_info & 0xFFFF:#06x}")

    root.after(50, update_display_labels)


root = tk.Tk()
root.title("AMKClone Control")
root.geometry("500x500")

# IntVar holds the state directly as 0 or 1 — no manual bool toggling needed.
# Must be created after root = tk.Tk(), since IntVar needs a root window to attach to.
rtd_state = tk.IntVar(value=0)

# Center container
main_frame = tk.Frame(root)
main_frame.place(relx=0.5, rely=0.5, anchor="center")

# Shared width for both boxes so they line up
BOX_WIDTH = 250

# Display box for live values coming back from C++
display_frame = tk.LabelFrame(main_frame, text="Inverter Values Read by ECU", padx=10, pady=10)
display_frame.pack(anchor="n", pady=(0, 10))
display_frame.pack_propagate(False)
display_frame.config(width=BOX_WIDTH, height=100)

status_label = tk.Label(display_frame, text="Status: --")
status_label.pack(anchor="w")
velocity_label = tk.Label(display_frame, text="Velocity: --")
velocity_label.pack(anchor="w")
error_label = tk.Label(display_frame, text="Error Info: --")
error_label.pack(anchor="w")

# Controls box holds a buttons sub-frame (left) and slider (right)
button_frame = tk.LabelFrame(main_frame, text="Controls", padx=10, pady=10)
button_frame.pack(anchor="n")

SLIDER_LENGTH = 150

# Fix button_frame's size so it matches display_frame's width
button_frame.pack_propagate(False)
button_frame.config(width=BOX_WIDTH, height=SLIDER_LENGTH + 40)

buttons_subframe = tk.Frame(button_frame)
buttons_subframe.pack(side=tk.LEFT, anchor="n", padx=(0, 10))

# Each button takes half the slider's height, so together they match it
btn1 = tk.Button(buttons_subframe, text="RTD: OFF", command=RTD_press, bg="white")
btn1.pack(fill=tk.BOTH, expand=True, ipady=(SLIDER_LENGTH // 2 - 10))

# Force the subframe to the same total height as the slider
buttons_subframe.pack_propagate(False)
buttons_subframe.config(width=120, height=SLIDER_LENGTH)

throttle = tk.Scale(
    button_frame,
    from_=100,
    to=0,
    orient=tk.VERTICAL,
    length=SLIDER_LENGTH,
    command=THROTTLE_change
)
throttle.pack(side=tk.LEFT, pady=5)

# Start FIFO reader thread (daemon so it doesn't block exit)
threading.Thread(target=read_display_values, daemon=True).start()

# Start the periodic label-update loop on Tkinter's own main thread
root.after(50, update_display_labels)

bring_to_front()
root.mainloop()