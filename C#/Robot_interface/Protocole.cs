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
            byte msb_msgFunction = (byte)(msgFunction >> 8);
            byte lsb_msgFunction = (byte)msgFunction;

            //Convertion de msgPayloadLenght(16bits) vers msgPayloadLenght LSB/MSB (8bits)
            byte msb_msgPayloadLenght = (byte)(msgPayloadLength >> 8);
            byte lsb_msgPayloadLenght = (byte)msgPayloadLength;

            for (int i = 0; ;i++)
            {

            }
            return checksum; 
        }
    }
}
