#include "../inc/Servo.hpp"
#include "../inc/PwmUtils.hpp"
#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>

namespace ServoUtils {

// Servo class implementation
Servo::Servo(const ServoConfig& servo_config) 
    : config(servo_config), initialized(false), current_angle(90.0) {
    // Validate configuration parameters
    if (config.period_ns <= 0) {
        throw ServoException("Period must be positive, got: " + std::to_string(config.period_ns));
    }
    if (config.min_pulse_ns >= config.max_pulse_ns) {
        throw ServoException("Minimum pulse (" + std::to_string(config.min_pulse_ns) + 
                           ") must be less than maximum pulse (" + std::to_string(config.max_pulse_ns) + ")");
    }
    if (config.min_angle >= config.max_angle) {
        throw ServoException("Minimum angle (" + std::to_string(config.min_angle) + 
                           ") must be less than maximum angle (" + std::to_string(config.max_angle) + ")");
    }
    
    std::cout << "Servo created for chip " << config.chip << ", channel " << config.channel << std::endl;
}

Servo::~Servo() {
    try {
        if (initialized) {
            deinitialize();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error during servo destruction: " << e.what() << std::endl;
    }
}

void Servo::initialize() {
    try {
        if (initialized) {
            std::cout << "Servo already initialized." << std::endl;
            return;
        }
        
        // Export PWM channel
        PwmUtils::exportPWM(config.chip, config.channel);
        
        // Set PWM period
        PwmUtils::setPeriod(config.chip, config.channel, config.period_ns);
        
        // Mark as initialized before calling setAngle
        initialized = true;
        
        // Set initial position to center (90 degrees or middle of range)
        double center_angle = (config.min_angle + config.max_angle) / 2.0;
        setAngle(center_angle);
        
        std::cout << "Servo initialized successfully on chip " << config.chip 
                  << ", channel " << config.channel << std::endl;
                  
    } catch (const std::exception& e) {
        throw ServoException("Failed to initialize servo: " + std::string(e.what()));
    }
}

void Servo::deinitialize() {
    try {
        if (!initialized) {
            std::cout << "Servo is not initialized." << std::endl;
            return;
        }
        
        // Disable PWM before unexporting
        disable();
        
        // Unexport PWM channel
        PwmUtils::unexportPWM(config.chip, config.channel);
        
        initialized = false;
        std::cout << "Servo deinitialized successfully." << std::endl;
        
    } catch (const std::exception& e) {
        throw ServoException("Failed to deinitialize servo: " + std::string(e.what()));
    }
}

void Servo::setAngle(double angle) {
    try {
        if (!initialized) {
            throw ServoException("Servo is not initialized. Call initialize() first.");
        }
        
        // Validate and clamp angle
        if (!ServoMath::isAngleValid(angle, config)) {
            angle = ServoMath::clampAngle(angle, config);
            std::cout << "Warning: Angle clamped to " << angle << " degrees." << std::endl;
        }
        
        // Convert angle to pulse width
        int pulse_width = ServoMath::angleToPulseWidth(angle, config);
        
        // Set PWM duty cycle
        PwmUtils::setDutyCycle(config.chip, config.channel, pulse_width);
        
        // Enable PWM if not already enabled
        PwmUtils::enablePWM(config.chip, config.channel, true);
        
        current_angle = angle;
        std::cout << "Servo moved to " << angle << " degrees (pulse: " 
                  << pulse_width << " ns)" << std::endl;
                  
    } catch (const std::exception& e) {
        throw ServoException("Failed to set servo angle: " + std::string(e.what()));
    }
}

double Servo::getAngle() const {
    return current_angle;
}

void Servo::setPulseWidth(int pulse_ns) {
    try {
        if (!initialized) {
            throw ServoException("Servo is not initialized. Call initialize() first.");
        }
        
        // Validate and clamp pulse width
        if (!ServoMath::isPulseWidthValid(pulse_ns, config)) {
            pulse_ns = ServoMath::clampPulseWidth(pulse_ns, config);
            std::cout << "Warning: Pulse width clamped to " << pulse_ns << " ns." << std::endl;
        }
        
        // Set PWM duty cycle
        PwmUtils::setDutyCycle(config.chip, config.channel, pulse_ns);
        
        // Enable PWM if not already enabled
        PwmUtils::enablePWM(config.chip, config.channel, true);
        
        // Update current angle
        current_angle = ServoMath::pulseWidthToAngle(pulse_ns, config);
        std::cout << "Servo set to pulse width " << pulse_ns << " ns (" 
                  << current_angle << " degrees)" << std::endl;
                  
    } catch (const std::exception& e) {
        throw ServoException("Failed to set servo pulse width: " + std::string(e.what()));
    }
}

int Servo::getPulseWidth() const {
    return ServoMath::angleToPulseWidth(current_angle, config);
}

void Servo::enable(bool enable) {
    try {
        if (!initialized) {
            throw ServoException("Servo is not initialized. Call initialize() first.");
        }
        
        PwmUtils::enablePWM(config.chip, config.channel, enable);
        std::cout << "Servo " << (enable ? "enabled" : "disabled") << std::endl;
        
    } catch (const std::exception& e) {
        throw ServoException("Failed to " + std::string(enable ? "enable" : "disable") + 
                           " servo: " + std::string(e.what()));
    }
}

void Servo::disable() {
    enable(false);
}

bool Servo::isInitialized() const {
    return initialized;
}

const ServoConfig& Servo::getConfig() const {
    return config;
}

void Servo::updateConfig(const ServoConfig& new_config) {
    try {
        bool was_initialized = initialized;
        
        if (initialized) {
            deinitialize();
        }
        
        config = new_config;
        
        if (was_initialized) {
            initialize();
        }
        
        std::cout << "Servo configuration updated." << std::endl;
        
    } catch (const std::exception& e) {
        throw ServoException("Failed to update servo configuration: " + std::string(e.what()));
    }
}

void Servo::calibrate(int min_pulse_ns, int max_pulse_ns, double min_angle, double max_angle) {
    try {
        if (min_pulse_ns >= max_pulse_ns) {
            throw ServoException("Minimum pulse must be less than maximum pulse");
        }
        if (min_angle >= max_angle) {
            throw ServoException("Minimum angle must be less than maximum angle");
        }
        
        config.min_pulse_ns = min_pulse_ns;
        config.max_pulse_ns = max_pulse_ns;
        config.min_angle = min_angle;
        config.max_angle = max_angle;
        
        std::cout << "Servo calibrated: pulse range [" << min_pulse_ns << "-" << max_pulse_ns 
                  << " ns], angle range [" << min_angle << "-" << max_angle << " degrees]" << std::endl;
                  
    } catch (const std::exception& e) {
        throw ServoException("Failed to calibrate servo: " + std::string(e.what()));
    }
}

void Servo::moveToAngle(double target_angle, int step_delay_ms) {
    try {
        if (!initialized) {
            throw ServoException("Servo is not initialized. Call initialize() first.");
        }
        
        target_angle = ServoMath::clampAngle(target_angle, config);
        
        double step_size = 1.0; // 1 degree steps
        double direction = (target_angle > current_angle) ? 1.0 : -1.0;
        
        while (std::abs(target_angle - current_angle) > step_size) {
            current_angle += direction * step_size;
            setAngle(current_angle);
            std::this_thread::sleep_for(std::chrono::milliseconds(step_delay_ms));
        }
        
        // Final position
        setAngle(target_angle);
        
        std::cout << "Servo smoothly moved to " << target_angle << " degrees." << std::endl;
        
    } catch (const std::exception& e) {
        throw ServoException("Failed to move servo smoothly: " + std::string(e.what()));
    }
}

// ServoMath namespace implementation
namespace ServoMath {

int angleToPulseWidth(double angle, const ServoConfig& config) {
    // Linear interpolation between min and max pulse widths
    double normalized = (angle - config.min_angle) / (config.max_angle - config.min_angle);
    return static_cast<int>(config.min_pulse_ns + normalized * (config.max_pulse_ns - config.min_pulse_ns));
}

double pulseWidthToAngle(int pulse_ns, const ServoConfig& config) {
    // Linear interpolation between min and max angles
    double normalized = static_cast<double>(pulse_ns - config.min_pulse_ns) / 
                       (config.max_pulse_ns - config.min_pulse_ns);
    return config.min_angle + normalized * (config.max_angle - config.min_angle);
}

bool isAngleValid(double angle, const ServoConfig& config) {
    return angle >= config.min_angle && angle <= config.max_angle;
}

bool isPulseWidthValid(int pulse_ns, const ServoConfig& config) {
    return pulse_ns >= config.min_pulse_ns && pulse_ns <= config.max_pulse_ns;
}

double clampAngle(double angle, const ServoConfig& config) {
    if (angle < config.min_angle) return config.min_angle;
    if (angle > config.max_angle) return config.max_angle;
    return angle;
}

int clampPulseWidth(int pulse_ns, const ServoConfig& config) {
    if (pulse_ns < config.min_pulse_ns) return config.min_pulse_ns;
    if (pulse_ns > config.max_pulse_ns) return config.max_pulse_ns;
    return pulse_ns;
}

} // namespace ServoMath

} // namespace ServoUtils
