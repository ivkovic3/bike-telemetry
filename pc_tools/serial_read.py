# Continuously read text lines sent by the MSP430 over the LaunchPad backchannel UART
import serial
# COM5 = "MSP Application UART1", 9600 baud, 8N1 (pyserial default)
# timeout=1: readline() gives up after 1s if no '\n' arrives
ser = serial.Serial('COM5', 9600, timeout=1)
while True:
    line = ser.readline() # read bytes until '\n' or timeout; b'' if nothing arrived
    if(line != b''):# skip empty reads caused by timeout
        line_strip = line.decode(errors='replace').strip() # strip() removes the trailing '\r\n'
        #invalid bytes (e.g. reset glitch) become '?' instead of crashing
        print('Line is:', line_strip) 