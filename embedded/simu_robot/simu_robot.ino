/*
 * simu_robot.ino
 * Simulation du robot sur un Arduino Uno, pour tester l'interface C# sans la carte dsPIC.
 *
 * Toutes les PERIODE_CONVERSION_MS millisecondes, on simule une conversion de l'ADC :
 * les 5 telemetres prennent des valeurs aleatoires qui evoluent doucement, la distance
 * est calculee avec la meme formule que dans ton main.c, puis SendRangeIR envoie le
 * message 0x0030 (telemetres gauche, centre, droit) a l'interface.
 *
 * L'Arduino decode aussi les trames recues du PC (ta machine a etats UartDecodeMessage) :
 *  - 0x0020 LED : la LED 1 commande la LED de la carte (broche 13) ;
 *  - 0x0080 texte : le texte est renvoye au PC.
 *
 * Avant de televerser : retire les fils RESET -> GND et TX -> RX, et ferme l'interface C#
 * (un seul programme a la fois peut utiliser le port COM).
 */

#include "Robot.h"
#include "UART_Protocol.h"
#include "CB_TX1.h"

// 250 Hz comme le Timer 1 du dsPIC = 4 ms. 100 ms (10 envois par seconde) suffit
// pour visualiser les valeurs et soulage l'affichage de l'interface.
#define PERIODE_CONVERSION_MS 100

volatile ROBOT_STATE_BITS robotState;

// Simulation des 5 valeurs brutes de l'ADC (12 bits : 0 a 4095), comme ADCGetResult()
unsigned int result[5] = {2000, 2000, 2000, 2000, 2000};
unsigned long dernierEnvoi = 0;

// ---------------------------------------------------------------------------
// Remplace le buffer circulaire CB_TX1 du dsPIC
// ---------------------------------------------------------------------------
extern "C" void SendMessage(unsigned char* message, int length)
{
    Serial.write(message, length);
}

// ---------------------------------------------------------------------------
// Simulation de l'ADC : chaque valeur se deplace un peu au hasard (marche aleatoire),
// pour que les distances evoluent de facon realiste a l'ecran.
// Entre 500 et 3500, soit 0,40 V a 2,82 V, donc des distances d'environ 7 a 80 cm.
// ---------------------------------------------------------------------------
void SimulerConversionADC(void)
{
    for (int i = 0; i < 5; i++)
    {
        long v = (long)result[i] + random(-150, 151);
        if (v < 500)  v = 500;
        if (v > 3500) v = 3500;
        result[i] = (unsigned int)v;
    }
}

void setup()
{
    Serial.begin(115200);
    pinMode(LED_BUILTIN, OUTPUT);
    randomSeed(analogRead(A0));   // broche en l'air : graine differente a chaque demarrage

    // Valeurs de depart differentes pour chaque telemetre
    for (int i = 0; i < 5; i++)
    {
        result[i] = (unsigned int)random(500, 3501);
    }
}

void loop()
{
    // ----- COMMUNICATION UART : decodage des octets recus -----
    while (Serial.available() > 0)
    {
        UartDecodeMessage((unsigned char)Serial.read());
    }

    // ----- "Conversion ADC terminee" toutes les PERIODE_CONVERSION_MS -----
    if (millis() - dernierEnvoi >= PERIODE_CONVERSION_MS)
    {
        dernierEnvoi = millis();
        SimulerConversionADC();

        // Meme calcul que dans ton main.c
        float volts = ((float) result [0])* 3.3 / 4096;
        robotState.distanceTelemetreExGauche = 34 / volts - 5;
        volts = ((float) result [1])* 3.3 / 4096;
        robotState.distanceTelemetreGauche = 34 / volts - 5;
        volts = ((float) result [2])* 3.3 / 4096;
        robotState.distanceTelemetreCentre = 34 / volts - 5;
        volts = ((float) result [3])* 3.3 / 4096;
        robotState.distanceTelemetreDroit = 34 / volts - 5;
        volts = ((float) result [4])* 3.3 / 4096;
        robotState.distanceTelemetreExDroit = 34 / volts - 5;

        // Envoi du message 0x0030 a la fin de la conversion
        SendRangeIR(&robotState);
    }
}
