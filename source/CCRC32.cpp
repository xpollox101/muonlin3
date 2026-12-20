#include "stdafx.h"
#include "CCRC32.h"

CCRC32::CCRC32()
{
	Initialize();
}

CCRC32::~CCRC32()
{
}

void CCRC32::Initialize()
{
	const unsigned long polynomial = 0x04C11DB7;

	for (int code = 0; code <= 0xFF; code++)
	{
		table[code] = Reflect(code, 8) << 24;

		for (int bit = 0; bit < 8; bit++)
		{
			table[code] = (table[code] << 1)
				^ ((table[code] & (1UL << 31)) ? polynomial : 0);
		}

		table[code] = Reflect(table[code], 32);
	}
}

unsigned long CCRC32::Reflect(unsigned long value, const char bitCount)
{
	unsigned long reflected = 0;

	for (int bit = 1; bit < bitCount + 1; bit++)
	{
		if (value & 1)
		{
			reflected |= (1UL << (bitCount - bit));
		}

		value >>= 1;
	}

	return reflected;
}

void CCRC32::PartialCRC(unsigned long* crc, const unsigned char* data, unsigned long length)
{
	while (length--)
	{
		*crc = (*crc >> 8) ^ table[(*crc & 0xFF) ^ *data++];
	}
}

void CCRC32::FullCRC(const unsigned char* data, unsigned long length, unsigned long* output)
{
	*output = 0xFFFFFFFF;
	PartialCRC(output, data, length);
	*output ^= 0xFFFFFFFF;
}

unsigned long CCRC32::FullCRC(const unsigned char* data, unsigned long length)
{
	unsigned long crc = 0xFFFFFFFF;
	PartialCRC(&crc, data, length);
	return crc ^ 0xFFFFFFFF;
}

bool CCRC32::FileCRC(const char* fileName, unsigned long* output, unsigned long bufferSize)
{
	*output = 0xFFFFFFFF;

	FILE* file = NULL;

	if (fopen_s(&file, fileName, "rb") != 0)
	{
		return false;
	}

	unsigned char* buffer = (unsigned char*)malloc(bufferSize);

	if (buffer == NULL)
	{
		fclose(file);
		return false;
	}

	size_t bytesRead = 0;

	while ((bytesRead = fread(buffer, sizeof(char), bufferSize, file)) != 0)
	{
		PartialCRC(output, buffer, (unsigned long)bytesRead);
	}

	free(buffer);
	fclose(file);

	*output ^= 0xFFFFFFFF;
	return true;
}

bool CCRC32::FileCRC(const char* fileName, unsigned long* output)
{
	return FileCRC(fileName, output, 1048576);
}
