/*
defaults to an image font at default location if no settings file is found in the local directory.

for image fonts:
save as .tga with rle compression unchecked and origin set to top-left.

in order to save time, just make one gimp project, and make a new layer for each character, and hide all the non-active layers.

check view > show grid.

there's no need for characters to leave any space to either side, but they need to leave a minimum of 3 pixels on top and 3 pixels 
on the bottom empty, so the actual characters should be 10 * 12 pixels.

remember when writing a program that uses an image font to have it include 3px of padding above and below all characters.

each file is named according to its unicode code. eg. exclamation mark is 0000033.tga.

the lower 3 pixels within an image are designated for hanging parts, like the bottom of a lowercase p, g etc.

this program tests the exclamation mark file to see if it contains the expected pixel data.

since all images are the same size and colour doesn't matter, each pixel can be represented with 1 bit.

when placed into a larger file, all image pixels are stored sequentially as bits, rather than having it be like a human-viewable tileset.

echo %errorlevel% to display return value on cmd.exe

utf conversion functions are untested right now
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdint.h>

#define TE_MODE_STNF_NOT_FOUND 0
#define TE_MODE_SNTF_FOUND 1

#define TE_UINT8_128 0b10000000
#define TE_UINT8_64  0b01000000
#define TE_UINT8_32  0b00100000
#define TE_UINT8_16  0b00010000
#define TE_UINT8_8   0b00001000
#define TE_UINT8_4   0b00000100
#define TE_UINT8_2   0b00000010
#define TE_UINT8_1   0b00000001

#define TE_OPERATING_SYSTEM_WINDOWS 0
#define TE_OPERATING_SYSTEM_LINUX 1

#define TE_OPERATING_SYSTEM TE_OPERATING_SYSTEM_WINDOWS

#if TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_WINDOWS
#include "windows.h"
#define TE_CHAR uint16_t
#define TE_MAX_PATH 260
#elif TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_LINUX
//includes
#define TE_CHAR uint8_t
#define TE_MAX_PATH 4096
#endif

#define TE_RETURN_SUCCESS 0
#define TE_RETURN_FAILURE 1
#define TE_RETURN_UNDEFINED 2

#define TE_WINDOWS_SLASH 0b00000000'01011100
#define TE_LINUX_SLASH 0b00101111

#define TE_UTF32_NULL				0b00000000'00000000'00000000'00000000
#define TE_UTF32_EXCLAMATION		0b00000000'00000000'00000000'00100001
#define TE_UTF32_QUOTATION			0b00000000'00000000'00000000'00100010
#define TE_UTF32_NUMBER				0b00000000'00000000'00000000'00100011
#define TE_UTF32_DOLLAR				0b00000000'00000000'00000000'00100100
#define TE_UTF32_PERCENT			0b00000000'00000000'00000000'00100101
#define TE_UTF32_AMPERSAND			0b00000000'00000000'00000000'00100110
#define TE_UTF32_APOSTROPHE			0b00000000'00000000'00000000'00100111
#define TE_UTF32_PARENTHESIS_LEFT	0b00000000'00000000'00000000'00101000
#define TE_UTF32_PARENTHESIS_RIGHT	0b00000000'00000000'00000000'00101001
#define TE_UTF32_ASTERISK			0b00000000'00000000'00000000'00101010
#define TE_UTF32_PLUS				0b00000000'00000000'00000000'00101011
#define TE_UTF32_COMMA				0b00000000'00000000'00000000'00101100
#define TE_UTF32_MINUS				0b00000000'00000000'00000000'00101101
#define TE_UTF32_PERIOD				0b00000000'00000000'00000000'00101110
#define TE_UTF32_FORWARD_SLASH		0b00000000'00000000'00000000'00101111
#define TE_UTF32_0					0b00000000'00000000'00000000'00110000
#define TE_UTF32_1					0b00000000'00000000'00000000'00110001
#define TE_UTF32_2					0b00000000'00000000'00000000'00110010
#define TE_UTF32_3					0b00000000'00000000'00000000'00110011
#define TE_UTF32_4					0b00000000'00000000'00000000'00110100
#define TE_UTF32_5					0b00000000'00000000'00000000'00110101
#define TE_UTF32_6					0b00000000'00000000'00000000'00110110
#define TE_UTF32_7					0b00000000'00000000'00000000'00110111
#define TE_UTF32_8					0b00000000'00000000'00000000'00111000
#define TE_UTF32_9					0b00000000'00000000'00000000'00111001
#define TE_UTF32_COLON				0b00000000'00000000'00000000'00111010
#define TE_UTF32_SEMI_COLON			0b00000000'00000000'00000000'00111011
#define TE_UTF32_ARROW_LEFT			0b00000000'00000000'00000000'00111100
#define TE_UTF32_EQUALS				0b00000000'00000000'00000000'00111101
#define TE_UTF32_ARROW_RIGHT		0b00000000'00000000'00000000'00111110
#define TE_UTF32_QUESTION			0b00000000'00000000'00000000'00111111
#define TE_UTF32_AT					0b00000000'00000000'00000000'01000000
#define TE_UTF32_A					0b00000000'00000000'00000000'01000001
#define TE_UTF32_B					0b00000000'00000000'00000000'01000010
#define TE_UTF32_C					0b00000000'00000000'00000000'01000011
#define TE_UTF32_D					0b00000000'00000000'00000000'01000100
#define TE_UTF32_E					0b00000000'00000000'00000000'01000101
#define TE_UTF32_F					0b00000000'00000000'00000000'01000110
#define TE_UTF32_G					0b00000000'00000000'00000000'01000111
#define TE_UTF32_H					0b00000000'00000000'00000000'01001000
#define TE_UTF32_I					0b00000000'00000000'00000000'01001001
#define TE_UTF32_J					0b00000000'00000000'00000000'01001010
#define TE_UTF32_K					0b00000000'00000000'00000000'01001011
#define TE_UTF32_L					0b00000000'00000000'00000000'01001100
#define TE_UTF32_M					0b00000000'00000000'00000000'01001101
#define TE_UTF32_N					0b00000000'00000000'00000000'01001110
#define TE_UTF32_0					0b00000000'00000000'00000000'01001111
#define TE_UTF32_P					0b00000000'00000000'00000000'01010000
#define TE_UTF32_Q					0b00000000'00000000'00000000'01010001
#define TE_UTF32_R					0b00000000'00000000'00000000'01010010
#define TE_UTF32_S					0b00000000'00000000'00000000'01010011
#define TE_UTF32_T					0b00000000'00000000'00000000'01010100
#define TE_UTF32_U					0b00000000'00000000'00000000'01010101
#define TE_UTF32_V					0b00000000'00000000'00000000'01010110
#define TE_UTF32_W					0b00000000'00000000'00000000'01010111
#define TE_UTF32_X					0b00000000'00000000'00000000'01011000
#define TE_UTF32_Y					0b00000000'00000000'00000000'01011001
#define TE_UTF32_Z					0b00000000'00000000'00000000'01011010
#define TE_UTF32_BRACKET_LEFT		0b00000000'00000000'00000000'01011011
#define TE_UTF32_BACK_SLASH			0b00000000'00000000'00000000'01011100
#define TE_UTF32_BRACKET_RIGHT		0b00000000'00000000'00000000'01011101
#define TE_UTF32_ARROW_UP			0b00000000'00000000'00000000'01011110
#define TE_UTF32_UNDERSCORE			0b00000000'00000000'00000000'01011111
#define TE_UTF32_TICK				0b00000000'00000000'00000000'01100000
#define TE_UTF32_a					0b00000000'00000000'00000000'01100001
#define TE_UTF32_b					0b00000000'00000000'00000000'01100010
#define TE_UTF32_c					0b00000000'00000000'00000000'01100011
#define TE_UTF32_d					0b00000000'00000000'00000000'01100100
#define TE_UTF32_e					0b00000000'00000000'00000000'01100101
#define TE_UTF32_f					0b00000000'00000000'00000000'01100110
#define TE_UTF32_g					0b00000000'00000000'00000000'01100111
#define TE_UTF32_h					0b00000000'00000000'00000000'01101000
#define TE_UTF32_i					0b00000000'00000000'00000000'01101001
#define TE_UTF32_j					0b00000000'00000000'00000000'01101010
#define TE_UTF32_k					0b00000000'00000000'00000000'01101011
#define TE_UTF32_l					0b00000000'00000000'00000000'01101100
#define TE_UTF32_m					0b00000000'00000000'00000000'01101101
#define TE_UTF32_n					0b00000000'00000000'00000000'01101110
#define TE_UTF32_o					0b00000000'00000000'00000000'01101111
#define TE_UTF32_p					0b00000000'00000000'00000000'01110000
#define TE_UTF32_q					0b00000000'00000000'00000000'01110001
#define TE_UTF32_r					0b00000000'00000000'00000000'01110010
#define TE_UTF32_s					0b00000000'00000000'00000000'01110011
#define TE_UTF32_t					0b00000000'00000000'00000000'01110100
#define TE_UTF32_u					0b00000000'00000000'00000000'01110101
#define TE_UTF32_v					0b00000000'00000000'00000000'01110110
#define TE_UTF32_w					0b00000000'00000000'00000000'01110111
#define TE_UTF32_x					0b00000000'00000000'00000000'01111000
#define TE_UTF32_y					0b00000000'00000000'00000000'01111001
#define TE_UTF32_z					0b00000000'00000000'00000000'01111010
#define TE_UTF32_BRACE_LEFT			0b00000000'00000000'00000000'01111011
#define TE_UTF32_OR					0b00000000'00000000'00000000'01111100
#define TE_UTF32_BRACE_RIGHT		0b00000000'00000000'00000000'01111101
#define TE_UTF32_BRACE_TILDE		0b00000000'00000000'00000000'01111110

#define TE_ERROR_NONE 0

struct te_Program {
	int returnValue;
	int mode;
	uint32_t pathUtf32[TE_MAX_PATH];
	TE_CHAR pathOperatingSystem[TE_MAX_PATH];
	FILE* readFile;
	uint8_t character[15];
};

int utf32StringToUtf16String(uint32_t* utf32, uint16_t* utf16) {
	int returnValue = TE_RETURN_UNDEFINED;
	for (size_t utf32Index = UINTMAX_C(0), utf16Index = UINTMAX_C(0); returnValue == TE_RETURN_UNDEFINED; ++utf32Index) {
		if (utf32[utf32Index] == UINT32_C(0b00000000'00000000'00000000'00000000)) //if the current utf32 character is the null byte, tell the loop to stop after writing it to the utf16 string
			returnValue = TE_RETURN_SUCCESS;
		if (utf32[utf32Index] <= UINT32_C(0b00000000'00000000'11111111'11111111)) //if the current utf32 character is within the range of the lower 16 bits, just copy it
			utf16[utf16Index++] = (uint16_t)utf32[utf32Index];
		else { //if the current utf32 character requires 32 bits to represent
			utf32[utf32Index] -= UINT32_C(0b00000000'00000001'00000000'00000000);
			utf16[utf16Index++] = (uint16_t)((utf32[utf32Index] >> 10) + UINT32_C(0b00000000'00000000'11011000'00000000));
			utf16[utf16Index++] = (uint16_t)((utf32[utf32Index] & UINT32_C(0b00000000'00000000'00000011'11111111)) + UINT32_C(0b00000000'00000000'11011100'00000000));
		}
		if ((utf32Index >= 260) || (utf16Index > 260)) //if the length of either string exceeds 260 return an error
			returnValue = TE_RETURN_FAILURE;
	}
	return returnValue;
}

int utf32StringToUtf8String(uint32_t* utf32, uint8_t* utf8) {
	int returnValue = TE_RETURN_UNDEFINED;
	for (size_t utf32Index = UINTMAX_C(0), utf8Index = UINTMAX_C(0); returnValue == TE_RETURN_UNDEFINED; ++utf32Index) {
		if (utf32[utf32Index] == UINT32_C(0b00000000'00000000'00000000'00000000)) //if the current utf32 character is the null byte, tell the loop to stop after writing it to the utf16 string
			returnValue = TE_RETURN_SUCCESS;
		if (utf32[utf32Index] <= UINT32_C(0b00000000'00000000'00000000'01111111)) //if the current utf32 character is within the range of a 1 byte utf8 character, just copy it
			utf8[utf8Index++] = (uint8_t)utf32[utf32Index];
		else if (utf32[utf32Index] <= UINT32_C(0b00000000'00000000'00000111'11111111)) { //if the current utf32 character is within the range of a 2 byte utf8 character
			utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'11000000) | (utf32[utf32Index] >> 6));
			utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | (utf32[utf32Index] & UINT32_C(0b00000000'00000000'00000000'00111111)));
		}
		else if (utf32[utf32Index] <= UINT32_C(0b00000000'00000000'11111111'11111111)) { //if the current utf32 character is within the range of a 3 byte utf8 character
			utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'11100000) | (utf32[utf32Index] >> 12));
			utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | ((utf32[utf32Index] >> 6) & UINT32_C(0b00000000'00000000'00000000'00111111)));
			utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | (utf32[utf32Index] & UINT32_C(0b00000000'00000000'00000000'00111111)));
		}
		else { //if the current utf32 character is within the range of a 4 byte utf8 character
			utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'11110000) | (utf32[utf32Index] >> 12));
			utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | ((utf32[utf32Index] >> 12) & UINT32_C(0b00000000'00000000'00000000'00111111)));
			utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | ((utf32[utf32Index] >> 6) & UINT32_C(0b00000000'00000000'00000000'00111111)));
			utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | (utf32[utf32Index] & UINT32_C(0b00000000'00000000'00000000'00111111)));
		}
		if ((utf32Index >= 4096) || (utf8Index > 4096)) //if the length of either string exceeds 4096 return an error
			returnValue = TE_RETURN_FAILURE;
	}
	return returnValue;
}

int testTGA(uint8_t* character) {
	int returnValue = TE_RETURN_SUCCESS;
	if (character[0] != UINT8_C(0b00001100))
		returnValue = TE_RETURN_FAILURE;
	if (character[1] != UINT8_C(0b00000011))
		returnValue = TE_RETURN_FAILURE;
	if (character[2] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_FAILURE;
	if (character[3] != UINT8_C(0b11000000))
		returnValue = TE_RETURN_FAILURE;
	if (character[4] != UINT8_C(0b00110000))
		returnValue = TE_RETURN_FAILURE;
	if (character[5] != UINT8_C(0b00001100))
		returnValue = TE_RETURN_FAILURE;
	if (character[6] != UINT8_C(0b00000011))
		returnValue = TE_RETURN_FAILURE;
	if (character[7] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_FAILURE;
	if (character[8] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_FAILURE;
	if (character[9] != UINT8_C(0b00110000))
		returnValue = TE_RETURN_FAILURE;
	if (character[10] != UINT8_C(0b00001100))
		returnValue = TE_RETURN_FAILURE;
	if (character[11] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_FAILURE;
	if (character[12] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_FAILURE;
	if (character[13] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_FAILURE;
	if (character[14] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_FAILURE;
	return returnValue;
}

void readTGA(uint8_t* character, FILE** readFile) {
	uint8_t idLength = UINT8_C(0);
	uint32_t input = UINT32_C(0);
	fread((void*)&idLength, sizeof(uint8_t), 1, *readFile);
	fseek(*readFile, 17 + idLength, SEEK_CUR);
	for (size_t currentCharacterIndex = UINTMAX_C(0); currentCharacterIndex < 15; ++currentCharacterIndex) {
		input = UINT32_C(0);
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_128;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_64;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_32;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_16;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_8;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_4;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_2;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_1;
	}
}

int main(int argc, char** argv) {
	struct te_Program* program = calloc(1, sizeof(struct  te_Program));
	if (program != NULL) {

	}
	int returnValue = TE_ERROR_NONE;
	int mode = TE_MODE_STNF_NOT_FOUND;
	char pathInput[256];
	pathInput[0] = 'a';
	pathInput[1] = '.';
	pathInput[2] = 's';
	pathInput[3] = 't';
	pathInput[4] = 'n';
	pathInput[5] = 'f';
	pathInput[6] = 0;
	pathInput[7] = 'r';
	pathInput[8] = 'b';
	pathInput[9] = 0;
	char pathOutput[256];
	FILE* readFile = fopen(&pathInput[0], &pathInput[7]);
	if (readFile != NULL) {
		mode = TE_MODE_SNTF_FOUND;
		//etc.
		fclose(readFile);
	}
	if (mode == TE_MODE_STNF_NOT_FOUND) { //creating image font using default locations
		pathInput[0] = 'd';
		pathInput[1] = 'e';
		pathInput[2] = 'f';
		pathInput[3] = 'a';
		pathInput[4] = 'u';
		pathInput[5] = 'l';
		pathInput[6] = 't';
		pathInput[7] = 47; //forward slash
		pathInput[8] = '0'; //there are up to 1,114,112 unicode characters
		pathInput[9] = '0';
		pathInput[10] = '0';
		pathInput[11] = '0';
		pathInput[12] = '0';
		pathInput[13] = '3';
		pathInput[14] = '3';
		pathInput[15] = '.';
		pathInput[16] = 't';
		pathInput[17] = 'g';
		pathInput[18] = 'a';
		pathInput[19] = 0;
		pathInput[20] = 'r';
		pathInput[21] = 'b';
		pathInput[22] = 0;
		uint8_t character[15] = { 0 }; //each character is 10 * 12 = 120px. 120 / 8 = 15. each pixel = 1 bit
		readFile = fopen(&pathInput[0], &pathInput[20]);
		if (readFile != NULL) {
			readTGA(character, readFile);
			fclose(readFile);
			returnValue = testTGA(character);
			if (returnValue == TE_ERROR_NONE) {

				//etc.
			}
		}
	}
	else if (mode == TE_MODE_SNTF_FOUND) { //creating vector font using custom locations

	}
	return returnValue;
}