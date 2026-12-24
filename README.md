# Sensor de Aparcamiento


Este proyecto consiste en el diseño y la implementación de un sensor de aparcamiento utilizando una placa de Arduino. El sistema mide la distancia entre el vehículo y un obstáculo mediante un sensor de ultrasonidos, y da al conductor avisos visuales y sonoros en tiempo real en función de la distancia. A medida que la distancia disminuye, se encienden de manera progresiva tres LEDs de colores (verde, amarillo y rojo) y emite pitidos cada vez mas rápidos a través de un buzzer, imitando el comportamiento de los sensores de aparcamiento que podemos encontrar en los vehículos. Adicionalmente, la distancia medida se muestra en una pantalla LCD que se actualiza en tiempo real. El contraste de la pantalla se realiza mediante un potenciómetro, dando versatilidad al sistema para diferentes condiciones lumínicas.

## Archivos

- `Sensor de aparcamiento.ino`: código principal del proyecto.

## Componentes

- Arduino UNO
- Sensor ultrasónico HC-SR04
- Pantalla LCD 16x2
- LED rojo, amarillo y verde
- Buzzer
- Potenciómetro 10k
- Resistencias 220 ohmios

## Código

El código está escrito en C++ para Arduino IDE y utiliza la librería `LiquidCrystal`, incluida con el IDE. El sensor recibe un pulso de 10 microsegundos y la respuesta tiene un timeout de 30 milisegundos; si no se recibe eco, se indica en la pantalla y en el monitor serie, sin activar una falsa alerta de proximidad.

Las alertas se actualizan sin pausas largas: a 40 cm o más se enciende el LED verde; entre 20 y 39 cm, el amarillo y pitidos cada 700 ms; entre 6 y 19 cm, el rojo y pitidos cada 250 ms; a 5 cm o menos, el rojo y un tono continuo. La distancia y el estado también se muestran en la pantalla LCD.

## Diagrama del proyecto
<img width="1270" height="750" alt="image" src="https://github.com/user-attachments/assets/107e4aa0-893d-408b-b7cc-4bf8184ae80d" />



