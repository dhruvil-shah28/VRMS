#ifndef INVOICEGENERATOR_H
#define INVOICEGENERATOR_H

#include <string>

class InvoiceGenerator{
public:    
    static void generateInvoiceQR(
        const std::string &customerName,
        const std::string &vehicleName,
        double dailyRate,
        int days,
        double totalCost
    );
};
#endif
