#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>

#define PI 3.14159265358979323846 

using namespace std;

struct RGB {
    unsigned char r, g, b;
};
struct Point {
    int x, y;
};
class Image1
{
public:
    int width, height;
    std::string magic_number;
    std::vector<RGB> pixels;

    Image1(const string& filepath)
    {
        ifstream stream(filepath, ios::binary);
        if (!stream) {
            cout << "Cant open file" << endl;
            return;
        }
        stream >> magic_number;
        stream.ignore(100, '\n');
        stream >> width >> height;
        stream.ignore(100, '\n');
        stream.ignore(100, '\n');

        pixels.resize(width * height);
        if(magic_number=="P6"){
            stream.read(reinterpret_cast<char*>(pixels.data()), pixels.size() * sizeof(RGB));
        }else if (magic_number=="P3"){
            for (int i = 0; i < width * height; i++) {
                int r, g, b;
                stream >> r >> g >> b;
                pixels[i] = {static_cast<unsigned char>(r), 
                            static_cast<unsigned char>(g), 
                            static_cast<unsigned char>(b)};
            }
        }else{
            return;
        }
    }
    void Replace_Pixel(int x, int y, unsigned char r, unsigned char g, unsigned char b)
    {
        pixels[y * width + x] = { r, g, b };
    }
    bool Save_image(const string& filepath)
    {
        ofstream stream(filepath, ios::binary);
        if (!stream) {
            cout << "Cant make file" << endl;
            return false;
        }
        stream << "P6\n" << width << " " << height << "\n255\n";
        stream.write(reinterpret_cast<const char*>(pixels.data()), pixels.size() * sizeof(RGB));
        return true;
    }
};

class Canvas1 {
public:
    int width, height;
    std::vector<RGB> pixels;
    Canvas1(const int& w, const int& h) 
    {
        width = w;
        height = h;
        pixels.assign(width * height,{255,255,255});
    }
    void Replace_Pixel(int x, int y, RGB& color)
    {
        pixels[y * width + x] = color;
    }
    void DrawLine(Point p1, Point p2, RGB& color)
    {
        int stepx = abs(p2.x - p1.x);
        int stepy = abs(p2.y - p1.y);
        int d = (stepx > stepy) ? stepx : stepy;
        int sx = (p1.x < p2.x) ? 1 : -1;
        int sy = (p1.y < p2.y) ? 1 : -1;
        int bx = 0;
        int by = 0;
        while (true) {
            if (p1.x == p2.x && p1.y == p2.y) break;
            Replace_Pixel(p1.x, p1.y, color);
            bx += stepx;
            by += stepy;
            p1.x += sx*(bx / d);
            p1.y += sy * (by / d);
            bx %= d;
            by %= d;
        }
       
    }
    void CopyLine(Point p1, Point p2, Point i1, Point i2, Image1 image)
    {
        int stepx = abs(p2.x - p1.x);
        int stepy = abs(p2.y - p1.y);
        int d = (stepx > stepy) ? stepx : stepy;
        int sx = (p1.x < p2.x) ? 1 : -1;
        int sy = (p1.y < p2.y) ? 1 : -1;
        int bx = 0;
        int by = 0;

        int istepx = abs(i2.x - i1.x);
        int istepy = abs(i2.y - i1.y);
        int id = (istepx > istepy) ? istepx : istepy;
        int isx = (i1.x < i2.x) ? 1 : -1;
        int isy = (i1.y < i2.y) ? 1 : -1;
        int ibx = 0;
        int iby = 0;

        while (true) {
            if (p1.x == p2.x && p1.y == p2.y) break;
            Replace_Pixel(p1.x, p1.y, image.pixels[i1.y*image.width+i1.x]);
            bx += stepx;
            by += stepy;
            p1.x += sx * (bx / d);
            p1.y += sy * (by / d);
            bx %= d;
            by %= d;

            ibx += istepx;
            iby += istepy;
            i1.x += isx * (ibx / id);
            i1.y += isy * (iby / id);
            ibx %= id;
            iby %= id;
        }
    }
    void CopyPart(Image1& image, Point place, Point dest, int width, int height)
    {
        for(int i = 0; i < width; i++){
	    CopyLine({dest.x+i, dest.y},{dest.x+i, dest.y+height},{place.x+i, place.y},{place.x+i, place.y+height},image);
	}
    }
    void DrawFunk(  Point zero, int l, RGB color)
    {
        for (int i = 1; i <= l; i += 1) 
        {
            DrawLine({zero.x+i,(zero.y-int((double(i)/10.0)*sin(double(i)/10.0)))}, {zero.x+i+1,(zero.y-int((double(i+1)/10.0)*sin(double(i+1)/10.0)))}, color);
        }
    }
    bool Save_Canvas(const string& filepath, std::string magic_number)
    {
        ofstream stream(filepath, ios::binary);
        if (!stream) {
            cout << "Cant make file" << endl;
            return false;
        }
        if(magic_number == "P6"){
            stream << "P6\n" << width << " " << height << "\n255\n";
            stream.write(reinterpret_cast<const char*>(pixels.data()), pixels.size() * sizeof(RGB));
            return true;
        }else if (magic_number=="P3"){
            stream << "P3\n" << width << " " << height << "\n255\n";
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width; j++) {
                    const RGB& pixel = pixels[i * width + j];
                    stream << static_cast<int>(pixel.r) << " "
                        << static_cast<int>(pixel.g) << " "
                        << static_cast<int>(pixel.b);
                    if (j < width - 1) stream << " ";
                    }
                stream << "\n";
            }
            return true;
        }else{
            return false;
        }
    }
};

int main(int argc, char *argv[])
{
    string input = "input.ppm";
    string output = "output.ppm";
    if(argc==2){
        input = argv[1];
    }else if(argc==3){
        input = argv[1];
        output = argv[2];
    }
    
    Image1 img(input);
    Canvas1 canvas(img.width, img.height);
    Point place{ 300,170 };
    Point p1{ 50,150 };
    Point p2{300,100 };
    RGB color = { 0,0,0 };
    RGB bl = { 0,0,255 };
    int width_rect = 200;
    int height_rect = 100;
    canvas.CopyPart(img, {img.width/4-width_rect/2, img.height/4*3-height_rect/2},{canvas.width-width_rect, canvas.height-height_rect},width_rect, height_rect);

    canvas.DrawLine({ 0, canvas.height / 2 }, { canvas.width-1, canvas.height / 2 }, color);
    canvas.DrawLine({ canvas.width / 2, 0 }, { canvas.width / 2, (canvas.height-1)}, color);

    canvas.DrawFunk({ canvas.width / 2, canvas.height / 2 }, canvas.width / 2 - 1,bl);
    canvas.Save_Canvas(output, "P6");
}
