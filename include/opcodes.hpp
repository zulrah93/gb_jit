#ifndef GB_JIT_OPCODES_HPP
#define GB_JIT_OPCODES_HPP

#include <gameboy_cpu_gpu_structures.hpp>

void gameboy_t::initialize_opcodes() {
        //Source: https://izik1.github.io/gbops/
        m_functors.opcodes[0x0] = [](gameboy_cpu_state_t& state) {
            //NOP
            state.program_counter++;
        };

        m_functors.opcodes[0x1] = [](gameboy_cpu_state_t& state) {
            uint16_t u16 = *reinterpret_cast<uint16_t*>(&state.ram[state.program_counter+1]);
            state.register_c = u16 & 0xff;
            state.register_b = (u16 >> 8) & 0xff;
            state.program_counter += 3;
        };

        m_functors.opcodes[0x2] = [](gameboy_cpu_state_t& state) {
            uint16_t address = (static_cast<uint16_t>(state.register_b) << 8) | state.register_c;
            state.ram[address] = state.register_a;
            state.program_counter++;
        };

        m_functors.opcodes[0x3] = [](gameboy_cpu_state_t& state) {
            uint16_t register_bc = (static_cast<uint16_t>(state.register_b) << 8) | state.register_c;
            register_bc++;
            state.register_c = register_bc & 0xff;
            state.register_b = (register_bc >> 8) & 0xff;
            state.program_counter++;
        };

        m_functors.opcodes[0x4] = [](gameboy_cpu_state_t& state) {
            state.register_b++;
            if (state.register_b == 0) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }
            if (state.register_b > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x5] = [](gameboy_cpu_state_t& state) {
            state.register_b--;
            if (state.register_b == 0) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }
            if (state.register_b > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            flag_register_helper::set_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x6] = [](gameboy_cpu_state_t& state) {
            uint8_t u8 = state.ram[state.program_counter+1];
            state.register_b = u8;
            state.program_counter += 2;
        };

        m_functors.opcodes[0x7] = [](gameboy_cpu_state_t& state) {
            uint16_t register_a = state.register_a;
            register_a <<= 1;
            bool has_carry = register_a & 0b100000000;
            flag_register_helper::unset_zero_on_flag_register(state);
            flag_register_helper::unset_negative_on_flag_register(state);
            flag_register_helper::unset_carry_on_flag_register(state);
            flag_register_helper::unset_half_carry_on_flag_register(state);
            if (has_carry) {
                flag_register_helper::set_carry_on_flag_register(state);
            }
            state.register_a = static_cast<uint8_t>(register_a & 0xff);
            state.program_counter++;
        };

        m_functors.opcodes[0x8] = [](gameboy_cpu_state_t& state) {
            uint16_t u16 = (state.ram[state.program_counter+2] << 1) | state.ram[state.program_counter+1];
            state.ram[u16] = state.stack_pointer & 0xff;
            state.ram[u16+1] = (state.stack_pointer >> 8) & 0xff;
            state.program_counter += 3;
        };

        m_functors.opcodes[0x9] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8)  | state.register_l;
            uint16_t bc = (static_cast<uint16_t>(state.register_b) << 8)  | state.register_c;
            hl = hl + bc;
            if (hl > 0xffff) {
                flag_register_helper::set_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_carry_on_flag_register(state);
            }
            if (hl > 0xfff) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            state.register_h = (hl >> 8) & 0xff;
            state.register_l = hl & 0xff;
            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0xa] = [](gameboy_cpu_state_t& state) {
            uint16_t address = (static_cast<uint16_t>(state.register_b) << 8) | state.register_c;
            state.register_a = state.ram[address];
            state.program_counter++;
        };

        m_functors.opcodes[0xb] = [](gameboy_cpu_state_t& state) {
            uint16_t register_bc = (static_cast<uint16_t>(state.register_b) << 8) | state.register_c;
            register_bc--;
            state.register_b = (register_bc >> 8) & 0xff;
            state.register_c = register_bc & 0xff;
            state.program_counter++;
        };

        m_functors.opcodes[0xc] = [](gameboy_cpu_state_t& state) {
            state.register_c++;
            if (0 == state.register_c) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }

            if (state.register_c > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }

            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0xd] = [](gameboy_cpu_state_t& state) {
            state.register_c--;
            if (0 == state.register_c) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }

            if (state.register_c > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }

            flag_register_helper::set_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0xe] = [](gameboy_cpu_state_t& state) {
            uint8_t u8 = state.ram[state.program_counter+1];
            state.register_c = u8;
            state.program_counter += 2;
        };

        m_functors.opcodes[0xf] = [](gameboy_cpu_state_t& state) {
            state.register_a >>= 1;
            if (state.register_a & 0b10000000) {
                flag_register_helper::set_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_carry_on_flag_register(state);
            }
            flag_register_helper::unset_zero_on_flag_register(state);
            flag_register_helper::unset_half_carry_on_flag_register(state);
            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x10] = [](gameboy_cpu_state_t& state) {
            state.program_counter += 2; //NOTE: STOP instruction skips the next byte but does not care what value that byte is
        };

        m_functors.opcodes[0x11] = [](gameboy_cpu_state_t& state) {
            uint16_t u16 = *reinterpret_cast<uint16_t*>(&state.ram[state.program_counter+1]);
            state.register_e = u16 & 0xff;
            state.register_d = (u16 >> 8) & 0xff;
            state.program_counter += 3;
        };

        m_functors.opcodes[0x12] = [](gameboy_cpu_state_t& state) {
            uint16_t address = (static_cast<uint16_t>(state.register_d) << 8)  | state.register_e;
            state.ram[address] = state.register_a;
            state.program_counter++;
        };

        m_functors.opcodes[0x13] = [](gameboy_cpu_state_t& state) {
            uint16_t de = (static_cast<uint16_t>(state.register_d) << 8)  | state.register_e;
            de++;
            state.register_d  = (de >> 8) & 0xff;
            state.register_e = de & 0xff;
            state.program_counter++;
        };

        m_functors.opcodes[0x14] = [](gameboy_cpu_state_t& state) {
            state.register_d++;
            if (state.register_d == 0) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }
            if (state.register_d > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x15] = [](gameboy_cpu_state_t& state) {
            state.register_d--;
            if (state.register_d == 0) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }
            if (state.register_d > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            flag_register_helper::set_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x16] = [](gameboy_cpu_state_t& state) {
            uint8_t u8 = state.ram[state.program_counter+1];
            state.register_d = u8;
            state.program_counter += 2;
        };

        m_functors.opcodes[0x17] = [](gameboy_cpu_state_t& state) {
              uint8_t previous_carry_value = (state.flag_register >> gameboy_flags_t::carry) & 1;
              uint8_t new_carry_value =  (state.register_a >> gameboy_flags_t::zero) & 1;
              if (1 == new_carry_value) {
                  flag_register_helper::set_carry_on_flag_register(state);
              }
              else {
                flag_register_helper::unset_carry_on_flag_register(state);
              }
              state.register_a <<= 1;
              state.register_a |= previous_carry_value;
              flag_register_helper::unset_zero_on_flag_register(state);
              flag_register_helper::unset_negative_on_flag_register(state);
              flag_register_helper::unset_half_carry_on_flag_register(state);
              state.program_counter++;
        };

        m_functors.opcodes[0x18] = [](gameboy_cpu_state_t& state) {
            uint8_t relative_offset = state.ram[state.program_counter+1];
            state.program_counter = state.program_counter+relative_offset+1;
        };

        m_functors.opcodes[0x19] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8)  | state.register_l;
            uint16_t de = (static_cast<uint16_t>(state.register_d) << 8)  | state.register_e;
            hl = hl + de;
            if (hl > 0xffff) {
                flag_register_helper::set_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_carry_on_flag_register(state);
            }
            if (hl > 0xfff) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            state.register_h = (hl >> 8) & 0xff;
            state.register_l = hl & 0xff;
            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x1a] = [](gameboy_cpu_state_t& state) {
            uint16_t address = (static_cast<uint16_t>(state.register_d) << 8) | state.register_e;
            state.register_a = state.ram[address];
            state.program_counter++;
        };

        m_functors.opcodes[0x1b] = [](gameboy_cpu_state_t& state) {
            uint16_t register_de = (static_cast<uint16_t>(state.register_d) << 8) | state.register_e;
            register_de--;
            state.register_d = (register_de >> 8) & 0xff;
            state.register_e = register_de & 0xff;
            state.program_counter++;
        };

        m_functors.opcodes[0x1c] = [](gameboy_cpu_state_t& state) {
            state.register_e++;
            if (0 == state.register_e) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }

            if (state.register_e > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }

            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x1d] = [](gameboy_cpu_state_t& state) {
            state.register_e--;
            if (0 == state.register_e) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }

            if (state.register_e > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }

            flag_register_helper::set_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x1e] = [](gameboy_cpu_state_t& state) {
            uint8_t u8 = state.ram[state.program_counter+1];
            state.register_e = u8;
            state.program_counter += 2;
        };

        m_functors.opcodes[0x1f] = [](gameboy_cpu_state_t& state) {
            uint8_t previous_carry_value = (state.flag_register >> gameboy_flags_t::carry) & 1;
            uint8_t new_carry_value =  state.register_a  & 1;
            if (1 == new_carry_value) {
                flag_register_helper::set_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_carry_on_flag_register(state);
            }
            state.register_a >>= 1;
            state.register_a |= (previous_carry_value << 7);
            flag_register_helper::unset_zero_on_flag_register(state);
            flag_register_helper::unset_negative_on_flag_register(state);
            flag_register_helper::unset_half_carry_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x20] = [](gameboy_cpu_state_t& state) {
            bool is_zero = (state.flag_register >> gameboy_flags_t::zero) & 1;
            if (!is_zero) { //  NZ
                uint8_t relative_address = state.ram[state.program_counter+1];
                state.program_counter = state.program_counter + relative_address + 1;
            }
            else {
                state.program_counter += 2;
            }
        };

        m_functors.opcodes[0x21] = [](gameboy_cpu_state_t& state) {
            uint16_t u16 = *reinterpret_cast<uint16_t*>(&state.ram[state.program_counter+1]);
            state.register_l = u16 & 0xff;
            state.register_h = (u16 >> 8) & 0xff;
            state.program_counter += 3;
        };

        m_functors.opcodes[0x22] = [](gameboy_cpu_state_t& state) {
            uint16_t address = (static_cast<uint16_t>(state.register_h) << 8) | state.register_l;
            state.ram[address] = state.register_a;
            const uint16_t hl = address+1;
            state.register_l = hl & 0xff;
            state.register_h = (hl >> 0x8) & 0xff;
            state.program_counter++;
        };

        m_functors.opcodes[0x23] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8)  | state.register_l;
            hl++;
            state.register_l  = (hl >> 8) & 0xff;
            state.register_h = hl & 0xff;
            state.program_counter++;
        };

        m_functors.opcodes[0x24] = [](gameboy_cpu_state_t& state) {
            state.register_h++;
            if (state.register_h == 0) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }
            if (state.register_h > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x25] = [](gameboy_cpu_state_t& state) {
            state.register_h--;
            if (state.register_h == 0) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }
            if (state.register_h > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            flag_register_helper::set_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x26] = [](gameboy_cpu_state_t& state) {
            uint8_t u8 = state.ram[state.program_counter+1];
            state.register_h = u8;
            state.program_counter += 2;
        };

        m_functors.opcodes[0x27] = [](gameboy_cpu_state_t& state) {
            bool half_carry = ((state.flag_register >> gameboy_flags_t::half_carry) & 1) == 1;
            bool carry = ((state.flag_register >> gameboy_flags_t::carry) & 1) == 1;
            if ((state.register_a & 0xf) > 0x09 || half_carry) {
                state.register_a |= 0x06;
            }

            if ((state.register_a > 0x99) || carry){
                state.register_a |= 0x60;
            }
            state.program_counter++;
        };

        m_functors.opcodes[0x28] = [](gameboy_cpu_state_t& state) {
            bool is_zero = (state.flag_register >> gameboy_flags_t::zero) & 1;
            if (is_zero) { //  NZ
                uint8_t relative_address = state.ram[state.program_counter+1];
                state.program_counter = state.program_counter + relative_address + 1;
            }
            else {
                state.program_counter += 2;
            }
        };

        m_functors.opcodes[0x29] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8)  | state.register_l;
            hl += hl;
            if (hl > 0xffff) {
                flag_register_helper::set_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_carry_on_flag_register(state);
            }
            if (hl > 0xfff) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            state.register_h = (hl >> 8) & 0xff;
            state.register_l = hl & 0xff;
            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x2a] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8)  | state.register_l;
            state.register_a = hl;
            hl++;
            state.register_l = hl & 0xff;
            state.register_h = (hl >> 8) & 0xff;
            state.program_counter++;
        };

        m_functors.opcodes[0x2b] = [](gameboy_cpu_state_t& state) {
            uint16_t register_hl = (static_cast<uint16_t>(state.register_h) << 8) | state.register_l;
            register_hl--;
            state.register_h = (register_hl >> 8) & 0xff;
            state.register_l = register_hl & 0xff;
            state.program_counter++;
        };

        m_functors.opcodes[0x2c] = [](gameboy_cpu_state_t& state) {
            state.register_l++;
            if (0 == state.register_l) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }

            if (state.register_l > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }

            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x2d] = [](gameboy_cpu_state_t& state) {
            state.register_l--;
            if (0 == state.register_l) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }

            if (state.register_l > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }

            flag_register_helper::set_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x2e] = [](gameboy_cpu_state_t& state) {
            uint8_t u8 = state.ram[state.program_counter+1];
            state.register_l = u8;
            state.program_counter += 2;
        };

        m_functors.opcodes[0x2f] = [](gameboy_cpu_state_t& state) {
            state.register_a = ~state.register_a;
            if (state.register_a & 0b10000000) {
                flag_register_helper::set_negative_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_negative_on_flag_register(state);
            }
            if (state.register_a > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            state.program_counter++;
        };

        m_functors.opcodes[0x30] = [](gameboy_cpu_state_t& state) {
            bool is_carry = (state.flag_register >> gameboy_flags_t::carry) & 1;
            if (!is_carry) { //  NC
                uint8_t relative_address = state.ram[state.program_counter+1];
                state.program_counter = state.program_counter + relative_address + 1;
            }
            else {
                state.program_counter += 2;
            }
        };

        m_functors.opcodes[0x31] = [](gameboy_cpu_state_t& state) {
            uint16_t u16 = *reinterpret_cast<uint16_t*>(&state.ram[state.program_counter+1]);
            state.stack_pointer = u16;
            state.program_counter += 2;
        };

        m_functors.opcodes[0x32] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8) | state.register_l;
            state.ram[hl] = state.register_a;
            hl--;
            state.register_l = hl & 0xff;
            state.register_h = (hl >> 8) & 0xff;
            state.program_counter++;
        };

        m_functors.opcodes[0x33] = [](gameboy_cpu_state_t& state) {
            state.stack_pointer++;
            state.program_counter++;
        };

        m_functors.opcodes[0x34] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8) | state.register_l;
            state.ram[hl]++;
            if (0 ==state.ram[hl]) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }
            if (state.ram[hl] > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x35] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8) | state.register_l;
            state.ram[hl]--;
            if (0 ==state.ram[hl]) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }
            if (state.ram[hl] > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            flag_register_helper::set_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x36] = [](gameboy_cpu_state_t& state) {
            uint8_t u8 = state.ram[state.program_counter+1];
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8) | state.register_l;
            state.ram[hl] = u8;
            state.program_counter += 2;
        };

        m_functors.opcodes[0x37] = [](gameboy_cpu_state_t& state) {
            flag_register_helper::set_carry_on_flag_register(state);
            flag_register_helper::unset_half_carry_on_flag_register(state);
            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x38] = [](gameboy_cpu_state_t& state) {
            bool is_carry = (state.flag_register >> gameboy_flags_t::carry) & 1;
            if (is_carry) { //  C
                uint8_t relative_address = state.ram[state.program_counter+1];
                state.program_counter = state.program_counter + relative_address + 1;
            }
            else {
                state.program_counter += 2;
            }
        };

        m_functors.opcodes[0x39] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8)  | state.register_l;
            hl += state.stack_pointer;
            if (hl > 0xffff) {
                flag_register_helper::set_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_carry_on_flag_register(state);
            }
            if (hl > 0xfff) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }
            state.register_h = (hl >> 8) & 0xff;
            state.register_l = hl & 0xff;
            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x3a] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8)  | state.register_l;
            state.register_a = hl;
            hl--;
            state.register_l = hl & 0xff;
            state.register_h = (hl >> 8) & 0xff;
            state.program_counter++;
        };

        m_functors.opcodes[0x3b] = [](gameboy_cpu_state_t& state) {
            state.stack_pointer--;
            state.program_counter++;
        };

        m_functors.opcodes[0x3c] = [](gameboy_cpu_state_t& state) {
            state.register_a++;
            if (0 == state.register_a) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }

            if (state.register_a > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }

            flag_register_helper::unset_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x3d] = [](gameboy_cpu_state_t& state) {
            state.register_a--;
            if (0 == state.register_a) {
                flag_register_helper::set_zero_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_zero_on_flag_register(state);
            }

            if (state.register_a > 0b1111) {
                flag_register_helper::set_half_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::unset_half_carry_on_flag_register(state);
            }

            flag_register_helper::set_negative_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x3e] = [](gameboy_cpu_state_t& state) {
            uint8_t u8 = state.ram[state.program_counter+1];
            state.register_a = u8;
            state.program_counter += 2;
        };

        m_functors.opcodes[0x3f] = [](gameboy_cpu_state_t& state) {
            bool is_carry = (state.flag_register >> gameboy_flags_t::carry) & 1;
            if (is_carry) {
                flag_register_helper::unset_carry_on_flag_register(state);
            }
            else {
                flag_register_helper::set_carry_on_flag_register(state);
            }
            flag_register_helper::unset_negative_on_flag_register(state);
            flag_register_helper::unset_half_carry_on_flag_register(state);
            state.program_counter++;
        };

        m_functors.opcodes[0x40] = [](gameboy_cpu_state_t& state) {
            state.program_counter++;
        };

        m_functors.opcodes[0x41] = [](gameboy_cpu_state_t& state) {
            state.register_b = state.register_c;
            state.program_counter++;
        };

        m_functors.opcodes[0x42] = [](gameboy_cpu_state_t& state) {
            state.register_b = state.register_d;
            state.program_counter++;
        };

        m_functors.opcodes[0x43] = [](gameboy_cpu_state_t& state) {
            state.register_b = state.register_e;
            state.program_counter++;
        };

        m_functors.opcodes[0x44] = [](gameboy_cpu_state_t& state) {
            state.register_b = state.register_h;
            state.program_counter++;
        };

        m_functors.opcodes[0x45] = [](gameboy_cpu_state_t& state) {
            state.register_b = state.register_l;
            state.program_counter++;
        };

        m_functors.opcodes[0x46] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8) | state.register_l;
            state.register_b = state.ram[hl];
            state.program_counter++;
        };

        m_functors.opcodes[0x47] = [](gameboy_cpu_state_t& state) {
            state.register_b = state.register_a;
            state.program_counter++;
        };

        m_functors.opcodes[0x48] = [](gameboy_cpu_state_t& state) {
            state.register_c = state.register_b;
            state.program_counter++;
        };

        m_functors.opcodes[0x49] = [](gameboy_cpu_state_t& state) {
            state.program_counter++;
        };

        m_functors.opcodes[0x4a] = [](gameboy_cpu_state_t& state) {
            state.register_c = state.register_d;
            state.program_counter++;
        };

        m_functors.opcodes[0x4b] = [](gameboy_cpu_state_t& state) {
            state.register_c = state.register_e;
            state.program_counter++;
        };

        m_functors.opcodes[0x4c] = [](gameboy_cpu_state_t& state) {
            state.register_c = state.register_h;
            state.program_counter++;
        };

        m_functors.opcodes[0x4d] = [](gameboy_cpu_state_t& state) {
            state.register_c = state.register_l;
            state.program_counter++;
        };

        m_functors.opcodes[0x4e] = [](gameboy_cpu_state_t& state) {
            uint16_t hl = (static_cast<uint16_t>(state.register_h) << 8) | state.register_l;
            state.register_c = state.ram[hl];
            state.program_counter++;
        };

        m_functors.opcodes[0x4f] = [](gameboy_cpu_state_t& state) {
            state.register_c = state.register_a;
            state.program_counter++;
        };

        m_functors.opcodes[0x50] = [](gameboy_cpu_state_t& state) {
            state.register_d = state.register_b;
            state.program_counter++;
        };

        m_functors.opcodes[0x51] = [](gameboy_cpu_state_t& state) {
            state.register_d = state.register_c;
            state.program_counter++;
        };

        m_functors.opcodes[0x52] = [](gameboy_cpu_state_t& state) {
            state.program_counter++;
        };

        m_functors.opcodes[0x53] = [](gameboy_cpu_state_t& state) {
            state.register_d = state.register_e;
            state.program_counter++;
        };

        m_functors.opcodes[0x54] = [](gameboy_cpu_state_t& state) {
            state.register_d = state.register_h;
            state.program_counter++;
        };

        m_functors.opcodes[0x55] = [](gameboy_cpu_state_t& state) {
            state.register_d = state.register_l;
            state.program_counter++;
        };
    }

#endif
