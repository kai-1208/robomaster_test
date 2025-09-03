#include "mbed.h"

BufferedSerial pc(USBTX, USBRX, 115200);
CAN can(PA_11, PA_12, (int)1e6);

int motor_power = 0;
int motor_id = 3;

void canSend(int16_t id1, int16_t id2, int16_t id3, int16_t id4) {
    uint8_t data[8];
    data[0] = id1 >> 8;
    data[1] = id1 & 0xFF;
    data[2] = id2 >> 8;
    data[3] = id2 & 0xFF;
    data[4] = id3 >> 8;
    data[5] = id3 & 0xFF;
    data[6] = id4 >> 8;
    data[7] = id4 & 0xFF;

    CANMessage msg(0x200, data, 8);
    can.write(msg);
}

int main () {
    char c;
    while (1) {
        if (pc.readable()) {
            pc.read(&c, 1);
            
            if (c=='a')         motor_power = 0;
            else if (c=='s')    motor_power = 4000;
            else if (c=='d')    motor_power = 6000;
            else if (c=='f')    motor_power = -4000; 
            else                motor_power = 0;

            printf("motor_id: %d, motor_power: %d\n", motor_id, motor_power);
        }

        int16_t output = static_cast<int16_t>(motor_power);
            if (motor_id == 1)      canSend(output, 0, 0, 0);
            else if (motor_id == 2) canSend(0, output, 0, 0);
            else if (motor_id == 3) canSend(0, 0, output, 0);
            else if (motor_id == 4) canSend(0, 0, 0, output);
            else                    canSend(0, 0, 0, 0);

        ThisThread::sleep_for(10ms);
    }
}