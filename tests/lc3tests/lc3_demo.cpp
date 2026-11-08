#include "lc3/lc3_emulator.hpp"

#include <iostream>
#include <string>  

int main() 
{
    using namespace lc3;

    LC3Emulator vm;

    std::cout << "Welcome to LC3 Emulator!\n";

    // retry loop for file loading
    bool loaded = false;

    while (!loaded) {
        std::cout << "Enter path to LC3 binary file (.bin)\n" 
                  << "[expected format: origin address followed by instructions]:\n";

        std::string path;
        std::getline(std::cin, path);  // getline handles spaces in paths

        LoadError load_error = vm.load_program(path);

        switch (load_error) {
            case LoadError::FileOpenError:
                std::cerr << "Error: could not open file.\n"
                          << "Please try again.\n"
                          << "\n";
                break;
            case LoadError::InvalidOrigin:
                std::cerr << "Error: invalid origin address.\n"
                          << "\n";
                break;
            case LoadError::MemoryWriteError:
                std::cerr << "Error: failed to write program to memory.\n"
                          << "\n";
                break;
            case LoadError::Success:
                loaded = true;
                std::cout << "Program loaded successfully.\n"
                          << "\n";
                break;
        }
    }

    char raw;
    bool valid = false;

    while (!valid) {
        std::cout << "Run in raw mode? (y/n)\n";
        std::cin >> raw;
        std::cin.ignore(); // flush the "enter" input before the bin program starts

        if (raw == 'y' || raw == 'Y' || raw == 'n' || raw == 'N') {
            valid = true;
        } else {
            std::cout << "Invalid input. Please enter y or n.\n" << "\n";
        }
    }

    if (raw == 'y' || raw == 'Y') {
        vm.run_raw_mode();
    } else {
        vm.run();   
    }

    return 0;
}