#ifndef PWM_UTILS_HPP
#define PWM_UTILS_HPP

#include <string>
#include <stdexcept>

// Custom exception class for PWM operations
class PwmException : public std::runtime_error {
public:
    explicit PwmException(const std::string& message) 
        : std::runtime_error("PWM Error: " + message) {}
};

// PWM utility functions 
namespace PwmUtils {
    // Export a PWM channel
    void exportPWM(int chip, int channel);
    
    // Unexport a PWM channel  
    void unexportPWM(int chip, int channel);
    
    // Set the PWM period in nanoseconds
    void setPeriod(int chip, int channel, int period_ns);
    
    // Set the PWM duty cycle in nanoseconds
    void setDutyCycle(int chip, int channel, int duty_ns);
    
    // Enable or disable the PWM channel
    void enablePWM(int chip, int channel, bool enable);
    
    // Check if PWM channel is exported
    bool isPWMExported(int chip, int channel);
    
    // Get current PWM period
    int getCurrentPeriod(int chip, int channel);
    
    // Get current PWM duty cycle
    int getCurrentDutyCycle(int chip, int channel);
    
    // Helper function to construct PWM paths
    std::string getPwmPath(int chip, int channel, const std::string& property);
    
    // Helper function to construct chip path
    std::string getChipPath(int chip, const std::string& property);
}

#endif
