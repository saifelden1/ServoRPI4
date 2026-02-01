#!/bin/bash

# File path for config.txt
CONFIG_FILE="/boot/firmware/config.txt"

# Prompt the user for input
echo "Enter a number (18, 12, 13, or 19):"
read input
# Determine the string to write based on the input
case $input in
    18)
        echo "Option 1 selected: Writing 'PWM Configuration:PWM0 pin 18 to config.txt"
        echo "dtoverlay=pwm-2chan,pin=18,func=2" | sudo tee -a "$CONFIG_FILE" > /dev/null
        ;;
    12)
        echo "Option 2 selected: Writing 'PWM Configuration:PWM0 pin 12 to config.txt"
        echo "dtoverlay=pwm-2chan,pin=12,func=4" | sudo tee -a "$CONFIG_FILE" > /dev/null
        ;;
    13)
        echo "Option 3 selected: Writing 'PWM Configuration:PWM1 pin 13 to config.txt"
        echo "dtoverlay=pwm-2chan,pin2=13,func2=4" | sudo tee -a "$CONFIG_FILE" > /dev/null
        ;;
    19)
        echo "Option 4 selected: Writing 'PWM Configuration:PWM1 pin 19 to config.txt"
        echo "dtoverlay=pwm-2chan,pin2=19,func2=2" | sudo tee -a "$CONFIG_FILE" > /dev/null
        ;;
    *)
        echo "Invalid input. Please enter 1, 2, 3, or 4."
        exit 1
        ;;
esac

echo "Configuration written successfully."
echo "Rebooting the system in 3 seconds..."
sleep 3
sudo reboot