#include <unordered_map>
#include <vector>

enum InstructionType {COPY, INCREMENT, DECREMENT, JUMP_NOT_ZERO, TOGGLE, OUT};
struct Instruction {
    InstructionType ins;
    char x{'\0'}, y{'\0'};
    int val{0}, val2{0};
};

struct Processor {
    int index{0};
    std::unordered_map<char, int> registers{};
    std::vector<Instruction> instructionsList;
    std::vector<int> outputs{};
    bool halt{false};

    bool tryOptimize(void);
    bool canContinue(void);
    void evaluateInstructions(int);
    void cpy(int, char); void cpy(char, char);
    void inc(char);
    void dec(char);
    void jnz(char, char);
    void jnz(char, int);
    void jnz(int, char);
    void jnz(int, int);
    void tgl(char);
    void tgl(int);
    void out(int);
    void out(char);
};
