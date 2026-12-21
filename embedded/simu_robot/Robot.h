/*
 * Robot.h (version Arduino)
 * Meme structure que embedded/robot_boyer_bruno.X/Robot.h.
 * talon et PWMUpdateSpeed sont retires : il n'y a pas de moteurs ici.
 */

#ifndef ROBOT_H
#define ROBOT_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct robotStateBITS {

    struct {
        unsigned char taskEnCours;

        float vitesseGaucheConsigne;
        float vitesseGaucheCommandeCourante;
        float vitesseDroiteConsigne;
        float vitesseDroiteCommandeCourante;
        float distanceTelemetreExGauche;
        float distanceTelemetreGauche;
        float distanceTelemetreCentre;
        float distanceTelemetreDroit;
        float distanceTelemetreExDroit;
        float targetAngle;
        float targetMagnitude;
        float vectorX;
        float vectorY;
    };
} ROBOT_STATE_BITS;

extern volatile ROBOT_STATE_BITS robotState;

#ifdef __cplusplus
}
#endif

#endif /* ROBOT_H */
