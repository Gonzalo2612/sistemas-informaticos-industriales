// Mundo.cpp: implementation of the CMundoServidor class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoServidor.h"
#include "glut.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <pthread.h> //Para poder usar los threads
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundoServidor::CMundoServidor()
{
	Init();
	puntos1 = 0;
	puntos2 = 0;
}
//  DESTRUCTOR 
CMundoServidor::~CMundoServidor()
{
    close(fd_logger);
    for (int i = 0; i < (int)conexiones.size(); i++)
        conexiones[i].Close();
    servidor.Close();
}
void CMundoServidor::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}

void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) 
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundoServidor::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}

void CMundoServidor::OnTimer(int value)
{	
	jugador1.Mueve(0.025f);
	jugador2.Mueve(0.025f);
	esfera.Mueve(0.025f);
	int i;
	for(i=0;i<paredes.size();i++)
	{
		paredes[i].Rebota(esfera);
		paredes[i].Rebota(jugador1);
		paredes[i].Rebota(jugador2);
	}

	jugador1.Rebota(esfera);
	jugador2.Rebota(esfera);
	if(fondo_izq.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=2+2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=2+2*rand()/(float)RAND_MAX;
		puntos2++;
		char cad[200];
    sprintf(cad, "Jugador 2 marca 1 punto, lleva un total de %d puntos.\n", puntos2);
    write(fd_logger, cad, strlen(cad));
	}

	if(fondo_dcho.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=-2-2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=-2-2*rand()/(float)RAND_MAX;
		puntos1++;
		char cad[200];
    sprintf(cad, "Jugador 1 marca 1 punto, lleva un total de %d puntos.\n", puntos1);
    write(fd_logger, cad, strlen(cad));
	}
	
	//Salir tras los tres puntos
	if (puntos1 >= 3 || puntos2 >= 3)
{
    char cad[200];
    int ganador = (puntos1 >= 3) ? 1 : 2;
    sprintf(cad, "Jugador %d ha ganado la partida.\n", ganador);
    write(fd_logger, cad, strlen(cad));
    exit(0);
}
//Comparto datos a traves del atributo Practica3
pdatos->esfera = esfera;
    pdatos->raqueta1 = jugador1;

    switch (pdatos->accion) {
        case 1:  OnKeyboardDown('w', 0, 0); break;
        case -1: OnKeyboardDown('s', 0, 0); break;
        case 0:  jugador1.velocidad.y = 0;  break;
    }

//Nuevo P4
char cad[200];
    sprintf(cad, "%f %f %f %f %f %f %f %f %f %f %d %d",
            esfera.centro.x, esfera.centro.y,
            jugador1.x1, jugador1.y1, jugador1.x2, jugador1.y2,
            jugador2.x1, jugador2.y1, jugador2.x2, jugador2.y2,
            puntos1, puntos2);
            
            //P5 enviar info en vez de usar WRITE
    for (int i = 0; i < (int)conexiones.size(); i++)
    conexiones[i].Send(cad, sizeof(cad));

}

void CMundoServidor::OnKeyboardDown(unsigned char key, int x, int y)
{
	switch(key)
	{
//	case 'a':jugador1.velocidad.x=-1;break;
//	case 'd':jugador1.velocidad.x=1;break;
	case 's':jugador1.velocidad.y=-4;break;
	case 'w':jugador1.velocidad.y=4;break;
	case 'l':jugador2.velocidad.y=-4;break;
	case 'o':jugador2.velocidad.y=4;break;

	}
}

//SOCKET P5 threads/recibir comandos/ gestion de conexiones

struct ArgsHilo {
    CMundoServidor* p;
    int indice;
};

void* hilo_conexiones(void* d)
{
    CMundoServidor* p = (CMundoServidor*) d;
    p->GestionaConexiones();
    return NULL;
}

void* hilo_comandos(void* d)
{
    ArgsHilo* a = (ArgsHilo*) d;
    a->p->RecibeComandosJugador(a->indice);
    delete a;
    return NULL;
}

void CMundoServidor::GestionaConexiones()
{
    while (1) {
        Socket s = servidor.Accept();
        char nombre[100];
        s.Receive(nombre, sizeof(nombre));
        printf("Se ha conectado %s\n", nombre);

        conexiones.push_back(s);
        nombres.push_back(nombre);
        int indice = conexiones.size() - 1;

        ArgsHilo* a = new ArgsHilo;
        a->p = this;
        a->indice = indice;
        pthread_t th;
        pthread_create(&th, NULL, hilo_comandos, a);
    }
}

void CMundoServidor::RecibeComandosJugador(int indice)
{
    while (1) {
        usleep(10);
        char cad[100];
        int n = conexiones[indice].Receive(cad, sizeof(cad));
        if (n <= 0) break;
        unsigned char key = cad[0];

        Raqueta& r = (indice == 0) ? jugador1 : jugador2;
        if (key == 's') r.velocidad.y = -4;
        if (key == 'w') r.velocidad.y = 4;
    }
}
void CMundoServidor::Init()
{
	Plano p;
//pared inferior
	p.x1=-7;p.y1=-5;
	p.x2=7;p.y2=-5;
	paredes.push_back(p);

//superior
	p.x1=-7;p.y1=5;
	p.x2=7;p.y2=5;
	paredes.push_back(p);

	fondo_izq.r=0;
	fondo_izq.x1=-7;fondo_izq.y1=-5;
	fondo_izq.x2=-7;fondo_izq.y2=5;

	fondo_dcho.r=0;
	fondo_dcho.x1=7;fondo_dcho.y1=-5;
	fondo_dcho.x2=7;fondo_dcho.y2=5;

	//a la izq
	jugador1.g=0;
	jugador1.x1=-6;jugador1.y1=-1;
	jugador1.x2=-6;jugador1.y2=1;

	//a la dcha
	jugador2.g=0;
	jugador2.x1=6;jugador2.y1=-1;
	jugador2.x2=6;jugador2.y2=1;
	
	//Practica3 Proyecto para el bot
	int fd_bot = open("/tmp/datosBot", O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (fd_bot < 0) { perror("Error creando fichero del bot"); exit(1); }
    ftruncate(fd_bot, sizeof(DatosMemCompartida));
    void *org = mmap(NULL, sizeof(DatosMemCompartida),
                     PROT_READ | PROT_WRITE, MAP_SHARED, fd_bot, 0);
    if (org == MAP_FAILED) { perror("Error en mmap"); exit(1); }
    close(fd_bot);
    pdatos = (DatosMemCompartida *)org;
    pdatos->accion = 0;
	
	//Para abrir la tuberia en escritura Practica 2
	fd_logger = open("/tmp/FIFO_LOGGER", O_WRONLY);
    if (fd_logger < 0)
        perror("No puede abrirse el FIFO del logger");
        
        //Practica 5 cambiamos las tuberias por sockets
        
 char ip[] = "127.0.0.1";
int puerto = 4200;
if (servidor.InitServer(ip, puerto) == -1) {
    printf("Error al iniciar el servidor\n");
    exit(1);
}
conexiones.reserve(10);
pthread_create(&thid_conexiones, NULL, hilo_conexiones, this);
printf("Servidor esperando clientes...\n");
        
}
void CMundoServidor::OnKeyboardUp(unsigned char key, int x, int y)
{
	switch(key)
	{
	case 's': case 'w': jugador1.velocidad.y = 0; break;
	case 'l': case 'o': jugador2.velocidad.y = 0; break;
	}
}
