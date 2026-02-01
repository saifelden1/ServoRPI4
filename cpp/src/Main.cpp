#include "../inc/Servo.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <sys/stat.h>

// Global flag for graceful shutdown
volatile bool running = true;


// Signal handler for graceful shutdown (Ctrl+C)
void signalHandler(int signal) {
    std::cout << "\nReceived signal " << signal << ". Shutting down gracefully..." << std::endl;
    running = false;
}

int main() {
    // Create log directory if it doesn't exist
    mkdir("log", 0755);
    
    // Redirect stdout and stderr to log file FIRST
    if (freopen("log/log.txt", "a", stdout) == nullptr) {
        std::cerr << "Failed to redirect stdout to log file" << std::endl;
        return 1;
    }
    if (freopen("log/log.txt", "a", stderr) == nullptr) {
        std::cerr << "Failed to redirect stderr to log file" << std::endl;
        return 1;
    }
    
    // Disable buffering for immediate output to file
    std::cout.setf(std::ios::unitbuf);
    std::cerr.setf(std::ios::unitbuf);
    
    // Set up signal handler for graceful shutdown
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);
    try {
        // Configure the servo
        ServoUtils::ServoConfig config;
        config.chip = 0;                // PWM chip number
        config.channel = 0;             // PWM channel number (GPIO18 = PWM0)
        config.period_ns = 20000000;    // 20ms period (standard for servos)
        config.min_pulse_ns = 1000000;  // 1ms minimum pulse
        config.max_pulse_ns = 2000000;  // 2ms maximum pulse
        config.min_angle = 0.0;         // 0 degrees
        config.max_angle = 180.0;       // 180 degrees

        // Create servo object
        std::cout << "Creating servo object..." << std::endl;
        ServoUtils::Servo servo(config);

        // Initialize the servo
        std::cout << "Initializing servo..." << std::endl;
        servo.initialize();

        std::cout << "Starting infinite servo movement from 0° to 180° and back..." << std::endl;
        std::cout << "Press Ctrl+C to stop the program gracefully." << std::endl;

        // Infinite loop to move servo from 0 to 180 and back
        while (running) {
            // Move from 0 to 180 degrees
            std::cout << "\n--- Moving from 0° to 180° ---" << std::endl;
            for (double angle = 0.0; angle <= 180.0 && running; angle += 1.0) {
                servo.setAngle(angle);
                std::this_thread::sleep_for(std::chrono::milliseconds(10)); // Wait 50ms between steps
            }

            if (!running) break;

            // Move from 180 to 0 degrees
            std::cout << "\n--- Moving from 180° to 0° ---" << std::endl;
            for (double angle = 180.0; angle >= 0.0 && running; angle -= 1.0) {
                servo.setAngle(angle);
                std::this_thread::sleep_for(std::chrono::milliseconds(10)); // Wait 50ms between steps
            }
        }

        // Graceful shutdown
        std::cout << "\nShutting down servo..." << std::endl;
        servo.setAngle(90.0); // Move to center position before shutdown
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        servo.deinitialize();
        std::cout << "Servo deinitialized. Goodbye!" << std::endl;

    } catch (const ServoUtils::ServoException& e) {
        std::cerr << "Servo error: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "General error: " << e.what() << std::endl;
        return 1;
    }

    // Ensure all output is written to the log file
    std::cout.flush();
    std::cerr.flush();
    return 0;
}