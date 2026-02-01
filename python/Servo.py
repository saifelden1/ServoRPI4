import tkinter as tk
from tkinter import ttk
import os

# Function to send the angle to the servo
def set_servo_angle(angle):
    try:
        angle = int(angle)
        if 0 <= angle <= 180:  # Ensure the angle is within the valid range
            print(f"Setting servo angle to: {angle}")
            # Example: Write the angle to a file for the C++ program to read
            with open("servo_angle.txt", "w") as f:
                f.write(str(angle))
            # Alternatively, call the C++ program directly
            # os.system(f"./cpp/bin/PwmApp {angle}")
        else:
            print("Angle must be between 0 and 180.")
    except ValueError:
        print("Invalid angle. Please enter a number.")

# Function to handle slider movement (instant update)
def on_slider_change(value):
    set_servo_angle(value)

# Function to handle button press for the text box
def on_button_press():
    set_servo_angle(angle_entry.get())

# Create the main tkinter window
root = tk.Tk()
root.title("Servo Control")

# Create a label for the entry box
entry_label = tk.Label(root, text="Enter Angle (0-180):")
entry_label.pack(pady=5)

# Create an entry box for typing the angle
angle_entry = tk.Entry(root)
angle_entry.pack(pady=5)

# Create a button to set the angle from the text box
set_button = tk.Button(root, text="Set Angle", command=on_button_press)
set_button.pack(pady=5)

# Create a slider for selecting the angle
slider_label = tk.Label(root, text="Adjust Angle with Slider:")
slider_label.pack(pady=5)

angle_slider = ttk.Scale(root, from_=0, to=180, orient="horizontal", command=on_slider_change)
angle_slider.pack(pady=5)

# Run the tkinter event loop
root.mainloop()