using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Robot_interface
{
    class Protocole
    {
        public const byte startOfFrame = 0xFE;
        
        public byte CalculateChecksum(int msgFunction, int msgPayloadLength, byte[] msgPayload)
        {
            byte checksum = startOfFrame;
            
            //Convertion de msgFunction(16bits) vers msgFunction LSB/MSB (8bits)
            checksum ^= (byte)(msgFunction >> 8);
            checksum ^= (byte)msgFunction;

            //Convertion de msgPayloadLenght(16bits) vers msgPayloadLenght LSB/MSB (8bits)
            checksum ^= (byte)(msgPayloadLength >> 8);
            checksum ^= (byte)msgPayloadLength;

            for (int i = 0; i < msgPayloadLength ;i++)
            {
                checksum ^= msgPayload[i];
            }
            
            return checksum; 
        }

        public void UartEncodeAndSendMessage(int msgFunction, int msgPayloadLength, byte[] msgPayload)
        {
            byte[] trame = new byte[6 + msgPayloadLength];

            trame[0] = startOfFrame;
            trame[1] = (byte)(msgFunction >> 8);
            trame[2] = (byte)msgFunction;
            trame[3] = (byte)(msgPayloadLength >> 8);
            trame[4] = (byte)msgPayloadLength;

            for(int i = 0; i < msgPayloadLength; i++)
            {
                trame[5+i] = msgPayload[i];
            }

            trame[msgPayloadLength + 5] = CalculateChecksum(msgFunction, msgPayloadLength, msgPayload);

            //serialPort1.Write(trame, 0, trame.Length);
        }
    }
}
