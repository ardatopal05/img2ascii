#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <iostream>

int w, h, ch;
int rw = 50, rh = 50; //renderer width and height to make the image fit in console
const char* filename = "catalyst.png"; //any image
unsigned char* data = stbi_load(filename, & w, & h, & ch, 3);
std::string gradient = ".:-=+*#%@"; //this gradient list for brightness, you can expand it if u want to

struct colorData {		//color data struct, this holds the pixel's color data
	unsigned char r;
	unsigned char g;
	unsigned char b;
};

colorData color(int x, int y, int w, unsigned char* data) { //read colors and return a colordata struct
	colorData pix;
	int index = (y * w + x) * 3;
	pix.r = data[index];
	pix.g = data[index + 1];
	pix.b = data[index + 2];
	return pix;
}

float brightness(colorData pixel) {
	// Y= 0.2126 * R + 0.7152 * G + 0.0722 * B
	return 0.2126f * pixel.r + 0.7152f * pixel.g + 0.0722f * pixel.b;
}

char getGradient(float brightness) {		//calculate brightness and map it to gradient characters
	int level = (int)(brightness / 255.0f * (gradient.size() - 1));
	return gradient[level];
}

void render(unsigned char* data, int w, int h) {	//renderer
	for (int y = 0; y < rh; y++) {
		for (int x = 0; x < rw; x++) {
			int sourceX = x * w / rw;
			int sourceY = y * h / rh;

			colorData pixel = color(sourceX, sourceY, w, data);
			float b = brightness(pixel);
			char c = getGradient(b);
			std::cout << "\033[38;2;"
				<< (int)pixel.r << ";"
				<< (int)pixel.g << ";"
				<< (int)pixel.b << "m";
			std::cout << c;
		}
		std::cout << "\033[0m\n";
	}
}

int main() {
	render(data, w, h);
	stbi_image_free(data);
}