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

#define TE_RETURN_DEFAULT 0 //should never return this
#define  TE_RETURN_IMAGE_FONT_SUCCESS 1
#define TE_RETURN_IMAGE_FONT_FAILURE 2

int testTGA(uint8_t* character) {
	int returnValue = TE_RETURN_DEFAULT;
	if (character[0] != UINT8_C(0b00001100))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[1] != UINT8_C(0b00000011))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[2] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[3] != UINT8_C(0b11000000))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[4] != UINT8_C(0b00110000))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[5] != UINT8_C(0b00001100))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[6] != UINT8_C(0b00000011))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[7] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[8] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[9] != UINT8_C(0b00110000))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[10] != UINT8_C(0b00001100))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[11] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[12] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[13] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	if (character[14] != UINT8_C(0b00000000))
		returnValue = TE_RETURN_IMAGE_FONT_FAILURE;
	return returnValue;
}

FILE* readTGA(uint8_t* character, FILE* readFile) {
	uint8_t idLength = UINT8_C(0);
	uint32_t input = UINT32_C(0);
	fread((void*)&idLength, sizeof(uint8_t), 1, readFile);
	fseek(readFile, 17 + idLength, SEEK_CUR);
	for (size_t currentCharacterIndex = UINTMAX_C(0); currentCharacterIndex < 15; ++currentCharacterIndex) {
		input = UINT32_C(0);
		fread((void*)&input, sizeof(uint32_t), 1, readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_128;
		fread((void*)&input, sizeof(uint32_t), 1, readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_64;
		fread((void*)&input, sizeof(uint32_t), 1, readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_32;
		fread((void*)&input, sizeof(uint32_t), 1, readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_16;
		fread((void*)&input, sizeof(uint32_t), 1, readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_8;
		fread((void*)&input, sizeof(uint32_t), 1, readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_4;
		fread((void*)&input, sizeof(uint32_t), 1, readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_2;
		fread((void*)&input, sizeof(uint32_t), 1, readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += TE_UINT8_1;
	}
	fclose(readFile);
}

int main(int argc, char** argv) {
	int returnValue = TE_RETURN_DEFAULT;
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
			readFile = readTGA(character, readFile);
			returnValue = testTGA(character);
			if (returnValue == TE_RETURN_DEFAULT) {

				returnValue = TE_RETURN_IMAGE_FONT_SUCCESS;
			}
		}
	}
	else if (mode == TE_MODE_SNTF_FOUND) { //creating vector font using custom locations

	}
	return returnValue;
}
