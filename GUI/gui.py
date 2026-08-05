import tkinter as tk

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
    #print("RTD:", rtd_state.get())


def THROTTLE_change(value):
    send_state()
   #print(f"Slider value: {value}")

def send_state():
    print(f"{rtd_state.get()},{throttle.get()}")

root = tk.Tk()
root.title("AMKClone Control")
root.geometry("500x500")

# IntVar holds the state directly as 0 or 1 — no manual bool toggling needed.
# Must be created after root = tk.Tk(), since IntVar needs a root window to attach to.
rtd_state = tk.IntVar(value=0)

# Center container
main_frame = tk.Frame(root)
main_frame.place(relx=0.5, rely=0.5, anchor="center")

# Controls box holds a buttons sub-frame (left) and slider (right)
button_frame = tk.LabelFrame(main_frame, text="Controls", padx=10, pady=10)
button_frame.pack(anchor="n")

SLIDER_LENGTH = 150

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

bring_to_front()
root.mainloop()