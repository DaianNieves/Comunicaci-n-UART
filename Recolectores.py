from machine import UART, Pin
import time

# --- Configuración del UART en la Pico W ---

# ID del UART (El 1 funciona en GP8/GP9)
UART_ID = 1

# Velocidad - ¡Debe ser 9600 para coincidir con el Arduino!
BAUDRATE = 9600 

# Pin TX de la Pico (Transmisor)
# Va al Pin D2 (RX) del Arduino
TX_PIN_NUM = 8    # Pin físico 11 (GP8)

# Pin RX de la Pico (Receptor)
# Recibe del Pin D3 (TX) del Arduino
RX_PIN_NUM = 9    # Pin físico 12 (GP9)

# Inicializa el UART
uart = UART(UART_ID, 
            baudrate=BAUDRATE, 
            tx=Pin(TX_PIN_NUM), 
            rx=Pin(RX_PIN_NUM))

# --- Mensajes de inicio ---
print("--- Pico W lista ---")
print(f"UART ID: {UART_ID} a {BAUDRATE} baudios")
print(f"TX (enviando) en Pin {TX_PIN_NUM} (Físico 11)")
print(f"RX (recibiendo) en Pin {RX_PIN_NUM} (Físico 12)")
print("--------------------")
print("Esperando datos del Arduino...")

# Bucle principal para leer datos
while True:
    try:
        # 1. Comprueba si hay algún dato esperando
        if uart.any(): 
            
            # 2. Lee una línea completa (hasta el salto de línea '\n')
            #    El Arduino usa .println(), así que esto funciona perfecto.
            data = uart.readline()
            
            # 3. Decodifica los bytes a un string (texto)
            #    .strip() elimina el salto de línea para que se vea limpio
            text = data.decode('utf-8').strip()
            
            # 4. Imprime el mensaje recibido en la consola
            print(f"Recibido: '{text}'")

    except Exception as e:
        # Imprime un error si algo falla (ej. datos corruptos)
        print(f"Error al leer: {e}")
        
    # Pequeña pausa para que el bucle no sature el CPU
    time.sleep_ms(50)