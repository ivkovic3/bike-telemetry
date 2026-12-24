import serial
ser = serial.Serial('COM5', 9600, timeout=1)
ser.write(b'k')
answer = ser.read(1)
print('Received:', answer)
ser.close()