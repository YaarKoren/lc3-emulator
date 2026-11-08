#ifndef PROGRAM_LOADER_H
#define PROGRAM_LOADER_H

#include <string>

namespace lc3 {

class LC3Emulator;

enum class LoadError {
    Success,
    FileOpenError,
    InvalidOrigin,
    MemoryWriteError
};

class ProgramLoader {
public:
    /**
     * Loads an LC3 binary program from a file into the emulator's memory.
     *  Sets the program counter to the origin address, 
     * which is expected to be the first word in the file.
     *
     * @param path  Path to the binary (.bin) file to load.
     * @param vm    The emulator instance to load the program into.
     * @return      LoadError::Success on success, or a specific error code on failure.
     */
    static LoadError load_program(const std::string& path, LC3Emulator& vm);


private:

};





} // namespace lc3

#endif // PROGRAM_LOADER_H
