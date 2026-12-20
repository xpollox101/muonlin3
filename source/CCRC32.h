#pragma once

class CCRC32
{
public:
	CCRC32();
	~CCRC32();

	void Initialize();
	bool FileCRC(const char* fileName, unsigned long* output);
	bool FileCRC(const char* fileName, unsigned long* output, unsigned long bufferSize);
	unsigned long FullCRC(const unsigned char* data, unsigned long length);
	void FullCRC(const unsigned char* data, unsigned long length, unsigned long* output);
	void PartialCRC(unsigned long* crc, const unsigned char* data, unsigned long length);

private:
	unsigned long Reflect(unsigned long value, const char bitCount);
	unsigned long table[256];
};
