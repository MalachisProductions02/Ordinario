#ifndef SALES_H
#define SALES_H

#include "cart.h"
#include <string>

bool registerSale(
    const Cart& cart,
    double subtotal, double tip, double total,
    const std::string& paymentMethod, const std::string& employee,
    const std::string& historyPath, const std::string& ticketsDirectory
);

#endif
