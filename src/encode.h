#ifndef ENCODE_H
#define ENCODE_H

#include <stdint.h>

// Encode R-type instruction
uint32_t encode_r(uint8_t opcode, uint8_t rd, uint8_t funct3, uint8_t rs1, uint8_t rs2, uint8_t funct7);

// Encode I-type instruction
uint32_t encode_i(uint8_t opcode, uint8_t rd, uint8_t funct3, uint8_t rs1, int16_t imm);

// Encode S-type instruction
uint32_t encode_s(uint8_t opcode, uint8_t funct3, uint8_t rs1, uint8_t rs2, int16_t imm);

// Encode B-type instruction
uint32_t encode_b(uint8_t opcode, uint8_t funct3, uint8_t rs1, uint8_t rs2, int16_t imm);

// Encode J-type instruction
uint32_t encode_j(uint8_t opcode, uint8_t rd, int32_t imm);

#endif // ENCODE_H
