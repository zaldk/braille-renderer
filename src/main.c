#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define u8  uint8_t
#define u16 uint16_t
#define u32 uint32_t
#define u64 uint64_t
#define i8  int8_t
#define i16 int16_t
#define i32 int32_t
#define i64 int64_t
#define f32 float
#define f64 double

#define WIDTH 128
#define HEIGHT 64
#define UTF8_BRAILLE_CHAR_WIDTH 3

const char* braille =
    "⠀⠁⠂⠃⠄⠅⠆⠇⠈⠉⠊⠋⠌⠍⠎⠏"
    "⠐⠑⠒⠓⠔⠕⠖⠗⠘⠙⠚⠛⠜⠝⠞⠟"
    "⠠⠡⠢⠣⠤⠥⠦⠧⠨⠩⠪⠫⠬⠭⠮⠯"
    "⠰⠱⠲⠳⠴⠵⠶⠷⠸⠹⠺⠻⠼⠽⠾⠿"
    "⡀⡁⡂⡃⡄⡅⡆⡇⡈⡉⡊⡋⡌⡍⡎⡏"
    "⡐⡑⡒⡓⡔⡕⡖⡗⡘⡙⡚⡛⡜⡝⡞⡟"
    "⡠⡡⡢⡣⡤⡥⡦⡧⡨⡩⡪⡫⡬⡭⡮⡯"
    "⡰⡱⡲⡳⡴⡵⡶⡷⡸⡹⡺⡻⡼⡽⡾⡿"
    "⢀⢁⢂⢃⢄⢅⢆⢇⢈⢉⢊⢋⢌⢍⢎⢏"
    "⢐⢑⢒⢓⢔⢕⢖⢗⢘⢙⢚⢛⢜⢝⢞⢟"
    "⢠⢡⢢⢣⢤⢥⢦⢧⢨⢩⢪⢫⢬⢭⢮⢯"
    "⢰⢱⢲⢳⢴⢵⢶⢷⢸⢹⢺⢻⢼⢽⢾⢿"
    "⣀⣁⣂⣃⣄⣅⣆⣇⣈⣉⣊⣋⣌⣍⣎⣏"
    "⣐⣑⣒⣓⣔⣕⣖⣗⣘⣙⣚⣛⣜⣝⣞⣟"
    "⣠⣡⣢⣣⣤⣥⣦⣧⣨⣩⣪⣫⣬⣭⣮⣯"
    "⣰⣱⣲⣳⣴⣵⣶⣷⣸⣹⣺⣻⣼⣽⣾⣿";

void print_bit(u8 bit) {
    u32 index = 0;
    index += ((bit >> 0) & 1) * 1;
    index += ((bit >> 1) & 1) * 2;
    index += ((bit >> 2) & 1) * 4;
    index += ((bit >> 3) & 1) * 8;
    index += ((bit >> 4) & 1) * 16;
    index += ((bit >> 5) & 1) * 32;
    index += ((bit >> 6) & 1) * 64;
    index += ((bit >> 7) & 1) * 128;
    printf("%.*s", UTF8_BRAILLE_CHAR_WIDTH, braille+index*UTF8_BRAILLE_CHAR_WIDTH);
}

int main(void) {
    u8 pixels[HEIGHT][WIDTH];
    memset(pixels, 0, HEIGHT*WIDTH);
    for (u32 i = 0; i < HEIGHT; i += 1) {
        for (u32 j = 0; j < WIDTH; j += 1) {
            pixels[i][j] = 1;

            i32 w = WIDTH;
            i32 h = HEIGHT;

            i32 x = j - w/2;
            i32 y = i - h/2;

            f32 mult = 10.0;
            f32 sx = (f32)x;
            f32 sy = sin(sx / mult) * mult*2;

            // cross at 0,0
            if (x==0 || y==0) continue;

            // border
            if (x == -w/2 || y == -h/2 || x == w/2-1 || y == h/2-1) continue;

            // sin wave
            if (fabs(sx - (f32)x) < 1 && fabs(sy - (f32)y) < 1) continue;

            pixels[i][j] = 0;
        }
    }
    for (int y = 0; y < HEIGHT; y += 4) {
        for (int x = 0; x < WIDTH; x += 2) {
            u8 bit = 0;
            bit |= pixels[y + 0][x + 0] << 0;
            bit |= pixels[y + 1][x + 0] << 1;
            bit |= pixels[y + 2][x + 0] << 2;
            bit |= pixels[y + 0][x + 1] << 3;
            bit |= pixels[y + 1][x + 1] << 4;
            bit |= pixels[y + 2][x + 1] << 5;
            bit |= pixels[y + 3][x + 0] << 6;
            bit |= pixels[y + 3][x + 1] << 7;
            print_bit(bit);
        }
        printf("\n");
    }
}
