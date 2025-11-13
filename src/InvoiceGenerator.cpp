#include "InvoiceGenerator.h"
#include "qrcodegen.hpp"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cctype>

using qrcodegen::QrCode;
using qrcodegen::QrSegment;

static std::string sanitizeFilename(const std::string &s) {
    std::string out;
    for (char c:s) {
        if (std::isalnum((unsigned char)c) ||c=='_'||c=='-') out.push_back(c);
        else if (c== ' ') out.push_back('_');        
    }
    if (out.empty())out="invoice";
    return out;
}
void InvoiceGenerator::generateInvoiceQR(
    const std::string &customerName,
    const std::string &vehicleName,
    double dailyRate,
    int days,
    double totalCost
) {
    
    std::ostringstream oss;
    oss << "Vehicle Rental Invoice\n";
    oss << "-----------------------\n";
    oss << "Customer: " << customerName << "\n";
    oss << "Vehicle: " << vehicleName << "\n";
    oss << "Daily Rate: Rs." << dailyRate << "\n";
    oss << "Days: " << days << "\n";
    oss << "Total: Rs." << totalCost << "\n";
    oss << "Thank you for choosing VRMS!\n";

    std::string invoiceText = oss.str();
    
    std::string safeName= sanitizeFilename(customerName);
    std::string invoiceFile="invoice_" +safeName+ ".txt";
    std::ofstream fout(invoiceFile);
    if (fout.is_open()) {
        fout << invoiceText;
        fout.close();
    } else {
        std::cerr<<"Warning: could not write invoice file: "<<invoiceFile<< "\n";
    }
    try {
        const QrCode qr=QrCode::encodeText(invoiceText.c_str(), QrCode::Ecc::LOW);
        int size= qr.getSize();
        int scale=8;   
        int border=4;  
        int imgSize=(size+border*2)* scale;
        
        std::vector<unsigned char> pixels(imgSize * imgSize, 255);

        for (int y=0;y<size;++y) {
            for (int x =0;x<size; ++x) {
                bool black=qr.getModule(x, y);
                if (!black) continue;
                
                int startX=(border + x) * scale;
                int startY = (border + y) * scale;
                for (int dy = 0; dy < scale; ++dy) {
                    for (int dx = 0; dx < scale; ++dx) {
                        int px = startX + dx;
                        int py = startY + dy;
                        pixels[py * imgSize + px] = 0;
                    }
                }
            }
        }
        
        std::string pngName = "invoice_qr_" + safeName + ".png";
        if (stbi_write_png(pngName.c_str(), imgSize, imgSize, 1, pixels.data(), imgSize) == 0) {
            std::cerr <<"Failed to write QR PNG: " << pngName << "\n";
        } else {
            std::cout<<"✅ Invoice QR generated: "<<pngName << "\n";
            std::cout<< "Saved invoice text: "<<invoiceFile << "\n";
        }
    } catch (const std::exception &e) {
        std::cerr << "QR generation failed: " << e.what() << "\n";
    }
}
