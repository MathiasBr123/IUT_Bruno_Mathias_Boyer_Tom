/*
 * CB_TX1.h (version Arduino)
 * Sur le dsPIC, SendMessage met les octets dans le buffer circulaire CB_TX1,
 * vide ensuite par l'interruption de l'UART.
 * Sur l'Arduino, la bibliotheque Serial a deja son propre buffer d'emission :
 * SendMessage (definie dans simu_robot.ino) appelle simplement Serial.write.
 */

#ifndef CB_TX1_H
#define	CB_TX1_H

#ifdef __cplusplus
extern "C" {
#endif

void SendMessage(unsigned char* message, int length);

#ifdef __cplusplus
}
#endif

#endif	/* CB_TX1_H */
