#ifndef IO_DEVICE_H
#define IO_DEVICE_H

namespace lc3 {

class IODevice {
public:
    virtual ~IODevice() = default;
    
    virtual bool input_ready() = 0;
    virtual uint16_t input_read() = 0;

    virtual void output_write(uint16_t word) = 0; 
    virtual void output_write(const std::string& str) = 0;   
};

} // namespace lc3

#endif // IO_DEVICE_H