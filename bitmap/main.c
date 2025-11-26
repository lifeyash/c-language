#include "bmp.h"

int main() {

    image bmp_file;

    bmp_file.file_header.header.signature[0]                = 'B';
    bmp_file.file_header.header.signature[1]                = 'M';
    bmp_file.file_header.header.file_size                   = sizeof(bmp_file);
    bmp_file.file_header.header.reserved                    = 0;
    bmp_file.file_header.header.data_offset          = sizeof(bmp_file.file_header);
    bmp_file.file_header.dib_header.dib_size         = sizeof(bmp_file.file_header.dib_header);
    bmp_file.file_header.dib_header.width            = SQUARE_SIZE;
    bmp_file.file_header.dib_header.height           = SQUARE_SIZE;
    bmp_file.file_header.dib_header.num_planes       = 1;
    bmp_file.file_header.dib_header.bpp              = sizeof(pixel) * 8;
    bmp_file.file_header.dib_header.compression      = 0;
    bmp_file.file_header.dib_header.image_size       = sizeof(bmp_file.pixel_data);
    bmp_file.file_header.dib_header.x_ppm            = 0;
    bmp_file.file_header.dib_header.y_ppm            = 0;
    bmp_file.file_header.dib_header.num_colors       = 0;
    bmp_file.file_header.dib_header.important_colors = 0;

    // generate the pixel data
    for (int x = 0; x < SQUARE_SIZE; x++) {
		for (int y = 0; y < SQUARE_SIZE; y++) {
			bmp_file.pixel_data[x][y].blue  = 0;
			bmp_file.pixel_data[x][y].green = 0;
			bmp_file.pixel_data[x][y].red = 255;
		}
	}

	// write the BMP file
	FILE *file = fopen("red-square.bmp", "wb");
	if (file == NULL) {
		printf("Error: could not create file.\n");
		return 1;
	}

	fwrite(&bmp_file, sizeof(bmp_file), 1, file);
	fclose(file);
    
  return 0;
}