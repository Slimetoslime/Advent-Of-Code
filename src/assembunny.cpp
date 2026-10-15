#include "assembunny.h"
#include <stdexcept>

bool Processor::canContinue() {
    if (halt) return false;
    else if (index >= static_cast<int>(instructionsList.size())) return false;
    return true;
}

void Processor::cpy(int x, char y) {
    registers[y] = x;
    index++;
}

void Processor::cpy(char x, char y) {
    registers[y] = registers[x];
    index++;
}

void Processor::inc(char x) {
    registers[x]++;
    index++;
}

void Processor::dec(char x) {
    registers[x]--;
    index++;
}

void Processor::jnz(char x, char y) {
    jnz(registers[x], registers[y]);
}

void Processor::jnz(char x, int y) {
    jnz(registers[x], y);
}

void Processor::jnz(int x, char y) {
    jnz(x, registers[y]);
}

void Processor::jnz(int x, int y) {
    if (x == 0) {
        index++;
        return;
    }

    int newIndex = index + y;
    if (newIndex < 0 || newIndex >= static_cast<int>(instructionsList.size())) {
        halt = true;
        return;
    }

    index = newIndex;
}

void Processor::tgl(char x) {
    tgl(registers[x]);
}

void Processor::tgl(int x) {
    int newIndex{ index + x };
    if (newIndex < 0 || newIndex >= static_cast<int>(instructionsList.size())) {
        index++;
        return;
    }

    Instruction& order{instructionsList[newIndex]};
    switch (order.ins) {
        case INCREMENT: order.ins = DECREMENT; break;
        case DECREMENT: order.ins = INCREMENT; break;
        case TOGGLE: order.ins = INCREMENT; break;
        case JUMP_NOT_ZERO: order.ins = COPY; break;
        case COPY: order.ins = JUMP_NOT_ZERO; break;
        default: throw std::logic_error("Unknown instruction!");
    }

    ++index;
}

bool Processor::tryOptimize() {
    const int size{ static_cast<int>(instructionsList.size()) };
    if (index+2 < size) {
        const Instruction& a{ instructionsList[index] }, b{ instructionsList[index+1] }, c{ instructionsList[index+2] };

        if (a.ins == INCREMENT && b.ins == DECREMENT && c.ins == JUMP_NOT_ZERO &&
            b.x == c.x && c.y == '\0' && c.val2 == -2) {
            registers[a.x] += registers[b.x];
            registers[b.x] = 0;
            index += 3;
            return true;
        }
    }

    if (index + 5 < size) {
        const Instruction& a{ instructionsList[index] }, b{ instructionsList[index+1] }, c{ instructionsList[index+2] },
            d{ instructionsList[index+3] }, e{ instructionsList[index+4] }, f{ instructionsList[index+5] };
        
        if (a.ins == COPY && b.ins == INCREMENT && c.ins == DECREMENT && d.ins == JUMP_NOT_ZERO && e.ins == DECREMENT && f.ins == JUMP_NOT_ZERO &&
        a.x != '\0' && a.y != '\0' && d.y == '\0' && f.y == '\0' && c.x == a.y && d.x == a.y && d.val2 == -2 && f.x == e.x && f.val2 == -5) {
            registers[b.x] += registers[a.x] * registers[e.x];
            registers[a.y] = 0;
            registers[e.x] = 0;
            index += 6;
            return true;
        }
    }
    return false;
}

void Processor::out(int x) {
    outputs.push_back(x);
    ++index;
}

void Processor::out(char x) {
    out(registers[x]);
}

void Processor::evaluateInstructions(int maxOutputs) {
    while (canContinue() && static_cast<int>(outputs.size()) < maxOutputs) {
        if (tryOptimize()) continue;
        Instruction i{ instructionsList[static_cast<std::size_t>(index)] };

        switch (i.ins) {
            case COPY:
                if (i.y == '\0') {++index; break;}
                else if (i.x == '\0') {cpy(i.val, i.y);} 
                else {cpy(i.x, i.y);} break;
            case INCREMENT: inc(i.x); break;
            case DECREMENT: dec(i.x); break;
            case JUMP_NOT_ZERO:
                if (i.x == '\0' && i.y == '\0') {jnz(i.val, i.val2);}
                else if (i.x == '\0' && i.y != '\0') {jnz(i.val, i.y);}
                else if (i.x != '\0' && i.y == '\0') {jnz(i.x, i.val2);}
                else {jnz(i.x, i.y);} break;
            case TOGGLE:
                if (i.x == '\0') tgl(i.val); else tgl(i.x); break;
            case OUT:
                if (i.x == '\0') out(i.val); else out(i.x); break;
            default: throw std::logic_error("Unknown instruction!");
        }
    }
}
