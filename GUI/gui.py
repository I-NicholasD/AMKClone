"""
Graphical User Interface for the users to interact instead of the terminal
"""

import tkinter as tk
import threading

# Setup pipe from C++ to the python
FIFO_PATH = "/tmp/gui_display_fifo"

# Function to move the gui to the front of the screen
def bring_to_front():
    root.lift()
    root.attributes('-topmost', True)
    root.attributes('-topmost', False)
    root.focus_force()

#Function for when the RTD button is pressed
def RTD_press():
    # Change title and send state to the C++ program 
    rtd_state.set(1 - rtd_state.get())
    is_on = rtd_state.get()
    btn1.config(bg="grey" if is_on else "white", text="RTD: ON" if is_on else "RTD: OFF")
    send_state()


#Function for throttle change 
def THROTTLE_change(value):
    # send state to the C++ program 
    send_state()

# Function to print so the C++ program can read from STDIN
def send_state():
    print(f"{rtd_state.get()},{throttle.get()}", flush=True)


# Values from the C++ that will be displayed - lock for paralellism
display_lock = threading.Lock()
display_values = {
    "AMK_Status": 0,
    "AMK_ActualVelocity": 0,
    "AMK_ErrorInfo": 0,
    "Reserve": 0,
}

# Function to read values from the pipe
def read_display_values():
    with open(FIFO_PATH, "r") as fifo:
        for line in fifo:
            line = line.strip()
            if not line:
                continue
            try:
                parts = line.split(",")
                status, velocity, error_info, reserve = map(int, parts)
            except (ValueError, IndexError):
                continue 
            with display_lock:
                display_values["AMK_Status"] = status
                display_values["AMK_ActualVelocity"] = velocity
                display_values["AMK_ErrorInfo"] = error_info
                display_values["Reserve"] = reserve


# Function to update the display box with the latest information from the C++ pipe
def update_display_labels():
    with display_lock:
        status = display_values["AMK_Status"]
        velocity = display_values["AMK_ActualVelocity"]
        error_info = display_values["AMK_ErrorInfo"]

    status_label.config(text=f"Status: {status}")
    velocity_label.config(text=f"Velocity: {velocity}")
    error_label.config(text=f"Error Info: {error_info & 0xFFFF:#06x}")

    root.after(50, update_display_labels)


# Setup GUI APP
root = tk.Tk()
root.title("AMKClone - Sydney Motorsport Software Induction Task")
root.geometry("500x500")

rtd_state = tk.IntVar(value=0)

main_frame = tk.Frame(root)
main_frame.place(relx=0.5, rely=0.5, anchor="center")
BOX_WIDTH = 250

# Display Inverter values from the ECU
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

# Controls box
button_frame = tk.LabelFrame(main_frame, text="Controls", padx=10, pady=10)
button_frame.pack(anchor="n")
SLIDER_LENGTH = 150

button_frame.pack_propagate(False)
button_frame.config(width=BOX_WIDTH, height=SLIDER_LENGTH + 40)

buttons_subframe = tk.Frame(button_frame)
buttons_subframe.pack(side=tk.LEFT, anchor="n", padx=(0, 10))

# RTD Button
btn1 = tk.Button(buttons_subframe, text="RTD: OFF", command=RTD_press, bg="white")
btn1.pack(fill=tk.BOTH, expand=True, ipady=(SLIDER_LENGTH // 2 - 10))

buttons_subframe.pack_propagate(False)
buttons_subframe.config(width=120, height=SLIDER_LENGTH)

# Throttle Slider
throttle = tk.Scale(
    button_frame,
    from_=100,
    to=0,
    orient=tk.VERTICAL,
    length=SLIDER_LENGTH,
    command=THROTTLE_change
)
throttle.pack(side=tk.LEFT, pady=5)

# Create a thread to read from the display values in the background
threading.Thread(target=read_display_values, daemon=True).start()

# Using Tkinter update the labels 
root.after(50, update_display_labels)

# Bring the tkinter to the front of the screen
bring_to_front()

# Run the application
root.mainloop()