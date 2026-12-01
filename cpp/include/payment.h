#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>

double calculateTips(double subtotal, double percentage);

bool processCashPayment(double total, double received, double& change);

bool processCardPayment(const std::string& cardNumber, const std::string& nip,
    double total, const std::string& bankFile);

#endif
