#ifndef SERVO_HPP
#define SERVO_HPP

#include <string>
#include <stdexcept>

// Servo utility functions and class 
namespace ServoUtils {
    
    // Custom exception class for Servo operations
    class ServoException : public std::runtime_error {
    public:
        explicit ServoException(const std::string& message) 
            : std::runtime_error("Servo Error: " + message) {}
    };
    
    // Servo configuration structure
    struct ServoConfig {
        int chip;           // PWM chip number
        int channel;        // PWM channel number
        int period_ns;      // PWM period in nanoseconds (default: 20ms = 20000000ns)
        int min_pulse_ns;   // Minimum pulse width in nanoseconds (default: 1ms = 1000000ns)
        int max_pulse_ns;   // Maximum pulse width in nanoseconds (default: 2ms = 2000000ns)
        double min_angle;   // Minimum servo angle in degrees (default: 0°)
        double max_angle;   // Maximum servo angle in degrees (default: 180°)
        
        // Default constructor with standard servo values
        ServoConfig(int chip = 0, int channel = 0) :
            chip(chip), channel(channel),
            period_ns(20000000),        // 20ms standard servo period
            min_pulse_ns(1000000),      // 1ms minimum pulse
            max_pulse_ns(2000000),      // 2ms maximum pulse
            min_angle(0.0),             // 0 degrees minimum
            max_angle(180.0) {}         // 180 degrees maximum
    };

    // Servo class for managing individual servo motors
    class Servo {
    private:
        ServoConfig config;
        bool initialized;
        double current_angle;

    public:
        // Constructor
        explicit Servo(const ServoConfig& servo_config);
        
        // Destructor
        ~Servo();
        
        // Initialize the servo (export PWM, set period)
        void initialize();
        
        // Deinitialize the servo (disable PWM, unexport)
        void deinitialize();
        
        // Set servo angle (0-180 degrees by default, or custom range)
        void setAngle(double angle);
        
        // Get current servo angle
        double getAngle() const;
        
        // Set servo position using pulse width in nanoseconds
        void setPulseWidth(int pulse_ns);
        
        // Get current pulse width
        int getPulseWidth() const;
        
        // Enable/disable servo
        void enable(bool enable = true);
        
        // Disable servo
        void disable();
        
        // Check if servo is initialized
        bool isInitialized() const;
        
        // Get servo configuration
        const ServoConfig& getConfig() const;
        
        // Update servo configuration (requires re-initialization)
        void updateConfig(const ServoConfig& new_config);
        
        // Calibrate servo with custom pulse ranges
        void calibrate(int min_pulse_ns, int max_pulse_ns, double min_angle, double max_angle);
        
        // Move servo smoothly to target angle (blocking)
        void moveToAngle(double target_angle, int step_delay_ms = 20);
    };

    // Utility functions for servo calculations
    namespace ServoMath {
        // Convert angle to pulse width in nanoseconds
        int angleToPulseWidth(double angle, const ServoConfig& config);
        
        // Convert pulse width to angle
        double pulseWidthToAngle(int pulse_ns, const ServoConfig& config);
        
        // Validate angle within servo range
        bool isAngleValid(double angle, const ServoConfig& config);
        
        // Validate pulse width within servo range
        bool isPulseWidthValid(int pulse_ns, const ServoConfig& config);
        
        // Clamp angle to valid range
        double clampAngle(double angle, const ServoConfig& config);
        
        // Clamp pulse width to valid range
        int clampPulseWidth(int pulse_ns, const ServoConfig& config);
    }
}

#endif // SERVO_HPP
