#include "payment.h"

double calculateTips(double subtotal, double percentage) {
    if (subtotal < 0 || percentage < 0) {
        return 0.0;
    }

    return subtotal * (percentage / 100.0);
}

bool processCashPayment(double total, double received, double& change) {
    change = 0.0;

    if (total < 0 || received < total) {
        return false;
    }

    change = received - total;

    return true;
}
