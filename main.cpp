#include <array>
#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

/**
 * @brief Defines the operations supported by the virtual CPU.
 *
 * LOAD copies RAM into a register.
 * ADD adds two registers.
 * STORE copies a register into RAM.
 * HALT stops execution.
 */
enum class Op { LOAD, ADD, STORE, HALT };

/**
 * @brief Represents one instruction in a virtual CPU program.
 *
 * op identifies the operation/opcode to execute.
 * a identifies the destination register (or source for STORE).
 * b identifies a RAM address for LOAD/STORE or a source register for ADD.
 * HALT uses neither operand. Unused operands default to zero.
 */
struct Instruction { Op op; std::size_t a = 0, b = 0; };

/**
 * @brief Simulates a simplified computer processor for a satellite.
 *
 * Owns 256 dynamically allocated 64-bit RAM cells, four registers,
 * and a program counter. Executes custom instructions using a
 * fetch-decode-execute loop.
 */
class CPU {
    // RAM contains 256 cells, each holding a signed 64-bit integer.
    // constexpr makes this size a compile-time constant.
    static constexpr std::size_t memorySize = 256;

    // Allocate RAM dynamically on the heap and initialize all cells to zero.
    // unique_ptr owns the array and automatically frees it when the CPU
    // is destroyed (RAII), so we do not need to call delete[].
    std::unique_ptr<std::int64_t[]> ram = std::make_unique<std::int64_t[]>(memorySize);

    // Four simulated CPU registers (R0 through R3), initially zero.
    // Registers are small storage locations used during instruction execution.
    std::array<std::int64_t, 4> registers{};

    // Program counter: the index of the next instruction to execute.
    std::size_t pc = 0;

    // Return a reference to a RAM cell, not a copy of its value.
    std::int64_t& cell(std::size_t address) {
        // Valid simulated addresses are 0 through 255.
        // Reject invalid addresses before indexing the allocated array.
        if (address >= memorySize) throw std::out_of_range("RAM address");
        return ram[address];
    }
public:
    // Store a value in RAM. 
        // cell() returns reference to modify the actual memory cell
    void write(std::size_t address, std::int64_t value) { cell(address) = value; }

    // Read a value from RAM and return a copy of it
    std::int64_t read(std::size_t address) { return cell(address); }

    // Execute program (represented as a vector of decoded instructions)
        // const & - to avoid copying the vector and prevent modifying it
    void run(const std::vector<Instruction>& program) {
        // Start at the first instruction. RAM and registers are not reset.
        pc = 0;

        // Repeat the fetch-decode-execute cycle until HALT or program end.
        while (pc < program.size()) {
            // FETCH: retrieve the current instruction, then advance pc.
            const auto instruction = program.at(pc++); // fetch

            // DECODE: identify the operation using its opcode.
            // EXECUTE: perform the corresponding operation.
                // registers.at() checks register indexes for out-of-range access.
            switch (instruction.op) { // decode and execute
                // LOAD: copy RAM[b] into register R[a].
                case Op::LOAD: registers.at(instruction.a) = cell(instruction.b); break;

                // ADD: add R[b] to R[a], storing the result in R[a].
                case Op::ADD: registers.at(instruction.a) += registers.at(instruction.b); break;

                // STORE: copy register R[a] back into RAM[b].
                case Op::STORE: cell(instruction.b) = registers.at(instruction.a); break;

                // HALT: exit run() and stop executing instructions.
                case Op::HALT: return;
            }
        }

        // Reaching the end without HALT is treated as an invalid program.
        throw std::runtime_error("Program ended without HALT");
    }
};

int main() {
    // Create the CPU, allocating its RAM and initializing its registers.
    CPU cpu;

    // Seed RAM with simulated satellite data
    cpu.write(0, 72); // battery percentage
    cpu.write(1, 3);  // charge increment

    // Execute a five-instruction program:
    // LOAD R0, 0  -> R0 = 72
    // LOAD R1, 1  -> R1 = 3
    // ADD R0, R1  -> R0 = 75
    // STORE R0, 0 -> RAM[0] = 75
    // HALT        -> stop execution
    cpu.run({{Op::LOAD, 0, 0}, {Op::LOAD, 1, 1}, {Op::ADD, 0, 1},
            {Op::STORE, 0, 0}, {Op::HALT}});

    // Read the updated battery value from RAM and print it.
    std::cout << "Battery: " << cpu.read(0) << "%\n";

    // Return exit code 0 if the result is correct, or 1 otherwise.
    return cpu.read(0) == 75 ? 0 : 1;
}