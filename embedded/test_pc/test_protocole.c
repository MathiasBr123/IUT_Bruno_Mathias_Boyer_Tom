/*
 * test_protocole.c
 * Maquette de test sur PC du protocole UART (partie 3.2), sans carte dsPIC.
 *
 * Principe : la trame construite par UartEncodeAndSendMessage est affichee en
 * hexadecimal, comparee a une trame de reference calculee a la main, puis
 * renvoyee octet par octet dans UartDecodeMessage (comme un loopback).
 * Le message decode est enfin affiche avec ses valeurs.
 *
 * ---------------------------------------------------------------------------
 * Compilation
 *   Visual Studio : ouvrir "Developer PowerShell for VS" (ou l'invite de
 *   commandes developpeur), aller dans ce dossier, puis :
 *       cl /W4 test_protocole.c
 *   gcc (MinGW, MSYS2, Linux) :
 *       gcc -Wall -o test_protocole test_protocole.c
 *
 * Utilisation
 *   test_protocole                 menu interactif
 *   test_protocole 1               trame n°1 (liste avec : test_protocole aide)
 *   test_protocole 3 corrompu      un octet est modifie pendant le transfert :
 *                                  le checksum doit rejeter le message
 *   test_protocole 2 parasites     des octets parasites arrivent avant la
 *                                  trame : le decodeur doit se resynchroniser
 *   test_protocole perso 0080 42 6F 6E
 *                                  fonction et payload au choix (en hexa)
 * ---------------------------------------------------------------------------
 *
 * Attention : sur le PC un int fait 32 bits, sur le dsPIC il en fait 16.
 * Pour des fonctions et des longueurs < 0x8000, le comportement est le meme.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========================================================================= */
/* Partie 1 : remplacement des fichiers du dsPIC (UART_Protocol.h, CB_TX1)   */
/* ========================================================================= */

#define MAX_PAYLOAD_LENGTH 128

/* Sur le dsPIC, SendMessage met la trame dans le buffer circulaire CB_TX1.
 * Ici, elle la copie simplement dans ce tableau pour que main() la lise. */
static unsigned char trameEnvoyee[6 + MAX_PAYLOAD_LENGTH];
static int longueurTrameEnvoyee = 0;

void SendMessage(unsigned char* message, int length)
{
    int i;
    longueurTrameEnvoyee = length;
    for (i = 0; i < length && i < (int)sizeof(trameEnvoyee); i++)
    {
        trameEnvoyee[i] = message[i];
    }
}

/* Definie plus bas (partie 3), appelee par UartDecodeMessage */
void UartProcessDecodedMessage(int function, int payloadLength, unsigned char* payload);

/* ========================================================================= */
/* Partie 2 : TON code, copie de UART_Protocol.c                            */
/* Seule modification : la syntaxe de l'enum, ecrite en C                    */
/* (enum StateReception, et Waiting au lieu de StateReception.Waiting).      */
/* ========================================================================= */

enum StateReception {
    Waiting,
    FunctionMSB,
    FunctionLSB,
    PayloadLengthMSB,
    PayloadLengthLSB,
    Payload,
    CheckSum
};

const unsigned char SOF = 0xFE;

unsigned char UartCalculateChecksum(int msgFunction, int msgPayloadLength, unsigned char* msgPayload)
{
    unsigned char cheksum = 0;

    cheksum = cheksum ^ SOF;

    //XOR avec msgFoncton cast en 8bits avec msgFunction MSB/LSB
    cheksum = cheksum ^ (char)(msgFunction >> 8);
    cheksum = cheksum ^ (char)msgFunction;
    //XOR avec msgFoncton cast en 8bits avec msgPayloadLength MSB/LSB
    cheksum = cheksum ^ (char)(msgPayloadLength >> 8);
    cheksum = cheksum ^ (char)msgPayloadLength;

    //XOR octet par octet avec msgPayload
    for(int i = 0; i < msgPayloadLength; i++)
    {
        cheksum = cheksum ^ msgPayload[i];
    }

    return cheksum;
}

void UartEncodeAndSendMessage(int msgFunction, int msgPayloadLength, unsigned char* msgPayload)
{
    unsigned char trame[6 + MAX_PAYLOAD_LENGTH];

    trame[0] = SOF;
    trame[1] = (char)(msgFunction >> 8);
    trame[2] = (char)msgFunction;
    trame[3] = (char)(msgPayloadLength >> 8);
    trame[4] = (char)msgPayloadLength;

    for(int i = 0; i < msgPayloadLength; i++)
    {
    trame[i + 5] = msgPayload[i];
    }

    //Calcule de cheksum de la trame
    trame[msgPayloadLength + 5] = UartCalculateChecksum(msgFunction, msgPayloadLength, msgPayload);

    //Envois de la tramme sur le buffer circulere
    SendMessage(trame, 6 + msgPayloadLength);
}

enum StateReception rcvState = Waiting;

int msgDecodedFunction = 0;
int msgDecodedPayloadLength = 0;
unsigned char msgDecodedPayload[MAX_PAYLOAD_LENGTH];
unsigned char receivedChecksum = 0;
int msgDecodedPayloadIndex = 0;

void UartDecodeMessage(unsigned char c)
{
    switch (rcvState)
    {
        case Waiting:
            if (c == 0xFE)
            {
                rcvState = FunctionMSB;
            }
        break;

        case FunctionMSB:
            msgDecodedFunction = (c << 8);

            rcvState = FunctionLSB;
        break;

        case FunctionLSB:
            msgDecodedFunction = (msgDecodedFunction | c);

            rcvState = PayloadLengthMSB;
        break;

        case PayloadLengthMSB:
            msgDecodedPayloadLength = (c << 8);

            rcvState = PayloadLengthLSB;
        break;

        case PayloadLengthLSB:
            msgDecodedPayloadLength = (msgDecodedPayloadLength | c);

            if (msgDecodedPayloadLength > MAX_PAYLOAD_LENGTH)
            {
                rcvState = Waiting;
            }else if(msgDecodedPayloadLength > 0)
            {
                rcvState = Payload;
                msgDecodedPayloadIndex = 0;
            }else if(msgDecodedPayloadLength == 0)
            {
                rcvState = CheckSum;
            }

        break;

        case Payload:

            msgDecodedPayload[msgDecodedPayloadIndex] = c;
            msgDecodedPayloadIndex++;

            if(msgDecodedPayloadIndex == msgDecodedPayloadLength)
            {
                rcvState = CheckSum;
                msgDecodedPayloadIndex = 0;
            }
        break;

        case CheckSum:

            receivedChecksum = c;

        if (UartCalculateChecksum(msgDecodedFunction, msgDecodedPayloadLength, msgDecodedPayload) == receivedChecksum)
        {
                UartProcessDecodedMessage(msgDecodedFunction, msgDecodedPayloadLength, msgDecodedPayload);
        }
            rcvState = Waiting;
        break;

        default:
            rcvState = Waiting;
        break;
    }
}

/* ========================================================================= */
/* Partie 3 : affichage du message decode                                    */
/* Sur le dsPIC, UartProcessDecodedMessage agira sur le robot (LED,          */
/* moteurs...). Ici, elle affiche seulement ce qui a ete compris.            */
/* ========================================================================= */

#define FCT_TEXTE      0x0080
#define FCT_LED        0x0020
#define FCT_TELEMETRES 0x0030
#define FCT_VITESSES   0x0040

static int nombreMessagesDecodes = 0;

void UartProcessDecodedMessage(int function, int payloadLength, unsigned char* payload)
{
    int i;
    nombreMessagesDecodes++;

    printf("\n=== Message decode (checksum valide) ===\n");
    printf("  Fonction : 0x%04X\n", function);
    printf("  Longueur : %d octet(s)\n", payloadLength);

    switch (function)
    {
        case FCT_TEXTE:
            printf("  Type     : texte\n  Texte    : \"");
            for (i = 0; i < payloadLength; i++)
                putchar(payload[i]);
            printf("\"\n");
            break;

        case FCT_LED:
            printf("  Type     : LED\n");
            if (payloadLength == 2)
                printf("  LED      : %d (%s)\n", payload[0], payload[1] ? "allumee" : "eteinte");
            else
                printf("  ERREUR   : une LED attend 2 octets\n");
            break;

        case FCT_TELEMETRES:
            printf("  Type     : telemetres IR\n");
            if (payloadLength == 3)
                printf("  Gauche   : %d cm\n  Centre   : %d cm\n  Droit    : %d cm\n",
                       payload[0], payload[1], payload[2]);
            else
                printf("  ERREUR   : les telemetres attendent 3 octets\n");
            break;

        case FCT_VITESSES:
            printf("  Type     : vitesses moteurs\n");
            if (payloadLength == 2)
                printf("  Gauche   : %d %%\n  Droite   : %d %%\n", payload[0], payload[1]);
            else
                printf("  ERREUR   : les vitesses attendent 2 octets\n");
            break;

        default:
            printf("  Type     : fonction inconnue\n  Payload  :");
            for (i = 0; i < payloadLength; i++)
                printf(" %02X", payload[i]);
            printf("\n");
            break;
    }
}

/* ========================================================================= */
/* Partie 4 : le banc de test                                                */
/* ========================================================================= */

typedef struct {
    const char* nom;
    int fonction;
    int longueur;
    unsigned char payload[8];
    int longueurAttendue;
    unsigned char attendue[16];   /* trame de reference, calculee a la main */
} TrameTest;

static const TrameTest trames[] = {
    { "Texte \"Bonjour\"", FCT_TEXTE, 7, { 'B','o','n','j','o','u','r' },
      13, { 0xFE,0x00,0x80,0x00,0x07,0x42,0x6F,0x6E,0x6A,0x6F,0x75,0x72,0x38 } },
    { "LED 2 allumee", FCT_LED, 2, { 2, 1 },
      8, { 0xFE,0x00,0x20,0x00,0x02,0x02,0x01,0xDF } },
    { "Telemetres 40 / 60 / 65 cm", FCT_TELEMETRES, 3, { 40, 60, 65 },
      9, { 0xFE,0x00,0x30,0x00,0x03,0x28,0x3C,0x41,0x98 } },
    { "Vitesses 55 % / 15 %", FCT_VITESSES, 2, { 55, 15 },
      8, { 0xFE,0x00,0x40,0x00,0x02,0x37,0x0F,0x84 } },
};
#define NB_TRAMES ((int)(sizeof(trames) / sizeof(trames[0])))

static const char* nomEtat(enum StateReception e)
{
    switch (e)
    {
        case Waiting:          return "Waiting";
        case FunctionMSB:      return "FunctionMSB";
        case FunctionLSB:      return "FunctionLSB";
        case PayloadLengthMSB: return "PayloadLengthMSB";
        case PayloadLengthLSB: return "PayloadLengthLSB";
        case Payload:          return "Payload";
        case CheckSum:         return "CheckSum";
        default:               return "?";
    }
}

static void afficherOctets(const char* titre, const unsigned char* t, int n)
{
    int i;
    printf("%s (%d octets) :", titre, n);
    for (i = 0; i < n; i++)
        printf(" %02X", t[i]);
    printf("\n");
}

static void afficherAide(void)
{
    int i;
    printf("Trames disponibles :\n");
    for (i = 0; i < NB_TRAMES; i++)
        printf("  %d : %s (fonction 0x%04X)\n", i + 1, trames[i].nom, trames[i].fonction);
    printf("\nOptions apres le numero : corrompu, parasites\n");
    printf("Trame libre : test_protocole perso <fonction hexa> <octets hexa...>\n");
    printf("  exemple   : test_protocole perso 0080 48 69\n");
}

/* Encode, verifie, puis decode une trame. Renvoie 0 si tout est conforme. */
static int executerTest(int fonction, int longueur, unsigned char* payload,
                        const unsigned char* attendue, int longueurAttendue,
                        int corrompu, int parasites)
{
    unsigned char recue[6 + MAX_PAYLOAD_LENGTH + 4];
    int n = 0, i, erreurs = 0;
    int doitEtreAccepte = !corrompu;

    if (longueur > MAX_PAYLOAD_LENGTH)
    {
        printf("Payload trop longue (%d > %d)\n", longueur, MAX_PAYLOAD_LENGTH);
        return 1;
    }

    /* 1) Encodage par TON code */
    longueurTrameEnvoyee = 0;
    UartEncodeAndSendMessage(fonction, longueur, payload);
    printf("\n--- 1) Encodage : UartEncodeAndSendMessage ---\n");
    afficherOctets("Trame construite ", trameEnvoyee, longueurTrameEnvoyee);

    /* 2) Comparaison avec la reference independante */
    if (attendue != NULL)
    {
        afficherOctets("Trame de reference", attendue, longueurAttendue);
        if (longueurTrameEnvoyee != longueurAttendue)
        {
            printf("ECART : longueur %d au lieu de %d\n", longueurTrameEnvoyee, longueurAttendue);
            erreurs++;
        }
        else
        {
            for (i = 0; i < longueurAttendue; i++)
            {
                if (trameEnvoyee[i] != attendue[i])
                {
                    printf("ECART a l'indice %d : %02X au lieu de %02X\n", i, trameEnvoyee[i], attendue[i]);
                    erreurs++;
                }
            }
        }
        printf(erreurs ? "=> Encodage FAUX\n" : "=> Encodage conforme a la reference\n");
    }

    /* 3) "Transmission" : parasites et corruption eventuels */
    if (parasites)
    {
        recue[n++] = 0x12;
        recue[n++] = 0x00;
        recue[n++] = 0x34;
    }
    for (i = 0; i < longueurTrameEnvoyee; i++)
        recue[n++] = trameEnvoyee[i];
    if (corrompu)
    {
        int indice = n - 2;   /* avant-dernier octet : dernier octet de payload */
        printf("\nCorruption : l'octet %02X devient %02X pendant le transfert\n",
               recue[indice], (unsigned char)(recue[indice] ^ 0x01));
        recue[indice] ^= 0x01;
    }

    /* 4) Decodage par TON code, octet par octet */
    printf("\n--- 2) Decodage : UartDecodeMessage ---\n");
    printf("Octet  Etat avant           ->  Etat apres\n");
    nombreMessagesDecodes = 0;
    for (i = 0; i < n; i++)
    {
        enum StateReception avant = rcvState;
        UartDecodeMessage(recue[i]);
        printf(" %02X    %-18s  ->  %s\n", recue[i], nomEtat(avant), nomEtat(rcvState));
    }
    if (rcvState == CheckSum || rcvState == Payload)
        printf("(attention : le decodeur attend encore des octets)\n");

    /* 5) Bilan */
    printf("\n--- Bilan ---\n");
    if (nombreMessagesDecodes == 0)
        printf("Aucun message accepte (checksum faux ou trame incomplete).\n");
    if (doitEtreAccepte && nombreMessagesDecodes != 1)
    {
        printf("ECHEC : le message aurait du etre accepte.\n");
        erreurs++;
    }
    else if (!doitEtreAccepte && nombreMessagesDecodes != 0)
    {
        printf("ECHEC : la trame corrompue aurait du etre rejetee.\n");
        erreurs++;
    }
    printf(erreurs ? "RESULTAT : ECHEC\n" : "RESULTAT : OK\n");
    return erreurs ? 1 : 0;
}

int main(int argc, char* argv[])
{
    char ligne[64];
    int choix = 0, i, corrompu = 0, parasites = 0;

    if (argc >= 2 && strcmp(argv[1], "aide") == 0)
    {
        afficherAide();
        return 0;
    }

    /* Trame libre : perso <fonction> <octets...> */
    if (argc >= 3 && strcmp(argv[1], "perso") == 0)
    {
        unsigned char payload[MAX_PAYLOAD_LENGTH];
        int fonction = (int)strtol(argv[2], NULL, 16);
        int longueur = argc - 3;
        if (longueur > MAX_PAYLOAD_LENGTH)
        {
            printf("Trop d'octets (maximum %d)\n", MAX_PAYLOAD_LENGTH);
            return 1;
        }
        for (i = 0; i < longueur; i++)
            payload[i] = (unsigned char)strtol(argv[3 + i], NULL, 16);
        printf("Trame libre : fonction 0x%04X, %d octet(s) de payload\n", fonction, longueur);
        return executerTest(fonction, longueur, payload, NULL, 0, 0, 0);
    }

    if (argc >= 2)
    {
        choix = atoi(argv[1]);
        for (i = 2; i < argc; i++)
        {
            if (strcmp(argv[i], "corrompu") == 0)  corrompu = 1;
            if (strcmp(argv[i], "parasites") == 0) parasites = 1;
        }
    }
    else
    {
        afficherAide();
        printf("\nNumero de la trame : ");
        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
            return 1;
        choix = atoi(ligne);
    }

    if (choix < 1 || choix > NB_TRAMES)
    {
        printf("Numero invalide.\n\n");
        afficherAide();
        return 1;
    }

    {
        const TrameTest* t = &trames[choix - 1];
        unsigned char payload[8];
        memcpy(payload, t->payload, sizeof(payload));
        printf("Trame %d : %s\n", choix, t->nom);
        return executerTest(t->fonction, t->longueur, payload,
                            t->attendue, t->longueurAttendue, corrompu, parasites);
    }
}
