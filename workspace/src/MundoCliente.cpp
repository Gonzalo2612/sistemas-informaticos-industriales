// Mundo.cpp: implementation of the CMundoCliente class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoCliente.h"
#include "glut.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <sys/mman.h>
#include <sys/stat.h>
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundoCliente::CMundoCliente()
{
	Init();
	puntos1 = 0;
	puntos2 = 0;
}

CMundoCliente::~CMundoCliente()
{
    s_comunicacion.Close();
    if (usar_bot) munmap(pdatos, sizeof(DatosMemCompartida));
}

void CMundoCliente::InitGL()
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
void CMundoCliente::OnDraw()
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

void CMundoCliente::OnTimer(int value)
{
    char cad[200];
    int n = s_comunicacion.Receive(cad, sizeof(cad));
    if (n <= 0) exit(0);

    sscanf(cad, "%f %f %f %f %f %f %f %f %f %f %d %d",
           &esfera.centro.x, &esfera.centro.y,
           &jugador1.x1, &jugador1.y1, &jugador1.x2, &jugador1.y2,
           &jugador2.x1, &jugador2.y1, &jugador2.x2, &jugador2.y2,
           &puntos1, &puntos2);

    if (usar_bot) {
        pdatos->esfera = esfera;
        pdatos->raqueta1 = jugador1;
        if (pdatos->accion == 1)  OnKeyboardDown('w', 0, 0);
        if (pdatos->accion == -1) OnKeyboardDown('s', 0, 0);
    }
}

void CMundoCliente::OnKeyboardDown(unsigned char key, int x, int y)
{
    char cad[100];
    sprintf(cad, "%c", key);
    s_comunicacion.Send(cad, sizeof(cad));//P5
}

void CMundoCliente::Init()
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
	
	//Quito el open del looger de P2 para P4
	//Para abrir la tuberia en escritura Practica 2
	//fd_logger = open("/tmp/FIFO_LOGGER", O_WRONLY);
    //if (fd_logger < 0)
      //  perror("No puede abrirse el FIFO del logger");
      
      
      //P5 proyeccion con mmap del bot
      
    char nombre[100];
printf("Introduce tu nombre: ");
scanf("%99s", nombre);

char resp;
printf("¿Usar bot para controlar tu raqueta? (s/n): ");
scanf(" %c", &resp);
usar_bot = (resp == 's');

 // Fichero proyectado para el bot (solo si se usa)
    if (usar_bot) {
        int fd_bot = open("/tmp/datosBot", O_RDWR | O_CREAT | O_TRUNC, 0666);
        if (fd_bot < 0) { perror("Error creando fichero del bot"); exit(1); }
        ftruncate(fd_bot, sizeof(DatosMemCompartida));
        void *org = mmap(NULL, sizeof(DatosMemCompartida),
                         PROT_READ | PROT_WRITE, MAP_SHARED, fd_bot, 0);
        if (org == MAP_FAILED) { perror("Error en mmap"); exit(1); }
        close(fd_bot);
        pdatos = (DatosMemCompartida *)org;
        pdatos->accion = 0;
    }
    
    //Conexion con el servidor

   char ip[] = "127.0.0.1";
    int puerto = 4200;
    if (s_comunicacion.Connect(ip, puerto) == -1) {
        printf("No se pudo conectar con el servidor\n");
        exit(1);
    }
    s_comunicacion.Send(nombre, sizeof(nombre));
}
void CMundoCliente::OnKeyboardUp(unsigned char key, int x, int y)
{
	switch(key)
	{
	case 's': case 'w': jugador1.velocidad.y = 0; break;
	case 'l': case 'o': jugador2.velocidad.y = 0; break;
	}
}
