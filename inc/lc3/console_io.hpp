#ifndef CONSOLE_IO_H
#define CONSOLE_IO_H

namespace lc3 {

class ConsoleIO : public IODevice {
public:
    bool input_ready() override;
    uint16_t input_read() override;
    void output_write(uint16_t word) override;
    void output_write(const std::string& str) override; 
};

inline bool ConsoleIO::input_ready() 
{
    return true;
}

inline uint16_t ConsoleIO::input_read()
{ 
    return std::cin.get();
}

inline void ConsoleIO::output_write(uint16_t word)
{
    std::cout << static_cast<char>(word);
}

void ConsoleIO::output_write(const std::string& str)
{
    std::cout << str;
}


} // namespace lc3

#endif // CONSOLE_IO_H