#include "qrcodegen.hpp"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <iostream>
#include <vector>
using namespace std;
using namespace qrcodegen;

int main() {
    string data = "Hello VRMS - Invoice #123";

    // Generate QR code
    const QrCode qr = QrCode::encodeText(data.c_str(), QrCode::Ecc::LOW);
    int size = qr.getSize();
    int scale = 10;
    int imgSize = size * scale;

    // Create white image buffer
    vector<unsigned char> img(imgSize * imgSize * 3, 255);

    // Draw black modules
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            if (qr.getModule(x, y)) {
                for (int dy = 0; dy < scale; dy++) {
                    for (int dx = 0; dx < scale; dx++) {
                        int pixelIndex = ((y * scale + dy) * imgSize + (x * scale + dx)) * 3;
                        img[pixelIndex + 0] = 0;
                        img[pixelIndex + 1] = 0;
                        img[pixelIndex + 2] = 0;
                    }
                }
            }
        }
    }

    // Save as PNG
    if (stbi_write_png("invoice_qr.png", imgSize, imgSize, 3, img.data(), imgSize * 3))
        cout << "✅ QR code image saved as invoice_qr.png" << endl;
    else
        cout << "❌ Failed to save QR image!" << endl;

    return 0;
}
