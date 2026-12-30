#include "Chip8.h"
#include <chrono>


Chip8::Chip8() 
	: randGen(std::chrono::system_clock::now().time_since_epoch().count())
{
	// Load fonts into memory
	for (unsigned int i = 0; i < FONTSET_SIZE; ++i)
	{
		memory[FONTSET_START_ADDRESS + i] = fontset[i];
	}

	randByte = std::uniform_int_distribution<uint8_t>(0, 255U);

	pc = START_ADDRESS;
}

void Chip8::LoadROM(char const* filename)
{
	std::ifstream file(filename, std::ios::binary | std::ios::ate);

	//tellg returns the size of the file since ate sets the reader pointer to the end of the file
	std::size_t size = file.tellg();
	char* buffer = new char[size];

	if (file.is_open() == false) { return; }

	// Go back to the beginning of the file and fill the buffer
	file.seekg(0, std::ios::beg);
	file.read(buffer, size);
	file.close();

	for (size_t i = 0; i < size; ++i)
	{
		memory[START_ADDRESS + i] = buffer[i];
	}

	delete[] buffer;
}

uint8_t Chip8::GetX()
{
	return (opcode & 0x0F00u) >> 8u;
}

uint8_t Chip8::GetY()
{
	return (opcode & 0x0F00u) >> 4u;
}

uint8_t Chip8::GetKK()
{
	return opcode & 0x00FFu;
}

void Chip8::OP_00E0()
{
	for (int i = 0; i < sizeof(video); ++i)
	{
		video[i] = 0;
	}
}

void Chip8::OP_00EE()
{
	--sp;
	pc = stack[sp];
}

/// <summary>
/// JMP Instruction
/// </summary>
void Chip8::OP_1nnn()
{
	uint16_t address = opcode & 0x0FFFu;

	pc = address;
}

/// <summary>
/// CALL instruction
/// </summary>
void Chip8::OP_2nnn()
{
	uint16_t address = opcode & 0x0FFFu;

	stack[sp] = pc;
	++sp;

	pc = address;
}
/// <summary>
/// if x == kk, skip next instruction
/// </summary>
void Chip8::OP_3xkk()
{
	uint8_t x = GetX();
	uint8_t kk = GetKK();

	if (registers[x] == kk)
	{
		pc += 2;
	}
}

void Chip8::OP_4xkk()
{
	uint8_t x = GetX();
	uint8_t kk = GetKK();

	if (registers[x] != kk)
	{
		pc += 2;
	}
}

void Chip8::OP_5xy0()
{
	uint8_t x = GetX();
	uint8_t y = GetY();

	if (registers[x] == y) {
		pc += 2;
	}
}

void Chip8::OP_6xkk()
{
	uint8_t x = GetX();
	uint8_t kk = GetKK();

	registers[x] = kk;
}

void Chip8::OP_7xkk()
{
	uint8_t x = GetX();
	uint8_t kk = GetKK();

	registers[x] += kk;
}

void Chip8::OP_8xy0()
{
	uint8_t x = GetX();
	uint8_t y = GetY();

	registers[x] = registers[y];
}

void Chip8::OP_8xy1()
{
	uint8_t x = GetX();
	uint8_t y = GetY();

	registers[x] = registers[x] | registers[y];
}

void Chip8::OP_8xy2()
{
	uint8_t x = GetX();
	uint8_t y = GetY();

	registers[x] = registers[x] & registers[y];
}

void Chip8::OP_8xy3()
{
	uint8_t x = GetX();
	uint8_t y = GetY();

	registers[x] = registers[x] ^ registers[y];
}

void Chip8::OP_8xy4()
{
	uint8_t x = GetX();
	uint8_t y = GetY();

	uint16_t sum = registers[x] + registers[y];

	if (sum > 255U)
	{
		registers[0xF] = 1;
	}
	else
	{
		registers[0xF] = 0;
	}

	registers[x] = sum & 0xFFu;
}


