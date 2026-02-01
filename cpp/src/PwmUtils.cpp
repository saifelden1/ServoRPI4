#include "../inc/PwmUtils.hpp"
#include "../inc/FileUtils.hpp"
#include <iostream>
#include <sstream>
#include <fstream>

namespace PwmUtils {

// Helper function to construct the PWM path till the property needed 
//eg./sys/class/pwm/pwmchip0/pwm1/duty_cycle for example
std::string getPwmPath(int chip, int channel, const std::string& property) {
    std::ostringstream path;
    path << "/sys/class/pwm/pwmchip" << chip << "/pwm" << channel << "/" << property;
    return path.str();
}

// Helper function to construct chip path
//eg./sys/class/pwm/pwmchip0/export for example 
std::string getChipPath(int chip, const std::string& property) {
    std::ostringstream path;
    path << "/sys/class/pwm/pwmchip" << chip << "/" << property;
    return path.str();
}

// Check if PWM channel is exported
/*      
            explaination
the is PWMExported function takes the chip number and the channel number 
and first it constructs the enable path witht he getPWMpath and then attempts to accses any file
inside it with the file.good

*/
bool isPWMExported(int chip, int channel) {
    try {
        std::string enablePath = getPwmPath(chip, channel, "enable");
        std::ifstream file(enablePath);
        return file.good();
    } catch (const std::exception& e) {
        return false;
    }
}

// Export a PWM channel
/*      
            explaination
this function exports pwm by writing the channel number to the "export" file in the PWMCHIP0 folder
*/
void exportPWM(int chip, int channel) {
    try {
        if (isPWMExported(chip, channel)) {
            std::cout << "PWM channel " << channel << " on chip " << chip << " is already exported." << std::endl;
            return;
        }
        
        std::string exportPath = getChipPath(chip, "export");
        writeFile(exportPath, std::to_string(channel));
        std::cout << "Successfully exported PWM channel " << channel << " on chip " << chip << std::endl;
    } catch (const std::exception& e) {
        throw PwmException("Failed to export PWM channel " + std::to_string(channel) + 
                          " on chip " + std::to_string(chip) + ": " + e.what());
    }
}

// Unexport a PWM channel
void unexportPWM(int chip, int channel) {
    try {
        if (!isPWMExported(chip, channel)) {
            std::cout << "PWM channel " << channel << " on chip " << chip << " is not exported." << std::endl;
            return;
        }
        
        // Disable PWM before unexporting
        enablePWM(chip, channel, false);
        
        std::string unexportPath = getChipPath(chip, "unexport");
        writeFile(unexportPath, std::to_string(channel));
        std::cout << "Successfully unexported PWM channel " << channel << " on chip " << chip << std::endl;
    } catch (const std::exception& e) {
        throw PwmException("Failed to unexport PWM channel " + std::to_string(channel) + 
                          " on chip " + std::to_string(chip) + ": " + e.what());
    }
}

// Set the PWM period in nanoseconds
void setPeriod(int chip, int channel, int period_ns) {
    try {
        if (!isPWMExported(chip, channel)) {
            throw PwmException("PWM channel " + std::to_string(channel) + 
                              " on chip " + std::to_string(chip) + " is not exported");
        }
        
        if (period_ns <= 0) {
            throw PwmException("Period must be positive, got: " + std::to_string(period_ns));
        }
        
        std::string periodPath = getPwmPath(chip, channel, "period");
        writeFile(periodPath, std::to_string(period_ns));
        std::cout << "Set PWM period to " << period_ns << " ns for channel " << channel << std::endl;
    } catch (const std::exception& e) {
        throw PwmException("Failed to set PWM period: " + std::string(e.what()));
    }
}

// Set the PWM duty cycle in nanoseconds
void setDutyCycle(int chip, int channel, int duty_ns) {
    try {
        if (!isPWMExported(chip, channel)) {
            throw PwmException("PWM channel " + std::to_string(channel) + 
                              " on chip " + std::to_string(chip) + " is not exported");
        }
        
        if (duty_ns < 0) {
            throw PwmException("Duty cycle cannot be negative, got: " + std::to_string(duty_ns));
        }
        
        // Validate duty cycle doesn't exceed period
        int currentPeriod = getCurrentPeriod(chip, channel);
        if (duty_ns > currentPeriod) {
            throw PwmException("Duty cycle (" + std::to_string(duty_ns) + 
                              ") cannot exceed period (" + std::to_string(currentPeriod) + ")");
        }
        
        std::string dutyPath = getPwmPath(chip, channel, "duty_cycle");
        writeFile(dutyPath, std::to_string(duty_ns));
        std::cout << "Set PWM duty cycle to " << duty_ns << " ns for channel " << channel << std::endl;
    } catch (const std::exception& e) {
        throw PwmException("Failed to set PWM duty cycle: " + std::string(e.what()));
    }
}

// Enable or disable the PWM channel
void enablePWM(int chip, int channel, bool enable) {
    try {
        if (!isPWMExported(chip, channel)) {
            throw PwmException("PWM channel " + std::to_string(channel) + 
                              " on chip " + std::to_string(chip) + " is not exported");
        }
        
        std::string enablePath = getPwmPath(chip, channel, "enable");
        writeFile(enablePath, enable ? "1" : "0");
        std::cout << (enable ? "Enabled" : "Disabled") << " PWM channel " << channel << std::endl;
    } catch (const std::exception& e) {
        throw PwmException("Failed to " + std::string(enable ? "enable" : "disable") + 
                          " PWM: " + std::string(e.what()));
    }
}

// Get current PWM period
int getCurrentPeriod(int chip, int channel) {
    try {
        if (!isPWMExported(chip, channel)) {
            throw PwmException("PWM channel " + std::to_string(channel) + 
                              " on chip " + std::to_string(chip) + " is not exported");
        }
        
        std::string periodPath = getPwmPath(chip, channel, "period");
        std::string periodStr = readFile(periodPath);
        return std::stoi(periodStr);
    } catch (const std::exception& e) {
        throw PwmException("Failed to read PWM period: " + std::string(e.what()));
    }
}

// Get current PWM duty cycle
int getCurrentDutyCycle(int chip, int channel) {
    try {
        if (!isPWMExported(chip, channel)) {
            throw PwmException("PWM channel " + std::to_string(channel) + 
                              " on chip " + std::to_string(chip) + " is not exported");
        }
        
        std::string dutyPath = getPwmPath(chip, channel, "duty_cycle");
        std::string dutyStr = readFile(dutyPath);
        return std::stoi(dutyStr);
    } catch (const std::exception& e) {
        throw PwmException("Failed to read PWM duty cycle: " + std::string(e.what()));
    }
}

} // namespace PwmUtils
