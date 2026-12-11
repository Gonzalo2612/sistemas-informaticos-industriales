// Mundo.h: interface for the CMundoServidor class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
#define AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_

#include <string>
#include <vector>
#include "Plano.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Esfera.h"
#include "Raqueta.h"
#include "DatosMemCompartida.h"
#include "Socket.h" //P5 Sockets
class CMundoServidor  
{
public:
	void Init();
	CMundoServidor();
	virtual ~CMundoServidor();	
	int fd_logger; //Tuberia
        //int fd_sc; // tubería servidor -> cliente (coordenadas)
        //int fd_cs; // tubería cliente -> servidor (teclas)
       Socket servidor;
       std::vector<Socket> conexiones;
       std::vector<std::string> nombres;
       pthread_t thid_conexiones;
       void GestionaConexiones();
      void RecibeComandosJugador(int indice);
	
	void InitGL();	
	void OnKeyboardDown(unsigned char key, int x, int y);
	void OnKeyboardUp(unsigned char key, int x, int y); 
	void OnTimer(int value);
	void OnDraw();	

	Esfera esfera;
	std::vector<Plano> paredes;
	Plano fondo_izq;
	Plano fondo_dcho;
	Raqueta jugador1;
	Raqueta jugador2;
	DatosMemCompartida *pdatos; // Puntero al atributo

	int puntos1;
	int puntos2;
};

#endif // !defined(AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
