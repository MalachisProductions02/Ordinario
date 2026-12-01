#ifndef PAYMENT_H
#define PAYMENT_H

double calculateTips(double subtotal, double percentage);

bool processCashPayment(double total, double received, double& change);

#endif
