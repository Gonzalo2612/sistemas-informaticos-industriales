# Juego de Pong

#Practica 1

He creado el juego del tenis, los comandos para poder moverse son `w` y `s` para mover la raqueta izquierda,  `o` y `l` para mover la raqueta derecha, he modificado todos los .cpp y algunos .h para lograr una mejor cohesion de la clase mundo. Las esferas son capaces de rebotar tanto con el entorno como con las raquetas.

#Practica 2

He modificado la clase logger para crear una tuberia FIFO y que ambas consolas se comuniquen entre ellas,  en una hago ./tenis y en la otra ./logger , cada vez que se actualiza un punto, se modifica la consola para avisar de este punto.

#Practica 3

En esta practica programo la clase bot que mediante un puntero accede a la clase esfera y raqueta para calcular la mejor posicion en funcion a la trayectoria de la esfera. Mediante mmap se hace una proyeccion del bot con los punteros asociados para que el SO tenga que trabajar menos y asi lograr una respuesta mas rapida.
Todo queda implementado dentro de la clase mundo modificando los metodos onTimer() y onInit(). Seguimos usando un terminal con el logger para que nos indique los puntos que lleva cada uno de los jugadores.


#Practica 4

Creo el thread en el MundoServidor, luego los conecto mediante la tuberia y se pasan la informacion mediante el ONTimer a traves de ssprintf, al final abro 4 terminales ./logger ./servidor ./cliente y ./bot, se abren dos terminales iguales, el jugador de la izquierda es un bot y nosotros podemos controlar el de la derecha. El logger lleva recuento de los puntos.
