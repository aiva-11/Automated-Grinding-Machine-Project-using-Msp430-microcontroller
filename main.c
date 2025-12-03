#include <msp430.h>

unsigned int rotationCount = 0;

void setupGPIO() {
    // Motor and LEDs as outputs
    P1DIR |= BIT1 + BIT2 + BIT3 + BIT4 + BIT5 + BIT6;
    P1OUT &= ~(BIT0 + BIT1 + BIT2 + BIT3 + BIT4 + BIT5 + BIT6);
    P2DIR |= BIT0 + BIT1 + BIT2 + BIT3 + BIT5; // P2.2 for buzzer
    P2OUT &= ~(BIT0 + BIT1 + BIT2 + BIT3 +BIT5);
    
    // Buzzer on P2.2
    P2DIR |= BIT4;
    P2OUT &= ~BIT4; // buzzer OFF initially
}

void setupADC() {
    ADC10CTL1 = INCH_0;              // Input from A0 (P1.0)
    ADC10CTL0 = SREF_0 + ADC10SHT_3 + ADC10ON + ADC10IE;
    ADC10AE0 |= BIT0;                // Enable A0
}

unsigned int readTemperature() {
    ADC10CTL0 |= ENC + ADC10SC;      // Start conversion
    while (ADC10CTL1 & ADC10BUSY);   // Wait for conversion to complete
    return ADC10MEM;
}

void checkTemperatureAndControlBuzzer() {
    unsigned int rawADC = readTemperature();

    // LM35 gives 10mV/°C, ADC = (Vout / Vref) * 1023
    // For 3.3V Vref, 80°C -> 0.8V -> ADC = (0.8/3.3)*1023 ≈ 248
    if (rawADC >= 248) {
        P2OUT |= BIT4;  // Buzzer ON
    } else {
        P2OUT &= ~BIT4; // Buzzer OFF
    }
}

void motorForward() {
    P2OUT |= BIT5;
    P1OUT &= ~BIT1;
    P2OUT |= BIT0;
    P2OUT &= ~BIT1;
}

void motorStop() {
    P1OUT &= ~(BIT1);
    P2OUT &= ~(BIT0 + BIT1 + BIT5);
}

void motorForward1() {
    P2OUT |= BIT5;
    P1OUT &= ~BIT1;
}

void motorStop1() {
    P1OUT &= ~(BIT1);
     P2OUT &= ~(BIT5);
}


void showLEDs(unsigned int count) {
    if (count == 1) {
        P1OUT |= BIT2;
    } else if (count == 2) {
        P1OUT |= BIT3;
    } else if (count == 3) {
        P1OUT |= BIT4;
    } else if (count == 4) {
        P2OUT &= ~BIT3;
        P1OUT |= BIT5;
    } else if (count == 5) {
        P1OUT |= BIT6;
        P2OUT |= BIT3;
    }
}

int main(void) {
    WDTCTL = WDTPW | WDTHOLD;
    setupGPIO();
    setupADC();

    rotationCount = 1;
    int r = 2;

    while (rotationCount > 0) {
        P2OUT &= ~BIT3;

        checkTemperatureAndControlBuzzer(); // Check temperature and control buzzer

        if (rotationCount < 5) {
            showLEDs(rotationCount);
            motorForward();
            __delay_cycles(300000);
            motorStop();
            __delay_cycles(100000);
            rotationCount++;
            r++;

            if (r + 1 > 6 && rotationCount <= 5) {
                showLEDs(rotationCount);
                motorForward1();
                __delay_cycles(300000);
                motorStop1();
                __delay_cycles(100000);
            }
        } else {
            P2OUT |= BIT2; // Turn buzzer ON if rotation ends
        }
    }
}
