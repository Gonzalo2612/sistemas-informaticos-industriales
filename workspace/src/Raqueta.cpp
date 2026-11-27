#include "Raqueta.h"
#include "glut.h"

Raqueta::Raqueta()
{
	velocidad.x = 0;
	velocidad.y = 0;
}

Raqueta::~Raqueta()
{
}

void Raqueta::Dibuja()
{
	Plano::Dibuja();   // se dibuja como un plano (con su color r,g,b)
}

void Raqueta::Mueve(float t)
{
	x1 += velocidad.x * t;
	y1 += velocidad.y * t;
	x2 += velocidad.x * t;
	y2 += velocidad.y * t;
}
