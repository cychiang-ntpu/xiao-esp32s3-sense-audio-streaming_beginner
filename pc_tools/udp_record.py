import socket
import wave

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind(("0.0.0.0", 50005))

wav = wave.open("xiao_record.wav", "wb")
wav.setnchannels(1)
wav.setsampwidth(2)
wav.setframerate(16000)

try:
    while True:
        data, _ = sock.recvfrom(4096)
        wav.writeframes(data)
except KeyboardInterrupt:
    pass

wav.close()
sock.close()
