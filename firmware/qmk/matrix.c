#include "quantum.h"

static const pin_t row_pins[3] = { GP4, GP3, GP0 };
static const pin_t col_pins[3] = { GP26, GP1, GP2 };

void matrix_init_custom(void) {
    for (uint8_t i = 0; i < 3; i++) {
        setPinInputHigh(row_pins[i]);
        setPinInputHigh(col_pins[i]);
    }
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
    matrix_row_t temp_matrix[MATRIX_ROWS] = {0};

    for (uint8_t c = 0; c < 3; c++) {
        setPinOutput(col_pins[c]);
        writePinLow(col_pins[c]);
        wait_us(5);

        for (uint8_t r = 0; r < 3; r++) {
            if (!readPin(row_pins[r])) {
                temp_matrix[r] |= (1 << c);
            }
        }
        setPinInputHigh(col_pins[c]);
    }

    setPinOutput(row_pins[0]);
    writePinLow(row_pins[0]);
    wait_us(5);

    if (!readPin(col_pins[2])) {
        temp_matrix[3] |= (1 << 2);
    }
    setPinInputHigh(row_pins[0]);

    bool changed = memcmp(current_matrix, temp_matrix, sizeof(temp_matrix)) != 0;
    if (changed) {
        memcpy(current_matrix, temp_matrix, sizeof(temp_matrix));
    }
    return changed;
}
