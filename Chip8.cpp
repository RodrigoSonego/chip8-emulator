#include "Chip8.h"


Chip8::Chip8() 
{
	// Load fonts into memory
	for (unsigned int i = 0; i < FONTSET_SIZE; ++i)
	{
		memory[FONTSET_START_ADDRESS + i] = fontset[i];
	}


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
